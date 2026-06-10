"""The agentic chat loop: provider turns + tool dispatch + groups + safety caps.

One :meth:`ChatOrchestrator.run` call streams a full assistant response: it asks
the provider for a turn, forwards text/usage/tool-call events to the caller,
executes any requested tools (meta-tools locally, real tools via the registry,
code-exec tools gated by policy), feeds results back, and loops — bounded by
max-turns, a token budget, a same-tool repeat guard, and a cancel event.
"""

from __future__ import annotations

import asyncio
import json
import logging
from dataclasses import dataclass, field
from typing import Any, AsyncIterator, ClassVar, Dict, List, Optional, Set

from providers.base import (
    ErrorEvent,
    Provider,
    StreamEvent,
    TextDelta,
    ToolCall,
    ToolResult,
    TurnComplete,
    Usage,
    assistant_message,
    tool_message,
)
from tool_policy import ToolPolicy
from tool_registry import ToolRegistry
from tools.tool_groups import GROUP_BY_KEY, active_tools, describe_groups

logger = logging.getLogger("UnrealMCP")


# --------------------------------------------------------------------------- #
# Orchestrator-specific stream events
# --------------------------------------------------------------------------- #


@dataclass(frozen=True)
class ToolResultEvent(StreamEvent):
    kind: ClassVar[str] = "tool_result"
    id: str = ""
    name: str = ""
    result: Dict[str, Any] = field(default_factory=dict)
    is_error: bool = False

    def to_dict(self) -> Dict[str, Any]:
        return {
            "type": self.kind,
            "id": self.id,
            "name": self.name,
            "result": self.result,
            "is_error": self.is_error,
        }


@dataclass(frozen=True)
class GroupsLoadedEvent(StreamEvent):
    kind: ClassVar[str] = "groups_loaded"
    loaded: List[str] = field(default_factory=list)

    def to_dict(self) -> Dict[str, Any]:
        return {"type": self.kind, "loaded": list(self.loaded)}


@dataclass(frozen=True)
class DoneEvent(StreamEvent):
    kind: ClassVar[str] = "done"
    reason: str = "end_turn"
    input_tokens: int = 0
    output_tokens: int = 0
    turns: int = 0

    def to_dict(self) -> Dict[str, Any]:
        return {
            "type": self.kind,
            "reason": self.reason,
            "input_tokens": self.input_tokens,
            "output_tokens": self.output_tokens,
            "turns": self.turns,
        }


@dataclass
class OrchestratorConfig:
    # Safety caps for one response. None/0 = unlimited (default: no guards;
    # the user aborts via the UI if the model runs away).
    max_turns: Optional[int] = None
    max_total_tokens: Optional[int] = None
    max_same_tool_repeats: Optional[int] = None


