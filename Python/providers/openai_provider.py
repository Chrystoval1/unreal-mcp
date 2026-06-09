"""OpenAI (ChatGPT) provider adapter.

Translates the chat host's canonical vocabulary (see :mod:`providers.base`) to
OpenAI's Chat Completions streaming API and back. Tool schemas are serialized via
:func:`providers.schema.to_openai_tools` (strict function calling); we never hand-
roll schema cleaning here.

Streaming notes for Chat Completions:
  * Text arrives incrementally in ``choices[0].delta.content`` -> :class:`TextDelta`.
  * Tool calls arrive as *indexed* delta fragments: the function name and the
    arguments STRING are streamed piecemeal. We accumulate by index and
    ``json.loads`` the arguments at the end (defaulting to ``{}`` on failure).
  * With ``stream_options={"include_usage": True}`` the final chunk carries usage.
  * ``finish_reason`` maps: ``tool_calls`` -> ``tool_use``, ``stop`` -> ``end_turn``,
    ``length`` -> ``max_tokens``.
"""

from __future__ import annotations

import asyncio
import json
import logging
from typing import Any, AsyncIterator, ClassVar, Dict, List, Optional

import openai
from openai import AsyncOpenAI

from providers.base import (
    AuthError,
    Provider,
    ProviderError,
    RateLimitError,
    StreamEvent,
    TextDelta,
    ToolCall,
    ToolCallRequested,
    ToolSpec,
    TurnComplete,
    Usage,
)
from providers.schema import to_openai_tools

logger = logging.getLogger("UnrealMCP")

# OpenAI finish_reason -> canonical StopReason.
_STOP_REASONS: Dict[str, str] = {
    "tool_calls": "tool_use",
    "stop": "end_turn",
    "length": "max_tokens",
    "content_filter": "end_turn",
}


class _ToolCallAccumulator:
    """Accumulates streamed tool-call fragments keyed by their delta index."""

    def __init__(self) -> None:
        self._by_index: Dict[int, Dict[str, Any]] = {}

    def add(self, delta_tool_call: Any) -> None:
        index = getattr(delta_tool_call, "index", 0) or 0
        entry = self._by_index.setdefault(index, {"id": "", "name": "", "arguments": ""})
        if getattr(delta_tool_call, "id", None):
            entry["id"] = delta_tool_call.id
        func = getattr(delta_tool_call, "function", None)
        if func is not None:
            if getattr(func, "name", None):
                entry["name"] = func.name
            if getattr(func, "arguments", None):
                entry["arguments"] += func.arguments

    def build(self) -> List[ToolCall]:
        """Finalize accumulated fragments into canonical ToolCalls (args -> dict)."""
        calls: List[ToolCall] = []
        for index in sorted(self._by_index):
            entry = self._by_index[index]
            if not entry["name"]:
                continue
            calls.append(
                ToolCall(
                    id=entry["id"] or f"call_{index}",
                    name=entry["name"],
                    arguments=_parse_arguments(entry["arguments"]),
                )
            )
        return calls


def _parse_arguments(raw: str) -> Dict[str, Any]:
    """Parse a JSON arguments string into a dict; default to {} on failure."""
    if not raw:
        return {}
    try:
        value = json.loads(raw)
    except (json.JSONDecodeError, ValueError):
        logger.warning("Failed to parse OpenAI tool-call arguments: %r", raw)
        return {}
    return value if isinstance(value, dict) else {}


