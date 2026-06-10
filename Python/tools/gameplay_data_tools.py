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
    from tools.unreal_connection import get_unreal_connection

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

        row_data keys must match the row struct's field names; for User
        Defined Structs use the display names shown by get_struct_fields /
        the 'columns' list of get_data_table_rows (internal 'Name_N_<guid>'
        forms are also accepted). Unknown keys are rejected with the list of
        valid fields instead of being silently ignored.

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
    def update_data_table_row(
        ctx: Context,
        table_name: str,
        row_name: str,
        row_data: Dict[str, Any] = None,
    ) -> Dict[str, Any]:
        """Update fields of an existing DataTable row (partial update).

        Only the fields present in row_data are changed. Keys follow the same
        rules as add_data_table_row (display names, see get_data_table_rows
        'columns').

        Args:
            table_name: Name of the DataTable
            row_name: Name/key of the existing row
            row_data: JSON object with the field values to change
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("update_data_table_row", {
                "table_name": table_name,
                "row_name": row_name,
                "row_data": row_data or {},
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error updating data table row: {e}")

    @mcp.tool()
    def remove_data_table_row(
        ctx: Context,
        table_name: str,
        row_name: str,
    ) -> Dict[str, Any]:
        """Remove a row from a DataTable.

        Args:
            table_name: Name of the DataTable
            row_name: Name/key of the row to remove
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("remove_data_table_row", {
                "table_name": table_name,
                "row_name": row_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing data table row: {e}")

    @mcp.tool()
    def get_data_table_rows(
        ctx: Context,
        table_name: str,
    ) -> Dict[str, Any]:
        """Get all rows from a DataTable.

        The response includes 'columns' (the writable field names to use as
        row_data keys) and per-row 'data' objects keyed by those names.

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

    # ------------------------------------------------------------------
    # Curve tables
    # ------------------------------------------------------------------

    @mcp.tool()
    def create_curve_table(
        ctx: Context,
        name: str,
        folder: str = "/Game/",
    ) -> Dict[str, Any]:
        """Create a new CurveTable asset (rich curves).

        Args:
            name: Name of the CurveTable
            folder: Content browser folder (default /Game/)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_curve_table", {
                "name": name,
                "folder": folder,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating curve table: {e}")

    @mcp.tool()
    def add_curve_table_row(
        ctx: Context,
        table_name: str,
        row_name: str,
        keys: list = None,
    ) -> Dict[str, Any]:
        """Add a rich-curve row to a CurveTable.

        Args:
            table_name: Name of the CurveTable
            row_name: Name/key for the new curve row
            keys: List of {"time": float, "value": float} key points
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_curve_table_row", {
                "table_name": table_name,
                "row_name": row_name,
                "keys": keys or [],
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding curve table row: {e}")

    @mcp.tool()
    def get_curve_table_rows(
        ctx: Context,
        table_name: str,
    ) -> Dict[str, Any]:
        """Get all rows (and their keys) from a CurveTable.

        Args:
            table_name: Name of the CurveTable
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_curve_table_rows", {
                "table_name": table_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting curve table rows: {e}")

    @mcp.tool()
    def list_curve_tables(
        ctx: Context,
        path: str = "",
    ) -> Dict[str, Any]:
        """List all CurveTable assets in the project.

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

            response = unreal.send_command("list_curve_tables", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing curve tables: {e}")

    # ------------------------------------------------------------------
    # Struct / enum authoring
    # ------------------------------------------------------------------

    @mcp.tool()
    def create_struct(
        ctx: Context,
        name: str,
        folder: str = "/Game/",
        variables: list = None,
    ) -> Dict[str, Any]:
        """Create a new User Defined Struct asset.

        When 'variables' is given, the fields are created with those names
        (replacing the editor's default 'MemberVar_0' bool member) and the
        response lists each field's display and internal name.

        Args:
            name: Name of the struct
            folder: Content browser folder (default /Game/)
            variables: Optional list of {"name": ..., "type": ...} fields;
                type is one of bool/int/int64/float/double/string/name/text
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "name": name,
                "folder": folder,
            }
            if variables:
                params["variables"] = variables

            response = unreal.send_command("create_struct", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating struct: {e}")

    @mcp.tool()
    def add_struct_variable(
        ctx: Context,
        struct_path: str,
        variable_type: str,
        variable_name: str = "",
    ) -> Dict[str, Any]:
        """Add a member variable to a User Defined Struct.

        The response returns the final 'variable_name' (display name) and
        'internal_name'; the display name is the key to use in DataTable
        row_data. Omitting variable_name yields an auto-generated
        'MemberVar_N' display name.

        Args:
            struct_path: Full asset path of the struct (e.g. /Game/MyStruct)
            variable_type: One of bool, int, int64, float, double, string, name, text
            variable_name: Display name for the new field (recommended)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "struct_path": struct_path,
                "variable_type": variable_type,
            }
            if variable_name:
                params["variable_name"] = variable_name

            response = unreal.send_command("add_struct_variable", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding struct variable: {e}")

    @mcp.tool()
    def rename_struct_field(
        ctx: Context,
        struct_path: str,
        old_name: str,
        new_name: str,
    ) -> Dict[str, Any]:
        """Rename a field of a User Defined Struct.

        old_name accepts either the display name (e.g. 'Health') or the
        internal 'Name_N_<32hex>' form. Renaming updates every dependent
        asset (DataTables, blueprints) via the editor's structure change
        propagation. The response's 'internal_name' is the new internal
        property name.

        Args:
            struct_path: Full asset path of the struct (e.g. /Game/MyStruct)
            old_name: Current field name (display or internal form)
            new_name: New display name for the field
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("rename_struct_field", {
                "struct_path": struct_path,
                "old_name": old_name,
                "new_name": new_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error renaming struct field: {e}")

    @mcp.tool()
    def get_struct_fields(
        ctx: Context,
        struct_path: str,
    ) -> Dict[str, Any]:
        """List the fields of a User Defined Struct.

        Returns each field's display 'name' (the key to use in DataTable
        row_data), 'internal_name' and 'type'.

        Args:
            struct_path: Full asset path of the struct (e.g. /Game/MyStruct)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_struct_fields", {
                "struct_path": struct_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting struct fields: {e}")

    @mcp.tool()
    def create_enum(
        ctx: Context,
        name: str,
        folder: str = "/Game/",
    ) -> Dict[str, Any]:
        """Create a new User Defined Enum asset.

        Args:
            name: Name of the enum
            folder: Content browser folder (default /Game/)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_enum", {
                "name": name,
                "folder": folder,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating enum: {e}")

    @mcp.tool()
    def add_enum_value(
        ctx: Context,
        enum_path: str,
        display_name: str = "",
    ) -> Dict[str, Any]:
        """Append a new enumerator to a User Defined Enum.

        Args:
            enum_path: Full asset path of the enum (e.g. /Game/MyEnum)
            display_name: Optional human-readable label for the new value
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_enum_value", {
                "enum_path": enum_path,
                "display_name": display_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding enum value: {e}")

    # ------------------------------------------------------------------
    # Primary data assets
    # ------------------------------------------------------------------

    @mcp.tool()
    def create_primary_data_asset(
        ctx: Context,
        name: str,
        parent_class: str,
        folder: str = "/Game/",
    ) -> Dict[str, Any]:
        """Create a new data asset instance of a UPrimaryDataAsset/UDataAsset subclass.

        Args:
            name: Name of the new asset
            parent_class: Path or name of the parent class (must derive from UDataAsset)
            folder: Content browser folder (default /Game/)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_primary_data_asset", {
                "name": name,
                "parent_class": parent_class,
                "folder": folder,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating primary data asset: {e}")

    # ------------------------------------------------------------------
    # Gameplay tags
    # ------------------------------------------------------------------

    @mcp.tool()
    def list_gameplay_tags(
        ctx: Context,
        filter: str = "",
    ) -> Dict[str, Any]:
        """List all registered gameplay tags.

        Args:
            filter: Optional substring filter applied to tag strings
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if filter:
                params["filter"] = filter

            response = unreal.send_command("list_gameplay_tags", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing gameplay tags: {e}")

    @mcp.tool()
    def validate_gameplay_tag(
        ctx: Context,
        tag: str,
    ) -> Dict[str, Any]:
        """Check whether a gameplay tag string is registered/valid.

        Args:
            tag: The gameplay tag to validate (e.g. 'Ability.Fire')
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("validate_gameplay_tag", {
                "tag": tag,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error validating gameplay tag: {e}")

    logger.info("Gameplay data tools registered successfully")
