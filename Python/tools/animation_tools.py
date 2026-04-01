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
    from unreal_mcp_server import get_unreal_connection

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

    logger.info("Animation tools registered successfully")
