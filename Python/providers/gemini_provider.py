"""Google Gemini provider adapter (``google-genai`` SDK).

Translates the chat host's canonical vocabulary (see :mod:`providers.base`) to and
from the Gemini ``generate_content`` streaming API:

* canonical messages -> ``list[types.Content]`` with ``role`` ``user``/``model``
  (Gemini has no dedicated assistant role; assistant turns use ``model`` and tool
  results are sent back as ``user`` ``function_response`` parts),
* the system prompt goes in ``GenerateContentConfig.system_instruction``,
* canonical :class:`~providers.base.ToolSpec` -> a single ``types.Tool`` whose
  ``function_declarations`` come from :func:`providers.schema.to_gemini_tools`,
* streamed text parts -> :class:`~providers.base.TextDelta`,
* ``function_call`` parts -> :class:`~providers.base.ToolCallRequested` (Gemini
  already hands us ``args`` as a dict, so no JSON-string accumulation is needed).

Automatic function calling is disabled so the orchestrator owns the tool loop.
"""

from __future__ import annotations

import asyncio
import logging
from typing import Any, AsyncIterator, Dict, List, Optional

from google import genai
from google.genai import errors as genai_errors
from google.genai import types

from providers import catalog
from providers.base import (
    AuthError,
    Provider,
    ProviderError,
    RateLimitError,
    StopReason,
    StreamEvent,
    TextDelta,
    ToolCall,
    ToolCallRequested,
    ToolSpec,
    TurnComplete,
    Usage,
)
from providers.schema import to_gemini_tools

logger = logging.getLogger("UnrealMCP")

# Gemini sends tool results back inside a ``user`` turn (it lacks a "tool" role).
_FUNCTION_RESPONSE_ROLE = "user"
_ASSISTANT_ROLE = "model"
_USER_ROLE = "user"


class GeminiProvider(Provider):
    """Adapter for Google Gemini via the ``google-genai`` async client."""

    name = "gemini"

    def __init__(self, api_key: str, *, http_client: Any = None) -> None:
        super().__init__(api_key, http_client=http_client)
        self._client = genai.Client(api_key=api_key)

    # ------------------------------------------------------------------ #
    # Streaming turn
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
        contents = _to_gemini_contents(messages)
        config = _build_config(system=system, tools=tools, max_tokens=max_tokens)

        text_parts: List[str] = []
        tool_calls: List[ToolCall] = []
        input_tokens = 0
        output_tokens = 0
        aborted = False

        if cancel is not None and cancel.is_set():
            yield TurnComplete(
                stop_reason="aborted", text="", tool_calls=[], input_tokens=0, output_tokens=0
            )
            return

        try:
            stream = await self._client.aio.models.generate_content_stream(
                model=model,
                contents=contents,
                config=config,
            )
        except genai_errors.APIError as exc:
            raise _translate_error(exc) from exc

        try:
            async for chunk in stream:
                if cancel is not None and cancel.is_set():
                    aborted = True
                    break

                in_tok, out_tok = _usage_from(chunk)
                if in_tok or out_tok:
                    input_tokens = in_tok or input_tokens
                    output_tokens = out_tok or output_tokens

                for event in _events_from_chunk(chunk, tool_calls, text_parts):
                    yield event

                if in_tok or out_tok:
                    yield Usage(input_tokens=input_tokens, output_tokens=output_tokens)
        except genai_errors.APIError as exc:
            raise _translate_error(exc) from exc
        finally:
            await _aclose(stream)

        if aborted:
            yield TurnComplete(
                stop_reason="aborted",
                text="".join(text_parts),
                tool_calls=[],
                input_tokens=input_tokens,
                output_tokens=output_tokens,
            )
            return

        stop_reason = _resolve_stop_reason(tool_calls, aborted)
        yield TurnComplete(
            stop_reason=stop_reason,
            text="".join(text_parts),
            tool_calls=list(tool_calls),
            input_tokens=input_tokens,
            output_tokens=output_tokens,
        )

    # ------------------------------------------------------------------ #
    # Key validation + model listing
    # ------------------------------------------------------------------ #

    async def validate_key(self, model: str) -> None:
        """Make one cheap streaming call to confirm the key works."""
        config = types.GenerateContentConfig(max_output_tokens=1)
        try:
            stream = await self._client.aio.models.generate_content_stream(
                model=model,
                contents=[types.Content(role=_USER_ROLE, parts=[types.Part(text="ping")])],
                config=config,
            )
            async for _ in stream:
                break
        except genai_errors.APIError as exc:
            raise _translate_error(exc) from exc

    async def list_models(self) -> List[str]:
        """Return live model IDs for this key, falling back to the static catalog."""
        try:
            names: List[str] = []
            pager = await self._client.aio.models.list()
            async for model in pager:
                raw = getattr(model, "name", None)
                if raw:
                    names.append(raw.split("/", 1)[-1] if "/" in raw else raw)
            if names:
                return names
        except genai_errors.APIError:
            logger.debug("Gemini list_models failed; using catalog fallback", exc_info=True)
        except Exception:  # defensive: never break onboarding on a listing error
            logger.debug("Gemini list_models unexpected error", exc_info=True)

        info = catalog.get_provider(self.name)
        return [m.id for m in info.models] if info else []


