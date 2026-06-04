"""
Unreal Engine MCP Server

A simple MCP server for interacting with Unreal Engine.
"""

import json
import logging
import socket
import sys
from contextlib import asynccontextmanager
from typing import Any, AsyncIterator, Dict, Optional

from mcp.server.fastmcp import FastMCP

# Configure logging with more detailed format
logging.basicConfig(
    level=logging.DEBUG,
    format="%(asctime)s - %(name)s - %(levelname)s - [%(filename)s:%(lineno)d] - %(message)s",
    handlers=[
        logging.FileHandler("unreal_mcp.log"),
    ],
)
logger = logging.getLogger("UnrealMCP")

# Configuration
UNREAL_HOST = "127.0.0.1"
UNREAL_PORT = 55557


class UnrealConnection:
    """Connection to an Unreal Engine instance."""

    def __init__(self):
        self.socket: Optional[socket.socket] = None
        self.connected: bool = False

    def connect(self) -> bool:
        """Connect to the Unreal Engine instance."""
        try:
            if self.socket:
                try:
                    self.socket.close()
                except Exception:
                    pass
                self.socket = None

            logger.info(f"Connecting to Unreal at {UNREAL_HOST}:{UNREAL_PORT}...")
            self.socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            self.socket.settimeout(15)

            self.socket.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
            self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_KEEPALIVE, 1)
            self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 65536)
            self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_SNDBUF, 65536)

            self.socket.connect((UNREAL_HOST, UNREAL_PORT))
            self.connected = True
            logger.info("Connected to Unreal Engine")
            return True

        except Exception as e:
            logger.error(f"Failed to connect to Unreal: {e}")
            self.connected = False
            return False

    def disconnect(self):
        """Disconnect from the Unreal Engine instance."""
        if self.socket:
            try:
                self.socket.close()
            except Exception:
                pass
        self.socket = None
        self.connected = False

    def receive_full_response(self, sock: socket.socket, buffer_size: int = 4096) -> bytes:
        """Receive a complete response from Unreal, handling chunked data."""
        chunks: list[bytes] = []
        sock.settimeout(15)
        try:
            while True:
                chunk = sock.recv(buffer_size)
                if not chunk:
                    if not chunks:
                        raise Exception("Connection closed before receiving data")
                    break
                chunks.append(chunk)

                data = b"".join(chunks)
                try:
                    json.loads(data.decode("utf-8"))
                    logger.info(f"Received complete response ({len(data)} bytes)")
                    return data
                except json.JSONDecodeError:
                    continue
                except Exception as e:
                    logger.warning(f"Error processing response chunk: {e}")
                    continue
        except socket.timeout:
            logger.warning("Socket timeout during receive")
            if chunks:
                data = b"".join(chunks)
                try:
                    json.loads(data.decode("utf-8"))
                    logger.info(f"Using partial response after timeout ({len(data)} bytes)")
                    return data
                except Exception:
                    pass
            raise Exception("Timeout receiving Unreal response")
        except Exception as e:
            logger.error(f"Error during receive: {e}")
            raise

    def send_command(self, command: str, params: Optional[Dict[str, Any]] = None) -> Optional[Dict[str, Any]]:
        """Send a command to Unreal Engine and get the response."""
        # Always reconnect for each command (Unreal closes connection after each)
        if self.socket:
            try:
                self.socket.close()
            except Exception:
                pass
            self.socket = None
            self.connected = False

        if not self.connect():
            logger.error("Failed to connect to Unreal Engine for command")
            return None

        try:
            command_obj = {
                "type": command,
                "params": params or {},
            }

            command_json = json.dumps(command_obj)
            logger.info(f"Sending command: {command_json}")
            self.socket.sendall(command_json.encode("utf-8"))

            response_data = self.receive_full_response(self.socket)
            response = json.loads(response_data.decode("utf-8"))

            logger.info(f"Complete response from Unreal: {response}")

            # Normalize error formats
            if response.get("status") == "error":
                error_message = response.get("error") or response.get("message", "Unknown Unreal error")
                if "error" not in response:
                    response["error"] = error_message
            elif response.get("success") is False:
                error_message = response.get("error") or response.get("message", "Unknown Unreal error")
                response = {"status": "error", "error": error_message}

            # Always close (Unreal closes on its side anyway)
            try:
                self.socket.close()
            except Exception:
                pass
            self.socket = None
            self.connected = False

            return response

        except Exception as e:
            logger.error(f"Error sending command: {e}")
            self.connected = False
            try:
                self.socket.close()
            except Exception:
                pass
            self.socket = None
            return {"status": "error", "error": str(e)}


# Global connection state
_unreal_connection: Optional[UnrealConnection] = None


