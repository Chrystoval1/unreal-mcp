"""
Sequencer Tools for Unreal MCP.

This module provides tools for creating and editing Level Sequences (cinematics).
"""

import logging
from typing import Any, Dict, List, Optional

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from tools.unreal_connection import get_unreal_connection

    return get_unreal_connection()


def register_sequencer_tools(mcp: FastMCP):
    """Register Sequencer tools with the MCP server."""

    @mcp.tool()
    def create_level_sequence(
        ctx: Context,
        name: str,
        folder: str = "/Game/",
        duration: float = 5.0,
    ) -> Dict[str, Any]:
        """Create a new LevelSequence asset for cinematics.

        Args:
            name: Name of the sequence asset
            folder: Content browser folder path (default /Game/)
            duration: Duration in seconds (default 5.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_level_sequence", {
                "name": name,
                "folder": folder,
                "duration": duration,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating level sequence: {e}")

    @mcp.tool()
    def bind_actor_to_sequence(
        ctx: Context,
        sequence_name: str,
        actor_name: str,
    ) -> Dict[str, Any]:
        """Bind an actor in the level to a LevelSequence for animation.

        Args:
            sequence_name: Name or path of the LevelSequence
            actor_name: Name or label of the actor to bind
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("bind_actor_to_sequence", {
                "sequence_name": sequence_name,
                "actor_name": actor_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error binding actor to sequence: {e}")

    @mcp.tool()
    def add_transform_track(
        ctx: Context,
        sequence_name: str,
        binding_id: str,
    ) -> Dict[str, Any]:
        """Add a transform (location/rotation/scale) track to a sequence binding.

        Args:
            sequence_name: Name or path of the LevelSequence
            binding_id: GUID of the binding (returned by bind_actor_to_sequence)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_transform_track", {
                "sequence_name": sequence_name,
                "binding_id": binding_id,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding transform track: {e}")

    @mcp.tool()
    def add_keyframe(
        ctx: Context,
        sequence_name: str,
        binding_id: str,
        time: float,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a keyframe to a transform track at a specific time.

        Args:
            sequence_name: Name or path of the LevelSequence
            binding_id: GUID of the binding
            time: Time in seconds for the keyframe
            location: [X, Y, Z] position (optional)
            rotation: [Pitch, Yaw, Roll] rotation (optional)
            scale: [X, Y, Z] scale (optional)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "sequence_name": sequence_name,
                "binding_id": binding_id,
                "time": time,
            }
            if location:
                params["location"] = location
            if rotation:
                params["rotation"] = rotation
            if scale:
                params["scale"] = scale

            response = unreal.send_command("add_keyframe", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding keyframe: {e}")

    @mcp.tool()
    def set_sequence_playback_range(
        ctx: Context,
        sequence_name: str,
        start_time: float = 0.0,
        end_time: float = 5.0,
    ) -> Dict[str, Any]:
        """Set the playback range of a LevelSequence.

        Args:
            sequence_name: Name or path of the LevelSequence
            start_time: Start time in seconds
            end_time: End time in seconds
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_sequence_playback_range", {
                "sequence_name": sequence_name,
                "start_time": start_time,
                "end_time": end_time,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting playback range: {e}")

    @mcp.tool()
    def get_sequence_bindings(
        ctx: Context,
        sequence_name: str,
    ) -> Dict[str, Any]:
        """Get all bindings and tracks in a LevelSequence.

        Args:
            sequence_name: Name or path of the LevelSequence
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_sequence_bindings", {
                "sequence_name": sequence_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting sequence bindings: {e}")

    @mcp.tool()
    def add_camera_cut_track(
        ctx: Context,
        sequence_name: str,
        binding_id: str,
        time: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a camera cut section pointing at a bound camera.

        Creates (or reuses) the sequence's camera cut track and adds a cut
        section that switches the view to the given camera binding.

        Args:
            sequence_name: Name or path of the LevelSequence
            binding_id: GUID of the camera binding to cut to
            time: Start time of the cut in seconds (default 0.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_camera_cut_track", {
                "sequence_name": sequence_name,
                "binding_id": binding_id,
                "time": time,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding camera cut track: {e}")

    @mcp.tool()
    def add_float_track(
        ctx: Context,
        sequence_name: str,
        binding_id: str,
        property_name: str,
        value: float = 0.0,
        time: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a float property track to a binding and write one keyframe.

        Args:
            sequence_name: Name or path of the LevelSequence
            binding_id: GUID of the binding
            property_name: Name of the float property to animate
            value: Keyframe value (default 0.0)
            time: Keyframe time in seconds (default 0.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_float_track", {
                "sequence_name": sequence_name,
                "binding_id": binding_id,
                "property_name": property_name,
                "value": value,
                "time": time,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding float track: {e}")

    @mcp.tool()
    def add_bool_track(
        ctx: Context,
        sequence_name: str,
        binding_id: str,
        property_name: str,
        value: bool = False,
        time: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a bool property track to a binding and write one keyframe.

        Args:
            sequence_name: Name or path of the LevelSequence
            binding_id: GUID of the binding
            property_name: Name of the bool property to animate
            value: Keyframe value (default False)
            time: Keyframe time in seconds (default 0.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_bool_track", {
                "sequence_name": sequence_name,
                "binding_id": binding_id,
                "property_name": property_name,
                "value": value,
                "time": time,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding bool track: {e}")

    @mcp.tool()
    def add_color_track(
        ctx: Context,
        sequence_name: str,
        binding_id: str,
        property_name: str,
        color: List[float] = None,
        time: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a color property track to a binding and write one keyframe.

        Args:
            sequence_name: Name or path of the LevelSequence
            binding_id: GUID of the binding
            property_name: Name of the color property to animate
            color: [R, G, B] or [R, G, B, A] values 0-1 (default opaque white)
            time: Keyframe time in seconds (default 0.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "sequence_name": sequence_name,
                "binding_id": binding_id,
                "property_name": property_name,
                "time": time,
            }
            if color:
                params["color"] = color

            response = unreal.send_command("add_color_track", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding color track: {e}")

    @mcp.tool()
    def add_property_track(
        ctx: Context,
        sequence_name: str,
        binding_id: str,
        property_name: str,
        track_type: str,
        value: float = 0.0,
        color: List[float] = None,
        time: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a typed property track (float/bool/color) to a binding.

        Args:
            sequence_name: Name or path of the LevelSequence
            binding_id: GUID of the binding
            property_name: Name of the property to animate
            track_type: One of "float", "bool", "color"
            value: Keyframe value for float (or bool: non-zero = True)
            color: [R, G, B(, A)] values for color tracks
            time: Keyframe time in seconds (default 0.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "sequence_name": sequence_name,
                "binding_id": binding_id,
                "property_name": property_name,
                "track_type": track_type,
                "value": value,
                "time": time,
            }
            if color:
                params["color"] = color

            response = unreal.send_command("add_property_track", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding property track: {e}")

    @mcp.tool()
    def bind_actor_to_sequence_spawnable(
        ctx: Context,
        sequence_name: str,
        actor_name: str,
    ) -> Dict[str, Any]:
        """Bind an actor to a LevelSequence as a spawnable (the sequence owns and spawns it).

        Unlike bind_actor_to_sequence (possessable), this creates a spawnable
        binding with a spawn track so the object is spawned by the sequence.

        Args:
            sequence_name: Name or path of the LevelSequence
            actor_name: Name or label of the actor to use as the spawnable template
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("bind_actor_to_sequence_spawnable", {
                "sequence_name": sequence_name,
                "actor_name": actor_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error binding actor as spawnable: {e}")

    @mcp.tool()
    def create_cine_camera_in_sequence(
        ctx: Context,
        location: List[float] = None,
        rotation: List[float] = None,
        camera_name: str = "",
        sequence_name: str = "",
        focal_length: float = 0.0,
        aperture: float = 0.0,
        focus_distance: float = 0.0,
        add_camera_cut: bool = True,
    ) -> Dict[str, Any]:
        """Spawn a CineCameraActor and optionally bind it to a sequence with a camera cut.

        Args:
            location: [X, Y, Z] spawn location (optional)
            rotation: [Pitch, Yaw, Roll] spawn rotation (optional)
            camera_name: Optional label for the new camera actor
            sequence_name: If provided, possess the camera in this sequence
            focal_length: Optional focal length in mm
            aperture: Optional aperture (f-stop)
            focus_distance: Optional manual focus distance
            add_camera_cut: When bound, also add a camera cut (default True)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"add_camera_cut": add_camera_cut}
            if location:
                params["location"] = location
            if rotation:
                params["rotation"] = rotation
            if camera_name:
                params["camera_name"] = camera_name
            if sequence_name:
                params["sequence_name"] = sequence_name
            if focal_length:
                params["focal_length"] = focal_length
            if aperture:
                params["aperture"] = aperture
            if focus_distance:
                params["focus_distance"] = focus_distance

            response = unreal.send_command("create_cine_camera_in_sequence", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating cine camera: {e}")

    @mcp.tool()
    def set_cine_camera_properties(
        ctx: Context,
        actor_name: str,
        focal_length: float = 0.0,
        aperture: float = 0.0,
        focus_distance: float = 0.0,
        sensor_width: float = 0.0,
        sensor_height: float = 0.0,
    ) -> Dict[str, Any]:
        """Set CineCameraComponent properties on an existing CineCameraActor.

        Args:
            actor_name: Name or label of the CineCameraActor
            focal_length: Focal length in mm (ignored if <= 0)
            aperture: Aperture / f-stop (ignored if <= 0)
            focus_distance: Manual focus distance (ignored if <= 0)
            sensor_width: Filmback sensor width in mm (ignored if <= 0)
            sensor_height: Filmback sensor height in mm (ignored if <= 0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"actor_name": actor_name}
            if focal_length:
                params["focal_length"] = focal_length
            if aperture:
                params["aperture"] = aperture
            if focus_distance:
                params["focus_distance"] = focus_distance
            if sensor_width:
                params["sensor_width"] = sensor_width
            if sensor_height:
                params["sensor_height"] = sensor_height

            response = unreal.send_command("set_cine_camera_properties", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting cine camera properties: {e}")

    @mcp.tool()
    def add_shot_track(
        ctx: Context,
        sequence_name: str,
        shot_sequence_name: str,
        start_time: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a cinematic shot referencing another LevelSequence.

        Args:
            sequence_name: Name or path of the master LevelSequence
            shot_sequence_name: Name or path of the shot LevelSequence to reference
            start_time: Start time of the shot in seconds (default 0.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_shot_track", {
                "sequence_name": sequence_name,
                "shot_sequence_name": shot_sequence_name,
                "start_time": start_time,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding shot track: {e}")

    @mcp.tool()
    def add_subsequence(
        ctx: Context,
        sequence_name: str,
        sub_sequence_name: str,
        start_time: float = 0.0,
    ) -> Dict[str, Any]:
        """Add a sub-sequence section referencing another LevelSequence.

        Args:
            sequence_name: Name or path of the parent LevelSequence
            sub_sequence_name: Name or path of the LevelSequence to embed
            start_time: Start time of the sub-sequence in seconds (default 0.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_subsequence", {
                "sequence_name": sequence_name,
                "sub_sequence_name": sub_sequence_name,
                "start_time": start_time,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding subsequence: {e}")

    logger.info("Sequencer tools registered successfully")