# --------------------------------------------------------------------------- #
# Message + config translation
# --------------------------------------------------------------------------- #


def _to_gemini_contents(messages: List[Dict[str, Any]]) -> List[types.Content]:
    """Translate canonical conversation messages into Gemini ``Content`` turns."""
    contents: List[types.Content] = []
    for msg in messages:
        role = msg.get("role")
        if role == "user":
            contents.append(
                types.Content(
                    role=_USER_ROLE,
                    parts=[types.Part(text=str(msg.get("content", "")))],
                )
            )
        elif role == "assistant":
            contents.append(_assistant_content(msg))
        elif role == "tool":
            contents.append(_tool_result_content(msg))
    return contents


def _assistant_content(msg: Dict[str, Any]) -> types.Content:
    parts: List[types.Part] = []
    text = msg.get("content")
    if text:
        parts.append(types.Part(text=str(text)))
    for call in msg.get("tool_calls", []) or []:
        parts.append(
            types.Part(
                function_call=types.FunctionCall(
                    name=str(call.get("name", "")),
                    args=dict(call.get("arguments") or {}),
                )
            )
        )
    if not parts:
        parts.append(types.Part(text=""))
    return types.Content(role=_ASSISTANT_ROLE, parts=parts)


def _tool_result_content(msg: Dict[str, Any]) -> types.Content:
    is_error = bool(msg.get("is_error"))
    content = str(msg.get("content", ""))
    response: Dict[str, Any] = {"error": content} if is_error else {"output": content}
    return types.Content(
        role=_FUNCTION_RESPONSE_ROLE,
        parts=[
            types.Part(
                function_response=types.FunctionResponse(
                    name=str(msg.get("name", "")),
                    response=response,
                )
            )
        ],
    )


def _build_config(
    *, system: str, tools: List[ToolSpec], max_tokens: int
) -> types.GenerateContentConfig:
    gemini_tools = _to_tools(tools)
    return types.GenerateContentConfig(
        system_instruction=system or None,
        tools=gemini_tools or None,
        max_output_tokens=max_tokens,
        automatic_function_calling=types.AutomaticFunctionCallingConfig(disable=True),
    )


def _to_tools(tools: List[ToolSpec]) -> List[types.Tool]:
    if not tools:
        return []
    out: List[types.Tool] = []
    for tool in to_gemini_tools(tools):
        declarations = [
            types.FunctionDeclaration(
                name=decl["name"],
                description=decl.get("description"),
                parameters_json_schema=decl.get("parameters"),
            )
            for decl in tool.get("function_declarations", [])
        ]
        if declarations:
            out.append(types.Tool(function_declarations=declarations))
    return out


# --------------------------------------------------------------------------- #
# Chunk decoding
# --------------------------------------------------------------------------- #


def _events_from_chunk(
    chunk: Any, tool_calls: List[ToolCall], text_parts: List[str]
) -> List[StreamEvent]:
    """Decode one stream chunk's parts into text/tool-call events (no usage)."""
    events: List[StreamEvent] = []
    for candidate in getattr(chunk, "candidates", None) or []:
        content = getattr(candidate, "content", None)
        for part in getattr(content, "parts", None) or []:
            text = getattr(part, "text", None)
            if text:
                text_parts.append(text)
                events.append(TextDelta(text=text))
                continue
            fn = getattr(part, "function_call", None)
            if fn is not None and getattr(fn, "name", None):
                call = ToolCall(
                    id=fn.id or f"call_{len(tool_calls)}",
                    name=fn.name,
                    arguments=dict(fn.args or {}),
                )
                tool_calls.append(call)
                events.append(ToolCallRequested(call=call))
    return events


def _usage_from(chunk: Any) -> tuple[int, int]:
    meta = getattr(chunk, "usage_metadata", None)
    if meta is None:
        return 0, 0
    # Include tool-use prompt tokens (input) and thinking tokens (output) so the
    # orchestrator's budget guard reflects real consumption.
    in_tok = int(getattr(meta, "prompt_token_count", 0) or 0) + int(
        getattr(meta, "tool_use_prompt_token_count", 0) or 0
    )
    out_tok = int(getattr(meta, "candidates_token_count", 0) or 0) + int(
        getattr(meta, "thoughts_token_count", 0) or 0
    )
    return in_tok, out_tok


async def _aclose(stream: Any) -> None:
    """Best-effort close of the SDK stream to release the HTTP connection on any
    exit path (cancel/exception/generator close)."""
    closer = getattr(stream, "aclose", None) or getattr(stream, "close", None)
    if closer is None:
        return
    try:
        result = closer()
        if asyncio.iscoroutine(result):
            await result
    except Exception:  # pragma: no cover - cleanup must not raise
        pass


def _resolve_stop_reason(tool_calls: List[ToolCall], aborted: bool) -> StopReason:
    if aborted:
        return "aborted"
    if tool_calls:
        return "tool_use"
    return "end_turn"


def _translate_error(exc: genai_errors.APIError) -> ProviderError:
    code = getattr(exc, "code", None)
    message = str(exc)
    if code in (401, 403):
        return AuthError(message or "Invalid or missing Gemini API key")
    if code == 429:
        return RateLimitError(message or "Gemini rate limit or quota exceeded")
    return ProviderError(message or "Gemini request failed")
