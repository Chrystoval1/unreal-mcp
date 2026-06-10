"""
Unreal Engine MCP Server

A simple MCP server for interacting with Unreal Engine.
"""

import logging
from contextlib import asynccontextmanager
from typing import Any, AsyncIterator, Dict

from mcp.server.fastmcp import FastMCP

from log_setup import configure_logging
from tools.unreal_connection import (  # noqa: F401  (re-exported for back-compat)
    UNREAL_HOST,
    UNREAL_PORT,
    UnrealConnection,
    disconnect_unreal,
    get_unreal_connection,
)

# Configure file-only, secret-scrubbing logging.
# NOTE: stdout is reserved for the MCP stdio protocol — never log to stdout.
logger = configure_logging()


@asynccontextmanager
async def server_lifespan(server: FastMCP) -> AsyncIterator[Dict[str, Any]]:
    """Handle server startup and shutdown."""
    logger.info("UnrealMCP server starting up")
    try:
        if get_unreal_connection():
            logger.info("Connected to Unreal Engine on startup")
        else:
            logger.warning("Could not connect to Unreal Engine on startup")
    except Exception as e:
        logger.error(f"Error connecting to Unreal Engine on startup: {e}")

    try:
        yield {}
    finally:
        disconnect_unreal()
        logger.info("Unreal MCP server shut down")


# Initialize server
mcp = FastMCP(
    "UnrealMCP",
    description="Unreal Engine integration via Model Context Protocol",
    lifespan=server_lifespan,
)

# Import and register all tools through the shared registry (same 296 tools
# used by the web chat host — single source of truth, no duplication).
from tools.registry import register_all_tools

register_all_tools(mcp)


def _offload_sync_tools(server: FastMCP) -> None:
    """Run sync tool functions on worker threads instead of the event loop.

    FastMCP calls sync tool functions inline on the asyncio event loop; an
    Unreal command can legitimately take minutes (compile, import, packaging
    — see HEAVY_COMMAND_TIMEOUTS), which would freeze stdio pings and every
    queued request for its whole duration. Tool functions never touch
    FastMCP's per-request Context, so thread offload is safe; wire-level
    serialization is guaranteed by UnrealConnection's internal lock.
    """
    import functools

    import anyio.to_thread

    for tool in server._tool_manager.list_tools():
        if tool.is_async:
            continue
        fn = tool.fn

        @functools.wraps(fn)
        async def _wrapper(*args, _fn=fn, **kwargs):
            return await anyio.to_thread.run_sync(functools.partial(_fn, *args, **kwargs))

        tool.fn = _wrapper
        tool.is_async = True


_offload_sync_tools(mcp)


