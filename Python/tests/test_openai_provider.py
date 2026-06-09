"""Offline tests for :class:`providers.openai_provider.OpenAIProvider`.

No network and no API key: we monkeypatch ``AsyncOpenAI`` inside the adapter
module so ``stream_turn`` consumes a SCRIPTED fake stream. Fake chunks mimic the
shape of ``openai.types.chat.ChatCompletionChunk`` (attribute access only).
"""

from __future__ import annotations

import json
from types import SimpleNamespace
from typing import Any, Dict, List, Optional

import openai
import pytest

import providers.openai_provider as oa
from providers.base import (
    AuthError,
    ProviderError,
    TextDelta,
    ToolCallRequested,
    ToolSpec,
    TurnComplete,
    Usage,
)

EMPTY_SCHEMA: Dict[str, Any] = {"type": "object", "properties": {}}


# --------------------------------------------------------------------------- #
# Fake chunk builders (mimic ChatCompletionChunk attribute shapes)
# --------------------------------------------------------------------------- #


def _chunk(
    *,
    content: Optional[str] = None,
    tool_calls: Optional[List[Any]] = None,
    finish_reason: Optional[str] = None,
    usage: Optional[Any] = None,
) -> SimpleNamespace:
    delta = SimpleNamespace(content=content, tool_calls=tool_calls)
    choice = SimpleNamespace(delta=delta, finish_reason=finish_reason, index=0)
    return SimpleNamespace(choices=[choice], usage=usage)


def _usage_chunk(prompt: int, completion: int) -> SimpleNamespace:
    usage = SimpleNamespace(prompt_tokens=prompt, completion_tokens=completion)
    # Final usage chunk has an empty choices list in the real SDK.
    return SimpleNamespace(choices=[], usage=usage)


def _tool_fragment(
    *, index: int, call_id: Optional[str] = None,
    name: Optional[str] = None, arguments: Optional[str] = None,
) -> SimpleNamespace:
    func = SimpleNamespace(name=name, arguments=arguments)
    return SimpleNamespace(index=index, id=call_id, function=func, type="function")


class _FakeStream:
    """Async-iterable scripted stream; records whether it was closed."""

    def __init__(self, chunks: List[Any]) -> None:
        self._chunks = list(chunks)
        self.closed = False

    def __aiter__(self) -> "_FakeStream":
        return self

    async def __anext__(self) -> Any:
        if not self._chunks:
            raise StopAsyncIteration
        return self._chunks.pop(0)

    async def close(self) -> None:
        self.closed = True


class _FakeCompletions:
    def __init__(self, owner: "_FakeClient") -> None:
        self._owner = owner

    async def create(self, **kwargs: Any) -> Any:
        self._owner.last_request = kwargs
        if self._owner.error is not None:
            raise self._owner.error
        return _FakeStream(self._owner.chunks)


class _FakeModels:
    def __init__(self, owner: "_FakeClient") -> None:
        self._owner = owner

    async def list(self) -> Any:
        if self._owner.error is not None:
            raise self._owner.error
        return _FakeModelsPage(self._owner.model_ids)


class _FakeModelsPage:
    def __init__(self, ids: List[str]) -> None:
        self._ids = list(ids)

    def __aiter__(self):
        async def gen():
            for mid in self._ids:
                yield SimpleNamespace(id=mid)

        return gen()


class _FakeClient:
    """Stand-in for AsyncOpenAI; one instance per provider construction."""

    instances: List["_FakeClient"] = []

    chunks: List[Any] = []
    error: Optional[Exception] = None
    model_ids: List[str] = []

    def __init__(self, **kwargs: Any) -> None:
        self.init_kwargs = kwargs
        self.last_request: Optional[Dict[str, Any]] = None
        self.chat = SimpleNamespace(completions=_FakeCompletions(self))
        self.models = _FakeModels(self)
        _FakeClient.instances.append(self)


@pytest.fixture
def patched(monkeypatch):
    """Patch AsyncOpenAI in the adapter and reset class-level fake config."""
    _FakeClient.instances = []
    _FakeClient.chunks = []
    _FakeClient.error = None
    _FakeClient.model_ids = []
    monkeypatch.setattr(oa, "AsyncOpenAI", _FakeClient)
    return _FakeClient


