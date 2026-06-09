"""
AI Tools for Unreal MCP.

This module provides tools for BehaviorTrees, Blackboards, and AI navigation.
"""

import logging
from typing import Any, Dict

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from tools.unreal_connection import get_unreal_connection

    return get_unreal_connection()


def register_ai_tools(mcp: FastMCP):
    """Register AI tools with the MCP server."""

    @mcp.tool()
    def create_behavior_tree(
        ctx: Context,
        name: str,
        folder: str = "/Game/",
        blackboard: str = "",
    ) -> Dict[str, Any]:
        """Create a new BehaviorTree asset.

        Args:
            name: Name of the BehaviorTree
            folder: Content browser folder (default /Game/)
            blackboard: Optional path to a BlackboardData asset to assign
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"name": name, "folder": folder}
            if blackboard:
                params["blackboard"] = blackboard

            response = unreal.send_command("create_behavior_tree", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating behavior tree: {e}")

    @mcp.tool()
    def create_blackboard(
        ctx: Context,
        name: str,
        folder: str = "/Game/",
    ) -> Dict[str, Any]:
        """Create a new BlackboardData asset.

        Args:
            name: Name of the Blackboard
            folder: Content browser folder (default /Game/)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_blackboard", {
                "name": name,
                "folder": folder,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating blackboard: {e}")

    @mcp.tool()
    def add_blackboard_key(
        ctx: Context,
        blackboard_name: str,
        key_name: str,
        key_type: str,
    ) -> Dict[str, Any]:
        """Add a key to a BlackboardData asset.

        Args:
            blackboard_name: Name of the Blackboard asset
            key_name: Name for the new key
            key_type: Type of key: Bool, Int, Float, String, Name, Vector, Rotator, Object, Class, Enum
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blackboard_key", {
                "blackboard_name": blackboard_name,
                "key_name": key_name,
                "key_type": key_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding blackboard key: {e}")

    @mcp.tool()
    def get_blackboard_keys(
        ctx: Context,
        blackboard_name: str,
    ) -> Dict[str, Any]:
        """Get all keys from a BlackboardData asset.

        Args:
            blackboard_name: Name of the Blackboard asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_blackboard_keys", {
                "blackboard_name": blackboard_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting blackboard keys: {e}")

    @mcp.tool()
    def list_behavior_trees(
        ctx: Context,
        path: str = "",
    ) -> Dict[str, Any]:
        """List all BehaviorTree assets in the project.

        Args:
            path: Optional path filter
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if path:
                params["path"] = path

            response = unreal.send_command("list_behavior_trees", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing behavior trees: {e}")

    @mcp.tool()
    def create_ai_controller_blueprint(
        ctx: Context,
        name: str,
        folder: str = "/Game/",
        behavior_tree: str = "",
        blackboard: str = "",
    ) -> Dict[str, Any]:
        """Create a new Blueprint whose parent class is AAIController.

        Args:
            name: Name of the AIController Blueprint
            folder: Content browser folder (default /Game/)
            behavior_tree: Optional path to a BehaviorTree asset to associate
            blackboard: Optional path to a BlackboardData asset to associate
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"name": name, "folder": folder}
            if behavior_tree:
                params["behavior_tree"] = behavior_tree
            if blackboard:
                params["blackboard"] = blackboard

            response = unreal.send_command("create_ai_controller_blueprint", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating AI controller blueprint: {e}")

    @mcp.tool()
    def query_navigation_path(
        ctx: Context,
        start: list,
        end: list,
    ) -> Dict[str, Any]:
        """Query a navigation path between two world locations in the editor world.

        Requires a built navigation mesh (NavMeshBoundsVolume) in the level.

        Args:
            start: Start location as [x, y, z]
            end: End location as [x, y, z]

        Returns path_found, point_count, length, is_partial, and the path points.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"start": start, "end": end}
            response = unreal.send_command("query_navigation_path", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error querying navigation path: {e}")

    @mcp.tool()
    def project_point_to_navigation(
        ctx: Context,
        point: list,
        query_extent: list = None,
    ) -> Dict[str, Any]:
        """Project a world point onto the nearest point on the navigation mesh.

        Requires a built navigation mesh (NavMeshBoundsVolume) in the level.

        Args:
            point: Point to project as [x, y, z]
            query_extent: Optional search box half-extents as [x, y, z]

        Returns projected (bool) and the projected location when found.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"point": point}
            if query_extent:
                params["query_extent"] = query_extent

            response = unreal.send_command("project_point_to_navigation", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error projecting point to navigation: {e}")

    logger.info("AI tools registered successfully")
