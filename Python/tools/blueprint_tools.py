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
    from tools.unreal_connection import get_unreal_connection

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

    def _add_typed_component(
        blueprint_name: str,
        component_type: str,
        component_name: str,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
        component_properties: Dict[str, Any] = None,
    ) -> Dict[str, Any]:
        """Internal helper: dispatch to add_component_to_blueprint with typed params."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "component_type": component_type,
                "component_name": component_name,
                "location": location or [0.0, 0.0, 0.0],
                "rotation": rotation or [0.0, 0.0, 0.0],
                "scale": scale or [1.0, 1.0, 1.0],
            }
            if component_properties:
                params["component_properties"] = component_properties

            response = unreal.send_command("add_component_to_blueprint", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding {component_type}: {e}")

    @mcp.tool()
    def add_skeletal_mesh_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        skeletal_mesh: str = "",
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a SkeletalMeshComponent to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name for the new component
            skeletal_mesh: Asset path to skeletal mesh (optional)
        """
        props = {"skeletal_mesh": skeletal_mesh} if skeletal_mesh else None
        return _add_typed_component(
            blueprint_name, "SkeletalMesh", component_name,
            location, rotation, scale, props,
        )

    @mcp.tool()
    def add_niagara_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        niagara_system: str = "",
        auto_activate: bool = True,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a NiagaraComponent to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name for the new component
            niagara_system: Asset path to the Niagara System
            auto_activate: Whether the component should auto-activate
        """
        props: Dict[str, Any] = {"auto_activate": auto_activate}
        if niagara_system:
            props["niagara_system"] = niagara_system
        return _add_typed_component(
            blueprint_name, "Niagara", component_name,
            location, rotation, scale, props,
        )

    @mcp.tool()
    def add_audio_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        sound: str = "",
        auto_activate: bool = True,
        volume_multiplier: float = 1.0,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add an AudioComponent to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name for the new component
            sound: Asset path to SoundBase
            auto_activate: Whether the audio plays on activation
            volume_multiplier: Volume multiplier (default 1.0)
        """
        props: Dict[str, Any] = {
            "auto_activate": auto_activate,
            "volume_multiplier": volume_multiplier,
        }
        if sound:
            props["sound"] = sound
        return _add_typed_component(
            blueprint_name, "Audio", component_name,
            location, rotation, scale, props,
        )

    @mcp.tool()
    def add_widget_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        widget_class: str = "",
        draw_size: List[float] = None,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a WidgetComponent to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name for the new component
            widget_class: Asset path to the UserWidget class
            draw_size: [Width, Height] in pixels
        """
        props: Dict[str, Any] = {}
        if widget_class:
            props["widget_class"] = widget_class
        if draw_size:
            props["draw_size"] = draw_size
        return _add_typed_component(
            blueprint_name, "Widget", component_name,
            location, rotation, scale, props or None,
        )

    @mcp.tool()
    def add_spline_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        closed_loop: bool = False,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a SplineComponent to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name for the new component
            closed_loop: Whether the spline is a closed loop
        """
        return _add_typed_component(
            blueprint_name, "Spline", component_name,
            location, rotation, scale, {"closed_loop": closed_loop},
        )

    @mcp.tool()
    def add_instanced_static_mesh_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        static_mesh: str = "/Engine/BasicShapes/Cube.Cube",
        hierarchical: bool = False,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add an InstancedStaticMesh or HierarchicalInstancedStaticMesh component.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name for the new component
            static_mesh: Asset path to the static mesh
            hierarchical: If True, use HierarchicalInstancedStaticMeshComponent
        """
        component_type = "HierarchicalInstancedStaticMesh" if hierarchical else "InstancedStaticMesh"
        return _add_typed_component(
            blueprint_name, component_type, component_name,
            location, rotation, scale, {"static_mesh": static_mesh},
        )

    @mcp.tool()
    def add_spring_arm_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        target_arm_length: float = 300.0,
        enable_camera_lag: bool = True,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a SpringArmComponent to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name for the new component
            target_arm_length: Length of the spring arm
            enable_camera_lag: Whether to enable camera lag smoothing
        """
        return _add_typed_component(
            blueprint_name, "SpringArm", component_name,
            location, rotation, scale,
            {
                "target_arm_length": target_arm_length,
                "enable_camera_lag": enable_camera_lag,
            },
        )

    @mcp.tool()
    def add_scene_capture_component(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        capture_type: str = "2D",
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a SceneCapture component to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name for the new component
            capture_type: "2D" or "Cube"
        """
        component_type = "SceneCaptureComponentCube" if capture_type == "Cube" else "SceneCaptureComponent2D"
        return _add_typed_component(
            blueprint_name, component_type, component_name,
            location, rotation, scale, None,
        )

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
        socket_name: str = "",
    ) -> Dict[str, Any]:
        """Attach a component to a parent component in a Blueprint's component hierarchy.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name of the child component to attach
            parent_component_name: Name of the parent component to attach to
            socket_name: Optional socket name on the parent to attach to
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "parent_component_name": parent_component_name,
            }
            if socket_name:
                params["socket_name"] = socket_name

            response = unreal.send_command("attach_blueprint_component", params)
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
        expose_to_cinematics: bool = None,
        ui_min: float = None,
        ui_max: float = None,
        clamp_min: float = None,
        clamp_max: float = None,
        bitmask: bool = None,
        bitmask_enum: str = "",
        units: str = "",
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
            expose_to_cinematics: Enable Sequencer interpolation (CPF_Interp)
            ui_min: Details panel slider minimum
            ui_max: Details panel slider maximum
            clamp_min: Hard clamp minimum value
            clamp_max: Hard clamp maximum value
            bitmask: Display integer as a bitmask
            bitmask_enum: Enum name used for bitmask display
            units: Engineering units (e.g. "cm", "Degrees", "Seconds")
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
            if expose_to_cinematics is not None:
                params["expose_to_cinematics"] = expose_to_cinematics
            if ui_min is not None:
                params["ui_min"] = ui_min
            if ui_max is not None:
                params["ui_max"] = ui_max
            if clamp_min is not None:
                params["clamp_min"] = clamp_min
            if clamp_max is not None:
                params["clamp_max"] = clamp_max
            if bitmask is not None:
                params["bitmask"] = bitmask
            if bitmask_enum:
                params["bitmask_enum"] = bitmask_enum
            if units:
                params["units"] = units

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
            new_type: New type. Supports primitives (Boolean, Integer, Int64,
                Float, Byte, String, Name, Text), common structs (Vector,
                Vector2D, Rotator, Transform, Color), any struct or enum by name
                or asset path (e.g. "S_InventoryItem" or
                "/Game/Blueprints/S_InventoryItem"), object/class refs
                ("object:StaticMesh", "class:Actor"), and ARRAYS via a trailing
                "[]" (e.g. "int[]", "/Game/Blueprints/S_InventoryItem[]").
                Unknown types now return an error instead of silently becoming String.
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

    # ------------------------------------------------------------------
    # Variable default values and event dispatchers (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def set_blueprint_variable_default_value(
        ctx: Context,
        blueprint_name: str,
        variable_name: str,
        default_value: Any,
    ) -> Dict[str, Any]:
        """Set the default value of a Blueprint variable on the class default object.

        The value is imported via the UProperty's text format — the same format
        that appears in the Details panel when editing a default.

        Args:
            blueprint_name: Name of the target Blueprint
            variable_name: Name of the variable to set
            default_value: Default value — a number/bool, or a string-encoded
                value (e.g. "42", "true", "(X=1,Y=2,Z=3)", or a full object
                path for object refs)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_blueprint_variable_default_value", {
                "blueprint_name": blueprint_name,
                "variable_name": variable_name,
                "default_value": default_value,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting variable default value: {e}")

    @mcp.tool()
    def create_event_dispatcher(
        ctx: Context,
        blueprint_name: str,
        dispatcher_name: str,
    ) -> Dict[str, Any]:
        """Create a new event dispatcher (multicast delegate) on a Blueprint.

        Creates both the delegate member variable and its signature graph.
        Compile the Blueprint afterwards before adding Broadcast/Bind nodes with
        add_dispatcher_node (the delegate property only exists after a compile).

        Args:
            blueprint_name: Name of the target Blueprint
            dispatcher_name: Name of the new event dispatcher
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_event_dispatcher", {
                "blueprint_name": blueprint_name,
                "dispatcher_name": dispatcher_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating event dispatcher: {e}")

    @mcp.tool()
    def add_blueprint_local_variable(
        ctx: Context,
        blueprint_name: str,
        function_name: str,
        variable_name: str,
        variable_type: str,
    ) -> Dict[str, Any]:
        """Add a local variable to a Blueprint function.

        Args:
            blueprint_name: Name of the target Blueprint
            function_name: Name of the function graph
            variable_name: Local variable name
            variable_type: Variable type (bool, int, float, string, name, text,
                           vector, rotator, transform)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_local_variable", {
                "blueprint_name": blueprint_name,
                "function_name": function_name,
                "variable_name": variable_name,
                "variable_type": variable_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding local variable: {e}")

    @mcp.tool()
    def list_blueprint_graphs(
        ctx: Context,
        blueprint_name: str,
    ) -> Dict[str, Any]:
        """List all graphs in a Blueprint (ubergraph, function, macro, dispatcher).

        Args:
            blueprint_name: Name of the target Blueprint
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("list_blueprint_graphs", {
                "blueprint_name": blueprint_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing blueprint graphs: {e}")

    @mcp.tool()
    def create_blueprint_macro(
        ctx: Context,
        blueprint_name: str,
        macro_name: str,
    ) -> Dict[str, Any]:
        """Create a new macro graph in a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            macro_name: Name of the new macro graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_blueprint_macro", {
                "blueprint_name": blueprint_name,
                "macro_name": macro_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating blueprint macro: {e}")

    @mcp.tool()
    def add_function_return_value(
        ctx: Context,
        blueprint_name: str,
        function_name: str,
        param_name: str,
        param_type: str,
    ) -> Dict[str, Any]:
        """Add a return (output) value to a Blueprint function.

        Creates the FunctionResult node if missing, then adds the output pin.

        Args:
            blueprint_name: Name of the target Blueprint
            function_name: Name of the function graph
            param_name: Name of the return parameter
            param_type: Return type (bool, int, float, string, name, text,
                        vector, rotator, transform)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_function_return_value", {
                "blueprint_name": blueprint_name,
                "function_name": function_name,
                "param_name": param_name,
                "param_type": param_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding function return value: {e}")

    @mcp.tool()
    def implement_interface_function(
        ctx: Context,
        blueprint_name: str,
        interface_name: str,
        function_name: str,
    ) -> Dict[str, Any]:
        """Implement an interface function stub on a Blueprint.

        The interface must already be added via add_blueprint_interface.
        Creates a function graph matching the interface signature.

        Args:
            blueprint_name: Name of the target Blueprint
            interface_name: Name of the interface class (without U/I prefix)
            function_name: Name of the interface function to implement
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("implement_interface_function", {
                "blueprint_name": blueprint_name,
                "interface_name": interface_name,
                "function_name": function_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error implementing interface function: {e}")

    @mcp.tool()
    def add_macro_input(
        ctx: Context,
        blueprint_name: str,
        macro_name: str,
        pin_name: str,
        pin_type: str,
    ) -> Dict[str, Any]:
        """Add an input pin to a Blueprint macro graph.

        The pin is created on the macro's entry tunnel node so data flows
        into the macro body.

        Args:
            blueprint_name: Name of the target Blueprint
            macro_name: Name of the macro graph (created via create_blueprint_macro)
            pin_name: Name for the new input pin
            pin_type: Pin type (bool, int, float, string, name, text, vector,
                      rotator, transform, exec)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_macro_input", {
                "blueprint_name": blueprint_name,
                "macro_name": macro_name,
                "pin_name": pin_name,
                "pin_type": pin_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding macro input: {e}")

    @mcp.tool()
    def add_macro_output(
        ctx: Context,
        blueprint_name: str,
        macro_name: str,
        pin_name: str,
        pin_type: str,
    ) -> Dict[str, Any]:
        """Add an output pin to a Blueprint macro graph.

        The pin is created on the macro's exit tunnel node so data flows
        out of the macro body.

        Args:
            blueprint_name: Name of the target Blueprint
            macro_name: Name of the macro graph (created via create_blueprint_macro)
            pin_name: Name for the new output pin
            pin_type: Pin type (bool, int, float, string, name, text, vector,
                      rotator, transform, exec)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_macro_output", {
                "blueprint_name": blueprint_name,
                "macro_name": macro_name,
                "pin_name": pin_name,
                "pin_type": pin_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding macro output: {e}")

    @mcp.tool()
    def inspect_macro_graph(
        ctx: Context,
        blueprint_name: str,
        macro_name: str,
    ) -> Dict[str, Any]:
        """Inspect a Blueprint macro graph's input/output pins and node count.

        Args:
            blueprint_name: Name of the target Blueprint
            macro_name: Name of the macro graph to inspect

        Returns:
            A dict with 'inputs', 'outputs' (each a list of pin descriptors)
            and 'node_count'.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("inspect_macro_graph", {
                "blueprint_name": blueprint_name,
                "macro_name": macro_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error inspecting macro graph: {e}")

    @mcp.tool()
    def add_dispatcher_node(
        ctx: Context,
        blueprint_name: str,
        dispatcher_name: str,
        node_type: str = "call",
        node_x: float = 0.0,
        node_y: float = 0.0,
    ) -> Dict[str, Any]:
        """Add an event-dispatcher node to a Blueprint's event graph.

        Creates a Call (Broadcast), Bind (AddDelegate) or Unbind
        (RemoveDelegate) node for an existing event dispatcher. The dispatcher
        must already exist (see create_event_dispatcher) and the Blueprint
        must have been compiled so its generated class exposes the delegate.

        Args:
            blueprint_name: Name of the target Blueprint
            dispatcher_name: Name of the existing event dispatcher
            node_type: One of "call" (broadcast), "bind" (add), or "unbind"
                       (remove). Defaults to "call".
            node_x: X position of the node in the graph
            node_y: Y position of the node in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "dispatcher_name": dispatcher_name,
                "node_type": node_type,
                "node_x": node_x,
                "node_y": node_y,
            }
            response = unreal.send_command("add_dispatcher_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding dispatcher node: {e}")

    @mcp.tool()
    def reparent_blueprint(
        ctx: Context,
        blueprint_name: str,
        new_parent_class: str,
    ) -> Dict[str, Any]:
        """Change a Blueprint's parent class (reparent it).

        Args:
            blueprint_name: Name or path of the Blueprint to reparent.
            new_parent_class: The new parent class. Accepts a short class name
                (e.g. "Pawn"), a native /Script path
                (e.g. "/Script/Engine.Character"), or a Blueprint generated
                class path (e.g. "/Game/Blueprints/BP_Base" or its "_C" form).

        Returns:
            Dict with old_parent / new_parent paths and a reparented flag.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("reparent_blueprint", {
                "blueprint_name": blueprint_name,
                "new_parent_class": new_parent_class,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error reparenting blueprint: {e}")

    logger.info("Blueprint tools registered successfully")
