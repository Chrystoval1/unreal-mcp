"""Offline tests for the Anthropic provider adapter.

No network and no API key: we monkeypatch ``anthropic.AsyncAnthropic`` inside the
adapter module with a fake client whose ``messages.create`` returns a scripted
async stream of raw events (or raises a simulated SDK error).
"""

from __future__ import annotations

from types import SimpleNamespace
from typing import Any, Dict, List

import anthropic
import pytest

from providers import anthropic_provider
from providers.anthropic_provider import AnthropicProvider
from providers.base import (
    AuthError,
    TextDelta,
    ToolCall,
    ToolCallRequested,
    ToolSpec,
    TurnComplete,
    Usage,
)

EMPTY_SCHEMA: Dict[str, Any] = {"type": "object", "properties": {}}


# --------------------------------------------------------------------------- #
# Fake SDK event/stream/client doubles
# --------------------------------------------------------------------------- #


def ev(type_: str, **fields: Any) -> SimpleNamespace:
    """Build a raw-stream-event stand-in with attribute access."""
    return SimpleNamespace(type=type_, **fields)


class FakeStream:
    """Async-iterable over a fixed list of scripted events."""

    def __init__(self, events: List[Any]) -> None:
        self._events = events

    def __aiter__(self):
        return self._gen()

    async def _gen(self):
        for event in self._events:
            yield event


class FakeMessages:
    def __init__(self, *, stream_events=None, error=None) -> None:
        self._stream_events = stream_events or []
        self._error = error
        self.last_request: Dict[str, Any] = {}

    async def create(self, **kwargs: Any):
        self.last_request = kwargs
        if self._error is not None:
            raise self._error
        if kwargs.get("stream"):
            return FakeStream(self._stream_events)
        return SimpleNamespace(id="msg_validate", content=[], stop_reason="end_turn")


class FakeModelsPage:
    def __init__(self, ids: List[str]) -> None:
        self._ids = ids

    def __aiter__(self):
        return self._gen()

    async def _gen(self):
        for mid in self._ids:
            yield SimpleNamespace(id=mid)


class FakeModels:
    def __init__(self, ids: List[str]) -> None:
        self._ids = ids

    async def list(self):
        return FakeModelsPage(self._ids)


class FakeClient:
    def __init__(self, *, messages: FakeMessages, models: FakeModels = None, **_: Any) -> None:
        self.messages = messages
        self.models = models or FakeModels([])


def _patch_client(monkeypatch, *, messages: FakeMessages, models: FakeModels = None) -> None:
    def factory(*args: Any, **kwargs: Any) -> FakeClient:
        return FakeClient(messages=messages, models=models, **{})

    monkeypatch.setattr(anthropic_provider.anthropic, "AsyncAnthropic", factory)


async def _drain(provider, **kwargs) -> List[Any]:
    return [e async for e in provider.stream_turn(**kwargs)]


# --------------------------------------------------------------------------- #
# 1) Plain text turn
# --------------------------------------------------------------------------- #


async def test_plain_text_turn(monkeypatch):
    events = [
        ev("message_start", message=SimpleNamespace(
            usage=SimpleNamespace(input_tokens=11, output_tokens=0))),
        ev("content_block_start", index=0,
           content_block=SimpleNamespace(type="text", text="")),
        ev("content_block_delta", index=0,
           delta=SimpleNamespace(type="text_delta", text="Hello, ")),
        ev("content_block_delta", index=0,
           delta=SimpleNamespace(type="text_delta", text="world")),
        ev("content_block_stop", index=0),
        ev("message_delta",
           delta=SimpleNamespace(stop_reason="end_turn"),
           usage=SimpleNamespace(output_tokens=7)),
        ev("message_stop"),
    ]
    msgs = FakeMessages(stream_events=events)
    _patch_client(monkeypatch, messages=msgs)
    provider = AnthropicProvider("k")

    out = await _drain(
        provider, model="claude-x", system="be nice",
        messages=[{"role": "user", "content": "hi"}], tools=[],
    )

    deltas = [e for e in out if isinstance(e, TextDelta)]
    assert [d.text for d in deltas] == ["Hello, ", "world"]

    completes = [e for e in out if isinstance(e, TurnComplete)]
    assert len(completes) == 1
    tc = completes[0]
    assert tc.stop_reason == "end_turn"
    assert tc.text == "Hello, world"
    assert tc.tool_calls == []
    assert tc.input_tokens == 11
    assert tc.output_tokens == 7

    # System prompt landed in the vendor system slot.
    assert msgs.last_request["system"] == "be nice"
    assert "max_tokens" in msgs.last_request


# --------------------------------------------------------------------------- #
# 2) Tool-call turn (arguments streamed as JSON fragments -> dict)
# --------------------------------------------------------------------------- #


