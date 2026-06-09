"""Shared test doubles for orchestrator tests."""

from __future__ import annotations

import asyncio
from typing import Any, Dict, List, Optional

from providers.base import (
    Provider,
    TextDelta,
    ToolCall,
    ToolCallRequested,
    TurnComplete,
)


class FakeProvider(Provider):
    """Yields pre-scripted turns. Each script is a list of StreamEvents."""

    name = "fake"

    def __init__(self, scripts: List[List[Any]]) -> None:
        super().__init__("fake-key")
        self._scripts = list(scripts)
        self.turns_seen: List[Dict[str, Any]] = []

    async def stream_turn(self, *, model, system, messages, tools, max_tokens=4096, cancel=None):
        self.turns_seen.append(
            {"message_count": len(messages), "tool_names": [t.name for t in tools]}
        )
        script = self._scripts.pop(0) if self._scripts else [TurnComplete(stop_reason="end_turn")]
        for ev in script:
            yield ev

    async def validate_key(self, model: str) -> None:
        return None


def make_turn(
    *,
    text: str = "",
    tool_calls: Optional[List[ToolCall]] = None,
    input_tokens: int = 10,
    output_tokens: int = 5,
) -> List[Any]:
    events: List[Any] = []
    if text:
        events.append(TextDelta(text))
    for c in tool_calls or []:
        events.append(ToolCallRequested(c))
    stop = "tool_use" if tool_calls else "end_turn"
    events.append(
        TurnComplete(
            stop_reason=stop,
            text=text,
            tool_calls=list(tool_calls or []),
            input_tokens=input_tokens,
            output_tokens=output_tokens,
        )
    )
    return events


class FakeRegistry:
    """Minimal ToolRegistry stand-in for orchestrator tests."""

    def __init__(self, specs, results: Optional[Dict[str, Dict[str, Any]]] = None) -> None:
        self._specs = list(specs)
        self.results = results or {}
        self.called: List[tuple] = []

    def list_specs(self):
        return list(self._specs)

    async def call(self, name: str, arguments: Dict[str, Any]) -> Dict[str, Any]:
        self.called.append((name, arguments))
        return self.results.get(name, {"success": True})
