"""Entry point for the in-editor MCP chat web host.

Launched by the C++ plugin (hidden child process):

    web_host.py --host 127.0.0.1 --port <P> --token-file <PATH>

The token file is a JSON object ``{"session_token": "...", "bridge_token": "..."}``
written with owner-only permissions by the plugin; the host reads it ONCE and
immediately unlinks it (§2.10). For manual/dev use, ``--token`` may be passed
directly and a random token is generated if neither is supplied.

Binds 127.0.0.1 only. Refuses to bind a non-loopback host.
"""

from __future__ import annotations

import argparse
import json
import os
import secrets
import sys
from pathlib import Path
from typing import Optional, Tuple

from log_setup import configure_logging

logger = configure_logging()

_LOCAL_HOSTS = {"127.0.0.1", "localhost", "::1"}


def _read_token_file(path: str) -> Tuple[Optional[str], Optional[str]]:
    """Read {session_token, bridge_token} from ``path``, then delete the file."""
    p = Path(path)
    try:
        raw = p.read_text(encoding="utf-8")
    except OSError as e:
        logger.error("Could not read token file %s: %s", path, e)
        return None, None
    finally:
        try:
            p.unlink()
        except OSError:
            pass
    try:
        data = json.loads(raw)
        return data.get("session_token"), data.get("bridge_token")
    except (json.JSONDecodeError, ValueError):
        # Fall back to treating the whole file as the session token.
        return raw.strip() or None, None


def main(argv: Optional[list] = None) -> int:
    parser = argparse.ArgumentParser(description="Unreal MCP chat web host")
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=0, help="0 = OS-assigned free port")
    parser.add_argument("--token", default=None, help="session token (dev only)")
    parser.add_argument("--token-file", default=None, help="path to JSON token file (read once, then deleted)")
    parser.add_argument("--print-url", action="store_true", help="print the bound URL to stdout")
    args = parser.parse_args(argv)

    # Security: loopback only.
    if args.host not in _LOCAL_HOSTS:
        logger.error("Refusing to bind non-loopback host %r", args.host)
        print(f"ERROR: refusing to bind non-loopback host {args.host!r}", file=sys.stderr)
        return 2

    session_token: Optional[str] = args.token
    bridge_token: Optional[str] = None
    if args.token_file:
        session_token, bridge_token = _read_token_file(args.token_file)
    if not session_token:
        session_token = secrets.token_urlsafe(32)
        logger.warning("No token provided; generated an ephemeral session token.")

    # Wire the hardened-bridge token (if any) into the TCP connection layer.
    if bridge_token:
        from tools.unreal_connection import set_bridge_token

        set_bridge_token(bridge_token)

    # Build the shared tool surface + orchestrator (no Unreal connection yet).
    from chat_orchestrator import ChatOrchestrator
    from secret_store import SecretStore
    from tool_registry import ToolRegistry
    from web.app import create_app

    registry = ToolRegistry.build()
    orchestrator = ChatOrchestrator(registry)
    secret_store = SecretStore()
    app = create_app(
        token=session_token,
        secret_store=secret_store,
        registry=registry,
        orchestrator=orchestrator,
    )

    import uvicorn

    config = uvicorn.Config(app, host=args.host, port=args.port, log_level="warning", access_log=False)
    server = uvicorn.Server(config)

    # uvicorn assigns the real port after startup; surface it for the C++ launcher
    # which otherwise can't know an OS-assigned port.
    import asyncio

    async def _serve() -> None:
        serve_task = asyncio.ensure_future(server.serve())
        while not server.started and not serve_task.done():
            await asyncio.sleep(0.02)
        for srv in getattr(server, "servers", []):
            for sock in srv.sockets:
                bound_port = sock.getsockname()[1]
                logger.info("Chat host listening on http://%s:%s", args.host, bound_port)
                if args.print_url:
                    print(f"http://{args.host}:{bound_port}", flush=True)
        await serve_task

    asyncio.run(_serve())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
