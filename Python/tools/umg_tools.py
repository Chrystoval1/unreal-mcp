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
    from tools.unreal_connection import get_unreal_connection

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

    # ------------------------------------------------------------------
    # Phase 2: Styling, querying, functions, animations
    # ------------------------------------------------------------------

    @mcp.tool()
    def set_widget_style(
        ctx: Context,
        widget_name: str,
        component_name: str,
        font_asset: str = "",
        typeface: str = "",
        font_size: Optional[float] = None,
        color: Optional[List[float]] = None,
        image_asset: str = "",
        material_asset: str = "",
        tint: Optional[List[float]] = None,
        brush_size: Optional[List[float]] = None,
        normal_color: Optional[List[float]] = None,
        hovered_color: Optional[List[float]] = None,
        pressed_color: Optional[List[float]] = None,
        disabled_color: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Apply rich styling to a widget (fonts, brushes, button state colors).

        TextBlock:
            font_asset (content path to a UFont), typeface (typeface name),
            font_size, color [r,g,b,a]
        Image:
            image_asset (UTexture2D path) or material_asset (UMaterialInterface path),
            tint [r,g,b,a], brush_size [w,h], color [r,g,b,a]
        Border:
            image_asset or material_asset, color [r,g,b,a] (brush color)
        Button (FButtonStyle):
            normal_color / hovered_color / pressed_color / disabled_color [r,g,b,a],
            image_asset or material_asset applied to Normal/Hovered/Pressed states

        Args:
            widget_name: Name of the Widget Blueprint
            component_name: Name of the child widget to style
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "widget_name": widget_name,
                "component_name": component_name,
            }
            if font_asset: params["font_asset"] = font_asset
            if typeface: params["typeface"] = typeface
            if font_size is not None: params["font_size"] = font_size
            if color is not None: params["color"] = color
            if image_asset: params["image_asset"] = image_asset
            if material_asset: params["material_asset"] = material_asset
            if tint is not None: params["tint"] = tint
            if brush_size is not None: params["brush_size"] = brush_size
            if normal_color is not None: params["normal_color"] = normal_color
            if hovered_color is not None: params["hovered_color"] = hovered_color
            if pressed_color is not None: params["pressed_color"] = pressed_color
            if disabled_color is not None: params["disabled_color"] = disabled_color

            response = unreal.send_command("set_widget_style", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting widget style: {e}")

    @mcp.tool()
    def find_widgets_in_blueprint(
        ctx: Context,
        widget_name: str,
        name_contains: str = "",
        widget_class: str = "",
    ) -> Dict[str, Any]:
        """Find widgets in a Widget Blueprint by name substring and/or class.

        Args:
            widget_name: Name of the Widget Blueprint to search
            name_contains: Only return widgets whose name contains this substring
            widget_class: Only return widgets of this class (e.g. Button, TextBlock)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"widget_name": widget_name}
            if name_contains: params["name_contains"] = name_contains
            if widget_class: params["widget_class"] = widget_class

            response = unreal.send_command("find_widgets_in_blueprint", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error finding widgets: {e}")

    @mcp.tool()
    def create_widget_function(
        ctx: Context,
        widget_name: str,
        function_name: str,
    ) -> Dict[str, Any]:
        """Create a new function graph inside a Widget Blueprint.

        Args:
            widget_name: Name of the Widget Blueprint
            function_name: Name for the new function
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_widget_function", {
                "widget_name": widget_name,
                "function_name": function_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating widget function: {e}")

    @mcp.tool()
    def create_widget_animation(
        ctx: Context,
        widget_name: str,
        animation_name: str,
        duration: float = 1.0,
    ) -> Dict[str, Any]:
        """Create a new UWidgetAnimation in a Widget Blueprint.

        Creates the animation with an empty MovieScene and registers it on the
        blueprint. Tracks/keyframes must be authored in the editor.

        Args:
            widget_name: Name of the Widget Blueprint
            animation_name: Name for the new animation
            duration: Animation length in seconds (default 1.0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_widget_animation", {
                "widget_name": widget_name,
                "animation_name": animation_name,
                "duration": duration,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating widget animation: {e}")

    @mcp.tool()
    def list_widget_animations(ctx: Context, widget_name: str) -> Dict[str, Any]:
        """List the animations defined on a Widget Blueprint.

        Args:
            widget_name: Name of the Widget Blueprint to inspect
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("list_widget_animations", {"widget_name": widget_name})
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing widget animations: {e}")

    @mcp.tool()
    def add_widget_animation_track(
        ctx: Context,
        widget_name: str,
        animation_name: str,
        target_widget_name: str,
        property: str,
    ) -> Dict[str, Any]:
        """Add a possessable binding + property track to a widget animation.

        Creates a possessable binding for the target widget in the animation's
        MovieScene (if one does not already exist) and adds a property track for
        the chosen property. Idempotent: calling again for the same property
        reuses the existing binding/track.

        Args:
            widget_name: Name of the Widget Blueprint.
            animation_name: Name of an existing animation (see create_widget_animation).
            target_widget_name: Name of the child widget to animate.
            property: One of 'RenderOpacity' (float track),
                'ColorAndOpacity' / 'BackgroundColor' / 'ContentColorAndOpacity'
                (color track), or 'RenderTransform' (2D transform track).

        Returns:
            Result including 'binding_id' (Guid) and 'track_type'.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_widget_animation_track", {
                "widget_name": widget_name,
                "animation_name": animation_name,
                "target_widget_name": target_widget_name,
                "property": property,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding widget animation track: {e}")

    @mcp.tool()
    def add_widget_animation_keyframe(
        ctx: Context,
        widget_name: str,
        animation_name: str,
        target_widget_name: str,
        property: str,
        time: float = 0.0,
        value: Optional[float] = None,
        color: Optional[List[float]] = None,
        translation: Optional[List[float]] = None,
        rotation: Optional[float] = None,
        scale: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Write a keyframe into an existing animation property track.

        The track must already exist (call add_widget_animation_track first).
        Provide values matching the property's track type:
          - RenderOpacity: 'value' (float)
          - ColorAndOpacity/BackgroundColor/ContentColorAndOpacity: 'color' [R,G,B,A]
          - RenderTransform: any of 'translation' [X,Y], 'rotation' (degrees), 'scale' [X,Y]

        Args:
            widget_name: Name of the Widget Blueprint.
            animation_name: Name of the animation.
            target_widget_name: Name of the animated child widget.
            property: The property whose track receives the key.
            time: Key time in seconds.
            value: Float value for RenderOpacity.
            color: [R, G, B, A] for color tracks.
            translation: [X, Y] for RenderTransform translation.
            rotation: Rotation in degrees for RenderTransform.
            scale: [X, Y] for RenderTransform scale.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "widget_name": widget_name,
                "animation_name": animation_name,
                "target_widget_name": target_widget_name,
                "property": property,
                "time": time,
            }
            if value is not None:
                params["value"] = value
            if color is not None:
                params["color"] = color
            if translation is not None:
                params["translation"] = translation
            if rotation is not None:
                params["rotation"] = rotation
            if scale is not None:
                params["scale"] = scale

            response = unreal.send_command("add_widget_animation_keyframe", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding widget animation keyframe: {e}")

    @mcp.tool()
    def create_widget_property_binding(
        ctx: Context,
        widget_name: str,
        component_name: str,
        property_name: str,
        function_name: str,
    ) -> Dict[str, Any]:
        """Bind a widget property to a Blueprint function (property binding).

        Adds an FDelegateEditorBinding to the Widget Blueprint that binds a
        widget's delegate property to a function in the blueprint that returns
        the value. The function must already exist (see create_widget_function).

        Args:
            widget_name: Name of the Widget Blueprint.
            component_name: Name of the widget component the binding is on.
            property_name: The delegate property to bind, e.g. 'ColorAndOpacityDelegate',
                'TextDelegate', 'ToolTipTextDelegate', 'VisibilityDelegate'.
            function_name: Name of the blueprint function that returns the value.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_widget_property_binding", {
                "widget_name": widget_name,
                "component_name": component_name,
                "property_name": property_name,
                "function_name": function_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating widget property binding: {e}")

    @mcp.tool()
    def set_widget_slot_size_rule(
        ctx: Context,
        widget_name: str,
        component_name: str,
        size_rule: str = "",
        fill_value: Optional[float] = None,
        width_override: Optional[float] = None,
        height_override: Optional[float] = None,
        min_desired_width: Optional[float] = None,
        min_desired_height: Optional[float] = None,
        max_desired_width: Optional[float] = None,
        max_desired_height: Optional[float] = None,
        min_aspect_ratio: Optional[float] = None,
        max_aspect_ratio: Optional[float] = None,
    ) -> Dict[str, Any]:
        """Configure slot size rules and SizeBox sizing for a widget.

        For widgets in a Horizontal/Vertical Box slot, set the ESlateSizeRule
        ('Automatic' or 'Fill') plus optional fill value. For USizeBox widgets,
        set width/height overrides, min/max desired dimensions, and aspect ratios.

        Args:
            widget_name: Name of the Widget Blueprint.
            component_name: Name of the widget component to configure.
            size_rule: 'Automatic' or 'Fill' (applies to HBox/VBox slots).
            fill_value: Fill weight when size_rule is 'Fill'.
            width_override: SizeBox width override (px).
            height_override: SizeBox height override (px).
            min_desired_width: SizeBox minimum desired width (px).
            min_desired_height: SizeBox minimum desired height (px).
            max_desired_width: SizeBox maximum desired width (px).
            max_desired_height: SizeBox maximum desired height (px).
            min_aspect_ratio: SizeBox minimum aspect ratio.
            max_aspect_ratio: SizeBox maximum aspect ratio.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "widget_name": widget_name,
                "component_name": component_name,
            }
            if size_rule:
                params["size_rule"] = size_rule
            if fill_value is not None:
                params["fill_value"] = fill_value
            if width_override is not None:
                params["width_override"] = width_override
            if height_override is not None:
                params["height_override"] = height_override
            if min_desired_width is not None:
                params["min_desired_width"] = min_desired_width
            if min_desired_height is not None:
                params["min_desired_height"] = min_desired_height
            if max_desired_width is not None:
                params["max_desired_width"] = max_desired_width
            if max_desired_height is not None:
                params["max_desired_height"] = max_desired_height
            if min_aspect_ratio is not None:
                params["min_aspect_ratio"] = min_aspect_ratio
            if max_aspect_ratio is not None:
                params["max_aspect_ratio"] = max_aspect_ratio

            response = unreal.send_command("set_widget_slot_size_rule", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting widget slot size rule: {e}")

    @mcp.tool()
    def add_widget_animation_play_node(
        ctx: Context,
        widget_name: str,
        animation_name: str,
        mode: str = "play",
        event_name: str = "",
        num_loops_to_play: Optional[int] = None,
        playback_speed: Optional[float] = None,
        start_at_time: Optional[float] = None,
        node_position: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Add a Blueprint graph node that plays/stops/pauses a widget animation.

        Playing a widget animation is a runtime operation, so this authors the
        Blueprint graph node that calls it. It creates a Call Function node in the
        Widget Blueprint's event graph targeting UUserWidget::PlayAnimation,
        StopAnimation, or PauseAnimation (selected by ``mode``), and wires the named
        animation into the node's animation input pin (via a member-variable Get node,
        falling back to a literal default object). Optionally connects the call's
        execution input to an event node so it fires from that event.

        Args:
            widget_name: Name of the Widget Blueprint.
            animation_name: Name of the widget animation to play/stop/pause.
            mode: One of 'play', 'stop', or 'pause'. Defaults to 'play'.
            event_name: Optional event name (e.g. 'Construct'); when provided, the
                event node's exec output is connected to the call node's exec input.
            num_loops_to_play: Loops for 'play' mode (0 = loop indefinitely).
            playback_speed: Playback speed multiplier for 'play' mode.
            start_at_time: Start offset in seconds for 'play' mode.
            node_position: [X, Y] graph position for the created call node.

        Returns:
            Dict with node_id, function, mode, and wiring/connection flags.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "widget_name": widget_name,
                "animation_name": animation_name,
                "mode": mode,
            }
            if event_name:
                params["event_name"] = event_name
            if num_loops_to_play is not None:
                params["num_loops_to_play"] = num_loops_to_play
            if playback_speed is not None:
                params["playback_speed"] = playback_speed
            if start_at_time is not None:
                params["start_at_time"] = start_at_time
            if node_position is not None:
                params["node_position"] = node_position

            response = unreal.send_command("add_widget_animation_play_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding widget animation play node: {e}")

    logger.info("UMG tools registered successfully")