class OpenAIProvider(Provider):
    """Vendor adapter for OpenAI's Chat Completions API."""

    name: ClassVar[str] = "openai"

    def __init__(self, api_key: str, *, http_client: Any = None) -> None:
        super().__init__(api_key, http_client=http_client)
        kwargs: Dict[str, Any] = {"api_key": api_key}
        if http_client is not None:
            kwargs["http_client"] = http_client
        self._client = AsyncOpenAI(**kwargs)

    # ------------------------------------------------------------------ #
    # Message translation
    # ------------------------------------------------------------------ #

    @staticmethod
    def _to_openai_messages(
        system: str, messages: List[Dict[str, Any]]
    ) -> List[Dict[str, Any]]:
        """Translate canonical messages into OpenAI Chat Completions format."""
        out: List[Dict[str, Any]] = []
        if system:
            out.append({"role": "system", "content": system})

        for msg in messages:
            role = msg.get("role")
            if role == "user":
                out.append({"role": "user", "content": msg.get("content", "")})
            elif role == "assistant":
                out.append(OpenAIProvider._assistant_message(msg))
            elif role == "tool":
                out.append(
                    {
                        "role": "tool",
                        "tool_call_id": msg.get("tool_call_id", ""),
                        "content": msg.get("content", ""),
                    }
                )
            else:
                logger.warning("Dropping message with unknown role: %r", role)
        return out

    @staticmethod
    def _assistant_message(msg: Dict[str, Any]) -> Dict[str, Any]:
        text = msg.get("content") or ""
        tool_calls = msg.get("tool_calls") or []
        if not tool_calls:
            return {"role": "assistant", "content": text}
        out: Dict[str, Any] = {
            "role": "assistant",
            "content": text or None,
            "tool_calls": [
                {
                    "id": tc.get("id", ""),
                    "type": "function",
                    "function": {
                        "name": tc.get("name", ""),
                        "arguments": json.dumps(tc.get("arguments") or {}),
                    },
                }
                for tc in tool_calls
            ],
        }
        return out

    # ------------------------------------------------------------------ #
    # Streaming
    # ------------------------------------------------------------------ #

    async def stream_turn(
        self,
        *,
        model: str,
        system: str,
        messages: List[Dict[str, Any]],
        tools: List[ToolSpec],
        max_tokens: int = 4096,
        cancel: Optional[asyncio.Event] = None,
    ) -> AsyncIterator[StreamEvent]:
        cancel = cancel or asyncio.Event()
        request: Dict[str, Any] = {
            "model": model,
            "messages": self._to_openai_messages(system, messages),
            "max_completion_tokens": max_tokens,
            "stream": True,
            "stream_options": {"include_usage": True},
        }
        if tools:
            request["tools"] = to_openai_tools(tools)

        text_parts: List[str] = []
        accumulator = _ToolCallAccumulator()
        finish_reason: Optional[str] = None
        input_tokens = 0
        output_tokens = 0

        try:
            stream = await self._client.chat.completions.create(**request)
        except openai.AuthenticationError as exc:
            raise AuthError(str(exc)) from exc
        except openai.PermissionDeniedError as exc:
            raise AuthError(str(exc)) from exc
        except openai.RateLimitError as exc:
            raise RateLimitError(str(exc)) from exc
        except openai.APIError as exc:
            raise ProviderError(str(exc)) from exc

        try:
            async for chunk in stream:
                if cancel.is_set():
                    break

                usage = getattr(chunk, "usage", None)
                if usage is not None:
                    input_tokens = usage.prompt_tokens or 0
                    output_tokens = usage.completion_tokens or 0

                choices = getattr(chunk, "choices", None) or []
                if not choices:
                    continue
                choice = choices[0]
                if choice.finish_reason:
                    finish_reason = choice.finish_reason

                delta = getattr(choice, "delta", None)
                if delta is None:
                    continue

                content = getattr(delta, "content", None)
                if content:
                    text_parts.append(content)
                    yield TextDelta(content)

                for tc in getattr(delta, "tool_calls", None) or []:
                    accumulator.add(tc)
        except openai.AuthenticationError as exc:
            raise AuthError(str(exc)) from exc
        except openai.PermissionDeniedError as exc:
            raise AuthError(str(exc)) from exc
        except openai.RateLimitError as exc:
            raise RateLimitError(str(exc)) from exc
        except openai.APIError as exc:
            raise ProviderError(str(exc)) from exc
        finally:
            await self._close_stream(stream)

        tool_calls = accumulator.build()
        for call in tool_calls:
            yield ToolCallRequested(call=call)

        if input_tokens or output_tokens:
            yield Usage(input_tokens=input_tokens, output_tokens=output_tokens)

        if cancel.is_set():
            stop_reason = "aborted"
        elif tool_calls:
            stop_reason = "tool_use"
        else:
            stop_reason = _STOP_REASONS.get(finish_reason or "", "end_turn")

        yield TurnComplete(
            stop_reason=stop_reason,
            text="".join(text_parts),
            tool_calls=tool_calls,
            input_tokens=input_tokens,
            output_tokens=output_tokens,
        )

    @staticmethod
    async def _close_stream(stream: Any) -> None:
        """Best-effort early close of the underlying SDK stream on cancel."""
        closer = getattr(stream, "close", None)
        if closer is None:
            return
        try:
            result = closer()
            if asyncio.iscoroutine(result):
                await result
        except Exception:  # pragma: no cover - cleanup must not raise
            logger.debug("Ignoring error while closing OpenAI stream", exc_info=True)

    # ------------------------------------------------------------------ #
    # Key validation + model listing
    # ------------------------------------------------------------------ #

    async def validate_key(self, model: str) -> None:
        try:
            if model:
                # Exercise the actual model so the test reflects model access.
                await self._client.chat.completions.create(
                    model=model,
                    max_completion_tokens=1,
                    messages=[{"role": "user", "content": "ping"}],
                )
            else:
                await self._client.models.list()
        except openai.AuthenticationError as exc:
            raise AuthError(str(exc)) from exc
        except openai.PermissionDeniedError as exc:
            raise AuthError(str(exc)) from exc
        except openai.RateLimitError as exc:
            raise RateLimitError(str(exc)) from exc
        except openai.APIError as exc:
            raise ProviderError(str(exc)) from exc

    async def list_models(self) -> List[str]:
        try:
            page = await self._client.models.list()
            return [m.id async for m in page]
        except openai.OpenAIError:
            return []
        except Exception:  # pragma: no cover - defensive: never break the UI
            logger.debug("OpenAI list_models failed", exc_info=True)
            return []
