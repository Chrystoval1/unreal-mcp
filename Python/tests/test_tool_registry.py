"""Phase 1 — the real ToolRegistry over FastMCP (no Unreal required)."""

from tool_registry import ToolRegistry


def test_build_lists_full_surface_with_groups():
    reg = ToolRegistry.build()
    specs = reg.list_specs()
    assert len(specs) >= 296
    groups = reg.groups()
    for key in ("editor", "blueprint", "node", "umg", "sequencer"):
        assert key in groups and groups[key]
    assert "spawn_actor" in set(reg.names())


def test_specs_have_clean_schemas():
    reg = ToolRegistry.build()
    spawn = reg.get("spawn_actor")
    assert spawn is not None
    assert spawn.group == "editor"
    assert spawn.parameters.get("type") == "object"
    assert "ctx" not in spawn.parameters.get("properties", {})


async def test_call_unknown_tool_returns_error():
    reg = ToolRegistry.build()
    res = await reg.call("does_not_exist", {})
    assert res["success"] is False


async def test_call_real_tool_without_unreal_never_raises():
    reg = ToolRegistry.build()
    # No Unreal Engine running: the tool returns its own empty/error result,
    # the registry normalises it to a dict, and nothing raises.
    res = await reg.call("get_actors_in_level", {})
    assert isinstance(res, dict)