@mcp.prompt()
def info():
    """Information about available Unreal MCP tools and best practices."""
    return """
    # Unreal MCP Server - Tool Reference

    ## Capability Introspection
    - `get_capabilities()` - List all supported commands, categories, and version info

    ## Editor Tools

    ### Actor Management
    - `get_actors_in_level()` - List all actors in current level
    - `find_actors_by_name(pattern)` - Find actors by name pattern
    - `find_actors_by_class(class_name)` - Find actors by class
    - `find_actors_by_tag(tag)` - Find actors by tag
    - `spawn_actor(name, type, location, rotation, scale, static_mesh, class_path)` - Create actors
      Supported types: Actor, StaticMeshActor, PointLight, SpotLight,
      DirectionalLight, CameraActor, CineCameraActor, SkyLight,
      ExponentialHeightFog, SkyAtmosphere, DecalActor, PostProcessVolume.
      Also accepts any class path (e.g. /Script/Engine.TriggerBox).
    - `delete_actor(name)` - Remove actors
    - `set_actor_transform(name, location, rotation, scale)` - Modify actor transform
    - `get_actor_properties(name)` - Get actor properties
    - `set_actor_property(name, property_name, property_value)` - Set a property
    - `set_actor_label(name, label)` - Set display label
    - `set_actor_folder(name, folder_path)` - Set World Outliner folder
    - `set_actor_tags(name, tags)` - Set actor tags

    ### Viewport and Screenshots
    - `focus_viewport(target, location, distance, orientation)` - Focus viewport
    - `take_screenshot(filepath)` - Capture viewport to PNG

    ### Level Operations
    - `open_level(level_path)` - Open a level
    - `save_current_level()` - Save the current level
    - `create_level(level_path, template)` - Create a new level

    ### Runtime Control
    - `start_pie()` - Start Play-In-Editor
    - `stop_pie()` - Stop Play-In-Editor
    - `execute_console_command(command)` - Execute a console command

    ## Asset Management
    - `list_assets(search_path, class_name, recursive, include_engine_assets)` - List assets
    - `inspect_asset(asset_path)` - Inspect asset metadata and dependencies
    - `import_asset(source_filename, destination_path, destination_name, replace_existing)` - Import assets
    - `rename_asset(asset_path, new_name)` - Rename an asset
    - `delete_asset(asset_path)` - Delete an asset
    - `save_asset(asset_path)` - Save a single asset
    - `save_all_dirty_assets()` - Save all modified assets
    - `duplicate_asset(source_path, destination_path, destination_name)` - Duplicate an asset

    ## Material Tools
    - `get_available_materials(search_path, include_engine_materials)` - List materials
    - `create_material_instance(source_material_path, destination_path, destination_name)` - Create MI
    - `set_material_instance_parameter(material_instance_path, parameter_name, parameter_type, value, texture_path)` - Set MI param
    - `apply_material_to_actor(actor_name, material_path, material_slot, component_name)` - Apply material

    ## Blueprint Management
    - `create_blueprint(name, parent_class)` - Create new Blueprint
    - `compile_blueprint(blueprint_name)` - Compile Blueprint
    - `add_component_to_blueprint(blueprint_name, component_type, component_name, ...)` - Add component
    - `set_static_mesh_properties(blueprint_name, component_name, static_mesh)` - Set mesh
    - `set_component_property(blueprint_name, component_name, property_name, property_value)` - Set component property
    - `set_physics_properties(blueprint_name, component_name, ...)` - Configure physics
    - `set_blueprint_property(blueprint_name, property_name, property_value)` - Set CDO property
    - `set_blueprint_class_property(blueprint_name, property_name, class_path)` - Set class ref property
    - `attach_blueprint_component(blueprint_name, component_name, parent_component_name)` - Reparent component
    - `apply_material_to_blueprint(blueprint_name, component_name, material_path, material_slot)` - Apply material
    - `read_blueprint_content(blueprint_path, ...)` - Inspect Blueprint structure
    - `analyze_blueprint_graph(blueprint_path, graph_name, ...)` - Analyze graph
    - `get_blueprint_variable_details(blueprint_path, variable_name)` - Get variable info
    - `get_blueprint_function_details(blueprint_path, function_name, include_graph)` - Get function info
    - `create_blueprint_function(blueprint_name, function_name, inputs, outputs)` - Create function
    - `delete_blueprint_function(blueprint_name, function_name)` - Delete function
    - `rename_blueprint_function(blueprint_name, old_name, new_name)` - Rename function
    - `set_blueprint_variable_properties(blueprint_name, variable_name, ...)` - Set variable metadata
    - `spawn_blueprint_actor(blueprint_name, actor_name, location, rotation)` - Spawn BP actor

    ## Blueprint Node Tools
    - `add_blueprint_event_node(blueprint_name, event_name, node_position)` - Add event node
    - `add_blueprint_input_action_node(blueprint_name, action_name, node_position)` - Add input node
    - `add_blueprint_function_node(blueprint_name, target, function_name, params, node_position)` - Add function call
    - `connect_blueprint_nodes(blueprint_name, source_node_id, source_pin, target_node_id, target_pin)` - Connect nodes
    - `add_blueprint_variable(blueprint_name, variable_name, variable_type, is_exposed)` - Add variable
    - `add_blueprint_get_self_component_reference(blueprint_name, component_name, node_position)` - Component ref
    - `add_blueprint_get_component_node(blueprint_name, component_name, node_position)` - Component getter
    - `add_blueprint_self_reference(blueprint_name, node_position)` - Get Self node
    - `find_blueprint_nodes(blueprint_name, node_type, event_type)` - Find nodes
    - `delete_blueprint_node(blueprint_name, node_id)` - Delete a node
    - `set_node_pin_value(blueprint_name, node_id, pin_name, value)` - Set pin default value
    - `disconnect_blueprint_node_pin(blueprint_name, node_id, pin_name)` - Disconnect a pin

    ## UMG (Widget) Tools
    - `create_umg_widget_blueprint(widget_name, parent_class, path)` - Create widget BP
    - `add_text_block_to_widget(widget_name, text_block_name, text, ...)` - Add text
    - `add_button_to_widget(widget_name, button_name, text, ...)` - Add button
    - `bind_widget_event(widget_name, widget_component_name, event_name, function_name)` - Bind event
    - `add_widget_to_viewport(widget_name, z_order)` - Show widget
    - `set_text_block_binding(widget_name, text_block_name, binding_property, binding_type)` - Bind text

    ## Project Tools
    - `create_input_mapping(action_name, key, input_type)` - Create input mapping
    - `setup_enhanced_input()` - Create default Enhanced Input assets

    ## Response Format
    All tools return a consistent format:
    - Success: `{"success": true, "message": "...", ...data}`
    - Error: `{"success": false, "error": "..."}`
    - List tools: return `[]` on error

    ## Best Practices
    - Use `get_capabilities()` to discover available tools
    - Compile Blueprints after modifications
    - Use unique names for actors
    - Check response success before proceeding
    - Use `save_asset()` or `save_all_dirty_assets()` to persist changes
    """


# Run the server
if __name__ == "__main__":
    logger.info("Starting MCP server with stdio transport")
    mcp.run(transport="stdio")
