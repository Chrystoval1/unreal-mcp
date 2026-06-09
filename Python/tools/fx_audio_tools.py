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
    from tools.unreal_connection import get_unreal_connection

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

    @mcp.tool()
    def add_niagara_component_to_actor(
        ctx: Context,
        actor_name: str,
        system_path: str = "",
    ) -> Dict[str, Any]:
        """Add a NiagaraComponent to a placed actor and activate it.

        Args:
            actor_name: Label or internal name of the target actor.
            system_path: Optional content path to a NiagaraSystem asset to assign.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"actor_name": actor_name}
            if system_path:
                params["system_path"] = system_path

            response = unreal.send_command("add_niagara_component_to_actor", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding Niagara component to actor: {e}")

    @mcp.tool()
    def add_audio_component_to_actor(
        ctx: Context,
        actor_name: str,
        sound_path: str = "",
        auto_activate: bool = False,
    ) -> Dict[str, Any]:
        """Add an AudioComponent to a placed actor.

        Args:
            actor_name: Label or internal name of the target actor.
            sound_path: Optional content path to a SoundBase asset to assign.
            auto_activate: Whether the component plays automatically when activated.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "auto_activate": auto_activate,
            }
            if sound_path:
                params["sound_path"] = sound_path

            response = unreal.send_command("add_audio_component_to_actor", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding audio component to actor: {e}")

    @mcp.tool()
    def stop_actor_audio(
        ctx: Context,
        actor_name: str,
    ) -> Dict[str, Any]:
        """Stop all AudioComponents on a placed actor.

        Args:
            actor_name: Label or internal name of the target actor.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "stop_actor_audio", {"actor_name": actor_name}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error stopping actor audio: {e}")

    @mcp.tool()
    def play_actor_audio(
        ctx: Context,
        actor_name: str,
        start_time: float = 0.0,
    ) -> Dict[str, Any]:
        """Play the AudioComponent attached to a placed actor.

        Args:
            actor_name: Label or internal name of the target actor.
            start_time: Start time offset in seconds.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "play_actor_audio",
                {"actor_name": actor_name, "start_time": start_time},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error playing actor audio: {e}")

    @mcp.tool()
    def list_sound_assets_by_class(
        ctx: Context,
        class_path: str,
        path: str = "",
        search_subclasses: bool = True,
    ) -> Dict[str, Any]:
        """List sound assets matching a class path (e.g. MetaSoundSource, SoundCue).

        Use the full script class path so modules like MetaSounds work without a
        compile-time dependency, e.g.
        '/Script/MetasoundEngine.MetaSoundSource' or '/Script/Engine.SoundCue'.

        Args:
            class_path: Full script class path of the asset class to list.
            path: Optional substring filter applied to the asset path.
            search_subclasses: Include subclasses of the given class.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "class_path": class_path,
                "search_subclasses": search_subclasses,
            }
            if path:
                params["path"] = path

            response = unreal.send_command("list_sound_assets_by_class", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing sound assets by class: {e}")

    @mcp.tool()
    def create_niagara_system(
        ctx: Context,
        name: str = "NewNiagaraSystem",
        package_path: str = "/Game",
        template_system_path: str = "",
    ) -> Dict[str, Any]:
        """Create a new Niagara System asset.

        Creates an empty NiagaraSystem (initialised graph + default system
        scripts) at ``package_path/name``. If ``template_system_path`` is given,
        the new system is duplicated from that existing NiagaraSystem instead.

        Requires the NiagaraEditor module (the standard Niagara plugin, enabled
        by default). Returns a graceful error if NiagaraEditor is unavailable.

        Args:
            name: Asset name for the new Niagara System.
            package_path: Content folder to create the asset in (e.g. /Game/FX).
            template_system_path: Optional content path to an existing
                NiagaraSystem to copy as the starting point.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "name": name,
                "package_path": package_path,
            }
            if template_system_path:
                params["template_system_path"] = template_system_path

            response = unreal.send_command("create_niagara_system", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating Niagara system: {e}")

    @mcp.tool()
    def add_niagara_emitter(
        ctx: Context,
        system_path: str,
        emitter_path: str,
        emitter_name: str = "",
    ) -> Dict[str, Any]:
        """Add an emitter to an existing Niagara System from a template emitter.

        Adds a new emitter handle to ``system_path`` based on the parent/template
        UNiagaraEmitter at ``emitter_path`` (using its exposed version), then
        recompiles and saves the system.

        Args:
            system_path: Content path to the target NiagaraSystem asset.
            emitter_path: Content path to a parent/template NiagaraEmitter asset.
            emitter_name: Optional name for the new emitter handle. Defaults to
                the source emitter's name.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "system_path": system_path,
                "emitter_path": emitter_path,
            }
            if emitter_name:
                params["emitter_name"] = emitter_name

            response = unreal.send_command("add_niagara_emitter", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding Niagara emitter: {e}")
