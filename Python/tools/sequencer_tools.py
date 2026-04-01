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
    from unreal_mcp_server import get_unreal_connection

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

    logger.info("Sequencer tools registered successfully")
