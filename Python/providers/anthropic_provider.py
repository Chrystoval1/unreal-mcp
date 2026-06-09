"""Anthropic (Claude) provider adapter.

Translates the host's canonical conversation/tool vocabulary (see
:mod:`providers.base`) into the Anthropic Messages API and back, streaming one
assistant turn at a time.

Vendor specifics handled here (anthropic SDK 0.105.x, ``AsyncAnthropic``):

* Streaming via ``client.messages.create(..., stream=True)`` which yields raw
  ``RawMessageStreamEvent`` objects we map onto :class:`StreamEvent`.
* The system prompt goes in the top-level ``system=`` slot; ``max_tokens`` is
  required by the API.
* Prior assistant tool calls become ``tool_use`` content blocks; tool results
  are sent back as a ``user`` message whose content is a list of
  ``tool_result`` blocks.
* Tool-call arguments stream as ``input_json_delta`` fragments that we
  accumulate per content-block index and ``json.loads`` at block stop.
* HTTP 401/invalid-key errors raise :class:`AuthError`; 429/quota raise
  :class:`RateLimitError`; everything else raises :class:`ProviderError`.
"""

from __future__ import annotations

import asyncio
import json
from typing import Any, AsyncIterator, ClassVar, Dict, List, Optional

import anthropic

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
from providers.catalog import get_provider
from providers.schema import to_anthropic_tools

# Anthropic stop_reason -> canonical StopReason.
_STOP_REASON_MAP: Dict[str, str] = {
    "tool_use": "tool_use",
    "end_turn": "end_turn",
    "max_tokens": "max_tokens",
    "stop_sequence": "end_turn",
}

# Minimal max_tokens used for the cheap validate_key probe.
_VALIDATE_MAX_TOKENS = 1


class AnthropicProvider(Provider):
    """Adapter mapping the Anthropic Messages API to the host contract."""

    name: ClassVar[str] = "anthropic"

    def __init__(self, api_key: str, *, http_client: Any = None) -> None:
        super().__init__(api_key, http_client=http_client)
        self._client = anthropic.AsyncAnthropic(api_key=api_key, http_client=http_client)

    # ------------------------------------------------------------------ #
    # Streaming a single turn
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
        vendor_messages = _to_anthropic_messages(messages)
        request: Dict[str, Any] = {
            "model": model,
            "messages": vendor_messages,
            "max_tokens": max_tokens,
            "stream": True,
        }
        if system:
            request["system"] = system
        if tools:
            request["tools"] = to_anthropic_tools(tools)

        # Per-content-block accumulators keyed by stream index.
        tool_blocks: Dict[int, Dict[str, Any]] = {}
        json_fragments: Dict[int, str] = {}
        text_parts: List[str] = []
        tool_calls: List[ToolCall] = []
        stop_reason = "end_turn"
        input_tokens = 0
        output_tokens = 0

        aborted = False
        try:
            stream = await self._client.messages.create(**request)
        except anthropic.APIError as exc:
            raise _translate_error(exc) from exc

        try:
            async for event in stream:
                if cancel is not None and cancel.is_set():
                    aborted = True
                    break

                etype = getattr(event, "type", None)

                if etype == "message_start":
                    usage = getattr(getattr(event, "message", None), "usage", None)
                    if usage is not None:
                        input_tokens = getattr(usage, "input_tokens", 0) or 0
                        output_tokens = getattr(usage, "output_tokens", 0) or 0

                elif etype == "content_block_start":
                    block = getattr(event, "content_block", None)
                    index = getattr(event, "index", 0)
                    if getattr(block, "type", None) == "tool_use":
                        tool_blocks[index] = {
                            "id": getattr(block, "id", ""),
                            "name": getattr(block, "name", ""),
                        }
                        json_fragments[index] = ""

                elif etype == "content_block_delta":
                    index = getattr(event, "index", 0)
                    delta = getattr(event, "delta", None)
                    dtype = getattr(delta, "type", None)
                    if dtype == "text_delta":
                        text = getattr(delta, "text", "") or ""
                        if text:
                            text_parts.append(text)
                            yield TextDelta(text=text)
                    elif dtype == "input_json_delta":
                        fragment = getattr(delta, "partial_json", "") or ""
                        json_fragments[index] = json_fragments.get(index, "") + fragment

                elif etype == "content_block_stop":
                    index = getattr(event, "index", 0)
                    if index in tool_blocks:
                        info = tool_blocks[index]
                        arguments = _parse_arguments(json_fragments.get(index, ""))
                        call = ToolCall(
                            id=info["id"], name=info["name"], arguments=arguments
                        )
                        tool_calls.append(call)
                        yield ToolCallRequested(call=call)

                elif etype == "message_delta":
                    delta = getattr(event, "delta", None)
                    reason = getattr(delta, "stop_reason", None)
                    if reason:
                        stop_reason = reason
                    usage = getattr(event, "usage", None)
                    if usage is not None:
                        out = getattr(usage, "output_tokens", None)
                        if out is not None:
                            output_tokens = out
                        inp = getattr(usage, "input_tokens", None)
                        if inp:
                            input_tokens = inp

                # message_stop / unknown event types need no handling here.
        except anthropic.APIError as exc:
            raise _translate_error(exc) from exc
        finally:
            await _aclose(stream)

        if input_tokens or output_tokens:
            yield Usage(input_tokens=input_tokens, output_tokens=output_tokens)

        if aborted:
            # Drop any partially-collected tool calls: returning them would create
            # a dangling tool_use the next request can't satisfy.
            yield TurnComplete(
                stop_reason="aborted",
                text="".join(text_parts),
                tool_calls=[],
                input_tokens=input_tokens,
                output_tokens=output_tokens,
            )
            return

        canonical_stop = _STOP_REASON_MAP.get(stop_reason, "end_turn")
        if tool_calls:
            canonical_stop = "tool_use"

        yield TurnComplete(
            stop_reason=canonical_stop,
            text="".join(text_parts),
            tool_calls=tool_calls,
            input_tokens=input_tokens,
            output_tokens=output_tokens,
        )

    # ------------------------------------------------------------------ #
    # Key validation + model listing
    # ------------------------------------------------------------------ #

    async def validate_key(self, model: str) -> None:
        """Make one cheap call to confirm the key works."""
        try:
            await self._client.messages.create(
                model=model,
                max_tokens=_VALIDATE_MAX_TOKENS,
                messages=[{"role": "user", "content": "ping"}],
            )
        except anthropic.APIError as exc:
            raise _translate_error(exc) from exc

    async def list_models(self) -> List[str]:
        """Return live model IDs for this key, or the catalog fallback / []."""
        try:
            page = await self._client.models.list()
            ids = [m.id async for m in page if getattr(m, "id", None)]
            if ids:
                return ids
        except anthropic.APIError:
            pass
        except Exception:  # network/other; degrade to catalog fallback
            pass
        info = get_provider(self.name)
        return [m.id for m in info.models] if info else []


