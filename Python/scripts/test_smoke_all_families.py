"""
Smoke test for the Unreal MCP command surface.

Exercises at least one representative command from every command family end-to-end
against a running editor (the UnrealMCP plugin must be loaded and its TCP server up).
Most checks are non-destructive: read-only queries plus dry-run validation of mutating
commands via the bridge's dry_run support.

Usage:
    # With the editor running and the MCP plugin loaded:
    python scripts/test_smoke_all_families.py

Exit code 0 if all probes succeed, 1 otherwise. This is intentionally dependency-free
(uses a raw socket) so it can run without the FastMCP server process.
"""

import json
import socket
import sys

HOST = "127.0.0.1"
PORT = 55557


def send(command: str, params: dict | None = None, timeout: float = 20.0) -> dict:
    """Send one command to the bridge and return the parsed JSON response."""
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    s.settimeout(timeout)
    s.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
    try:
        s.connect((HOST, PORT))
        s.sendall(json.dumps({"type": command, "params": params or {}}).encode("utf-8"))
        chunks: list[bytes] = []
        while True:
            chunk = s.recv(8192)
            if not chunk:
                break
            chunks.append(chunk)
            try:
                return json.loads(b"".join(chunks).decode("utf-8"))
            except json.JSONDecodeError:
                continue
        return json.loads(b"".join(chunks).decode("utf-8"))
    finally:
        try:
            s.close()
        except OSError:
            pass


def ok(resp: dict) -> bool:
    """A response is OK if the bridge reported success at either envelope level."""
    if resp.get("status") == "error":
        return False
    result = resp.get("result", resp)
    return result.get("success", True) is not False


# (label, command, params) — read-only or dry-run probes, one per family.
PROBES = [
    ("infra: ping", "ping", {}),
    ("infra: server info", "get_server_info", {}),
    ("editor: list actors", "get_actors_in_level", {}),
    ("editor: list assets", "list_assets", {"search_path": "/Game", "recursive": True}),
    ("editor: spawn (dry-run)", "spawn_actor", {"name": "SmokeCube", "type": "StaticMeshActor", "dry_run": True}),
    ("blueprint: dry-run create", "create_blueprint", {"name": "SmokeBP", "parent_class": "Actor", "dry_run": True}),
    ("node: dry-run timer", "add_set_timer_by_function_name", {"blueprint_name": "SmokeBP", "dry_run": True}),
    ("umg: dry-run widget", "create_umg_widget_blueprint", {"widget_name": "SmokeW", "dry_run": True}),
    ("sequencer: dry-run seq", "create_level_sequence", {"name": "SmokeSeq", "dry_run": True}),
    ("animation: list skeletal meshes", "list_skeletal_meshes", {}),
    ("fx/audio: list niagara", "list_niagara_systems", {}),
    ("gameplay: list data tables", "list_data_tables", {}),
    ("ai: list behavior trees", "list_behavior_trees", {}),
    ("project: capabilities", "get_server_info", {}),
    ("world: world partition info", "get_world_partition_info", {}),
    ("advanced: control rig (dry-run)", "create_control_rig", {"name": "SmokeCR", "package_path": "/Game", "dry_run": True}),
    ("batch dry-run", "batch", {"dry_run": True, "commands": [
        {"type": "ping", "params": {}},
        {"type": "get_actors_in_level", "params": {}},
    ]}),
]


def main() -> int:
    passed = 0
    failed = 0
    for label, command, params in PROBES:
        try:
            resp = send(command, params)
            if ok(resp):
                print(f"PASS  {label}")
                passed += 1
            else:
                print(f"FAIL  {label}: {resp}")
                failed += 1
        except Exception as exc:  # noqa: BLE001 - smoke test reports any failure
            print(f"ERROR {label}: {exc}")
            failed += 1
    print(f"\n{passed} passed, {failed} failed out of {len(PROBES)} probes")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