class ChatOrchestrator:
    def __init__(self, registry: ToolRegistry, *, config: Optional[OrchestratorConfig] = None) -> None:
        self.registry = registry
        self.config = config or OrchestratorConfig()

    async def run(
        self,
        *,
        provider: Provider,
        model: str,
        system: str,
        messages: List[Dict[str, Any]],
        loaded_groups: Set[str],
        policy: ToolPolicy,
        cancel: Optional[asyncio.Event] = None,
    ) -> AsyncIterator[StreamEvent]:
        """Stream a full assistant response. ``messages``/``loaded_groups`` are
        mutated in place so the caller retains conversation state."""
        cancel = cancel or asyncio.Event()
        total_in = 0
        total_out = 0
        repeats: Dict[str, int] = {}
        any_text_emitted = False

        turn = 0
        while True:
            turn += 1
            if self.config.max_turns and turn > self.config.max_turns:
                break
            specs = self.registry.list_specs()
            tools = active_tools(specs, loaded_groups)

            turn_complete: Optional[TurnComplete] = None
            first_text_of_turn = True
            try:
                async for ev in provider.stream_turn(
                    model=model,
                    system=system,
                    messages=messages,
                    tools=tools,
                    cancel=cancel,
                ):
                    if isinstance(ev, TurnComplete):
                        turn_complete = ev
                    else:
                        # The UI renders one bubble per response: separate each
                        # turn's text with a paragraph break so consecutive turns
                        # don't run together into a single wall of text.
                        if isinstance(ev, TextDelta) and first_text_of_turn:
                            first_text_of_turn = False
                            if any_text_emitted:
                                yield TextDelta(text="\n\n")
                            any_text_emitted = True
                        yield ev
                        if isinstance(ev, ErrorEvent):
                            yield DoneEvent("error", total_in, total_out, turn)
                            return
            except asyncio.CancelledError:
                raise
            except Exception as e:  # network/provider explosion
                logger.exception("Provider stream failed")
                yield ErrorEvent(message=str(e))
                yield DoneEvent("error", total_in, total_out, turn)
                return

            if turn_complete is None:
                yield ErrorEvent(message="Provider produced no completion")
                yield DoneEvent("error", total_in, total_out, turn)
                return

            total_in += turn_complete.input_tokens
            total_out += turn_complete.output_tokens

            tool_calls = turn_complete.tool_calls
            # Never persist an empty assistant turn — some vendor APIs reject a
            # message with no content on the next request.
            has_content = bool((turn_complete.text or "").strip()) or bool(tool_calls)
            if has_content:
                messages.append(assistant_message(turn_complete.text, tool_calls))

            if turn_complete.stop_reason != "tool_use" or not tool_calls:
                reason = "aborted" if cancel.is_set() else (turn_complete.stop_reason or "end_turn")
                yield DoneEvent(reason, total_in, total_out, turn)
                return

            # Execute every requested tool call, feeding results back. On abort we
            # still append a synthetic result for each not-yet-run call so history
            # never has a tool_use without a matching tool_result (vendor APIs
            # reject that on the following turn).
            for i, call in enumerate(tool_calls):
                if cancel.is_set():
                    for pending in tool_calls[i:]:
                        messages.append(
                            tool_message(
                                ToolResult(
                                    pending.id,
                                    pending.name,
                                    json.dumps({"success": False, "error": "aborted"}),
                                    is_error=True,
                                )
                            )
                        )
                    yield DoneEvent("aborted", total_in, total_out, turn)
                    return

                result = await self._dispatch(call, loaded_groups, policy, specs)
                messages.append(tool_message(result))

                parsed = _safe_json(result.content)
                yield ToolResultEvent(
                    id=result.id, name=result.name, result=parsed, is_error=result.is_error
                )
                if call.name == "load_tool_group" and not result.is_error:
                    yield GroupsLoadedEvent(sorted(loaded_groups))

                # Loop guard: only identical invocations (same tool AND same
                # arguments) count as repeats. Graph wiring legitimately calls
                # the same tool dozens of times with different arguments.
                if not self.config.max_same_tool_repeats:
                    continue
                repeat_key = f"{call.name}:{json.dumps(call.arguments or {}, sort_keys=True, default=str)}"
                repeats[repeat_key] = repeats.get(repeat_key, 0) + 1
                if repeats[repeat_key] > self.config.max_same_tool_repeats:
                    logger.warning("Loop guard tripped on tool '%s' (identical call repeated)", call.name)
                    yield ErrorEvent(
                        message=(
                            f"Stopped: tool '{call.name}' was called more than "
                            f"{self.config.max_same_tool_repeats} times with identical "
                            "arguments (loop guard). Send a new message to continue."
                        )
                    )
                    yield DoneEvent("loop_guard", total_in, total_out, turn)
                    return

            if self.config.max_total_tokens and total_in + total_out >= self.config.max_total_tokens:
                logger.warning(
                    "Token budget reached (%d in + %d out >= %d)",
                    total_in, total_out, self.config.max_total_tokens,
                )
                yield ErrorEvent(
                    message=(
                        "Stopped: token budget for this response was reached. "
                        "Send a new message to continue."
                    )
                )
                yield DoneEvent("budget", total_in, total_out, turn)
                return

        logger.warning("Max turns reached (%d)", self.config.max_turns)
        yield ErrorEvent(
            message=(
                f"Stopped: maximum of {self.config.max_turns} turns reached for this "
                "response. Send a new message to continue."
            )
        )
        yield DoneEvent("max_turns", total_in, total_out, self.config.max_turns)

    # ------------------------------------------------------------------ #

    async def _dispatch(
        self,
        call: ToolCall,
        loaded_groups: Set[str],
        policy: ToolPolicy,
        specs: List[Any],
    ) -> ToolResult:
        name = call.name
        args = call.arguments or {}

        if name == "list_tool_groups":
            groups = describe_groups(specs)
            summary = [
                {
                    "key": g["key"],
                    "title": g["title"],
                    "description": g["description"],
                    "tool_count": g["tool_count"],
                    "loaded": g["key"] in loaded_groups,
                }
                for g in groups
            ]
            return ToolResult(call.id, name, json.dumps({"success": True, "groups": summary}))

        if name == "load_tool_group":
            key = str(args.get("group", "")).strip()
            if key not in GROUP_BY_KEY:
                return ToolResult(
                    call.id,
                    name,
                    json.dumps(
                        {"success": False, "error": f"Unknown group '{key}'. Valid: {sorted(GROUP_BY_KEY)}"}
                    ),
                    is_error=True,
                )
            loaded_groups.add(key)
            added = sorted(s.name for s in specs if s.group == key)
            return ToolResult(
                call.id,
                name,
                json.dumps({"success": True, "loaded": key, "tools": added}),
            )

        blocked = policy.blocked_reason(name)
        if blocked:
            return ToolResult(call.id, name, json.dumps({"success": False, "error": blocked}), is_error=True)

        result = await self.registry.call(name, args)
        is_error = result.get("success") is False
        return ToolResult(call.id, name, json.dumps(result), is_error=is_error)


def _safe_json(text: str) -> Dict[str, Any]:
    try:
        value = json.loads(text)
        return value if isinstance(value, dict) else {"result": value}
    except (json.JSONDecodeError, ValueError):
        return {"result": text}
