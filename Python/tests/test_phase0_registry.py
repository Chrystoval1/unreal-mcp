"""Phase 0 — verify the shared tool-registry refactor keeps stdio green.

These tests must pass WITHOUT a running Unreal Engine: importing/registering
tools never opens a socket (connection is lazy, on first tool call).
"""

from mcp.server.fastmcp import FastMCP

EXPECTED_MIN_TOOLS = 296


def test_no_circular_import():
    import tools.registry as reg
    import tools.unreal_connection as uc

    assert hasattr(uc, "get_unreal_connection")
    assert hasattr(uc, "disconnect_unreal")
    assert hasattr(reg, "register_all_tools")


def test_register_all_tools_registers_full_surface():
    from tools.registry import register_all_tools

    mcp = FastMCP("test")
    register_all_tools(mcp)
    tools = mcp._tool_manager.list_tools()
    assert len(tools) >= EXPECTED_MIN_TOOLS, f"expected >= {EXPECTED_MIN_TOOLS}, got {len(tools)}"


def test_stdio_server_module_has_full_surface():
    import unreal_mcp_server as srv

    tools = srv.mcp._tool_manager.list_tools()
    assert len(tools) >= EXPECTED_MIN_TOOLS
    # Backward-compatible re-exports for any external importer.
    assert hasattr(srv, "get_unreal_connection")
    assert hasattr(srv, "UnrealConnection")
    assert hasattr(srv, "UNREAL_HOST")
    assert hasattr(srv, "UNREAL_PORT")


def test_ctx_excluded_from_tool_schema():
    from tools.registry import register_all_tools

    mcp = FastMCP("test-ctx")
    register_all_tools(mcp)
    by_name = {t.name: t for t in mcp._tool_manager.list_tools()}
    spawn = by_name.get("spawn_actor")
    assert spawn is not None, "spawn_actor should be registered"
    props = spawn.parameters.get("properties", {})
    assert "ctx" not in props, "Context must not leak into the JSON schema"


def test_tools_map_to_module_groups():
    from tools.registry import register_all_tools

    mcp = FastMCP("test-groups")
    register_all_tools(mcp)
    modules = {t.fn.__module__ for t in mcp._tool_manager.list_tools()}
    # A representative subset of the 12 module-derived groups.
    for expected in ("tools.editor_tools", "tools.blueprint_tools", "tools.node_tools"):
        assert expected in modules, f"{expected} not represented in registered tools"


def test_secret_scrub_redacts_keys():
    from log_setup import scrub

    assert "sk-ant-abcdefgh12345678" not in scrub("anthropic sk-ant-abcdefgh12345678 done")
    assert "AIzaSecretValue1234567890abcd" not in scrub("AIzaSecretValue1234567890abcd")
    redacted = scrub('{"api_key": "supersecretvalue123"}')
    assert "supersecretvalue123" not in redacted
    assert "REDACTED" in redacted