async def test_tool_call_turn_parses_arguments(monkeypatch):
    events = [
        ev("message_start", message=SimpleNamespace(
            usage=SimpleNamespace(input_tokens=20, output_tokens=0))),
        ev("content_block_start", index=0,
           content_block=SimpleNamespace(
               type="tool_use", id="toolu_1", name="spawn_actor")),
        ev("content_block_delta", index=0,
           delta=SimpleNamespace(type="input_json_delta", partial_json='{"name":')),
        ev("content_block_delta", index=0,
           delta=SimpleNamespace(type="input_json_delta", partial_json=' "Cube"}')),
        ev("content_block_stop", index=0),
        ev("message_delta",
           delta=SimpleNamespace(stop_reason="tool_use"),
           usage=SimpleNamespace(output_tokens=9)),
        ev("message_stop"),
    ]
    msgs = FakeMessages(stream_events=events)
    _patch_client(monkeypatch, messages=msgs)
    provider = AnthropicProvider("k")

    tools = [ToolSpec("spawn_actor", "spawn an actor", EMPTY_SCHEMA, "editor")]
    out = await _drain(
        provider, model="claude-x", system="",
        messages=[{"role": "user", "content": "spawn a cube"}], tools=tools,
    )

    requested = [e for e in out if isinstance(e, ToolCallRequested)]
    assert len(requested) == 1
    call = requested[0].call
    assert call.id == "toolu_1"
    assert call.name == "spawn_actor"
    assert call.arguments == {"name": "Cube"}
    assert isinstance(call.arguments, dict)

    tc = next(e for e in out if isinstance(e, TurnComplete))
    assert tc.stop_reason == "tool_use"
    assert len(tc.tool_calls) == 1
    assert tc.tool_calls[0].arguments == {"name": "Cube"}

    # Tools were serialized into the request.
    assert [t["name"] for t in msgs.last_request["tools"]] == ["spawn_actor"]


async def test_malformed_tool_json_defaults_to_empty_dict(monkeypatch):
    events = [
        ev("content_block_start", index=0,
           content_block=SimpleNamespace(
               type="tool_use", id="toolu_2", name="noop")),
        ev("content_block_delta", index=0,
           delta=SimpleNamespace(type="input_json_delta", partial_json="{not json")),
        ev("content_block_stop", index=0),
        ev("message_delta", delta=SimpleNamespace(stop_reason="tool_use"),
           usage=SimpleNamespace(output_tokens=1)),
    ]
    _patch_client(monkeypatch, messages=FakeMessages(stream_events=events))
    provider = AnthropicProvider("k")

    out = await _drain(provider, model="m", system="", messages=[], tools=[])
    call = next(e for e in out if isinstance(e, ToolCallRequested)).call
    assert call.arguments == {}


# --------------------------------------------------------------------------- #
# 3) Second turn: prior assistant tool_call + tool result -> vendor translation
# --------------------------------------------------------------------------- #


async def test_second_turn_includes_tool_result_in_request(monkeypatch):
    events = [
        ev("content_block_delta", index=0,
           delta=SimpleNamespace(type="text_delta", text="done")),
        ev("message_delta", delta=SimpleNamespace(stop_reason="end_turn"),
           usage=SimpleNamespace(output_tokens=2)),
    ]
    msgs = FakeMessages(stream_events=events)
    _patch_client(monkeypatch, messages=msgs)
    provider = AnthropicProvider("k")

    conversation = [
        {"role": "user", "content": "spawn a cube"},
        {
            "role": "assistant",
            "content": "",
            "tool_calls": [
                {"id": "toolu_1", "name": "spawn_actor", "arguments": {"name": "Cube"}}
            ],
        },
        {
            "role": "tool",
            "tool_call_id": "toolu_1",
            "name": "spawn_actor",
            "content": '{"success": true}',
            "is_error": False,
        },
    ]

    await _drain(provider, model="m", system="", messages=conversation, tools=[])

    sent = msgs.last_request["messages"]
    # user, assistant(tool_use), user(tool_result)
    assert sent[0] == {"role": "user", "content": "spawn a cube"}

    assistant = sent[1]
    assert assistant["role"] == "assistant"
    use_blocks = [b for b in assistant["content"] if b["type"] == "tool_use"]
    assert use_blocks == [
        {"type": "tool_use", "id": "toolu_1", "name": "spawn_actor",
         "input": {"name": "Cube"}}
    ]

    result_msg = sent[2]
    assert result_msg["role"] == "user"
    result_block = result_msg["content"][0]
    assert result_block["type"] == "tool_result"
    assert result_block["tool_use_id"] == "toolu_1"
    assert result_block["content"] == '{"success": true}'
    assert "is_error" not in result_block  # not an error result


