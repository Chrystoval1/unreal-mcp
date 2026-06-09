"""Offline tests for the Gemini provider adapter.

No network or API key: the ``google-genai`` async client is replaced with a fake
that returns a scripted async stream and records the request the adapter builds.
"""

from __future__ import annotations

import asyncio
from typing import Any, Dict, List, Optional

import pytest

from google.genai import errors as genai_errors

import providers.gemini_provider as gp
from providers.base import (
    AuthError,
    TextDelta,
    ToolCall,
    ToolCallRequested,
    ToolSpec,
    TurnComplete,
    Usage,
)

EMPTY = {"type": "object", "properties": {}}
SPAWN = ToolSpec(
    "spawn_actor",
    "Spawn an actor",
    {
        "type": "object",
        "properties": {"name": {"type": "string"}},
        "required": ["name"],
    },
    "editor",
)


# --------------------------------------------------------------------------- #
# Fakes mirroring the google-genai SDK surface the adapter touches
# --------------------------------------------------------------------------- #


class FakePart:
    def __init__(self, *, text=None, function_call=None):
        self.text = text
        self.function_call = function_call


class FakeFunctionCall:
    def __init__(self, name, args, id=None):
        self.name = name
        self.args = args
        self.id = id


class FakeContent:
    def __init__(self, parts):
        self.parts = parts


class FakeCandidate:
    def __init__(self, parts):
        self.content = FakeContent(parts)


class FakeUsage:
    def __init__(self, prompt, candidates):
        self.prompt_token_count = prompt
        self.candidates_token_count = candidates


class FakeChunk:
    def __init__(self, parts, *, usage=None):
        self.candidates = [FakeCandidate(parts)]
        self.usage_metadata = usage


class FakeModel:
    def __init__(self, name):
        self.name = name


def _api_error(code: int) -> genai_errors.APIError:
    err = genai_errors.APIError.__new__(genai_errors.ClientError)
    err.code = code
    err.message = f"http {code}"
    Exception.__init__(err, f"http {code}")
    return err


class FakeAsyncModels:
    def __init__(self, *, chunks=None, models=None, error=None):
        self._chunks = chunks or []
        self._models = models or []
        self._error = error
        self.last_request: Optional[Dict[str, Any]] = None

    async def generate_content_stream(self, *, model, contents, config):
        self.last_request = {"model": model, "contents": contents, "config": config}
        if self._error is not None:
            raise self._error

        async def _gen():
            for chunk in self._chunks:
                yield chunk

        return _gen()

    async def list(self, *, config=None):
        models = self._models

        class _Pager:
            def __aiter__(self_inner):
                async def _it():
                    for m in models:
                        yield m

                return _it()

        return _Pager()


class FakeAio:
    def __init__(self, models):
        self.models = models


class FakeClient:
    def __init__(self, models):
        self.aio = FakeAio(models)


def _install_client(monkeypatch, fake_models: FakeAsyncModels) -> None:
    """Patch genai.Client inside the adapter so a fake client is used."""

    def _factory(*, api_key):  # noqa: ARG001 - signature parity
        return FakeClient(fake_models)

    monkeypatch.setattr(gp.genai, "Client", _factory)


async def _drain(provider, **kw) -> List[Any]:
    kw.setdefault("tools", [])
    events: List[Any] = []
    async for ev in provider.stream_turn(model="gemini-3.5-flash", system="sys", **kw):
        events.append(ev)
    return events


# --------------------------------------------------------------------------- #
# 1) Plain text turn
# --------------------------------------------------------------------------- #


async def test_plain_text_turn(monkeypatch):
    chunks = [
        FakeChunk([FakePart(text="Hello ")]),
        FakeChunk(
            [FakePart(text="world")],
            usage=FakeUsage(prompt=11, candidates=3),
        ),
    ]
    models = FakeAsyncModels(chunks=chunks)
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    events = await _drain(provider, messages=[{"role": "user", "content": "hi"}])

    deltas = [e for e in events if isinstance(e, TextDelta)]
    assert [d.text for d in deltas] == ["Hello ", "world"]

    completes = [e for e in events if isinstance(e, TurnComplete)]
    assert len(completes) == 1
    done = completes[0]
    assert done.stop_reason == "end_turn"
    assert done.text == "Hello world"
    assert done.tool_calls == []
    assert done.input_tokens == 11
    assert done.output_tokens == 3
    assert any(isinstance(e, Usage) for e in events)


# --------------------------------------------------------------------------- #
# 2) Tool-call turn
# --------------------------------------------------------------------------- #