def _make_status_error(cls: type, status: int) -> Exception:
    """Construct a real openai status error without a network round-trip."""
    request = SimpleNamespace(method="GET", url="https://api.openai.com/v1/x")
    response = SimpleNamespace(status_code=status, request=request, headers={})
    return cls("boom", response=response, body=None)


async def _drain(provider, **kwargs) -> List[Any]:
    return [ev async for ev in provider.stream_turn(**kwargs)]


# --------------------------------------------------------------------------- #
# 1) Plain text turn
# --------------------------------------------------------------------------- #


async def test_plain_text_turn(patched):
    patched.chunks = [
        _chunk(content="Hello"),
        _chunk(content=", world"),
        _chunk(finish_reason="stop"),
        _usage_chunk(7, 3),
    ]
    provider = oa.OpenAIProvider("sk-test")

    events = await _drain(
        provider,
        model="gpt-5.5",
        system="be nice",
        messages=[{"role": "user", "content": "hi"}],
        tools=[],
    )

    deltas = [e for e in events if isinstance(e, TextDelta)]
    assert [d.text for d in deltas] == ["Hello", ", world"]

    completes = [e for e in events if isinstance(e, TurnComplete)]
    assert len(completes) == 1
    tc = completes[0]
    assert tc.stop_reason == "end_turn"
    assert tc.text == "Hello, world"
    assert tc.tool_calls == []
    assert tc.input_tokens == 7
    assert tc.output_tokens == 3

    usage = [e for e in events if isinstance(e, Usage)]
    assert usage and usage[0].input_tokens == 7

    # System prompt routed to the vendor's system slot.
    req = patched.instances[0].last_request
    assert req["messages"][0] == {"role": "system", "content": "be nice"}
    assert "tools" not in req


# --------------------------------------------------------------------------- #
# 2) Tool-call turn (arguments streamed as JSON-string fragments)
# --------------------------------------------------------------------------- #


async def test_tool_call_turn(patched):
    patched.chunks = [
        _chunk(tool_calls=[_tool_fragment(index=0, call_id="call_abc", name="spawn_actor")]),
        _chunk(tool_calls=[_tool_fragment(index=0, arguments='{"name":')]),
        _chunk(tool_calls=[_tool_fragment(index=0, arguments='"Cube"}')]),
        _chunk(finish_reason="tool_calls"),
        _usage_chunk(20, 8),
    ]
    provider = oa.OpenAIProvider("sk-test")

    tools = [ToolSpec("spawn_actor", "spawn an actor", EMPTY_SCHEMA, "editor")]
    events = await _drain(
        provider,
        model="gpt-5.5",
        system="sys",
        messages=[{"role": "user", "content": "spawn a cube"}],
        tools=tools,
    )

    requested = [e for e in events if isinstance(e, ToolCallRequested)]
    assert len(requested) == 1
    call = requested[0].call
    assert call.id == "call_abc"
    assert call.name == "spawn_actor"
    assert call.arguments == {"name": "Cube"}  # parsed to a dict
    assert isinstance(call.arguments, dict)

    tc = next(e for e in events if isinstance(e, TurnComplete))
    assert tc.stop_reason == "tool_use"
    assert tc.tool_calls[0].arguments == {"name": "Cube"}

    # Strict tool schema was forwarded to the vendor.
    req = patched.instances[0].last_request
    assert req["tools"][0]["function"]["name"] == "spawn_actor"
    assert req["tools"][0]["function"]["strict"] is True


async def test_bad_tool_arguments_default_to_empty_dict(patched):
    patched.chunks = [
        _chunk(tool_calls=[_tool_fragment(index=0, call_id="c1", name="noop", arguments="{not json")]),
        _chunk(finish_reason="tool_calls"),
    ]
    provider = oa.OpenAIProvider("sk-test")

    events = await _drain(
        provider, model="m", system="", messages=[{"role": "user", "content": "x"}],
        tools=[ToolSpec("noop", "noop", EMPTY_SCHEMA, "core")],
    )
    call = next(e for e in events if isinstance(e, ToolCallRequested)).call
    assert call.arguments == {}


# --------------------------------------------------------------------------- #
# 3) Second turn with prior assistant tool_call + tool result translation
# --------------------------------------------------------------------------- #


