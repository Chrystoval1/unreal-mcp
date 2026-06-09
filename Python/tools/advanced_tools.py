"""
Advanced Tools for Unreal MCP.

Exposes optional-plugin asset creation (ControlRig, PCG, MetaSound, IKRig,
IKRetargeter), EQS query asset creation, and Movie Render Queue rendering.

All of these target plugins that may not be enabled in a given project. The C++
handler resolves the relevant asset/factory classes via runtime reflection and
returns a clean error (success=False) when the owning plugin is disabled, so
these tools never crash the editor.
"""

import logging
from typing import Any, Dict

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from tools.unreal_connection import get_unreal_connection

    return get_unreal_connection()


def register_advanced_tools(mcp: FastMCP):
    """Register advanced optional-plugin tools with the MCP server."""

    @mcp.tool()
    def create_control_rig(
        ctx: Context,
        name: str = "NewControlRig",
        path: str = "/Game",
        skeletal_mesh: str = "",
    ) -> Dict[str, Any]:
        """Create a Control Rig Blueprint asset.

        Requires the ControlRig plugin to be enabled. If it is not, this returns
        a clean error ("ControlRig plugin is not enabled in this project").

        Args:
            name: Name of the new Control Rig asset.
            path: Content folder path (e.g. /Game/Rigs).
            skeletal_mesh: Optional content path to a SkeletalMesh to assign as
                the rig's preview mesh.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"name": name, "path": path}
            if skeletal_mesh:
                params["skeletal_mesh"] = skeletal_mesh

            response = unreal.send_command("create_control_rig", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating Control Rig: {e}")

    @mcp.tool()
    def create_pcg_graph(
        ctx: Context,
        name: str = "NewPCGGraph",
        path: str = "/Game",
    ) -> Dict[str, Any]:
        """Create a PCG (Procedural Content Generation) Graph asset.

        Requires the PCG plugin to be enabled. If it is not, this returns a clean
        error ("PCG plugin is not enabled in this project").

        Args:
            name: Name of the new PCG Graph asset.
            path: Content folder path (e.g. /Game/PCG).
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_pcg_graph", {"name": name, "path": path}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating PCG graph: {e}")

    @mcp.tool()
    def create_metasound_source(
        ctx: Context,
        name: str = "NewMetaSoundSource",
        path: str = "/Game",
    ) -> Dict[str, Any]:
        """Create a MetaSound Source asset.

        Requires the MetaSounds plugin to be enabled. If it is not, this returns
        a clean error ("MetaSound plugin is not enabled in this project").

        Args:
            name: Name of the new MetaSound Source asset.
            path: Content folder path (e.g. /Game/Audio).
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_metasound_source", {"name": name, "path": path}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating MetaSound source: {e}")

    @mcp.tool()
    def create_eqs_query(
        ctx: Context,
        name: str = "NewEQSQuery",
        path: str = "/Game",
    ) -> Dict[str, Any]:
        """Create an empty Environment Query (EQS) asset.

        EQS lives in AIModule which is always available, so this works regardless
        of optional plugins.

        Args:
            name: Name of the new EnvQuery asset.
            path: Content folder path (e.g. /Game/AI).
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_eqs_query", {"name": name, "path": path}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating EQS query: {e}")

    @mcp.tool()
    def create_ik_rig(
        ctx: Context,
        name: str = "NewIKRig",
        path: str = "/Game",
    ) -> Dict[str, Any]:
        """Create an IK Rig Definition asset (for retargeting support).

        Requires the IK Rig plugin to be enabled. If it is not, this returns a
        clean error ("IKRig plugin is not enabled in this project").

        Args:
            name: Name of the new IK Rig asset.
            path: Content folder path (e.g. /Game/Rigs).
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_ik_rig", {"name": name, "path": path}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating IK Rig: {e}")

    @mcp.tool()
    def create_ik_retargeter(
        ctx: Context,
        name: str = "NewIKRetargeter",
        path: str = "/Game",
    ) -> Dict[str, Any]:
        """Create an IK Retargeter asset (for animation retargeting).

        Requires the IK Rig plugin to be enabled. If it is not, this returns a
        clean error ("IKRig plugin is not enabled in this project").

        Args:
            name: Name of the new IK Retargeter asset.
            path: Content folder path (e.g. /Game/Rigs).
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_ik_retargeter", {"name": name, "path": path}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating IK Retargeter: {e}")

    @mcp.tool()
    def render_sequence_mrq(
        ctx: Context,
        sequence_path: str,
        map_path: str = "",
    ) -> Dict[str, Any]:
        """Enqueue and (best-effort) start a Movie Render Queue render.

        Requires the Movie Render Queue plugin to be enabled. If it is not, this
        returns a clean error ("MovieRenderPipeline plugin is not enabled in this
        project"). When enabled, the LevelSequence is added to the queue and the
        local PIE executor is started if it can be resolved; otherwise the job is
        enqueued and the caller is told to start it from the MRQ window.

        Args:
            sequence_path: Content path to the LevelSequence to render.
            map_path: Optional content path to the map/level to load for the render.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"sequence_path": sequence_path}
            if map_path:
                params["map_path"] = map_path

            response = unreal.send_command("render_sequence_mrq", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error starting Movie Render Queue render: {e}")
