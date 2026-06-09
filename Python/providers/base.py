"""Canonical types and the Provider ABC shared by all LLM adapters.

The chat host speaks ONE canonical vocabulary; each provider adapter translates
to/from its vendor API:

* Tools         -> :class:`ToolSpec`            (name, description, JSON-schema params, group)
* Model wants   -> :class:`ToolCall`            (id, name, args dict)
* We answer     -> :class:`ToolResult`          (id, name, content str, is_error)
* Conversation  -> canonical message dicts      (see message builders below)
* Streaming     -> :class:`StreamEvent` union   (text deltas, tool requests, usage, done)

A provider performs ONE assistant turn via :meth:`Provider.stream_turn`, yielding
events as they arrive and finishing with exactly one :class:`TurnComplete`. The
orchestrator decides whether to run tools and loop again.
"""

from __future__ import annotations

import asyncio
from abc import ABC, abstractmethod
from dataclasses import dataclass, field
from typing import Any, AsyncIterator, ClassVar, Dict, List, Literal, Optional

# --------------------------------------------------------------------------- #
# Tool + call/result types
# --------------------------------------------------------------------------- #

Role = Literal["user", "assistant", "tool"]
StopReason = Literal["end_turn", "tool_use", "max_tokens", "error", "aborted"]


@dataclass(frozen=True)
class ToolSpec:
    """A canonical tool: name, human description, JSON-schema params, and group."""

    name: str
    description: str
    parameters: Dict[str, Any]
    group: str = "core"


@dataclass(frozen=True)
class ToolCall:
    """A model's request to invoke a tool."""

    id: str
    name: str
    arguments: Dict[str, Any] = field(default_factory=dict)


@dataclass(frozen=True)
class ToolResult:
    """The result of running a tool, fed back to the model next turn."""

    id: str
    name: str
    content: str
    is_error: bool = False


# --------------------------------------------------------------------------- #
# Canonical message builders (provider-agnostic conversation history)
# --------------------------------------------------------------------------- #


def user_message(text: str) -> Dict[str, Any]:
    return {"role": "user", "content": text}


def assistant_message(text: str, tool_calls: Optional[List[ToolCall]] = None) -> Dict[str, Any]:
    msg: Dict[str, Any] = {"role": "assistant", "content": text or ""}
    if tool_calls:
        msg["tool_calls"] = [
            {"id": c.id, "name": c.name, "arguments": c.arguments} for c in tool_calls
        ]
    return msg


def tool_message(result: ToolResult) -> Dict[str, Any]:
    return {
        "role": "tool",
        "tool_call_id": result.id,
        "name": result.name,
        "content": result.content,
        "is_error": result.is_error,
    }


# --------------------------------------------------------------------------- #
# Streaming events
# --------------------------------------------------------------------------- #


@dataclass(frozen=True)
class StreamEvent:
    """Base class for streamed events. Use :meth:`to_dict` for SSE payloads."""

    kind: ClassVar[str] = "event"

    def to_dict(self) -> Dict[str, Any]:  # pragma: no cover - overridden
        return {"type": self.kind}


@dataclass(frozen=True)
class TextDelta(StreamEvent):
    kind: ClassVar[str] = "text"
    text: str = ""

    def to_dict(self) -> Dict[str, Any]:
        return {"type": self.kind, "text": self.text}


@dataclass(frozen=True)
class ToolCallRequested(StreamEvent):
    kind: ClassVar[str] = "tool_call"
    call: Optional[ToolCall] = None

    def to_dict(self) -> Dict[str, Any]:
        c = self.call
        return {
            "type": self.kind,
            "id": c.id if c else "",
            "name": c.name if c else "",
            "arguments": c.arguments if c else {},
        }


@dataclass(frozen=True)
class Usage(StreamEvent):
    kind: ClassVar[str] = "usage"
    input_tokens: int = 0
    output_tokens: int = 0

    def to_dict(self) -> Dict[str, Any]:
        return {
            "type": self.kind,
            "input_tokens": self.input_tokens,
            "output_tokens": self.output_tokens,
        }


@dataclass(frozen=True)
class TurnComplete(StreamEvent):
    kind: ClassVar[str] = "turn_complete"
    stop_reason: StopReason = "end_turn"
    text: str = ""
    tool_calls: List[ToolCall] = field(default_factory=list)
    input_tokens: int = 0
    output_tokens: int = 0

    def to_dict(self) -> Dict[str, Any]:
        return {
            "type": self.kind,
            "stop_reason": self.stop_reason,
            "text": self.text,
            "tool_calls": [
                {"id": c.id, "name": c.name, "arguments": c.arguments} for c in self.tool_calls
            ],
            "input_tokens": self.input_tokens,
            "output_tokens": self.output_tokens,
        }


@dataclass(frozen=True)
class ErrorEvent(StreamEvent):
    kind: ClassVar[str] = "error"
    message: str = ""
    code: str = "provider_error"

    def to_dict(self) -> Dict[str, Any]:
        return {"type": self.kind, "message": self.message, "code": self.code}


# --------------------------------------------------------------------------- #
# Provider errors
# --------------------------------------------------------------------------- #


class ProviderError(Exception):
    """Base error for provider failures (key, rate limit, network, etc.)."""

    def __init__(self, message: str, *, code: str = "provider_error") -> None:
        super().__init__(message)
        self.code = code


class AuthError(ProviderError):
    def __init__(self, message: str = "Invalid or missing API key") -> None:
        super().__init__(message, code="auth")


class RateLimitError(ProviderError):
    def __init__(self, message: str = "Rate limit or quota exceeded") -> None:
        super().__init__(message, code="rate_limit")


# --------------------------------------------------------------------------- #
# Provider ABC
# --------------------------------------------------------------------------- #


class Provider(ABC):
    """Vendor-agnostic chat provider. One instance per (provider, api_key)."""

    name: ClassVar[str] = "base"

    def __init__(self, api_key: str, *, http_client: Any = None) -> None:
        self.api_key = api_key
        self._http_client = http_client

    @abstractmethod
    def stream_turn(
        self,
        *,
        model: str,
        system: str,
        messages: List[Dict[str, Any]],
        tools: List[ToolSpec],
        max_tokens: int = 4096,
        cancel: Optional[asyncio.Event] = None,
    ) -> AsyncIterator[StreamEvent]:
        """Run one assistant turn, streaming events; end with a TurnComplete.

        Implementations must:
          * translate canonical ``messages``/``tools`` to the vendor format,
          * stream text as :class:`TextDelta`,
          * emit a :class:`ToolCallRequested` per requested tool,
          * stop early and finish if ``cancel`` is set,
          * always finish with exactly one :class:`TurnComplete`.
        """
        raise NotImplementedError

    @abstractmethod
    async def validate_key(self, model: str) -> None:
        """Make one cheap call to confirm the key works; raise ProviderError on failure."""
        raise NotImplementedError

    async def list_models(self) -> List[str]:
        """Return live model IDs for this key, or [] if unsupported/unavailable.

        Adapters override this to query the vendor's models endpoint so the UI
        dropdown reflects what the key can actually use. The static catalog is
        only the offline fallback / initial default.
        """
        return []