async def test_second_turn_includes_tool_result(patched):
    patched.chunks = [_chunk(content="done"), _chunk(finish_reason="stop")]
    provider = oa.OpenAIProvider("sk-test")

    messages = [
        {"role": "user", "content": "spawn a cube"},
        {
            "role": "assistant",
            "content": "",
            "tool_calls": [
                {"id": "call_abc", "name": "spawn_actor", "arguments": {"name": "Cube"}}
            ],
        },
        {
            "role": "tool",
            "tool_call_id": "call_abc",
            "name": "spawn_actor",
            "content": '{"success": true}',
            "is_error": False,
        },
    ]

    await _drain(provider, model="m", system="sys", messages=messages, tools=[])

    sent = patched.instances[0].last_request["messages"]
    # system, user, assistant(tool_calls), tool
    assert sent[0]["role"] == "system"
    assert sent[1] == {"role": "user", "content": "spawn a cube"}

    assistant = sent[2]
    assert assistant["role"] == "assistant"
    assert assistant["content"] is None  # empty text + tool calls -> None
    tcall = assistant["tool_calls"][0]
    assert tcall["id"] == "call_abc"
    assert tcall["type"] == "function"
    assert tcall["function"]["name"] == "spawn_actor"
    assert json.loads(tcall["function"]["arguments"]) == {"name": "Cube"}

    tool_msg = sent[3]
    assert tool_msg["role"] == "tool"
    assert tool_msg["tool_call_id"] == "call_abc"
    assert tool_msg["content"] == '{"success": true}'


# --------------------------------------------------------------------------- #
# 4) validate_key success + AuthError on 401
# --------------------------------------------------------------------------- #


async def test_validate_key_success(patched):
    patched.model_ids = ["gpt-5.5"]
    provider = oa.OpenAIProvider("sk-test")
    # Should not raise.
    await provider.validate_key("gpt-5.5")


async def test_validate_key_auth_error(patched):
    patched.error = _make_status_error(openai.AuthenticationError, 401)
    provider = oa.OpenAIProvider("sk-bad")
    with pytest.raises(AuthError):
        await provider.validate_key("gpt-5.5")


async def test_stream_turn_auth_error(patched):
    patched.error = _make_status_error(openai.AuthenticationError, 401)
    provider = oa.OpenAIProvider("sk-bad")
    with pytest.raises(AuthError):
        await _drain(
            provider, model="m", system="", messages=[{"role": "user", "content": "hi"}], tools=[]
        )


async def test_stream_turn_rate_limit_error(patched):
    patched.error = _make_status_error(openai.RateLimitError, 429)
    provider = oa.OpenAIProvider("sk-test")
    with pytest.raises(ProviderError) as ei:
        await _drain(
            provider, model="m", system="", messages=[{"role": "user", "content": "hi"}], tools=[]
        )
    assert ei.value.code == "rate_limit"


# --------------------------------------------------------------------------- #
# list_models + cancel + max_tokens mapping
# --------------------------------------------------------------------------- #


async def test_list_models_returns_ids(patched):
    patched.model_ids = ["gpt-5.5", "gpt-5.4-mini"]
    provider = oa.OpenAIProvider("sk-test")
    assert await provider.list_models() == ["gpt-5.5", "gpt-5.4-mini"]


async def test_list_models_returns_empty_on_error(patched):
    patched.error = _make_status_error(openai.AuthenticationError, 401)
    provider = oa.OpenAIProvider("sk-test")
    assert await provider.list_models() == []


async def test_length_finish_maps_to_max_tokens(patched):
    patched.chunks = [_chunk(content="trunc"), _chunk(finish_reason="length")]
    provider = oa.OpenAIProvider("sk-test")
    events = await _drain(
        provider, model="m", system="", messages=[{"role": "user", "content": "hi"}], tools=[]
    )
    tc = next(e for e in events if isinstance(e, TurnComplete))
    assert tc.stop_reason == "max_tokens"


async def test_cancel_stops_and_finishes(patched):
    import asyncio

    cancel = asyncio.Event()
    cancel.set()  # pre-set: should stop ASAP and still finish.
    patched.chunks = [_chunk(content="a"), _chunk(content="b"), _chunk(finish_reason="stop")]
    provider = oa.OpenAIProvider("sk-test")

    events = await _drain(
        provider,
        model="m",
        system="",
        messages=[{"role": "user", "content": "hi"}],
        tools=[],
        cancel=cancel,
    )
    completes = [e for e in events if isinstance(e, TurnComplete)]
    assert len(completes) == 1
    assert completes[0].stop_reason == "aborted"
