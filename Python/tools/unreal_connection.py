"""
Unreal Engine TCP connection layer.

Extracted from ``unreal_mcp_server.py`` so it can be shared by BOTH the stdio
MCP server and the web chat host without importing FastMCP. This module must
stay free of any ``mcp``/FastMCP dependency.

Protocol: a JSON command ``{"type": ..., "params": {...}}`` is sent over a TCP
socket to the C++ Unreal plugin (default 127.0.0.1:55557); the plugin replies
with a single JSON object and closes the connection.
"""

import json
import logging
import os
import socket
from typing import Any, Dict, List, Optional

logger = logging.getLogger("UnrealMCP")

# Configuration (overridable via environment for the bundled host).
UNREAL_HOST: str = os.environ.get("UNREAL_MCP_HOST", "127.0.0.1")
UNREAL_PORT: int = int(os.environ.get("UNREAL_MCP_PORT", "55557"))

# Optional shared-secret token for the hardened bridge handshake (Phase 4).
# When set, it is sent as part of every command so the C++ bridge can reject
# unauthenticated local processes. Empty string == legacy behaviour (no token).
# Initialised from the environment; the web host overrides it at runtime via
# set_bridge_token() after reading the C++-provided token file.
_bridge_token: str = os.environ.get("UNREAL_MCP_BRIDGE_TOKEN", "")


def set_bridge_token(token: str) -> None:
    """Set the shared-secret token sent with every bridge command."""
    global _bridge_token
    _bridge_token = token or ""


class UnrealConnection:
    """Connection to an Unreal Engine instance."""

    def __init__(self) -> None:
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

    def disconnect(self) -> None:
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
        chunks: List[bytes] = []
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
            command_obj: Dict[str, Any] = {
                "type": command,
                "params": params or {},
            }
            # Hardened-bridge handshake: include the shared secret when configured.
            if _bridge_token:
                command_obj["token"] = _bridge_token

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
                if self.socket:
                    self.socket.close()
            except Exception:
                pass
            self.socket = None
            return {"status": "error", "error": str(e)}


# Global connection state (module-level singleton, shared by all callers).
_unreal_connection: Optional[UnrealConnection] = None


def get_unreal_connection() -> Optional[UnrealConnection]:
    """Get the (singleton) connection to Unreal Engine, reconnecting if stale."""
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


def disconnect_unreal() -> None:
    """Tear down the singleton connection (used on server shutdown)."""
    global _unreal_connection
    if _unreal_connection is not None:
        _unreal_connection.disconnect()
        _unreal_connection = None
