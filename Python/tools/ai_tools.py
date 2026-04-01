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
    from unreal_mcp_server import get_unreal_connection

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

    logger.info("AI tools registered successfully")
