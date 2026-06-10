"""
Blueprint Node Tools for Unreal MCP.

This module provides tools for manipulating Blueprint graph nodes and connections.
"""

import logging
from typing import Any, Dict, List, Optional

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from tools.unreal_connection import get_unreal_connection

    return get_unreal_connection()


def register_blueprint_node_tools(mcp: FastMCP):
    """Register Blueprint node manipulation tools with the MCP server."""

    @mcp.tool()
    def add_blueprint_event_node(
        ctx: Context,
        blueprint_name: str,
        event_name: str,
        node_position: List[int] = None,
    ) -> Dict[str, Any]:
        """Add an event node to a Blueprint's event graph.

        Args:
            blueprint_name: Name of the target Blueprint
            event_name: Name of the event (e.g. ReceiveBeginPlay, ReceiveTick)
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_event_node", {
                "blueprint_name": blueprint_name,
                "event_name": event_name,
                "node_position": node_position or [0, 0],
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding event node: {e}")

    @mcp.tool()
    def add_blueprint_input_action_node(
        ctx: Context,
        blueprint_name: str,
        action_name: str,
        node_position: List[int] = None,
    ) -> Dict[str, Any]:
        """Add an input action event node to a Blueprint's event graph.

        Args:
            blueprint_name: Name of the target Blueprint
            action_name: Name of the input action to respond to
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_input_action_node", {
                "blueprint_name": blueprint_name,
                "action_name": action_name,
                "node_position": node_position or [0, 0],
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding input action node: {e}")

    @mcp.tool()
    def add_blueprint_function_node(
        ctx: Context,
        blueprint_name: str,
        target: str,
        function_name: str,
        params: Dict[str, Any] = None,
        node_position: List[int] = None,
        graph_name: str = "",
    ) -> Dict[str, Any]:
        """Add a function call node to a Blueprint graph.

        Args:
            blueprint_name: Name of the target Blueprint
            target: Target for the function: a component name, "self", or a
                library class name (e.g. "KismetStringLibrary", "GameplayStatics")
                for static functions
            function_name: Name of the function to call
            params: Optional parameters to set on the function node
            node_position: Optional [X, Y] position in the graph
            graph_name: Optional graph to add the node to (e.g. a custom function
                name like "AddItem"). Defaults to the EventGraph.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            payload = {
                "blueprint_name": blueprint_name,
                "target": target,
                "function_name": function_name,
                "params": params or {},
                "node_position": node_position or [0, 0],
            }
            if graph_name:
                payload["graph_name"] = graph_name
            response = unreal.send_command("add_blueprint_function_node", payload)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding function node: {e}")

    @mcp.tool()
    def connect_blueprint_nodes(
        ctx: Context,
        blueprint_name: str,
        source_node_id: str,
        source_pin: str,
        target_node_id: str,
        target_pin: str,
        graph_name: str = "",
    ) -> Dict[str, Any]:
        """Connect two nodes in any Blueprint graph (event graph or function graphs).

        Args:
            blueprint_name: Name of the target Blueprint
            source_node_id: Node GUID or node object name (e.g. "K2Node_VariableSet_0").
                Node object names repeat across graphs (every function has its own
                "K2Node_FunctionEntry_0") — pass graph_name to disambiguate, or use GUIDs.
            source_pin: Name of the output pin on the source node
            target_node_id: Node GUID or node object name
            target_pin: Name of the input pin on the target node
            graph_name: Optional graph to scope the node lookup (e.g. "AddItem")
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            payload = {
                "blueprint_name": blueprint_name,
                "source_node_id": source_node_id,
                "source_pin": source_pin,
                "target_node_id": target_node_id,
                "target_pin": target_pin,
            }
            if graph_name:
                payload["graph_name"] = graph_name
            response = unreal.send_command("connect_blueprint_nodes", payload)
            return unwrap(response)

        except Exception as e:
            return error(f"Error connecting nodes: {e}")

    @mcp.tool()
    def add_blueprint_variable(
        ctx: Context,
        blueprint_name: str,
        variable_name: str,
        variable_type: str,
        is_exposed: bool = False,
    ) -> Dict[str, Any]:
        """Add a variable to a Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            variable_name: Name of the variable
            variable_type: Type. Supports primitives (Boolean, Integer, Int64,
                Float, Byte, String, Name, Text), common structs (Vector,
                Vector2D, Rotator, Transform, Color), any struct or enum by name
                or asset path (e.g. "S_InventoryItem" or
                "/Game/Blueprints/S_InventoryItem"), object/class refs
                ("object:StaticMesh", "class:Actor"), and ARRAYS via a trailing
                "[]" (e.g. "int[]", "/Game/Blueprints/S_InventoryItem[]").
            is_exposed: Whether to expose the variable to the editor
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_variable", {
                "blueprint_name": blueprint_name,
                "variable_name": variable_name,
                "variable_type": variable_type,
                "is_exposed": is_exposed,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding variable: {e}")

    @mcp.tool()
    def add_blueprint_get_self_component_reference(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        node_position: List[int] = None,
    ) -> Dict[str, Any]:
        """Add a node that gets a reference to a component owned by the current Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            component_name: Name of the component to get a reference to
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_get_self_component_reference", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "node_position": node_position or [0, 0],
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding self component reference node: {e}")

    @mcp.tool()
    def add_blueprint_get_component_node(
        ctx: Context,
        blueprint_name: str,
        component_name: str,
        node_position: List[int] = None,
    ) -> Dict[str, Any]:
        """Add a component getter node to a Blueprint graph."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_get_component_node", {
                "blueprint_name": blueprint_name,
                "component_name": component_name,
                "node_position": node_position or [0, 0],
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding component getter node: {e}")

    @mcp.tool()
    def add_blueprint_self_reference(
        ctx: Context,
        blueprint_name: str,
        node_position: List[int] = None,
    ) -> Dict[str, Any]:
        """Add a 'Get Self' node to a Blueprint's event graph.

        Args:
            blueprint_name: Name of the target Blueprint
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_self_reference", {
                "blueprint_name": blueprint_name,
                "node_position": node_position or [0, 0],
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding self reference node: {e}")

    @mcp.tool()
    def find_blueprint_nodes(
        ctx: Context,
        blueprint_name: str,
        node_type: str = None,
        event_name: str = None,
        graph_name: str = None,
    ) -> Dict[str, Any]:
        """List nodes in a Blueprint's graphs. All filters optional.

        Returns entries with node_id (GUID), node_name, class, graph and title —
        use these ids with connect_blueprint_nodes / set_node_pin_value.

        Args:
            blueprint_name: Name of the target Blueprint
            node_type: Optional node class filter, substring match
                (e.g. "Event", "FunctionEntry", "FunctionResult", "VariableSet", "CallFunction")
            event_name: Optional exact event name filter (e.g. "ReceiveBeginPlay")
            graph_name: Optional graph to search (default: all graphs)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            payload: Dict[str, Any] = {"blueprint_name": blueprint_name}
            if node_type:
                payload["node_type"] = node_type
            if event_name:
                payload["event_name"] = event_name
            if graph_name:
                payload["graph_name"] = graph_name
            response = unreal.send_command("find_blueprint_nodes", payload)
            return unwrap(response)

        except Exception as e:
            return error(f"Error finding nodes: {e}")

    # ------------------------------------------------------------------
    # Node maintenance (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def delete_blueprint_node(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
    ) -> Dict[str, Any]:
        """Delete a node from a Blueprint graph.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: ID of the node to delete
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("delete_blueprint_node", {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error deleting node: {e}")

    @mcp.tool()
    def set_node_pin_value(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
        pin_name: str,
        value: Any,
    ) -> Dict[str, Any]:
        """Set a default/literal value on a node pin.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: ID of the node
            pin_name: Name of the pin to set the value on
            value: Default value (string, number or bool)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            if isinstance(value, bool):
                value = "true" if value else "false"
            elif not isinstance(value, str):
                value = str(value)
            response = unreal.send_command("set_node_pin_value", {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
                "pin_name": pin_name,
                "value": value,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting node pin value: {e}")

    @mcp.tool()
    def disconnect_blueprint_node_pin(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
        pin_name: str,
    ) -> Dict[str, Any]:
        """Disconnect all links from a specific pin on a node.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: ID of the node
            pin_name: Name of the pin to disconnect
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("disconnect_blueprint_node_pin", {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
                "pin_name": pin_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error disconnecting pin: {e}")

    # ------------------------------------------------------------------
    # Generic node creation and graph utilities (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_blueprint_generic_node(
        ctx: Context,
        blueprint_name: str,
        node_type: str,
        graph_name: str = "EventGraph",
        node_position: List[int] = None,
        variable_name: str = "",
        struct_type: str = "",
        target_class: str = "",
    ) -> Dict[str, Any]:
        """Add a generic node to a Blueprint graph by type name.

        Supports control-flow, data, and utility nodes from a single unified surface.

        Args:
            blueprint_name: Name of the target Blueprint
            node_type: Type of node to create. Supported types:
                Control flow: Branch, Sequence, DoOnce, Gate, FlipFlop,
                    ForLoop, ForEachLoop, WhileLoop
                Timing: Delay, RetriggerableDelay
                Utility: PrintString, SpawnActor, DestroyActor,
                    SetTimerByFunctionName, GetAllActorsOfClass
                Variables: VariableGet, VariableSet (requires variable_name)
                Structs: MakeStruct, BreakStruct (requires struct_type — use
                    these for custom structs, NOT add_blueprint_function_node)
                Misc: MakeArray, Select, Cast (requires target_class),
                    SwitchInt, SwitchString, SwitchName
            graph_name: Target graph name (default EventGraph; pass a function
                name like "AddItem" to build inside that function)
            node_position: Optional [X, Y] position in the graph
            variable_name: Required for VariableGet/VariableSet node types
            struct_type: Required for MakeStruct/BreakStruct — struct name or
                asset path (e.g. "S_InventoryItem" or "/Game/Blueprints/S_InventoryItem")
            target_class: Required for Cast — class name or path
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "node_type": node_type,
                "graph_name": graph_name,
                "node_position": node_position or [0, 0],
            }
            if variable_name:
                params["variable_name"] = variable_name
            if struct_type:
                params["struct_type"] = struct_type
            if target_class:
                params["target_class"] = target_class

            response = unreal.send_command("add_blueprint_generic_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding generic node: {e}")

    @mcp.tool()
    def compile_blueprint_with_diagnostics(
        ctx: Context,
        blueprint_name: str,
    ) -> Dict[str, Any]:
        """Compile a Blueprint and return detailed diagnostics (errors and warnings).

        Args:
            blueprint_name: Name of the target Blueprint
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("compile_blueprint_with_diagnostics", {
                "blueprint_name": blueprint_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error compiling blueprint with diagnostics: {e}")

    @mcp.tool()
    def list_node_pins(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
    ) -> Dict[str, Any]:
        """List all pins on a Blueprint node, including connection info.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: GUID of the node to inspect
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("list_node_pins", {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing node pins: {e}")

    @mcp.tool()
    def add_blueprint_comment_node(
        ctx: Context,
        blueprint_name: str,
        comment_text: str = "",
        graph_name: str = "",
        node_position: Optional[List[float]] = None,
        comment_size: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Add a comment node to a Blueprint graph.

        Args:
            blueprint_name: Name of the target Blueprint
            comment_text: Comment text displayed on the node
            graph_name: Optional graph name; defaults to the first ubergraph
            node_position: Graph position as [X, Y]
            comment_size: Comment box size as [Width, Height]
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "comment_text": comment_text,
            }
            if graph_name:
                params["graph_name"] = graph_name
            if node_position is not None:
                params["node_position"] = node_position
            if comment_size is not None:
                params["comment_size"] = comment_size

            response = unreal.send_command("add_blueprint_comment_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding comment node: {e}")

    @mcp.tool()
    def move_blueprint_node(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
        node_position: List[float],
    ) -> Dict[str, Any]:
        """Move a Blueprint node to a new [X, Y] position in its graph.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: GUID of the node to move
            node_position: New [X, Y] position
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("move_blueprint_node", {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
                "node_position": node_position,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error moving node: {e}")

    @mcp.tool()
    def add_blueprint_reroute_node(
        ctx: Context,
        blueprint_name: str,
        graph_name: str = "",
        node_position: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Add a reroute (knot) node to a Blueprint graph.

        Args:
            blueprint_name: Name of the target Blueprint
            graph_name: Optional graph name; defaults to first ubergraph
            node_position: Graph position as [X, Y]
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"blueprint_name": blueprint_name}
            if graph_name:
                params["graph_name"] = graph_name
            if node_position is not None:
                params["node_position"] = node_position

            response = unreal.send_command("add_blueprint_reroute_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding reroute node: {e}")

    @mcp.tool()
    def duplicate_blueprint_node(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
        offset: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Duplicate a Blueprint node in its current graph.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: GUID of the node to duplicate
            offset: Optional [X, Y] offset from the source node (default [40, 40])
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
            }
            if offset is not None:
                params["offset"] = offset

            response = unreal.send_command("duplicate_blueprint_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error duplicating node: {e}")

    @mcp.tool()
    def update_blueprint_comment_node(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
        comment_text: Optional[str] = None,
        comment_size: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Update the text or size of an existing comment node.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: GUID of the comment node
            comment_text: New comment text (optional)
            comment_size: New [Width, Height] (optional)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
            }
            if comment_text is not None:
                params["comment_text"] = comment_text
            if comment_size is not None:
                params["comment_size"] = comment_size

            response = unreal.send_command("update_blueprint_comment_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error updating comment node: {e}")

    @mcp.tool()
    def add_node_dynamic_pin(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
    ) -> Dict[str, Any]:
        """Add a dynamic input pin to a node that supports it.

        Supported node types: Sequence, MakeArray, Select, Switch (Int/String/Name),
        and commutative binary operators (Add, Multiply, etc.).

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: GUID of the target node
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_node_dynamic_pin", {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding dynamic pin: {e}")

    @mcp.tool()
    def remove_node_dynamic_pin(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
        pin_name: str,
    ) -> Dict[str, Any]:
        """Remove a dynamic pin from a node that supports it.

        Supported node types: Sequence, MakeArray, Select, Switch (Int/String/Name),
        and commutative binary operators (Add, Multiply, etc.).

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: GUID of the target node
            pin_name: Name of the pin to remove
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("remove_node_dynamic_pin", {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
                "pin_name": pin_name,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing dynamic pin: {e}")

    @mcp.tool()
    def change_pin_type(
        ctx: Context,
        blueprint_name: str,
        node_id: str,
        pin_name: str,
        new_type: str,
    ) -> Dict[str, Any]:
        """Change the type of a pin on a node that supports it.

        Works on Select, MakeArray, and other nodes with type-propagated pins.
        Breaks any existing links on the pin and rebuilds the node.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: GUID of the target node
            pin_name: Name of the pin to retype
            new_type: Target type (bool, int, float, string, name, text,
                      vector, rotator, transform)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("change_pin_type", {
                "blueprint_name": blueprint_name,
                "node_id": node_id,
                "pin_name": pin_name,
                "new_type": new_type,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error changing pin type: {e}")

    # ------------------------------------------------------------------
    # Timers (backlog L341)
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_set_timer_by_function_name(
        ctx: Context,
        blueprint_name: str,
        timer_function_name: str = "",
        time: float = 0.0,
        looping: bool = False,
        next_tick: bool = False,
        graph_name: str = "",
        node_position: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Add a "Set Timer by Function Name" node to a Blueprint graph.

        Creates a UKismetSystemLibrary::K2_SetTimer node (or
        K2_SetTimerForNextTick when next_tick=True) calling a function/custom
        event on self by name.

        Args:
            blueprint_name: Name of the target Blueprint
            timer_function_name: Function/custom event name the timer invokes
            time: Timer interval in seconds (ignored when next_tick=True)
            looping: Whether the timer repeats (ignored when next_tick=True)
            next_tick: Use the "for next tick" variant instead of a timed one
            graph_name: Optional target graph name (function/macro/event graph);
                defaults to the event graph
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "timer_function_name": timer_function_name,
                "time": time,
                "looping": looping,
                "next_tick": next_tick,
            }
            if graph_name:
                params["graph_name"] = graph_name
            if node_position is not None:
                params["node_position"] = node_position

            response = unreal.send_command("add_set_timer_by_function_name", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding set timer node: {e}")

    @mcp.tool()
    def clear_timer_by_function_name(
        ctx: Context,
        blueprint_name: str,
        timer_function_name: str = "",
        graph_name: str = "",
        node_position: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Add a "Clear Timer by Function Name" node to a Blueprint graph.

        Creates a UKismetSystemLibrary::K2_ClearTimer node targeting a
        function/custom event on self by name.

        Args:
            blueprint_name: Name of the target Blueprint
            timer_function_name: Function/custom event name whose timer to clear
            graph_name: Optional target graph name; defaults to the event graph
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "timer_function_name": timer_function_name,
            }
            if graph_name:
                params["graph_name"] = graph_name
            if node_position is not None:
                params["node_position"] = node_position

            response = unreal.send_command("clear_timer_by_function_name", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding clear timer node: {e}")

    # ------------------------------------------------------------------
    # Deeper graph authoring: custom events, timelines, delegate binds
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_custom_event(
        ctx: Context,
        blueprint_name: str,
        event_name: str,
        node_position: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Add a Custom Event node to a Blueprint's event graph.

        Creates a UK2Node_CustomEvent whose CustomFunctionName is set to
        event_name, allocating its default exec/parameter pins.

        Args:
            blueprint_name: Name of the target Blueprint
            event_name: Name to assign to the custom event
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "event_name": event_name,
            }
            if node_position is not None:
                params["node_position"] = node_position

            response = unreal.send_command("add_custom_event", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding custom event: {e}")

    @mcp.tool()
    def add_timeline(
        ctx: Context,
        blueprint_name: str,
        timeline_name: str = "",
        node_position: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Add a Timeline node (and backing template) to a Blueprint.

        Creates a UTimelineTemplate on the Blueprint and a UK2Node_Timeline in
        the event graph referencing it. If timeline_name is omitted or already
        in use, a unique name is generated automatically.

        Args:
            blueprint_name: Name of the target Blueprint (must be an Actor-based
                Blueprint that supports timelines)
            timeline_name: Optional desired timeline variable name
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"blueprint_name": blueprint_name}
            if timeline_name:
                params["timeline_name"] = timeline_name
            if node_position is not None:
                params["node_position"] = node_position

            response = unreal.send_command("add_timeline", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding timeline: {e}")

    @mcp.tool()
    def add_delegate_bind_node(
        ctx: Context,
        blueprint_name: str,
        delegate_name: str,
        bind_type: str = "add",
        node_position: Optional[List[float]] = None,
    ) -> Dict[str, Any]:
        """Add an event-dispatcher/delegate bind node to a Blueprint graph.

        Creates a UK2Node_AddDelegate (bind) or, when bind_type is "assign", a
        UK2Node_AssignDelegate for the named multicast delegate/event dispatcher
        declared on the Blueprint.

        Args:
            blueprint_name: Name of the target Blueprint
            delegate_name: Name of the multicast delegate / event dispatcher
            bind_type: "add" for a plain bind node, or "assign" for a bind node
                with an attached custom event (default "add")
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "blueprint_name": blueprint_name,
                "delegate_name": delegate_name,
                "bind_type": bind_type,
            }
            if node_position is not None:
                params["node_position"] = node_position

            response = unreal.send_command("add_delegate_bind_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding delegate bind node: {e}")

    logger.info("Blueprint node tools registered successfully")
