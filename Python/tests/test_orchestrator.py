"""Phase 1 — the agentic loop: tool dispatch, meta-tools, policy, caps, abort."""

import asyncio

import pytest

from chat_orchestrator import (
    ChatOrchestrator,
    DoneEvent,
    GroupsLoadedEvent,
    OrchestratorConfig,
    ToolResultEvent,
)
from providers.base import TextDelta, ToolCall, user_message
from tests.conftest_helpers import FakeProvider, FakeRegistry, make_turn
from tool_policy import ToolPolicy
from providers.base import ToolSpec

EMPTY = {"type": "object", "properties": {}}


def specs():
    return [
        ToolSpec("spawn_actor", "spawn", EMPTY, "editor"),
        ToolSpec("create_blueprint", "bp", EMPTY, "blueprint"),
        ToolSpec("add_component_to_blueprint", "add comp", EMPTY, "blueprint"),
        ToolSpec("execute_console_command", "console", EMPTY, "editor"),
    ]


async def drain(orch, provider, **kw):
    events = []
    async for ev in orch.run(provider=provider, model="m", system="s", **kw):
        events.append(ev)
    return events


async def test_plain_text_turn_ends():
    reg = FakeRegistry(specs())
    orch = ChatOrchestrator(reg)
    provider = FakeProvider([make_turn(text="Hello there")])
    events = await drain(
        orch, provider,
        messages=[user_message("hi")], loaded_groups=set(), policy=ToolPolicy(),
    )
    assert any(isinstance(e, TextDelta) and e.text == "Hello there" for e in events)
    done = [e for e in events if isinstance(e, DoneEvent)][-1]
    assert done.reason == "end_turn"
    assert reg.called == []  # no tools run


async def test_meta_load_tool_group_exposes_group_next_turn():
    reg = FakeRegistry(specs())
    orch = ChatOrchestrator(reg)
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall("c1", "load_tool_group", {"group": "blueprint"})]),
        make_turn(text="loaded"),
    ])
    loaded = set()
    events = await drain(
        orch, provider,
        messages=[user_message("make a blueprint")], loaded_groups=loaded, policy=ToolPolicy(),
    )
    assert "blueprint" in loaded
    assert any(isinstance(e, GroupsLoadedEvent) for e in events)
    # second turn must now include the blueprint tools
    second_turn_tools = provider.turns_seen[1]["tool_names"]
    assert "create_blueprint" in second_turn_tools
    assert "add_component_to_blueprint" in second_turn_tools


async def test_unknown_group_is_error():
    reg = FakeRegistry(specs())
    orch = ChatOrchestrator(reg)
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall("c1", "load_tool_group", {"group": "nope"})]),
        make_turn(text="ok"),
    ])
    events = await drain(
        orch, provider,
        messages=[user_message("x")], loaded_groups=set(), policy=ToolPolicy(),
    )
    tr = [e for e in events if isinstance(e, ToolResultEvent)][0]
    assert tr.is_error is True


async def test_real_tool_dispatched_to_registry():
    reg = FakeRegistry(specs(), results={"spawn_actor": {"success": True, "name": "Cube"}})
    orch = ChatOrchestrator(reg)
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall("c1", "spawn_actor", {"name": "Cube"})]),
        make_turn(text="done"),
    ])
    events = await drain(
        orch, provider,
        messages=[user_message("spawn a cube")], loaded_groups=set(), policy=ToolPolicy(),
    )
    assert reg.called == [("spawn_actor", {"name": "Cube"})]
    tr = [e for e in events if isinstance(e, ToolResultEvent)][0]
    assert tr.result.get("name") == "Cube"
    assert tr.is_error is False


async def test_code_exec_blocked_when_disabled():
    reg = FakeRegistry(specs())
    orch = ChatOrchestrator(reg)
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall("c1", "execute_console_command", {"command": "quit"})]),
        make_turn(text="should not reach tool"),
    ])
    events = await drain(
        orch, provider,
        messages=[user_message("run quit")], loaded_groups=set(), policy=ToolPolicy(code_execution_enabled=False),
    )
    # tool must NOT be dispatched to the registry
    assert reg.called == []
    tr = [e for e in events if isinstance(e, ToolResultEvent)][0]
    assert tr.is_error is True
    assert "disabled" in tr.result.get("error", "").lower()


async def test_code_exec_runs_when_enabled():
    reg = FakeRegistry(specs(), results={"execute_console_command": {"success": True}})
    orch = ChatOrchestrator(reg)
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall("c1", "execute_console_command", {"command": "stat fps"})]),
        make_turn(text="ran"),
    ])
    await drain(
        orch, provider,
        messages=[user_message("x")], loaded_groups=set(),
        policy=ToolPolicy(code_execution_enabled=True),
    )
    assert reg.called == [("execute_console_command", {"command": "stat fps"})]


async def test_max_turns_cap():
    reg = FakeRegistry(specs(), results={"spawn_actor": {"success": True}})
    orch = ChatOrchestrator(reg, config=OrchestratorConfig(max_turns=3))
    # Always request a tool -> never terminates on its own.
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall(f"c{i}", "spawn_actor", {})]) for i in range(10)
    ])
    events = await drain(
        orch, provider,
        messages=[user_message("loop")], loaded_groups=set(), policy=ToolPolicy(),
    )
    done = [e for e in events if isinstance(e, DoneEvent)][-1]
    assert done.reason == "max_turns"
    assert done.turns == 3


async def test_loop_guard_same_tool():
    reg = FakeRegistry(specs(), results={"spawn_actor": {"success": True}})
    orch = ChatOrchestrator(reg, config=OrchestratorConfig(max_turns=50, max_same_tool_repeats=3))
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall(f"c{i}", "spawn_actor", {})]) for i in range(20)
    ])
    events = await drain(
        orch, provider,
        messages=[user_message("spam")], loaded_groups=set(), policy=ToolPolicy(),
    )
    done = [e for e in events if isinstance(e, DoneEvent)][-1]
    assert done.reason == "loop_guard"


async def test_abort_before_tool_execution():
    reg = FakeRegistry(specs(), results={"spawn_actor": {"success": True}})
    orch = ChatOrchestrator(reg)
    cancel = asyncio.Event()
    cancel.set()  # pre-aborted
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall("c1", "spawn_actor", {})]),
    ])
    events = await drain(
        orch, provider,
        messages=[user_message("x")], loaded_groups=set(), policy=ToolPolicy(), cancel=cancel,
    )
    done = [e for e in events if isinstance(e, DoneEvent)][-1]
    assert done.reason == "aborted"
    assert reg.called == []  # aborted before dispatch


async def test_token_budget_stops_loop():
    reg = FakeRegistry(specs(), results={"spawn_actor": {"success": True}})
    orch = ChatOrchestrator(reg, config=OrchestratorConfig(max_turns=50, max_total_tokens=20))
    provider = FakeProvider([
        make_turn(tool_calls=[ToolCall(f"c{i}", "spawn_actor", {})], input_tokens=10, output_tokens=10)
        for i in range(20)
    ])
    events = await drain(
        orch, provider,
        messages=[user_message("x")], loaded_groups=set(), policy=ToolPolicy(),
    )
    done = [e for e in events if isinstance(e, DoneEvent)][-1]
    assert done.reason == "budget"
