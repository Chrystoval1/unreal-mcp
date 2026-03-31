"""
UMG Tools for Unreal MCP.

This module provides tools for creating and manipulating UMG Widget Blueprints in Unreal Engine.
"""

import logging
from typing import Any, Dict, List

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from unreal_mcp_server import get_unreal_connection

    return get_unreal_connection()


def register_umg_tools(mcp: FastMCP):
    """Register UMG tools with the MCP server."""

    @mcp.tool()
    def create_umg_widget_blueprint(
        ctx: Context,
        widget_name: str,
        parent_class: str = "UserWidget",
        path: str = "/Game/UI",
    ) -> Dict[str, Any]:
        """Create a new UMG Widget Blueprint.

        Args:
            widget_name: Name of the widget blueprint to create
            parent_class: Parent class for the widget (default: UserWidget)
            path: Content browser path where the widget should be created
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_umg_widget_blueprint", {
                "widget_name": widget_name,
                "parent_class": parent_class,
                "path": path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating UMG Widget Blueprint: {e}")

    @mcp.tool()
    def add_text_block_to_widget(
        ctx: Context,
        widget_name: str,
        text_block_name: str,
        text: str = "",
        position: List[float] = None,
        size: List[float] = None,
        font_size: int = 12,
        color: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a Text Block widget to a UMG Widget Blueprint.

        Args:
            widget_name: Name of the target Widget Blueprint
            text_block_name: Name to give the new Text Block
            text: Initial text content
            position: [X, Y] position in the canvas panel
            size: [Width, Height] of the text block
            font_size: Font size in points
            color: [R, G, B, A] color values (0.0 to 1.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_text_block_to_widget", {
                "widget_name": widget_name,
                "text_block_name": text_block_name,
                "text": text,
                "position": position or [0.0, 0.0],
                "size": size or [200.0, 50.0],
                "font_size": font_size,
                "color": color or [1.0, 1.0, 1.0, 1.0],
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding Text Block to widget: {e}")

    @mcp.tool()
    def add_button_to_widget(
        ctx: Context,
        widget_name: str,
        button_name: str,
        text: str = "",
        position: List[float] = None,
        size: List[float] = None,
        font_size: int = 12,
        color: List[float] = None,
        background_color: List[float] = None,
    ) -> Dict[str, Any]:
        """Add a Button widget to a UMG Widget Blueprint.

        Args:
            widget_name: Name of the target Widget Blueprint
            button_name: Name to give the new Button
            text: Text to display on the button
            position: [X, Y] position in the canvas panel
            size: [Width, Height] of the button
            font_size: Font size for button text
            color: [R, G, B, A] text color values (0.0 to 1.0)
            background_color: [R, G, B, A] button background color (0.0 to 1.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_button_to_widget", {
                "widget_name": widget_name,
                "button_name": button_name,
                "text": text,
                "position": position or [0.0, 0.0],
                "size": size or [200.0, 50.0],
                "font_size": font_size,
                "color": color or [1.0, 1.0, 1.0, 1.0],
                "background_color": background_color or [0.1, 0.1, 0.1, 1.0],
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding Button to widget: {e}")

    @mcp.tool()
    def bind_widget_event(
        ctx: Context,
        widget_name: str,
        widget_component_name: str,
        event_name: str,
        function_name: str = "",
    ) -> Dict[str, Any]:
        """Bind an event on a widget component to a function.

        Args:
            widget_name: Name of the target Widget Blueprint
            widget_component_name: Name of the widget component (button, etc.)
            event_name: Name of the event to bind (OnClicked, etc.)
            function_name: Function to bind to (defaults to ComponentName_EventName)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            if not function_name:
                function_name = f"{widget_component_name}_{event_name}"

            response = unreal.send_command("bind_widget_event", {
                "widget_name": widget_name,
                "widget_component_name": widget_component_name,
                "event_name": event_name,
                "function_name": function_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error binding widget event: {e}")

    @mcp.tool()
    def add_widget_to_viewport(
        ctx: Context,
        widget_name: str,
        z_order: int = 0,
    ) -> Dict[str, Any]:
        """Add a Widget Blueprint instance to the viewport.

        Args:
            widget_name: Name of the Widget Blueprint to add
            z_order: Z-order for the widget (higher numbers appear on top)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_widget_to_viewport", {
                "widget_name": widget_name,
                "z_order": z_order,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding widget to viewport: {e}")

    @mcp.tool()
    def set_text_block_binding(
        ctx: Context,
        widget_name: str,
        text_block_name: str,
        binding_property: str,
        binding_type: str = "Text",
    ) -> Dict[str, Any]:
        """Set up a property binding for a Text Block widget.

        Args:
            widget_name: Name of the target Widget Blueprint
            text_block_name: Name of the Text Block to bind
            binding_property: Name of the property to bind to
            binding_type: Type of binding (Text, Visibility, etc.)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("set_text_block_binding", {
                "widget_name": widget_name,
                "text_block_name": text_block_name,
                "binding_property": binding_property,
                "binding_type": binding_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting text block binding: {e}")

    # ------------------------------------------------------------------
    # Generic widget addition (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_widget_to_widget(
        ctx: Context,
        widget_name: str,
        widget_type: str,
        component_name: str,
        parent_name: str = "",
        position: List[float] = None,
        size: List[float] = None,
    ) -> Dict[str, Any]:
        """Add any widget type to a Widget Blueprint.

        Args:
            widget_name: Name of the target Widget Blueprint
            widget_type: Type of widget to add. Supported:
                Image, Border, Overlay, HorizontalBox, VerticalBox,
                ScrollBox, SizeBox, ScaleBox, ProgressBar, RichTextBlock,
                CheckBox, Slider, EditableTextBox, CanvasPanel, GridPanel,
                TextBlock, Button, Spacer
            component_name: Name for the new widget component
            parent_name: Optional parent widget name (defaults to root)
            position: Optional [X, Y] position (for CanvasPanel children)
            size: Optional [Width, Height] size (for CanvasPanel children)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "widget_name": widget_name,
                "widget_type": widget_type,
                "component_name": component_name,
            }
            if parent_name:
                params["parent_name"] = parent_name
            if position:
                params["position"] = position
            if size:
                params["size"] = size

            response = unreal.send_command("add_widget_to_widget", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding widget: {e}")

    @mcp.tool()
    def get_widget_tree(ctx: Context, widget_name: str) -> Dict[str, Any]:
        """Get the widget hierarchy tree of a Widget Blueprint.

        Args:
            widget_name: Name of the Widget Blueprint to inspect
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_widget_tree", {"widget_name": widget_name})
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting widget tree: {e}")

    @mcp.tool()
    def remove_widget_from_tree(
        ctx: Context,
        widget_name: str,
        component_name: str,
    ) -> Dict[str, Any]:
        """Remove a widget component from a Widget Blueprint.

        Args:
            widget_name: Name of the Widget Blueprint
            component_name: Name of the widget component to remove
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("remove_widget_from_tree", {
                "widget_name": widget_name,
                "component_name": component_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing widget: {e}")

    @mcp.tool()
    def set_widget_properties(
        ctx: Context,
        widget_name: str,
        component_name: str,
        visibility: str = "",
        tooltip: str = "",
        is_enabled: bool = None,
    ) -> Dict[str, Any]:
        """Set properties on a widget in a Widget Blueprint.

        Args:
            widget_name: Name of the Widget Blueprint
            component_name: Name of the widget component
            visibility: Visible, Collapsed, Hidden, HitTestInvisible, SelfHitTestInvisible
            tooltip: Tooltip text
            is_enabled: Whether the widget is enabled
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "widget_name": widget_name,
                "component_name": component_name,
            }
            if visibility:
                params["visibility"] = visibility
            if tooltip:
                params["tooltip"] = tooltip
            if is_enabled is not None:
                params["is_enabled"] = is_enabled

            response = unreal.send_command("set_widget_properties", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting widget properties: {e}")

    logger.info("UMG tools registered successfully")
