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
    from unreal_mcp_server import get_unreal_connection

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
    ) -> Dict[str, Any]:
        """Add a function call node to a Blueprint's event graph.

        Args:
            blueprint_name: Name of the target Blueprint
            target: Target object for the function (component name or self)
            function_name: Name of the function to call
            params: Optional parameters to set on the function node
            node_position: Optional [X, Y] position in the graph
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_blueprint_function_node", {
                "blueprint_name": blueprint_name,
                "target": target,
                "function_name": function_name,
                "params": params or {},
                "node_position": node_position or [0, 0],
            })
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
    ) -> Dict[str, Any]:
        """Connect two nodes in a Blueprint's event graph.

        Args:
            blueprint_name: Name of the target Blueprint
            source_node_id: ID of the source node
            source_pin: Name of the output pin on the source node
            target_node_id: ID of the target node
            target_pin: Name of the input pin on the target node
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("connect_blueprint_nodes", {
                "blueprint_name": blueprint_name,
                "source_node_id": source_node_id,
                "source_pin": source_pin,
                "target_node_id": target_node_id,
                "target_pin": target_pin,
            })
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
            variable_type: Type (Boolean, Integer, Float, Vector, String, etc.)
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
        event_type: str = None,
    ) -> Dict[str, Any]:
        """Find nodes in a Blueprint's event graph.

        Args:
            blueprint_name: Name of the target Blueprint
            node_type: Optional type of node to find (Event, Function, Variable, etc.)
            event_type: Optional specific event type to find (BeginPlay, Tick, etc.)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("find_blueprint_nodes", {
                "blueprint_name": blueprint_name,
                "node_type": node_type,
                "event_type": event_type,
            })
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
        value: str,
    ) -> Dict[str, Any]:
        """Set a default/literal value on a node pin.

        Args:
            blueprint_name: Name of the target Blueprint
            node_id: ID of the node
            pin_name: Name of the pin to set the value on
            value: Default value as a string
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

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
    # Control-flow and data nodes (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_blueprint_control_flow_node(
        ctx: Context,
        blueprint_name: str,
        node_type: str,
        graph_name: str = "EventGraph",
        node_position: List[int] = None,
    ) -> Dict[str, Any]:
        """Add a control-flow node to a Blueprint graph.

        Args:
            blueprint_name: Name of the target Blueprint
            node_type: Type of control-flow node. Supported:
                Branch, Sequence, Delay, RetriggerableDelay, PrintString
            graph_name: Target graph name (default EventGraph, can target function graphs)
            node_position: Optional [X, Y] position in the graph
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

            response = unreal.send_command("add_blueprint_control_flow_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding control-flow node: {e}")

    @mcp.tool()
    def add_blueprint_data_node(
        ctx: Context,
        blueprint_name: str,
        node_type: str,
        graph_name: str = "EventGraph",
        node_position: List[int] = None,
        target_class: str = "",
    ) -> Dict[str, Any]:
        """Add a data/utility node to a Blueprint graph.

        Args:
            blueprint_name: Name of the target Blueprint
            node_type: Type of data node. Supported:
                MakeArray, Cast, DestroyActor, SetTimerByFunctionName,
                GetActorOfClass, GetAllActorsOfClass
            graph_name: Target graph name (default EventGraph)
            node_position: Optional [X, Y] position in the graph
            target_class: Required for Cast node - class path to cast to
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
            if target_class:
                params["target_class"] = target_class

            response = unreal.send_command("add_blueprint_data_node", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding data node: {e}")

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

    logger.info("Blueprint node tools registered successfully")
