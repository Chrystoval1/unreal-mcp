"""
Blueprint Tools for Unreal MCP.

This module provides tools for creating and manipulating Blueprint assets in Unreal Engine.
"""

import logging
from typing import Any, Dict, List

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from unreal_mcp_server import get_unreal_connection

    return get_unreal_connection()


def register_blueprint_tools(mcp: FastMCP):
    """Register Blueprint tools with the MCP server."""

    @mcp.tool()
    def create_blueprint(ctx: Context, name: str, parent_class: str) -> Dict[str, Any]:
        """Create a new Blueprint class."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_blueprint", {
                "name": name, "parent_class": parent_class
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating blueprint: {e}")

    @mcp.tool()
    def add_component_to_blueprint(
        ctx: Context,
        blueprint_name: str,
        component_type: str,
        component_name: str,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
        component_properties: Dict[str, Any] = None,
    ) -> Dict[str, Any]:
        """Add a component to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_type: Type of component (class name without U prefix)
            component_name: Name for the new component
            location: [X, Y, Z] position
            rotation: [Pitch, Yaw, Roll] rotation
            scale: [X, Y, Z] scale
            component_properties: Additional properties to set on the component
        """
        try:
            location = location or [0.0, 0.0, 0.0]
            rotation = rotation or [0.0, 0.0, 0.0]
            scale = scale or [1.0, 1.0, 1.0]

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "component_type": component_type,
                "component_name": component_name,
                "location": location,
                "rotation": rotation,
                "scale": scale,
            }

            if component_properties:
                params["component_properties"] = component_properties

            for key in ("location", "rotation", "scale"):
                val = params[key]
                if not isinstance(val, list) or len(val) != 3:
                    return error(f"Invalid {key} format. Must be a list of 3 float values.")
                params[key] = [float(v) for v in val]

            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_component_to_blueprint", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding component to blueprint: {e}")

    @mcp.tool()
    def set_static_mesh_properties(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        static_mesh: str = "/Engine/BasicShapes/Cube.Cube",
    ) -> Dict[str, Any]:
        """Set static mesh properties on a StaticMeshComponent.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name of the StaticMeshComponent
            static_mesh: Path to the static mesh asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_static_mesh_properties", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "static_mesh": static_mesh,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting static mesh properties: {e}")

    @mcp.tool()
    def apply_material_to_blueprint(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        material_path: str,
        material_slot: int = 0,
    ) -> Dict[str, Any]:
        """Apply a material to a mesh component in a Blueprint."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("apply_material_to_blueprint", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "material_path": material_path,
                "material_slot": int(material_slot),
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error applying material to blueprint: {e}")

    @mcp.tool()
    def set_component_property(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        property_name: str,
        property_value: Any,
    ) -> Dict[str, Any]:
        """Set a property on a component in a Blueprint."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_component_property", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "property_name": property_name,
                "property_value": property_value,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting component property: {e}")

    @mcp.tool()
    def set_physics_properties(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        simulate_physics: bool = True,
        gravity_enabled: bool = True,
        mass: float = 1.0,
        linear_damping: float = 0.01,
        angular_damping: float = 0.0,
    ) -> Dict[str, Any]:
        """Set physics properties on a component."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_physics_properties", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "simulate_physics": simulate_physics,
                "gravity_enabled": gravity_enabled,
                "mass": float(mass),
                "linear_damping": float(linear_damping),
                "angular_damping": float(angular_damping),
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting physics properties: {e}")

    @mcp.tool()
    def compile_blueprint(ctx: Context, blueprint_name: str) -> Dict[str, Any]:
        """Compile a Blueprint."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("compile_blueprint", {
                "blueprint_name": blueprint_name
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error compiling blueprint: {e}")

    @mcp.tool()
    def set_blueprint_property(
        ctx: Context,
        blueprint_name: str,
        property_name: str,
        property_value: Any,
    ) -> Dict[str, Any]:
        """Set a property on a Blueprint class default object.

        Args:
            blueprint_name: Name of the target Blueprint
            property_name: Name of the property to set
            property_value: Value to set the property to
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_blueprint_property", {
                "blueprint_name": blueprint_name,
                "property_name": property_name,
                "property_value": property_value,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting blueprint property: {e}")

    @mcp.tool()
    def set_blueprint_class_property(
        ctx: Context,
        blueprint_name: str,
        property_name: str,
        class_path: str,
    ) -> Dict[str, Any]:
        """Set a class reference property (TSubclassOf) on a Blueprint's CDO.

        Use this for properties like DefaultPawnClass, PlayerControllerClass, etc.

        Args:
            blueprint_name: Name of the target Blueprint
            property_name: Name of the class property (e.g. DefaultPawnClass)
            class_path: Path or name of the class to set
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_blueprint_property", {
                "blueprint_name": blueprint_name,
                "property_name": property_name,
                "property_value": class_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting blueprint class property: {e}")

    @mcp.tool()
    def attach_blueprint_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        parent_component_name: str,
    ) -> Dict[str, Any]:
        """Attach a component to a parent component in a Blueprint's component hierarchy.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name of the child component to attach
            parent_component_name: Name of the parent component to attach to
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("attach_blueprint_component", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "parent_component_name": parent_component_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error attaching blueprint component: {e}")

    @mcp.tool()
    def read_blueprint_content(
        ctx: Context,
        blueprint_path: str,
        include_event_graph: bool = True,
        include_functions: bool = True,
        include_variables: bool = True,
        include_components: bool = True,
        include_interfaces: bool = True,
    ) -> Dict[str, Any]:
        """Read the complete content of a Blueprint asset."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("read_blueprint_content", {
                "blueprint_path": blueprint_path,
                "include_event_graph": include_event_graph,
                "include_functions": include_functions,
                "include_variables": include_variables,
                "include_components": include_components,
                "include_interfaces": include_interfaces,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error reading blueprint content: {e}")

    @mcp.tool()
    def analyze_blueprint_graph(
        ctx: Context,
        blueprint_path: str,
        graph_name: str = "EventGraph",
        include_node_details: bool = True,
        include_pin_connections: bool = True,
        trace_execution_flow: bool = True,
    ) -> Dict[str, Any]:
        """Analyze a Blueprint graph and return node and connection information."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("analyze_blueprint_graph", {
                "blueprint_path": blueprint_path,
                "graph_name": graph_name,
                "include_node_details": include_node_details,
                "include_pin_connections": include_pin_connections,
                "trace_execution_flow": trace_execution_flow,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error analyzing blueprint graph: {e}")

    @mcp.tool()
    def get_blueprint_variable_details(
        ctx: Context,
        blueprint_path: str,
        variable_name: str = "",
    ) -> Dict[str, Any]:
        """Get detailed information about Blueprint variables."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"blueprint_path": blueprint_path}
            if variable_name:
                params["variable_name"] = variable_name

            response = unreal.send_command("get_blueprint_variable_details", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting blueprint variable details: {e}")

    @mcp.tool()
    def get_blueprint_function_details(
        ctx: Context,
        blueprint_path: str,
        function_name: str = "",
        include_graph: bool = True,
    ) -> Dict[str, Any]:
        """Get detailed information about Blueprint functions."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_path": blueprint_path,
                "include_graph": include_graph,
            }
            if function_name:
                params["function_name"] = function_name

            response = unreal.send_command("get_blueprint_function_details", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting blueprint function details: {e}")

    # ------------------------------------------------------------------
    # Blueprint function lifecycle (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def create_blueprint_function(
        ctx: Context,
        blueprint_name: str,
        function_name: str,
        inputs: List[Dict[str, str]] = None,
        outputs: List[Dict[str, str]] = None,
    ) -> Dict[str, Any]:
        """Create a new function in a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            function_name: Name for the new function
            inputs: Optional list of input parameters, each as {"name": "...", "type": "..."}
            outputs: Optional list of output parameters, each as {"name": "...", "type": "..."}
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "function_name": function_name,
            }
            if inputs:
                params["inputs"] = inputs
            if outputs:
                params["outputs"] = outputs

            response = unreal.send_command("create_blueprint_function", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating blueprint function: {e}")

    @mcp.tool()
    def delete_blueprint_function(
        ctx: Context,
        blueprint_name: str,
        function_name: str,
    ) -> Dict[str, Any]:
        """Delete a function from a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            function_name: Name of the function to delete
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("delete_blueprint_function", {
                "blueprint_name": blueprint_name,
                "function_name": function_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error deleting blueprint function: {e}")

    @mcp.tool()
    def rename_blueprint_function(
        ctx: Context,
        blueprint_name: str,
        old_name: str,
        new_name: str,
    ) -> Dict[str, Any]:
        """Rename a function in a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            old_name: Current name of the function
            new_name: New name for the function
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("rename_blueprint_function", {
                "blueprint_name": blueprint_name,
                "old_name": old_name,
                "new_name": new_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error renaming blueprint function: {e}")

    # ------------------------------------------------------------------
    # Blueprint variable lifecycle (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def set_blueprint_variable_properties(
        ctx: Context,
        blueprint_name: str,
        variable_name: str,
        category: str = "",
        tooltip: str = "",
        is_instance_editable: bool = None,
        is_blueprint_read_only: bool = None,
        expose_on_spawn: bool = None,
        replicated: bool = None,
    ) -> Dict[str, Any]:
        """Set metadata properties on a Blueprint variable.

        Args:
            blueprint_name: Name of the target Blueprint
            variable_name: Name of the variable
            category: Category for grouping in the details panel
            tooltip: Tooltip description
            is_instance_editable: Allow editing per instance
            is_blueprint_read_only: Make read-only in Blueprint graph
            expose_on_spawn: Expose as a pin when spawning
            replicated: Enable replication
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "variable_name": variable_name,
            }
            if category:
                params["category"] = category
            if tooltip:
                params["tooltip"] = tooltip
            if is_instance_editable is not None:
                params["is_instance_editable"] = is_instance_editable
            if is_blueprint_read_only is not None:
                params["is_blueprint_read_only"] = is_blueprint_read_only
            if expose_on_spawn is not None:
                params["expose_on_spawn"] = expose_on_spawn
            if replicated is not None:
                params["replicated"] = replicated

            response = unreal.send_command("set_blueprint_variable_properties", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting blueprint variable properties: {e}")

    # ------------------------------------------------------------------
    # Function parameter management (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_function_parameter(
        ctx: Context,
        blueprint_name: str,
        function_name: str,
        param_name: str,
        param_type: str,
        direction: str = "input",
    ) -> Dict[str, Any]:
        """Add an input or output parameter to a Blueprint function.

        Args:
            blueprint_name: Name of the target Blueprint
            function_name: Name of the function to add the parameter to
            param_name: Name for the new parameter
            param_type: Type (Boolean, Integer, Float, String, Vector, Rotator, Transform, Name, Text, Object, Byte)
            direction: "input" or "output" (default: input)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_function_parameter", {
                "blueprint_name": blueprint_name,
                "function_name": function_name,
                "param_name": param_name,
                "param_type": param_type,
                "direction": direction,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding function parameter: {e}")

    @mcp.tool()
    def remove_function_parameter(
        ctx: Context,
        blueprint_name: str,
        function_name: str,
        param_name: str,
    ) -> Dict[str, Any]:
        """Remove a parameter from a Blueprint function.

        Args:
            blueprint_name: Name of the target Blueprint
            function_name: Name of the function
            param_name: Name of the parameter to remove
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("remove_function_parameter", {
                "blueprint_name": blueprint_name,
                "function_name": function_name,
                "param_name": param_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing function parameter: {e}")

    # ------------------------------------------------------------------
    # Variable lifecycle (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def rename_blueprint_variable(
        ctx: Context,
        blueprint_name: str,
        old_name: str,
        new_name: str,
    ) -> Dict[str, Any]:
        """Rename a variable in a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            old_name: Current name of the variable
            new_name: New name for the variable
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("rename_blueprint_variable", {
                "blueprint_name": blueprint_name,
                "old_name": old_name,
                "new_name": new_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error renaming blueprint variable: {e}")

    @mcp.tool()
    def change_blueprint_variable_type(
        ctx: Context,
        blueprint_name: str,
        variable_name: str,
        new_type: str,
    ) -> Dict[str, Any]:
        """Change the type of a Blueprint variable.

        Args:
            blueprint_name: Name of the target Blueprint
            variable_name: Name of the variable to change
            new_type: New type (Boolean, Integer, Float, String, Vector, Rotator, Transform, Name, Text, Object, Byte)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("change_blueprint_variable_type", {
                "blueprint_name": blueprint_name,
                "variable_name": variable_name,
                "new_type": new_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error changing variable type: {e}")

    # ------------------------------------------------------------------
    # Interface support (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_blueprint_interface(
        ctx: Context,
        blueprint_name: str,
        interface_name: str,
    ) -> Dict[str, Any]:
        """Add a Blueprint interface implementation.

        Args:
            blueprint_name: Name of the target Blueprint
            interface_name: Name or path of the interface class to implement
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_interface", {
                "blueprint_name": blueprint_name,
                "interface_name": interface_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding blueprint interface: {e}")

    @mcp.tool()
    def remove_blueprint_interface(
        ctx: Context,
        blueprint_name: str,
        interface_name: str,
    ) -> Dict[str, Any]:
        """Remove a Blueprint interface implementation.

        Args:
            blueprint_name: Name of the target Blueprint
            interface_name: Name of the interface to remove
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("remove_blueprint_interface", {
                "blueprint_name": blueprint_name,
                "interface_name": interface_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing blueprint interface: {e}")

    logger.info("Blueprint tools registered successfully")
