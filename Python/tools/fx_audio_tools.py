"""
FX and Audio Tools for Unreal MCP.

Exposes Niagara and audio asset operations (list, spawn, set parameters).
"""

import logging
from typing import Any, Dict, List, Optional

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from unreal_mcp_server import get_unreal_connection

    return get_unreal_connection()


def register_fx_audio_tools(mcp: FastMCP):
    """Register FX (Niagara) and Audio tools with the MCP server."""

    @mcp.tool()
    def list_audio_assets(
        ctx: Context,
        path: str = "",
        type: str = "",
    ) -> Dict[str, Any]:
        """List audio assets (SoundWave/SoundCue) in the project.

        Args:
            path: Optional substring filter applied to the asset path.
            type: Optional asset class filter. Use 'SoundCue' to restrict to cues,
                  otherwise SoundWave + SoundCue are both returned.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if path:
                params["path"] = path
            if type:
                params["type"] = type

            response = unreal.send_command("list_audio_assets", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing audio assets: {e}")

    @mcp.tool()
    def list_niagara_systems(
        ctx: Context,
        path: str = "",
    ) -> Dict[str, Any]:
        """List Niagara systems in the project.

        Args:
            path: Optional substring filter applied to the asset path.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if path:
                params["path"] = path

            response = unreal.send_command("list_niagara_systems", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing Niagara systems: {e}")

    @mcp.tool()
    def spawn_niagara_at_location(
        ctx: Context,
        system_path: str,
        location: Optional[List[float]] = None,
        rotation: Optional[List[float]] = None,
        auto_destroy: bool = True,
    ) -> Dict[str, Any]:
        """Spawn a Niagara system in the current editor world.

        Args:
            system_path: Content path to the NiagaraSystem asset.
            location: World location as [X, Y, Z]. Defaults to origin.
            rotation: Rotation as [Pitch, Yaw, Roll]. Defaults to zero.
            auto_destroy: Whether the component should auto-destroy when finished.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "system_path": system_path,
                "auto_destroy": auto_destroy,
            }
            if location is not None:
                params["location"] = location
            if rotation is not None:
                params["rotation"] = rotation

            response = unreal.send_command("spawn_niagara_at_location", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error spawning Niagara system: {e}")

    @mcp.tool()
    def set_niagara_parameter(
        ctx: Context,
        actor_name: str,
        parameter_name: str,
        float_value: Optional[float] = None,
        bool_value: Optional[bool] = None,
        vector_value: Optional[List[float]] = None,
        color_value: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Set a user parameter on a NiagaraComponent attached to an actor.

        Provide exactly one of float_value, bool_value, vector_value, or color_value.

        Args:
            actor_name: Label or internal name of the target actor.
            parameter_name: Name of the Niagara user parameter.
            float_value: Float parameter value.
            bool_value: Bool parameter value.
            vector_value: Vector3 value as [X, Y, Z].
            color_value: LinearColor as [R, G, B, A].
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "parameter_name": parameter_name,
            }
            if float_value is not None:
                params["float_value"] = float_value
            if bool_value is not None:
                params["bool_value"] = bool_value
            if vector_value is not None:
                params["vector_value"] = vector_value
            if color_value is not None:
                params["color_value"] = color_value

            response = unreal.send_command("set_niagara_parameter", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting Niagara parameter: {e}")

    @mcp.tool()
    def spawn_sound_at_location(
        ctx: Context,
        sound_path: str,
        location: List[float],
        volume: float = 1.0,
        pitch: float = 1.0,
        start_time: float = 0.0,
    ) -> Dict[str, Any]:
        """Play a SoundBase (SoundWave/SoundCue) at a world location (3D spatialized).

        Args:
            sound_path: Content path of the sound (e.g. /Game/Audio/SFX/Shot)
            location: [X, Y, Z] world location
            volume: Volume multiplier
            pitch: Pitch multiplier
            start_time: Start time offset in seconds
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "spawn_sound_at_location",
                {
                    "sound_path": sound_path,
                    "location": location,
                    "volume": volume,
                    "pitch": pitch,
                    "start_time": start_time,
                },
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error spawning sound at location: {e}")

    @mcp.tool()
    def play_sound_2d(
        ctx: Context,
        sound_path: str,
        volume: float = 1.0,
        pitch: float = 1.0,
        start_time: float = 0.0,
    ) -> Dict[str, Any]:
        """Play a SoundBase as a 2D (non-spatialized) UI/music sound.

        Args:
            sound_path: Content path of the sound
            volume: Volume multiplier
            pitch: Pitch multiplier
            start_time: Start time offset in seconds
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "play_sound_2d",
                {
                    "sound_path": sound_path,
                    "volume": volume,
                    "pitch": pitch,
                    "start_time": start_time,
                },
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error playing 2D sound: {e}")
