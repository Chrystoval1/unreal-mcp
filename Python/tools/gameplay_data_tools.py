"""
Gameplay Data Tools for Unreal MCP.

This module provides tools for DataTables, DataAssets, and other gameplay data systems.
"""

import logging
from typing import Any, Dict

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from unreal_mcp_server import get_unreal_connection

    return get_unreal_connection()


def register_gameplay_data_tools(mcp: FastMCP):
    """Register Gameplay Data tools with the MCP server."""

    @mcp.tool()
    def create_data_table(
        ctx: Context,
        name: str,
        row_struct: str,
        folder: str = "/Game/",
    ) -> Dict[str, Any]:
        """Create a new DataTable asset.

        Args:
            name: Name of the DataTable
            row_struct: Name or path of the row struct (e.g. 'FCharacterStatsRow')
            folder: Content browser folder (default /Game/)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_data_table", {
                "name": name,
                "row_struct": row_struct,
                "folder": folder,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating data table: {e}")

    @mcp.tool()
    def add_data_table_row(
        ctx: Context,
        table_name: str,
        row_name: str,
        row_data: Dict[str, Any] = None,
    ) -> Dict[str, Any]:
        """Add a row to a DataTable.

        Args:
            table_name: Name of the DataTable
            row_name: Name/key for the new row
            row_data: JSON object with row field values
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_data_table_row", {
                "table_name": table_name,
                "row_name": row_name,
                "row_data": row_data or {},
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding data table row: {e}")

    @mcp.tool()
    def get_data_table_rows(
        ctx: Context,
        table_name: str,
    ) -> Dict[str, Any]:
        """Get all rows from a DataTable.

        Args:
            table_name: Name of the DataTable
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_data_table_rows", {
                "table_name": table_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting data table rows: {e}")

    @mcp.tool()
    def list_data_tables(
        ctx: Context,
        path: str = "",
    ) -> Dict[str, Any]:
        """List all DataTable assets in the project.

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

            response = unreal.send_command("list_data_tables", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing data tables: {e}")

    logger.info("Gameplay data tools registered successfully")