def get_unreal_connection() -> Optional[UnrealConnection]:
    """Get the connection to Unreal Engine."""
    global _unreal_connection
    try:
        if _unreal_connection is None:
            _unreal_connection = UnrealConnection()
            if not _unreal_connection.connect():
                logger.warning("Could not connect to Unreal Engine")
                _unreal_connection = None
        else:
            try:
                _unreal_connection.socket.sendall(b"\x00")
            except Exception as e:
                logger.warning(f"Existing connection failed: {e}")
                _unreal_connection.disconnect()
                _unreal_connection = None
                _unreal_connection = UnrealConnection()
                if not _unreal_connection.connect():
                    logger.warning("Could not reconnect to Unreal Engine")
                    _unreal_connection = None
                else:
                    logger.info("Successfully reconnected to Unreal Engine")

        return _unreal_connection
    except Exception as e:
        logger.error(f"Error getting Unreal connection: {e}")
        return None


@asynccontextmanager
async def server_lifespan(server: FastMCP) -> AsyncIterator[Dict[str, Any]]:
    """Handle server startup and shutdown."""
    global _unreal_connection
    logger.info("UnrealMCP server starting up")
    try:
        _unreal_connection = get_unreal_connection()
        if _unreal_connection:
            logger.info("Connected to Unreal Engine on startup")
        else:
            logger.warning("Could not connect to Unreal Engine on startup")
    except Exception as e:
        logger.error(f"Error connecting to Unreal Engine on startup: {e}")
        _unreal_connection = None

    try:
        yield {}
    finally:
        if _unreal_connection:
            _unreal_connection.disconnect()
            _unreal_connection = None
        logger.info("Unreal MCP server shut down")


# Initialize server
mcp = FastMCP(
    "UnrealMCP",
    description="Unreal Engine integration via Model Context Protocol",
    lifespan=server_lifespan,
)

# Import and register tools
from tools.editor_tools import register_editor_tools
from tools.blueprint_tools import register_blueprint_tools
from tools.node_tools import register_blueprint_node_tools
from tools.project_tools import register_project_tools
from tools.umg_tools import register_umg_tools
from tools.sequencer_tools import register_sequencer_tools
from tools.animation_tools import register_animation_tools
from tools.gameplay_data_tools import register_gameplay_data_tools
from tools.ai_tools import register_ai_tools
from tools.fx_audio_tools import register_fx_audio_tools
from tools.world_tools import register_world_tools
from tools.advanced_tools import register_advanced_tools

register_editor_tools(mcp)
register_blueprint_tools(mcp)
register_blueprint_node_tools(mcp)
register_project_tools(mcp)
register_umg_tools(mcp)
register_sequencer_tools(mcp)
register_animation_tools(mcp)
register_gameplay_data_tools(mcp)
register_ai_tools(mcp)
register_fx_audio_tools(mcp)
register_world_tools(mcp)
register_advanced_tools(mcp)


