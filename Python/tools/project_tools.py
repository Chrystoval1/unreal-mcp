"""
Project Tools for Unreal MCP.

This module provides tools for managing project-wide settings, configuration,
and editor/runtime control.
"""

import logging
from typing import Any, Dict, Optional

from mcp.server.fastmcp import Context, FastMCP

from tools.doc_gen import write_tool_docs
from tools.response import CONNECTION_ERROR, error, unwrap
from tools.versioning import (
    MCP_PLUGIN_VERSION,
    MCP_SCHEMA_VERSION,
    MCP_TOOLS_VERSION,
)

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from tools.unreal_connection import get_unreal_connection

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
    def simulate_in_editor(ctx: Context) -> Dict[str, Any]:
        """Start a Simulate-In-Editor (SIE) session in the active editor world.

        SIE runs the world simulation without spawning a player controller
        (unlike Play-In-Editor). Fails if a play/simulate session is already running.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("simulate_in_editor", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error starting Simulate-In-Editor: {e}")

    @mcp.tool()
    def build_all(ctx: Context) -> Dict[str, Any]:
        """Trigger a full editor 'Build All' (geometry, lighting, navigation paths).

        Runs synchronously on the active editor world without a modal lighting dialog.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("build_all", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error running Build All: {e}")

    @mcp.tool()
    def toggle_game_view(ctx: Context, enabled: Optional[bool] = None) -> Dict[str, Any]:
        """Toggle (or set) Game View on the active level editor viewport.

        Game View hides editor-only elements (icons, widgets, grid) to preview
        how the level looks in-game.

        Args:
            enabled: If provided, force game view on (True) or off (False).
                     If omitted, the current state is toggled.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if enabled is not None:
                params["enabled"] = enabled
            response = unreal.send_command("toggle_game_view", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error toggling game view: {e}")

    @mcp.tool()
    def enable_plugin(ctx: Context, plugin_name: str) -> Dict[str, Any]:
        """Enable a plugin and persist the change to the .uproject descriptor.

        An editor restart is required for the change to take effect
        (reported via 'requires_restart' in the response).

        Args:
            plugin_name: Name of the plugin to enable (e.g. 'Niagara').
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("enable_plugin", {
                "plugin_name": plugin_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error enabling plugin: {e}")

    @mcp.tool()
    def disable_plugin(ctx: Context, plugin_name: str) -> Dict[str, Any]:
        """Disable a plugin and persist the change to the .uproject descriptor.

        An editor restart is required for the change to take effect
        (reported via 'requires_restart' in the response).

        Args:
            plugin_name: Name of the plugin to disable.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("disable_plugin", {
                "plugin_name": plugin_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error disabling plugin: {e}")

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
                # Backward-compatible legacy field.
                "mcp_version": MCP_PLUGIN_VERSION,
                # Stable capability-versioning fields.
                "mcp_plugin_version": MCP_PLUGIN_VERSION,
                "mcp_tools_version": MCP_TOOLS_VERSION,
                "schema_version": MCP_SCHEMA_VERSION,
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
                            "list_static_meshes",
                            "list_skeletal_meshes",
                            "list_textures",
                            "list_blueprints",
                            "inspect_asset",
                            "rename_asset",
                            "delete_asset",
                            "save_asset",
                            "save_all_dirty_assets",
                            "duplicate_asset",
                            "list_mesh_sockets",
                            "set_asset_property",
                            "create_asset",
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
                            "add_skeletal_mesh_component",
                            "add_niagara_component",
                            "add_audio_component",
                            "add_widget_component",
                            "add_spline_component",
                            "add_instanced_static_mesh_component",
                            "add_spring_arm_component",
                            "add_scene_capture_component",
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
                            "set_blueprint_variable_default_value",
                            "create_event_dispatcher",
                            "add_blueprint_local_variable",
                            "list_blueprint_graphs",
                            "create_blueprint_macro",
                            "add_function_return_value",
                            "implement_interface_function",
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
                            "add_blueprint_comment_node",
                            "move_blueprint_node",
                            "add_blueprint_reroute_node",
                            "duplicate_blueprint_node",
                            "update_blueprint_comment_node",
                            "add_node_dynamic_pin",
                            "remove_node_dynamic_pin",
                            "change_pin_type",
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
                            "add_widget_to_widget",
                            "get_widget_tree",
                            "remove_widget_from_tree",
                            "set_widget_properties",
                            "set_widget_slot_properties",
                        ],
                    },
                    "project": {
                        "description": "Project settings and input configuration",
                        "tools": [
                            "create_input_mapping",
                            "setup_enhanced_input",
                            "simulate_in_editor",
                            "build_all",
                            "toggle_game_view",
                            "enable_plugin",
                            "disable_plugin",
                            "get_developer_setting",
                            "set_developer_setting",
                            "package_project",
                            "create_plugin",
                            "create_cpp_class",
                            "run_editor_python",
                            "get_capabilities",
                            "generate_tool_docs",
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
                    "fx_audio": {
                        "description": "Niagara FX and audio asset tools",
                        "tools": [
                            "list_audio_assets",
                            "list_niagara_systems",
                            "spawn_niagara_at_location",
                            "set_niagara_parameter",
                            "spawn_sound_at_location",
                            "play_sound_2d",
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

    @mcp.tool()
    def generate_tool_docs(ctx: Context, output_path: str = "") -> Dict[str, Any]:
        """Generate Markdown documentation for every registered MCP tool.

        Walks the FastMCP server's tool registry and renders each tool's name,
        description, and parameters into a Markdown reference. This requires no
        connection to Unreal Engine (it documents the Python tool surface).

        Args:
            output_path: Optional absolute file path to write the Markdown to.
                If omitted, the docs are only returned (not written to disk).

        Returns:
            A response containing the rendered ``docs`` text, the ``tool_count``,
            version fields, and (when written) the ``output_path``.
        """
        try:
            result = write_tool_docs(mcp, output_path or None)
            payload: Dict[str, Any] = {
                "success": True,
                "mcp_plugin_version": MCP_PLUGIN_VERSION,
                "mcp_tools_version": MCP_TOOLS_VERSION,
                "schema_version": MCP_SCHEMA_VERSION,
                "tool_count": result.get("tool_count", 0),
                "docs": result.get("docs", ""),
            }
            if "output_path" in result:
                payload["output_path"] = result["output_path"]
            if "write_error" in result:
                # Docs were generated but the file write failed; surface a hint.
                return error(
                    result["write_error"],
                    hint="Check that output_path is an absolute, writable path.",
                    docs=payload["docs"],
                    tool_count=payload["tool_count"],
                )
            return payload

        except Exception as e:
            return error(f"Error generating tool docs: {e}")

    # ------------------------------------------------------------------
    # P2: batch execution, undo/redo, dry-run passthrough
    # ------------------------------------------------------------------

    @mcp.tool()
    def get_server_info(ctx: Context) -> Dict[str, Any]:
        """Get MCP plugin version, schema version, host engine version, and server status."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR
            return unwrap(unreal.send_command("get_server_info", {}))
        except Exception as e:
            return error(f"Error getting server info: {e}")

    @mcp.tool()
    def batch_commands(
        ctx: Context,
        commands: list,
        transaction: bool = False,
        stop_on_error: bool = True,
        dry_run: bool = False,
    ) -> Dict[str, Any]:
        """Run multiple Unreal commands in a single MCP call.

        Args:
            commands: List of {"type": "<command>", "params": {...}} entries.
            transaction: Wrap all sub-commands in one undo transaction (editor only).
            stop_on_error: Stop at the first failing sub-command.
            dry_run: Validate each sub-command without executing it.

        Returns a summary with per-command results and succeeded/failed counts.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR
            response = unreal.send_command("batch", {
                "commands": commands,
                "transaction": transaction,
                "stop_on_error": stop_on_error,
                "dry_run": dry_run,
            })
            return unwrap(response)
        except Exception as e:
            return error(f"Error running batch: {e}")

    @mcp.tool()
    def undo_transaction(ctx: Context) -> Dict[str, Any]:
        """Undo the most recent editor transaction."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR
            return unwrap(unreal.send_command("undo", {}))
        except Exception as e:
            return error(f"Error performing undo: {e}")

    @mcp.tool()
    def redo_transaction(ctx: Context) -> Dict[str, Any]:
        """Redo the most recently undone editor transaction."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR
            return unwrap(unreal.send_command("redo", {}))
        except Exception as e:
            return error(f"Error performing redo: {e}")

    @mcp.tool()
    def execute_raw_command(
        ctx: Context,
        command: str,
        params: Optional[Dict[str, Any]] = None,
        dry_run: bool = False,
    ) -> Dict[str, Any]:
        """Send an arbitrary command to the Unreal MCP bridge.

        Useful for new/experimental commands and for dry-run validation of any
        command (set dry_run=True to validate without executing).

        Args:
            command: The command name (e.g. "spawn_actor").
            params: Parameter dict for the command.
            dry_run: If True, the bridge validates but does not execute.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR
            merged = dict(params or {})
            if dry_run:
                merged["dry_run"] = True
            return unwrap(unreal.send_command(command, merged))
        except Exception as e:
            return error(f"Error executing command '{command}': {e}")

    # ------------------------------------------------------------------
    # Gameplay / config asset editing (UDeveloperSettings & friends)
    # ------------------------------------------------------------------

    @mcp.tool()
    def get_developer_setting(
        ctx: Context,
        class_name: str,
        property_name: Optional[str] = None,
    ) -> Dict[str, Any]:
        """Read configuration values from a settings class via reflection.

        Resolves a settings class (typically a UDeveloperSettings subclass such as
        project settings, gameplay settings, or rendering settings) by name and
        reads its config-backed property values from the class default object.

        Args:
            class_name: The settings class. Accepts a /Script path
                (e.g. "/Script/Engine.RendererSettings"), a native class name
                (e.g. "RendererSettings" or "GameMapsSettings"), or a Blueprint
                class path.
            property_name: Optional single property to read. If omitted, all
                config-backed properties on the class are dumped.

        Returns:
            On success, either a single ``value`` (with ``property_name`` and
            ``property_type``) or a ``properties`` map of every config property.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"class_name": class_name}
            if property_name:
                params["property_name"] = property_name
            return unwrap(unreal.send_command("get_developer_setting", params))

        except Exception as e:
            return error(f"Error getting developer setting: {e}")

    @mcp.tool()
    def set_developer_setting(
        ctx: Context,
        class_name: str,
        property_name: str,
        value: Any,
    ) -> Dict[str, Any]:
        """Set a configuration value on a settings class and persist it.

        Resolves a settings class (e.g. a UDeveloperSettings subclass) by name,
        sets the named property on its class default object via reflection, then
        calls SaveConfig() to persist the change to the appropriate .ini file
        (e.g. DefaultEngine.ini, DefaultGame.ini).

        Args:
            class_name: The settings class (see get_developer_setting for accepted
                formats).
            property_name: The property to modify.
            value: The new value. Scalars (bool/int/float/string), enum names,
                structs (as dicts), and arrays (as lists) are supported by the
                reflection-based setter.

        Returns:
            The updated property value and a confirmation message on success.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            return unwrap(unreal.send_command("set_developer_setting", {
                "class_name": class_name,
                "property_name": property_name,
                "value": value,
            }))

        except Exception as e:
            return error(f"Error setting developer setting: {e}")

    # ------------------------------------------------------------------
    # Packaging / build helpers
    # ------------------------------------------------------------------

    @mcp.tool()
    def package_project(
        ctx: Context,
        platform: str,
        output_directory: str,
        configuration: str = "Development",
        extra_args: Optional[str] = None,
    ) -> Dict[str, Any]:
        """Package (cook, stage, pak, archive) the project for a target platform.

        Launches an asynchronous BuildCookRun task through the editor's UAT helper.
        The call returns immediately; packaging runs in the background and progress
        is reported in the editor output log.

        Args:
            platform: Target platform, e.g. "Mac", "Win64", "Linux", "Android",
                "IOS".
            output_directory: Absolute directory where the packaged build is
                archived.
            configuration: Build configuration: "Debug", "DebugGame",
                "Development" (default), "Test", or "Shipping".
            extra_args: Optional extra raw arguments appended to the UAT command
                line.

        Returns:
            ``{success: true, started: true, ...}`` with the resolved command line
            once the packaging task has been launched.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "platform": platform,
                "output_directory": output_directory,
                "configuration": configuration,
            }
            if extra_args:
                params["extra_args"] = extra_args
            return unwrap(unreal.send_command("package_project", params))

        except Exception as e:
            return error(f"Error packaging project: {e}")

    # ------------------------------------------------------------------
    # "Create anything" tools: scaffold plugins, generate C++ classes,
    # run editor Python (the universal escape hatch).
    # ------------------------------------------------------------------

    @mcp.tool()
    def create_plugin(
        ctx: Context,
        plugin_name: str,
        module_type: str = "Runtime",
        folder: Optional[str] = None,
    ) -> Dict[str, Any]:
        """Scaffold a new Unreal C++ plugin and attempt to mount it.

        Creates <Plugins>/<plugin_name>/ with a .uplugin descriptor, a
        Source/<plugin_name>/<plugin_name>.Build.cs, and a Public/Private
        IModuleInterface module pair. The generated C++ module must be compiled
        (regenerate project files + build, or use Live Coding) before it is
        usable; this is reported via 'requires_compile' in the response.

        Args:
            plugin_name: Name of the plugin/module (must be a valid C++ identifier:
                starts with a letter, letters/digits/underscores only).
            module_type: "Runtime" (default) or "Editor" module type.
            folder: Optional destination Plugins directory. Defaults to the
                project's Plugins/ folder.

        Returns:
            The plugin path, the list of files created, whether it was mounted,
            and 'requires_compile'.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "plugin_name": plugin_name,
                "module_type": module_type,
            }
            if folder:
                params["folder"] = folder
            return unwrap(unreal.send_command("create_plugin", params))

        except Exception as e:
            return error(f"Error creating plugin: {e}")

    @mcp.tool()
    def create_cpp_class(
        ctx: Context,
        class_name: str,
        parent_class: str = "Actor",
        module_name: Optional[str] = None,
    ) -> Dict[str, Any]:
        """Create a new C++ class in the project via the editor's class wizard.

        Uses GameProjectUtils::AddCodeToProject (the same path as the editor's
        'New C++ Class' wizard) to generate a header/source pair in the target
        module. A Live Coding / editor compile is required before the new class
        can be used; this is reported via 'requires_compile' in the response.

        Args:
            class_name: Name of the new class (without engine prefix), e.g.
                "MyActor". Must be a valid C++ identifier.
            parent_class: Base class. Accepts short native names ("Actor",
                "ActorComponent", "Object", "Pawn"), /Script paths, or Blueprint
                class paths. Defaults to "Actor".
            module_name: Target module. Defaults to the project's primary game
                module.

        Returns:
            The generated header_file and cpp_file paths, the resolved
            parent/module names, and whether the module hot-reloaded.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "class_name": class_name,
                "parent_class": parent_class,
            }
            if module_name:
                params["module_name"] = module_name
            return unwrap(unreal.send_command("create_cpp_class", params))

        except Exception as e:
            return error(f"Error creating C++ class: {e}")

    @mcp.tool()
    def run_editor_python(
        ctx: Context,
        command: Optional[str] = None,
        file: Optional[str] = None,
    ) -> Dict[str, Any]:
        """Execute Python inside the editor via the 'py' console command.

        Runs an inline Python string or a .py file through the editor's Python
        scripting plugin (the universal escape hatch for anything not covered by
        a dedicated tool). Requires the 'Python Editor Script Plugin' to be
        enabled; if it is disabled a clean error is returned.

        Args:
            command: Inline Python source to execute.
            file: Path to a .py file to execute. Provide either 'command' or
                'file'.

        Returns:
            The captured 'output' from execution and the 'mode' used.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            if not command and not file:
                return error("Provide a 'command' (python string) or 'file' (path to .py)")

            params: Dict[str, Any] = {}
            if command:
                params["command"] = command
            if file:
                params["file"] = file
            return unwrap(unreal.send_command("run_editor_python", params))

        except Exception as e:
            return error(f"Error running editor Python: {e}")

    logger.info("Project tools registered successfully")
