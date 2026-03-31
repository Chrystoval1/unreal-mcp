"""
Project Tools for Unreal MCP.

This module provides tools for managing project-wide settings, configuration,
and editor/runtime control.
"""

import logging
from typing import Any, Dict

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from unreal_mcp_server import get_unreal_connection

    return get_unreal_connection()


def register_project_tools(mcp: FastMCP):
    """Register project tools with the MCP server."""

    @mcp.tool()
    def create_input_mapping(
        ctx: Context,
        action_name: str,
        key: str,
        input_type: str = "Action",
    ) -> Dict[str, Any]:
        """Create an input mapping for the project.

        Args:
            action_name: Name of the input action
            key: Key to bind (SpaceBar, LeftMouseButton, etc.)
            input_type: Type of input mapping (Action or Axis)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_input_mapping", {
                "action_name": action_name,
                "key": key,
                "input_type": input_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating input mapping: {e}")

    @mcp.tool()
    def setup_enhanced_input(ctx: Context) -> Dict[str, Any]:
        """Create a minimal Enhanced Input asset set (move, look, jump, default mapping context)."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("setup_enhanced_input", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting up Enhanced Input: {e}")

    @mcp.tool()
    def get_capabilities(ctx: Context) -> Dict[str, Any]:
        """Get the list of all supported MCP commands, grouped by category.

        Returns version info, connection status, and a full tool catalog
        for capability introspection.
        """
        try:
            unreal = _get_connection()
            connected = unreal is not None

            return {
                "success": True,
                "mcp_version": "1.0.0",
                "connected": connected,
                "categories": {
                    "editor": {
                        "description": "Actor and viewport management",
                        "tools": [
                            "get_actors_in_level",
                            "find_actors_by_name",
                            "find_actors_by_class",
                            "find_actors_by_tag",
                            "spawn_actor",
                            "delete_actor",
                            "set_actor_transform",
                            "get_actor_properties",
                            "set_actor_property",
                            "set_actor_label",
                            "set_actor_folder",
                            "set_actor_tags",
                            "focus_viewport",
                            "take_screenshot",
                            "spawn_blueprint_actor",
                            "set_world_settings",
                            "attach_actor_to_actor",
                            "detach_actor",
                            "select_actors",
                            "clear_selection",
                            "get_selected_actors",
                            "get_actor_components",
                        ],
                    },
                    "assets": {
                        "description": "Content Browser and asset management",
                        "tools": [
                            "import_asset",
                            "list_assets",
                            "inspect_asset",
                            "rename_asset",
                            "delete_asset",
                            "save_asset",
                            "save_all_dirty_assets",
                            "duplicate_asset",
                        ],
                    },
                    "materials": {
                        "description": "Material and material instance tools",
                        "tools": [
                            "get_available_materials",
                            "create_material_instance",
                            "set_material_instance_parameter",
                            "apply_material_to_actor",
                            "apply_material_to_blueprint",
                        ],
                    },
                    "blueprints": {
                        "description": "Blueprint creation and component management",
                        "tools": [
                            "create_blueprint",
                            "compile_blueprint",
                            "add_component_to_blueprint",
                            "set_static_mesh_properties",
                            "set_component_property",
                            "set_physics_properties",
                            "set_blueprint_property",
                            "set_blueprint_class_property",
                            "attach_blueprint_component",
                            "read_blueprint_content",
                            "analyze_blueprint_graph",
                            "get_blueprint_variable_details",
                            "get_blueprint_function_details",
                            "create_blueprint_function",
                            "delete_blueprint_function",
                            "rename_blueprint_function",
                            "set_blueprint_variable_properties",
                        ],
                    },
                    "blueprint_nodes": {
                        "description": "Blueprint graph node manipulation",
                        "tools": [
                            "add_blueprint_event_node",
                            "add_blueprint_input_action_node",
                            "add_blueprint_function_node",
                            "connect_blueprint_nodes",
                            "add_blueprint_variable",
                            "add_blueprint_get_self_component_reference",
                            "add_blueprint_get_component_node",
                            "add_blueprint_self_reference",
                            "find_blueprint_nodes",
                            "delete_blueprint_node",
                            "set_node_pin_value",
                            "disconnect_blueprint_node_pin",
                        ],
                    },
                    "umg": {
                        "description": "UMG Widget Blueprint tools",
                        "tools": [
                            "create_umg_widget_blueprint",
                            "add_text_block_to_widget",
                            "add_button_to_widget",
                            "bind_widget_event",
                            "add_widget_to_viewport",
                            "set_text_block_binding",
                        ],
                    },
                    "project": {
                        "description": "Project settings and input configuration",
                        "tools": [
                            "create_input_mapping",
                            "setup_enhanced_input",
                            "get_capabilities",
                        ],
                    },
                    "levels": {
                        "description": "Level management",
                        "tools": [
                            "open_level",
                            "save_current_level",
                            "create_level",
                        ],
                    },
                    "runtime": {
                        "description": "Play-In-Editor and console control",
                        "tools": [
                            "start_pie",
                            "stop_pie",
                            "execute_console_command",
                        ],
                    },
                },
                "actor_types": [
                    "Actor",
                    "StaticMeshActor",
                    "PointLight",
                    "SpotLight",
                    "DirectionalLight",
                    "CameraActor",
                    "CineCameraActor",
                    "SkyLight",
                    "ExponentialHeightFog",
                    "SkyAtmosphere",
                    "DecalActor",
                    "PostProcessVolume",
                ],
            }

        except Exception as e:
            return error(f"Error getting capabilities: {e}")

    logger.info("Project tools registered successfully")
