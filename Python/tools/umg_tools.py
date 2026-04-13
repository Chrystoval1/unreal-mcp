"""
UMG Tools for Unreal MCP.

This module provides tools for creating and manipulating UMG Widget Blueprints in Unreal Engine.
"""

import logging
from typing import Any, Dict, List, Optional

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
        is_enabled: Optional[bool] = None,
        text: str = "",
        color: Optional[List[float]] = None,
        font_size: Optional[float] = None,
        justification: str = "",
        background_color: Optional[List[float]] = None,
        content_color: Optional[List[float]] = None,
        fill_color: Optional[List[float]] = None,
        percent: Optional[float] = None,
        is_checked: Optional[bool] = None,
        value: Optional[float] = None,
        min_value: Optional[float] = None,
        max_value: Optional[float] = None,
    ) -> Dict[str, Any]:
        """Set properties and type-specific styling on a widget in a Widget Blueprint.

        Common (all widgets):
            visibility, tooltip, is_enabled

        TextBlock:
            text, color [r,g,b,a], font_size, justification (Left/Center/Right)

        Button:
            color [r,g,b,a], background_color [r,g,b,a]

        Image:
            color [r,g,b,a]

        Border:
            background_color, content_color

        ProgressBar:
            percent (0..1), fill_color

        CheckBox:
            is_checked

        Slider:
            value, min_value, max_value
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "widget_name": widget_name,
                "component_name": component_name,
            }
            if visibility: params["visibility"] = visibility
            if tooltip: params["tooltip"] = tooltip
            if is_enabled is not None: params["is_enabled"] = is_enabled
            if text: params["text"] = text
            if color is not None: params["color"] = color
            if font_size is not None: params["font_size"] = font_size
            if justification: params["justification"] = justification
            if background_color is not None: params["background_color"] = background_color
            if content_color is not None: params["content_color"] = content_color
            if fill_color is not None: params["fill_color"] = fill_color
            if percent is not None: params["percent"] = percent
            if is_checked is not None: params["is_checked"] = is_checked
            if value is not None: params["value"] = value
            if min_value is not None: params["min_value"] = min_value
            if max_value is not None: params["max_value"] = max_value

            response = unreal.send_command("set_widget_properties", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting widget properties: {e}")

    @mcp.tool()
    def set_widget_slot_properties(
        ctx: Context,
        widget_name: str,
        component_name: str,
        position: Optional[List[float]] = None,
        size: Optional[List[float]] = None,
        anchor_min: Optional[List[float]] = None,
        anchor_max: Optional[List[float]] = None,
        alignment: Optional[List[float]] = None,
        z_order: Optional[int] = None,
        size_to_content: Optional[bool] = None,
        padding: Optional[List[float]] = None,
        h_align: str = "",
        v_align: str = "",
        size_rule: str = "",
        fill_value: Optional[float] = None,
        row: Optional[int] = None,
        column: Optional[int] = None,
        row_span: Optional[int] = None,
        column_span: Optional[int] = None,
        layer: Optional[int] = None,
    ) -> Dict[str, Any]:
        """Configure a widget's parent-slot layout (Canvas/HBox/VBox/Grid/Scroll/Border/Overlay/SizeBox/ScaleBox).

        Args:
            widget_name: Name of the Widget Blueprint
            component_name: Name of the child widget whose slot to edit
            position: [X, Y] Canvas position
            size: [W, H] Canvas size
            anchor_min: [X, Y] Canvas anchor min (0..1)
            anchor_max: [X, Y] Canvas anchor max (0..1)
            alignment: [X, Y] Canvas alignment (0..1)
            z_order: Canvas Z-order
            size_to_content: Canvas auto-size to content
            padding: [L,T,R,B] or [H,V] or [V] margin
            h_align: Left/Center/Right/Fill
            v_align: Top/Center/Bottom/Fill
            size_rule: Automatic / Fill (HBox/VBox)
            fill_value: Fill weight when size_rule=Fill
            row, column, row_span, column_span, layer: Grid/UniformGrid placement
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "widget_name": widget_name,
                "component_name": component_name,
            }
            if position is not None: params["position"] = position
            if size is not None: params["size"] = size
            if anchor_min is not None: params["anchor_min"] = anchor_min
            if anchor_max is not None: params["anchor_max"] = anchor_max
            if alignment is not None: params["alignment"] = alignment
            if z_order is not None: params["z_order"] = z_order
            if size_to_content is not None: params["size_to_content"] = size_to_content
            if padding is not None: params["padding"] = padding
            if h_align: params["h_align"] = h_align
            if v_align: params["v_align"] = v_align
            if size_rule: params["size_rule"] = size_rule
            if fill_value is not None: params["fill_value"] = fill_value
            if row is not None: params["row"] = row
            if column is not None: params["column"] = column
            if row_span is not None: params["row_span"] = row_span
            if column_span is not None: params["column_span"] = column_span
            if layer is not None: params["layer"] = layer

            response = unreal.send_command("set_widget_slot_properties", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting widget slot properties: {e}")

    logger.info("UMG tools registered successfully")