# --------------------------------------------------------------------------- #
# Message translation (canonical -> Anthropic)
# --------------------------------------------------------------------------- #


def _to_anthropic_messages(messages: List[Dict[str, Any]]) -> List[Dict[str, Any]]:
    """Translate canonical messages into Anthropic ``MessageParam`` dicts.

    Tool results (canonical ``role="tool"``) are folded into a single ``user``
    message carrying ``tool_result`` content blocks, per the Anthropic API.
    """
    out: List[Dict[str, Any]] = []
    pending_tool_results: List[Dict[str, Any]] = []

    def flush_tool_results() -> None:
        if pending_tool_results:
            out.append({"role": "user", "content": list(pending_tool_results)})
            pending_tool_results.clear()

    for msg in messages:
        role = msg.get("role")

        if role == "tool":
            pending_tool_results.append(_tool_result_block(msg))
            continue

        flush_tool_results()

        if role == "user":
            content = msg.get("content", "") or ""
            if content:  # Anthropic rejects empty-content messages
                out.append({"role": "user", "content": content})
        elif role == "assistant":
            content = _assistant_content(msg)
            if content:  # skip empty assistant turns (empty string is falsy)
                out.append({"role": "assistant", "content": content})
        # Unknown roles are ignored defensively.

    flush_tool_results()
    return out


def _assistant_content(msg: Dict[str, Any]) -> Any:
    """Build assistant content: plain text, or text + ``tool_use`` blocks."""
    text = msg.get("content", "") or ""
    tool_calls = msg.get("tool_calls") or []
    if not tool_calls:
        return text

    blocks: List[Dict[str, Any]] = []
    if text:
        blocks.append({"type": "text", "text": text})
    for call in tool_calls:
        blocks.append(
            {
                "type": "tool_use",
                "id": call.get("id", ""),
                "name": call.get("name", ""),
                "input": call.get("arguments") or {},
            }
        )
    return blocks


def _tool_result_block(msg: Dict[str, Any]) -> Dict[str, Any]:
    block: Dict[str, Any] = {
        "type": "tool_result",
        "tool_use_id": msg.get("tool_call_id", ""),
        "content": msg.get("content", "") or "",
    }
    if msg.get("is_error"):
        block["is_error"] = True
    return block


# --------------------------------------------------------------------------- #
# Helpers
# --------------------------------------------------------------------------- #


async def _aclose(stream: Any) -> None:
    """Best-effort close of the SDK stream so the HTTP connection is released
    even when iteration ends early (cancel/exception/generator close)."""
    closer = getattr(stream, "close", None) or getattr(stream, "aclose", None)
    if closer is None:
        return
    try:
        result = closer()
        if asyncio.iscoroutine(result):
            await result
    except Exception:  # pragma: no cover - cleanup must not raise
        pass


def _parse_arguments(raw: str) -> Dict[str, Any]:
    """Parse accumulated tool-input JSON; default to ``{}`` on any failure."""
    if not raw or not raw.strip():
        return {}
    try:
        value = json.loads(raw)
    except (json.JSONDecodeError, ValueError):
        return {}
    return value if isinstance(value, dict) else {}


def _translate_error(exc: anthropic.APIError) -> ProviderError:
    """Map an Anthropic SDK error onto the host's provider-error hierarchy."""
    status = getattr(exc, "status_code", None)
    if status == 401 or isinstance(exc, anthropic.AuthenticationError):
        return AuthError(str(exc) or "Invalid or missing API key")
    if status == 429 or isinstance(exc, anthropic.RateLimitError):
        return RateLimitError(str(exc) or "Rate limit or quota exceeded")
    return ProviderError(str(exc) or "Anthropic request failed")