async def test_tool_call_turn(monkeypatch):
    fc = FakeFunctionCall(name="spawn_actor", args={"name": "Cube"})
    chunks = [
        FakeChunk(
            [FakePart(function_call=fc)],
            usage=FakeUsage(prompt=20, candidates=8),
        ),
    ]
    models = FakeAsyncModels(chunks=chunks)
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    events: List[Any] = []
    async for ev in provider.stream_turn(
        model="gemini-3.5-flash",
        system="sys",
        messages=[{"role": "user", "content": "spawn a cube"}],
        tools=[SPAWN],
    ):
        events.append(ev)

    requested = [e for e in events if isinstance(e, ToolCallRequested)]
    assert len(requested) == 1
    call = requested[0].call
    assert call.name == "spawn_actor"
    assert call.arguments == {"name": "Cube"}
    assert isinstance(call.arguments, dict)

    done = [e for e in events if isinstance(e, TurnComplete)][0]
    assert done.stop_reason == "tool_use"
    assert len(done.tool_calls) == 1
    assert done.tool_calls[0].arguments == {"name": "Cube"}

    # The adapter sent the tool to Gemini as a function declaration.
    cfg = models.last_request["config"]
    assert cfg.tools and cfg.tools[0].function_declarations[0].name == "spawn_actor"
    # Automatic function calling is disabled so the orchestrator owns the loop.
    assert cfg.automatic_function_calling.disable is True


# --------------------------------------------------------------------------- #
# 3) Second turn: prior assistant tool_call + tool result are translated
# --------------------------------------------------------------------------- #


async def test_second_turn_includes_tool_result(monkeypatch):
    chunks = [FakeChunk([FakePart(text="done")], usage=FakeUsage(prompt=30, candidates=2))]
    models = FakeAsyncModels(chunks=chunks)
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    messages = [
        {"role": "user", "content": "spawn a cube"},
        {
            "role": "assistant",
            "content": "",
            "tool_calls": [{"id": "c1", "name": "spawn_actor", "arguments": {"name": "Cube"}}],
        },
        {
            "role": "tool",
            "tool_call_id": "c1",
            "name": "spawn_actor",
            "content": '{"success": true, "actor": "Cube_0"}',
            "is_error": False,
        },
    ]
    await _drain(provider, messages=messages, tools=[SPAWN])

    contents = models.last_request["contents"]
    assert [c.role for c in contents] == ["user", "model", "user"]

    # Assistant turn carries the function_call.
    assistant_fc = contents[1].parts[-1].function_call
    assert assistant_fc.name == "spawn_actor"
    assert assistant_fc.args == {"name": "Cube"}

    # Tool result is sent back as a function_response inside a user turn.
    fr = contents[2].parts[0].function_response
    assert fr is not None
    assert fr.name == "spawn_actor"
    assert fr.response == {"output": '{"success": true, "actor": "Cube_0"}'}


async def test_tool_error_result_translated(monkeypatch):
    chunks = [FakeChunk([FakePart(text="ok")])]
    models = FakeAsyncModels(chunks=chunks)
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    messages = [
        {"role": "user", "content": "go"},
        {
            "role": "tool",
            "tool_call_id": "c1",
            "name": "spawn_actor",
            "content": "boom",
            "is_error": True,
        },
    ]
    await _drain(provider, messages=messages)

    fr = models.last_request["contents"][1].parts[0].function_response
    assert fr.response == {"error": "boom"}


# --------------------------------------------------------------------------- #
# 4) validate_key success + AuthError on 401
# --------------------------------------------------------------------------- #


async def test_validate_key_success(monkeypatch):
    models = FakeAsyncModels(chunks=[FakeChunk([FakePart(text="pong")])])
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    await provider.validate_key("gemini-3.5-flash")  # must not raise
    assert models.last_request["model"] == "gemini-3.5-flash"


async def test_validate_key_auth_error_on_401(monkeypatch):
    models = FakeAsyncModels(error=_api_error(401))
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    with pytest.raises(AuthError):
        await provider.validate_key("gemini-3.5-flash")


async def test_stream_turn_auth_error_on_403(monkeypatch):
    models = FakeAsyncModels(error=_api_error(403))
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    with pytest.raises(AuthError):
        await _drain(provider, messages=[{"role": "user", "content": "hi"}])


# --------------------------------------------------------------------------- #
# Extra coverage: cancel + list_models
# --------------------------------------------------------------------------- #


async def test_cancel_emits_aborted_turn_complete(monkeypatch):
    chunks = [FakeChunk([FakePart(text="first")]), FakeChunk([FakePart(text="second")])]
    models = FakeAsyncModels(chunks=chunks)
    _install_client(monkeypatch, models)

    cancel = asyncio.Event()
    cancel.set()

    provider = gp.GeminiProvider("fake-key")
    events = await _drain(
        provider, messages=[{"role": "user", "content": "hi"}], cancel=cancel
    )
    done = [e for e in events if isinstance(e, TurnComplete)]
    assert len(done) == 1
    assert done[0].stop_reason == "aborted"
    assert not any(isinstance(e, TextDelta) for e in events)


async def test_list_models_strips_prefix(monkeypatch):
    models = FakeAsyncModels(
        models=[FakeModel("models/gemini-3.5-flash"), FakeModel("models/gemini-3.5-pro")]
    )
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    result = await provider.list_models()
    assert result == ["gemini-3.5-flash", "gemini-3.5-pro"]


async def test_list_models_falls_back_to_catalog(monkeypatch):
    models = FakeAsyncModels(error=_api_error(500))
    _install_client(monkeypatch, models)

    provider = gp.GeminiProvider("fake-key")
    result = await provider.list_models()
    assert "gemini-3.5-flash" in result
