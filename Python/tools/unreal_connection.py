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
import threading
import time
from typing import Any, Dict, List, Optional

logger = logging.getLogger("UnrealMCP")

# Configuration (overridable via environment for the bundled host).
UNREAL_HOST: str = os.environ.get("UNREAL_MCP_HOST", "127.0.0.1")
UNREAL_PORT: int = int(os.environ.get("UNREAL_MCP_PORT", "55557"))

# Timeout (seconds) for the initial TCP connect; connecting is near-instant
# when the editor is up, so this stays short.
CONNECT_TIMEOUT: float = 5.0

# Default per-command response budget (seconds). The C++ plugin executes the
# command on the game thread and replies when done, so the budget must cover
# the editor-side work, not just network latency.
DEFAULT_COMMAND_TIMEOUT: float = float(os.environ.get("UNREAL_MCP_COMMAND_TIMEOUT", "60"))

# Hard ceiling on any per-command budget, overridable by operators.
MAX_COMMAND_TIMEOUT: float = float(os.environ.get("UNREAL_MCP_MAX_COMMAND_TIMEOUT", "1800"))

# Commands known to keep the editor busy far longer than the default budget.
HEAVY_COMMAND_TIMEOUTS: Dict[str, float] = {
    "compile_blueprint": 300,
    "compile_blueprint_with_diagnostics": 300,
    "import_asset": 300,
    "import_gltf": 300,
    "import_usd": 300,
    "build_lighting": 600,
    "build_navigation": 300,
    "package_project": 1800,
    "save_all_dirty_assets": 120,
    "create_landscape": 300,
    "sculpt_landscape": 300,
    "render_sequence_mrq": 1800,
    "batch": 600,
}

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


# Cooperative abort for the command currently waiting on the editor. Commands
# are serialized by UnrealConnection._lock, so one module-level flag suffices;
# the receive poll loop checks it every <=2s. Editor-side work continues (the
# protocol has no cancel), but the caller unblocks immediately.
_abort_event = threading.Event()


def abort_current_command() -> None:
    """Make the in-flight send_command (if any) fail fast with 'aborted'."""
    _abort_event.set()


class UnrealConnection:
    """Connection to an Unreal Engine instance."""

    def __init__(self) -> None:
        self.socket: Optional[socket.socket] = None
        self.connected: bool = False
        # The singleton is shared across threads (web host offloads tool
        # calls to worker threads); commands must not interleave on the wire.
        self._lock = threading.Lock()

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
            self.socket.settimeout(CONNECT_TIMEOUT)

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

    def receive_full_response(self, sock: socket.socket, buffer_size: int = 4096,
                              timeout: float = DEFAULT_COMMAND_TIMEOUT) -> bytes:
        """Receive a complete JSON response from Unreal, handling chunked data.

        Polls in short intervals until ``timeout`` seconds have elapsed so a
        long-running editor command (compile, import, packaging...) is not
        killed by a fixed socket timeout while the editor is still working.
        """
        chunks: List[bytes] = []
        deadline = time.monotonic() + timeout
        sock.settimeout(2)
        try:
            while True:
                try:
                    chunk = sock.recv(buffer_size)
                except socket.timeout:
                    if _abort_event.is_set():
                        raise Exception("Command aborted by user")
                    if time.monotonic() >= deadline:
                        raise Exception(
                            f"No response from Unreal after {timeout:.0f}s; the editor may "
                            f"still be processing the command. Raise UNREAL_MCP_COMMAND_TIMEOUT "
                            f"or the per-command timeout if it legitimately takes longer."
                        )
                    continue

                if not chunk:
                    if not chunks:
                        raise Exception("Connection closed before receiving data")
                    raise Exception("Connection closed before the response was complete")
                chunks.append(chunk)

                data = b"".join(chunks)
                try:
                    json.loads(data.decode("utf-8"))
                except (json.JSONDecodeError, UnicodeDecodeError):
                    # Incomplete JSON: more chunks are coming.
                    continue
                logger.info(f"Received complete response ({len(data)} bytes)")
                return data
        except Exception as e:
            logger.error(f"Error during receive: {e}")
            raise

    def send_command(self, command: str, params: Optional[Dict[str, Any]] = None,
                     timeout: Optional[float] = None) -> Optional[Dict[str, Any]]:
        """Send a command to Unreal Engine and get the response.

        ``timeout`` overrides the per-command response budget; by default
        heavy commands get a higher budget from HEAVY_COMMAND_TIMEOUTS.
        """
        resolved_timeout = timeout if timeout is not None else HEAVY_COMMAND_TIMEOUTS.get(
            command, DEFAULT_COMMAND_TIMEOUT)
        resolved_timeout = min(resolved_timeout, MAX_COMMAND_TIMEOUT)

        with self._lock:
            return self._send_command_locked(command, params, resolved_timeout)

    def _send_command_locked(self, command: str, params: Optional[Dict[str, Any]],
                             timeout: float) -> Optional[Dict[str, Any]]:
        # A stale abort (set after the previous command already returned) must
        # not kill this one; _lock serializes commands so clearing here is safe.
        _abort_event.clear()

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

            response_data = self.receive_full_response(self.socket, timeout=timeout)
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
_factory_lock = threading.Lock()


def get_unreal_connection() -> Optional[UnrealConnection]:
    """Get the (singleton) connection wrapper to Unreal Engine.

    send_command() reconnects for every command (the plugin closes the socket
    after each response), so no liveness probe is needed here; the editor is
    only contacted on first creation to give callers an early, clear error
    when it is not running.
    """
    global _unreal_connection
    try:
        with _factory_lock:
            if _unreal_connection is None:
                conn = UnrealConnection()
                if not conn.connect():
                    logger.warning("Could not connect to Unreal Engine")
                    return None
                # send_command opens its own socket per command.
                conn.disconnect()
                _unreal_connection = conn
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