async def test_error_tool_result_marked(monkeypatch):
    events = [ev("message_delta", delta=SimpleNamespace(stop_reason="end_turn"),
                 usage=SimpleNamespace(output_tokens=1))]
    msgs = FakeMessages(stream_events=events)
    _patch_client(monkeypatch, messages=msgs)
    provider = AnthropicProvider("k")

    conversation = [
        {"role": "tool", "tool_call_id": "t1", "name": "x",
         "content": "boom", "is_error": True},
    ]
    await _drain(provider, model="m", system="", messages=conversation, tools=[])
    block = msgs.last_request["messages"][0]["content"][0]
    assert block["is_error"] is True


# --------------------------------------------------------------------------- #
# 4) validate_key: success path + AuthError on simulated 401
# --------------------------------------------------------------------------- #


async def test_validate_key_success(monkeypatch):
    msgs = FakeMessages(stream_events=[])
    _patch_client(monkeypatch, messages=msgs)
    provider = AnthropicProvider("k")

    await provider.validate_key("claude-x")  # must not raise
    assert msgs.last_request["model"] == "claude-x"
    assert msgs.last_request["max_tokens"] >= 1


def _make_status_error(cls, status: int):
    response = SimpleNamespace(
        status_code=status, headers={}, request=SimpleNamespace())
    err = cls.__new__(cls)
    anthropic.APIStatusError.__init__(err, "boom", response=response, body=None)
    return err


async def test_validate_key_auth_error_on_401(monkeypatch):
    err = _make_status_error(anthropic.AuthenticationError, 401)
    _patch_client(monkeypatch, messages=FakeMessages(error=err))
    provider = AnthropicProvider("bad-key")

    with pytest.raises(AuthError):
        await provider.validate_key("claude-x")


async def test_stream_turn_auth_error_on_401(monkeypatch):
    err = _make_status_error(anthropic.AuthenticationError, 401)
    _patch_client(monkeypatch, messages=FakeMessages(error=err))
    provider = AnthropicProvider("bad-key")

    with pytest.raises(AuthError):
        await _drain(provider, model="m", system="", messages=[], tools=[])


# --------------------------------------------------------------------------- #
# Extras: usage event, cancel, list_models
# --------------------------------------------------------------------------- #


async def test_usage_event_emitted(monkeypatch):
    events = [
        ev("message_start", message=SimpleNamespace(
            usage=SimpleNamespace(input_tokens=5, output_tokens=0))),
        ev("message_delta", delta=SimpleNamespace(stop_reason="end_turn"),
           usage=SimpleNamespace(output_tokens=3)),
    ]
    _patch_client(monkeypatch, messages=FakeMessages(stream_events=events))
    provider = AnthropicProvider("k")
    out = await _drain(provider, model="m", system="", messages=[], tools=[])
    usage = [e for e in out if isinstance(e, Usage)]
    assert usage and usage[0].input_tokens == 5 and usage[0].output_tokens == 3


async def test_cancel_stops_and_still_completes(monkeypatch):
    import asyncio

    cancel = asyncio.Event()
    cancel.set()
    events = [
        ev("content_block_delta", index=0,
           delta=SimpleNamespace(type="text_delta", text="should-not-appear")),
        ev("message_delta", delta=SimpleNamespace(stop_reason="end_turn"),
           usage=SimpleNamespace(output_tokens=1)),
    ]
    _patch_client(monkeypatch, messages=FakeMessages(stream_events=events))
    provider = AnthropicProvider("k")

    out = await _drain(
        provider, model="m", system="", messages=[], tools=[], cancel=cancel)
    # Cancel set before consuming: no text deltas, but exactly one TurnComplete.
    assert not any(isinstance(e, TextDelta) for e in out)
    assert sum(isinstance(e, TurnComplete) for e in out) == 1


async def test_list_models_returns_ids(monkeypatch):
    _patch_client(
        monkeypatch,
        messages=FakeMessages(stream_events=[]),
        models=FakeModels(["claude-a", "claude-b"]),
    )
    provider = AnthropicProvider("k")
    assert await provider.list_models() == ["claude-a", "claude-b"]


async def test_list_models_falls_back_to_catalog(monkeypatch):
    class BoomModels(FakeModels):
        async def list(self):
            raise RuntimeError("offline")

    _patch_client(
        monkeypatch,
        messages=FakeMessages(stream_events=[]),
        models=BoomModels([]),
    )
    provider = AnthropicProvider("k")
    ids = await provider.list_models()
    # Catalog fallback (anthropic provider) is non-empty.
    assert ids and all(isinstance(i, str) for i in ids)
