"""
Animation Tools for Unreal MCP.

This module provides tools for skeletal mesh, animation, and AnimBlueprint management.
"""

import logging
from typing import Any, Dict

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from tools.unreal_connection import get_unreal_connection

    return get_unreal_connection()


def register_animation_tools(mcp: FastMCP):
    """Register Animation tools with the MCP server."""

    @mcp.tool()
    def set_skeletal_mesh(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        mesh_path: str,
    ) -> Dict[str, Any]:
        """Set a skeletal mesh on a SkeletalMeshComponent in a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name of the SkeletalMeshComponent
            mesh_path: Content path to the skeletal mesh asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_skeletal_mesh", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "mesh_path": mesh_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting skeletal mesh: {e}")

    @mcp.tool()
    def set_animation_asset(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        animation_path: str,
    ) -> Dict[str, Any]:
        """Set an animation asset on a SkeletalMeshComponent (single node playback).

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name of the SkeletalMeshComponent
            animation_path: Content path to the animation asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_animation_asset", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "animation_path": animation_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting animation asset: {e}")

    @mcp.tool()
    def create_anim_blueprint(
        ctx: Context,
        name: str,
        skeleton_path: str,
        folder: str = "/Game/",
    ) -> Dict[str, Any]:
        """Create a new Animation Blueprint asset.

        Args:
            name: Name for the AnimBlueprint
            skeleton_path: Content path to the skeleton asset
            folder: Content browser folder (default /Game/)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_anim_blueprint", {
                "name": name,
                "skeleton_path": skeleton_path,
                "folder": folder,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating anim blueprint: {e}")

    @mcp.tool()
    def set_anim_blueprint_class(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        anim_blueprint_path: str,
    ) -> Dict[str, Any]:
        """Assign an AnimBlueprint class to a SkeletalMeshComponent.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name of the SkeletalMeshComponent
            anim_blueprint_path: Content path to the AnimBlueprint asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_anim_blueprint_class", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "anim_blueprint_path": anim_blueprint_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting anim blueprint class: {e}")

    @mcp.tool()
    def list_skeletal_meshes(
        ctx: Context,
        path: str = "",
    ) -> Dict[str, Any]:
        """List all skeletal mesh assets in the project.

        Args:
            path: Optional path filter to narrow results
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if path:
                params["path"] = path

            response = unreal.send_command("list_skeletal_meshes", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing skeletal meshes: {e}")

    @mcp.tool()
    def list_animation_assets(
        ctx: Context,
        path: str = "",
    ) -> Dict[str, Any]:
        """List all animation sequence assets in the project.

        Args:
            path: Optional path filter to narrow results
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if path:
                params["path"] = path

            response = unreal.send_command("list_animation_assets", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing animation assets: {e}")

    @mcp.tool()
    def create_montage(
        ctx: Context,
        name: str,
        skeleton_path: str,
        folder: str = "/Game/",
        source_animation_path: str = "",
    ) -> Dict[str, Any]:
        """Create a new Animation Montage asset bound to a skeleton.

        If source_animation_path is provided, the montage is built with that
        AnimSequence as its single slot segment (the animation's skeleton must
        match skeleton_path). Otherwise an empty montage bound to the skeleton
        is created.

        Args:
            name: Name for the montage asset
            skeleton_path: Content path to the skeleton asset
            folder: Content browser folder (default /Game/)
            source_animation_path: Optional AnimSequence to build the montage from
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "name": name,
                "skeleton_path": skeleton_path,
                "folder": folder,
            }
            if source_animation_path:
                params["source_animation_path"] = source_animation_path

            response = unreal.send_command("create_montage", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating montage: {e}")

    @mcp.tool()
    def create_blend_space(
        ctx: Context,
        name: str,
        skeleton_path: str,
        folder: str = "/Game/",
        x_axis_name: str = "X",
        x_axis_min: float = 0.0,
        x_axis_max: float = 100.0,
        x_axis_grid: int = 4,
        y_axis_name: str = "Y",
        y_axis_min: float = 0.0,
        y_axis_max: float = 100.0,
        y_axis_grid: int = 4,
        samples: list = None,
    ) -> Dict[str, Any]:
        """Create a 2D BlendSpace asset bound to a skeleton.

        Args:
            name: Name for the BlendSpace asset
            skeleton_path: Content path to the skeleton asset
            folder: Content browser folder (default /Game/)
            x_axis_name/x_axis_min/x_axis_max/x_axis_grid: X axis configuration
            y_axis_name/y_axis_min/y_axis_max/y_axis_grid: Y axis configuration
            samples: Optional list of {"animation_path": str, "x": float, "y": float}
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "name": name,
                "skeleton_path": skeleton_path,
                "folder": folder,
                "x_axis_name": x_axis_name,
                "x_axis_min": x_axis_min,
                "x_axis_max": x_axis_max,
                "x_axis_grid": x_axis_grid,
                "y_axis_name": y_axis_name,
                "y_axis_min": y_axis_min,
                "y_axis_max": y_axis_max,
                "y_axis_grid": y_axis_grid,
            }
            if samples:
                params["samples"] = samples

            response = unreal.send_command("create_blend_space", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating blend space: {e}")

    @mcp.tool()
    def create_blend_space_1d(
        ctx: Context,
        name: str,
        skeleton_path: str,
        folder: str = "/Game/",
        x_axis_name: str = "X",
        x_axis_min: float = 0.0,
        x_axis_max: float = 100.0,
        x_axis_grid: int = 4,
        samples: list = None,
    ) -> Dict[str, Any]:
        """Create a 1D BlendSpace asset bound to a skeleton.

        Args:
            name: Name for the BlendSpace1D asset
            skeleton_path: Content path to the skeleton asset
            folder: Content browser folder (default /Game/)
            x_axis_name/x_axis_min/x_axis_max/x_axis_grid: Axis configuration
            samples: Optional list of {"animation_path": str, "x": float}
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "name": name,
                "skeleton_path": skeleton_path,
                "folder": folder,
                "x_axis_name": x_axis_name,
                "x_axis_min": x_axis_min,
                "x_axis_max": x_axis_max,
                "x_axis_grid": x_axis_grid,
            }
            if samples:
                params["samples"] = samples

            response = unreal.send_command("create_blend_space_1d", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating 1D blend space: {e}")

    @mcp.tool()
    def add_skeleton_socket(
        ctx: Context,
        skeleton_path: str,
        socket_name: str,
        bone_name: str,
        location: list = None,
        rotation: list = None,
        scale: list = None,
    ) -> Dict[str, Any]:
        """Add a named socket to a skeleton, attached to a bone.

        Args:
            skeleton_path: Content path to the skeleton asset
            socket_name: Name for the new socket (must be unique)
            bone_name: Name of the bone the socket attaches to (must exist)
            location: Optional [x, y, z] relative location
            rotation: Optional [pitch, yaw, roll] relative rotation in degrees
            scale: Optional [x, y, z] relative scale
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "skeleton_path": skeleton_path,
                "socket_name": socket_name,
                "bone_name": bone_name,
            }
            if location is not None:
                params["location"] = location
            if rotation is not None:
                params["rotation"] = rotation
            if scale is not None:
                params["scale"] = scale

            response = unreal.send_command("add_skeleton_socket", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding skeleton socket: {e}")

    @mcp.tool()
    def list_skeleton_sockets(
        ctx: Context,
        skeleton_path: str,
    ) -> Dict[str, Any]:
        """List all sockets defined on a skeleton.

        Args:
            skeleton_path: Content path to the skeleton asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("list_skeleton_sockets", {
                "skeleton_path": skeleton_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing skeleton sockets: {e}")

    @mcp.tool()
    def remove_skeleton_socket(
        ctx: Context,
        skeleton_path: str,
        socket_name: str,
    ) -> Dict[str, Any]:
        """Remove a named socket from a skeleton.

        Args:
            skeleton_path: Content path to the skeleton asset
            socket_name: Name of the socket to remove
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("remove_skeleton_socket", {
                "skeleton_path": skeleton_path,
                "socket_name": socket_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing skeleton socket: {e}")

    @mcp.tool()
    def list_anim_graph_nodes(
        ctx: Context,
        anim_blueprint_path: str,
    ) -> Dict[str, Any]:
        """List the graph nodes contained in an Animation Blueprint.

        Args:
            anim_blueprint_path: Content path to the AnimBlueprint asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("list_anim_graph_nodes", {
                "anim_blueprint_path": anim_blueprint_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing anim graph nodes: {e}")

    @mcp.tool()
    def add_anim_state_machine(
        ctx: Context,
        anim_blueprint_path: str,
        name: str = "",
        position_x: float = 0.0,
        position_y: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a state machine node to an Animation Blueprint's AnimGraph.

        Creates a UAnimGraphNode_StateMachine in the AnimGraph (the graph named
        "AnimGraph"). The node's bound UAnimationStateMachineGraph (with its entry
        node) is created automatically. Returns the node id and the bound graph name.

        Args:
            anim_blueprint_path: Content path to the AnimBlueprint asset
            name: Optional name for the state machine graph
            position_x: Optional X position of the node in the graph
            position_y: Optional Y position of the node in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "anim_blueprint_path": anim_blueprint_path,
                "position_x": position_x,
                "position_y": position_y,
            }
            if name:
                params["name"] = name

            response = unreal.send_command("add_anim_state_machine", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding anim state machine: {e}")

    @mcp.tool()
    def add_anim_state(
        ctx: Context,
        anim_blueprint_path: str,
        state_machine_name: str,
        state_name: str,
        position_x: float = 0.0,
        position_y: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a named state to a state machine in an Animation Blueprint.

        Adds a UAnimStateNode to the state machine's bound graph. The state's own
        bound animation graph (with a result node) is created automatically.

        Args:
            anim_blueprint_path: Content path to the AnimBlueprint asset
            state_machine_name: Name of the target state machine graph
            state_name: Name for the new state (must be unique within the machine)
            position_x: Optional X position of the node in the graph
            position_y: Optional Y position of the node in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_anim_state", {
                "anim_blueprint_path": anim_blueprint_path,
                "state_machine_name": state_machine_name,
                "state_name": state_name,
                "position_x": position_x,
                "position_y": position_y,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding anim state: {e}")

    @mcp.tool()
    def add_anim_state_transition(
        ctx: Context,
        anim_blueprint_path: str,
        state_machine_name: str,
        from_state: str,
        to_state: str,
        crossfade_duration: float = None,
    ) -> Dict[str, Any]:
        """Add a transition between two states in a state machine (best-effort).

        Creates a UAnimStateTransitionNode and wires it from from_state to to_state.

        Args:
            anim_blueprint_path: Content path to the AnimBlueprint asset
            state_machine_name: Name of the target state machine graph
            from_state: Name of the source state
            to_state: Name of the destination state
            crossfade_duration: Optional crossfade duration in seconds
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "anim_blueprint_path": anim_blueprint_path,
                "state_machine_name": state_machine_name,
                "from_state": from_state,
                "to_state": to_state,
            }
            if crossfade_duration is not None:
                params["crossfade_duration"] = crossfade_duration

            response = unreal.send_command("add_anim_state_transition", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding anim state transition: {e}")

    @mcp.tool()
    def set_anim_state_sequence(
        ctx: Context,
        anim_blueprint_path: str,
        state_machine_name: str,
        state_name: str,
        sequence_path: str,
    ) -> Dict[str, Any]:
        """Set a state's animation to a sequence player (best-effort).

        Adds a UAnimGraphNode_SequencePlayer inside the state's bound graph, set to
        the given UAnimSequence, and wires its output pose to the state result node.

        Args:
            anim_blueprint_path: Content path to the AnimBlueprint asset
            state_machine_name: Name of the target state machine graph
            state_name: Name of the target state
            sequence_path: Content path to the UAnimSequence asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_anim_state_sequence", {
                "anim_blueprint_path": anim_blueprint_path,
                "state_machine_name": state_machine_name,
                "state_name": state_name,
                "sequence_path": sequence_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting anim state sequence: {e}")

    logger.info("Animation tools registered successfully")