@mcp.prompt()
def info():
    """Information about available Unreal MCP tools and best practices."""
    return """
    # Unreal MCP Server - Tool Reference

    ## Capability Introspection
    - `get_capabilities()` - List all supported commands, categories, and version info

    ## Editor Tools

    ### Actor Management
    - `get_actors_in_level()` - List all actors in current level
    - `find_actors_by_name(pattern)` - Find actors by name pattern
    - `find_actors_by_class(class_name)` - Find actors by class
    - `find_actors_by_tag(tag)` - Find actors by tag
    - `spawn_actor(name, type, location, rotation, scale, static_mesh, class_path)` - Create actors
      Supported types: Actor, StaticMeshActor, PointLight, SpotLight,
      DirectionalLight, CameraActor, CineCameraActor, SkyLight,
      ExponentialHeightFog, SkyAtmosphere, DecalActor, PostProcessVolume.
      Also accepts any class path (e.g. /Script/Engine.TriggerBox).
    - `delete_actor(name)` - Remove actors
    - `set_actor_transform(name, location, rotation, scale)` - Modify actor transform
    - `get_actor_properties(name)` - Get actor properties
    - `set_actor_property(name, property_name, property_value)` - Set a property
    - `set_actor_label(name, label)` - Set display label
    - `set_actor_folder(name, folder_path)` - Set World Outliner folder
    - `set_actor_tags(name, tags)` - Set actor tags

    ### Viewport and Screenshots
    - `focus_viewport(target, location, distance, orientation)` - Focus viewport
    - `take_screenshot(filepath)` - Capture viewport to PNG

    ### Level Operations
    - `open_level(level_path)` - Open a level
    - `save_current_level()` - Save the current level
    - `create_level(level_path, template)` - Create a new level

    ### Runtime Control
    - `start_pie()` - Start Play-In-Editor
    - `stop_pie()` - Stop Play-In-Editor
    - `execute_console_command(command)` - Execute a console command

    ## Asset Management
    - `list_assets(search_path, class_name, recursive, include_engine_assets)` - List assets
    - `inspect_asset(asset_path)` - Inspect asset metadata and dependencies
    - `import_asset(source_filename, destination_path, destination_name, replace_existing)` - Import assets
    - `rename_asset(asset_path, new_name)` - Rename an asset
    - `delete_asset(asset_path)` - Delete an asset
    - `save_asset(asset_path)` - Save a single asset
    - `save_all_dirty_assets()` - Save all modified assets
    - `duplicate_asset(source_path, destination_path, destination_name)` - Duplicate an asset

    ## Material Tools
    - `get_available_materials(search_path, include_engine_materials)` - List materials
    - `create_material_instance(source_material_path, destination_path, destination_name)` - Create MI
    - `set_material_instance_parameter(material_instance_path, parameter_name, parameter_type, value, texture_path)` - Set MI param
    - `apply_material_to_actor(actor_name, material_path, material_slot, component_name)` - Apply material

    ## Blueprint Management
    - `create_blueprint(name, parent_class)` - Create new Blueprint
    - `compile_blueprint(blueprint_name)` - Compile Blueprint
    - `add_component_to_blueprint(blueprint_name, component_type, component_name, ...)` - Add component
    - `set_static_mesh_properties(blueprint_name, component_name, static_mesh)` - Set mesh
    - `set_component_property(blueprint_name, component_name, property_name, property_value)` - Set component property
    - `set_physics_properties(blueprint_name, component_name, ...)` - Configure physics
    - `set_blueprint_property(blueprint_name, property_name, property_value)` - Set CDO property
    - `set_blueprint_class_property(blueprint_name, property_name, class_path)` - Set class ref property
    - `attach_blueprint_component(blueprint_name, component_name, parent_component_name)` - Reparent component
    - `apply_material_to_blueprint(blueprint_name, component_name, material_path, material_slot)` - Apply material
    - `read_blueprint_content(blueprint_path, ...)` - Inspect Blueprint structure
    - `analyze_blueprint_graph(blueprint_path, graph_name, ...)` - Analyze graph
    - `get_blueprint_variable_details(blueprint_path, variable_name)` - Get variable info
    - `get_blueprint_function_details(blueprint_path, function_name, include_graph)` - Get function info
    - `create_blueprint_function(blueprint_name, function_name, inputs, outputs)` - Create function
    - `delete_blueprint_function(blueprint_name, function_name)` - Delete function
    - `rename_blueprint_function(blueprint_name, old_name, new_name)` - Rename function
    - `set_blueprint_variable_properties(blueprint_name, variable_name, ...)` - Set variable metadata
    - `spawn_blueprint_actor(blueprint_name, actor_name, location, rotation)` - Spawn BP actor

    ## Blueprint Node Tools
    - `add_blueprint_event_node(blueprint_name, event_name, node_position)` - Add event node
    - `add_blueprint_input_action_node(blueprint_name, action_name, node_position)` - Add input node
    - `add_blueprint_function_node(blueprint_name, target, function_name, params, node_position)` - Add function call
    - `connect_blueprint_nodes(blueprint_name, source_node_id, source_pin, target_node_id, target_pin)` - Connect nodes
    - `add_blueprint_variable(blueprint_name, variable_name, variable_type, is_exposed)` - Add variable
    - `add_blueprint_get_self_component_reference(blueprint_name, component_name, node_position)` - Component ref
    - `add_blueprint_get_component_node(blueprint_name, component_name, node_position)` - Component getter
    - `add_blueprint_self_reference(blueprint_name, node_position)` - Get Self node
    - `find_blueprint_nodes(blueprint_name, node_type, event_type)` - Find nodes
    - `delete_blueprint_node(blueprint_name, node_id)` - Delete a node
    - `set_node_pin_value(blueprint_name, node_id, pin_name, value)` - Set pin default value
    - `disconnect_blueprint_node_pin(blueprint_name, node_id, pin_name)` - Disconnect a pin

    ## UMG (Widget) Tools
    - `create_umg_widget_blueprint(widget_name, parent_class, path)` - Create widget BP
    - `add_text_block_to_widget(widget_name, text_block_name, text, ...)` - Add text
    - `add_button_to_widget(widget_name, button_name, text, ...)` - Add button
    - `bind_widget_event(widget_name, widget_component_name, event_name, function_name)` - Bind event
    - `add_widget_to_viewport(widget_name, z_order)` - Show widget
    - `set_text_block_binding(widget_name, text_block_name, binding_property, binding_type)` - Bind text

    ## Project Tools
    - `create_input_mapping(action_name, key, input_type)` - Create input mapping
    - `setup_enhanced_input()` - Create default Enhanced Input assets

    ## Response Format
    All tools return a consistent format:
    - Success: `{"success": true, "message": "...", ...data}`
    - Error: `{"success": false, "error": "..."}`
    - List tools: return `[]` on error

    ## Best Practices
    - Use `get_capabilities()` to discover available tools
    - Compile Blueprints after modifications
    - Use unique names for actors
    - Check response success before proceeding
    - Use `save_asset()` or `save_all_dirty_assets()` to persist changes
    """


# Run the server
if __name__ == "__main__":
    logger.info("Starting MCP server with stdio transport")
    mcp.run(transport="stdio")
