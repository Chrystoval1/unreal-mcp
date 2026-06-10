"""FastAPI application factory for the in-editor MCP chat host.

Endpoints (all ``/api/*`` require the session Bearer token + localhost origin):
  GET  /health                 readiness probe (unauthenticated, used by C++)
  GET  /                       the SPA (unauthenticated navigation; token gates API)
  GET  /api/catalog            static model catalog (defaults, pricing, onboarding)
  GET  /api/keys               key status (which providers have keys, storage mode)
  POST /api/keys               store a provider API key
  DEL  /api/keys/{provider}    delete a provider API key
  POST /api/keys/remove_all    "remove my data"
  GET  /api/models?provider=   live model IDs for a provider (falls back to catalog)
  POST /api/providers/test     validate a stored key with one cheap call
  GET  /api/tools/groups       tool-group metadata + counts
  POST /api/chat               stream a chat turn (SSE)
  POST /api/abort              cancel the in-flight stream for a conversation
  POST /api/catalog/refresh    merge a refreshed model manifest
"""

from __future__ import annotations

import asyncio
import ipaddress
import json
import logging
import socket
from collections import OrderedDict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, Set
from urllib.parse import urlparse

from fastapi import FastAPI, Request
from fastapi.responses import FileResponse, HTMLResponse, JSONResponse
from fastapi.staticfiles import StaticFiles
from sse_starlette.sse import EventSourceResponse

from chat_orchestrator import ChatOrchestrator
from providers import catalog
from providers.base import AuthError, ProviderError
from secret_store import SecretStore
from tool_policy import ToolPolicy, tool_risk
from tool_registry import ToolRegistry
from tools.tool_groups import describe_groups
from web.models import (
    AbortRequest,
    CatalogRefreshRequest,
    ChatRequest,
    OAuthCompleteRequest,
    SetKeyRequest,
    TestProviderRequest,
)
from web.provider_factory import KEYLESS_PROVIDERS, create_provider
from web.security import AuthMiddleware

logger = logging.getLogger("UnrealMCP")

WEB_DIST = Path(__file__).resolve().parent / "dist"

# Cap on retained conversations (each holds full history). Oldest evicted first.
MAX_CONVERSATIONS = 200


def _refresh_url_ok(url: str) -> bool:
    """Allow only https URLs that resolve to a public IP (blocks SSRF to
    loopback/link-local/private/cloud-metadata targets)."""
    try:
        parsed = urlparse(url)
    except ValueError:
        return False
    if parsed.scheme != "https" or not parsed.hostname:
        return False
    try:
        infos = socket.getaddrinfo(parsed.hostname, parsed.port or 443, proto=socket.IPPROTO_TCP)
    except socket.gaierror:
        return False
    for info in infos:
        ip = ipaddress.ip_address(info[4][0])
        if ip.is_loopback or ip.is_link_local or ip.is_private or ip.is_reserved or ip.is_multicast:
            return False
    return True

SYSTEM_PROMPT = """You are an assistant embedded in the Unreal Engine editor. You help the user build
their game by calling Unreal tools on their behalf.

Tool discovery:
- Only a small set of core tools is available by default. Hundreds more are grouped by area.
- Call `list_tool_groups` to see groups, then `load_tool_group(group)` to enable a group's tools
  for the rest of the conversation. Load a group BEFORE trying to use tools you don't see yet.

Working rules:
- Prefer querying state (e.g. listing actors/assets) before mutating.
- Compile Blueprints after editing them; save assets when done.
- Be concise. Explain what you're about to do, then do it.
- Some tools delete data or execute code; the user must confirm those in the UI. If a tool is
  blocked, tell the user how to enable/confirm it rather than retrying blindly.
"""


@dataclass
class Conversation:
    messages: list = field(default_factory=list)
    loaded_groups: Set[str] = field(default_factory=set)


def create_app(
    *,
    token: str,
    secret_store: SecretStore,
    registry: ToolRegistry,
    orchestrator: ChatOrchestrator,
) -> FastAPI:
    app = FastAPI(title="Unreal MCP Chat Host", docs_url=None, redoc_url=None, openapi_url=None)
    app.add_middleware(AuthMiddleware, token=token, protected_prefix="/api")

    app.state.secret_store = secret_store
    app.state.registry = registry
    app.state.orchestrator = orchestrator
    app.state.conversations = OrderedDict()  # type: OrderedDict[str, Conversation]
    app.state.cancels = {}  # type: Dict[str, asyncio.Event]
    app.state.oauth_pending = None  # in-flight Claude Code OAuth (PKCE) flow

    # ----------------------------- health + SPA ----------------------------- #

    @app.get("/health")
    async def health():
        return {"status": "ok", "tools": len(registry.list_specs())}

    if WEB_DIST.exists():
        app.mount("/assets", StaticFiles(directory=WEB_DIST / "assets"), name="assets")

    @app.get("/")
    async def index():
        index_html = WEB_DIST / "index.html"
        if index_html.exists():
            return FileResponse(index_html)
        return HTMLResponse(
            "<!doctype html><html><body style='font-family:sans-serif;padding:2rem'>"
            "<h2>Unreal MCP Chat host is running</h2>"
            "<p>The web UI has not been built yet (web/dist missing). "
            "Run the SPA build, or use the API directly.</p></body></html>"
        )

    # ------------------------------ catalog ------------------------------ #

    @app.get("/api/catalog")
    async def get_catalog():
        return catalog.to_public_dict()

    @app.post("/api/catalog/refresh")
    async def refresh_catalog(req: CatalogRefreshRequest):
        manifest = req.manifest
        if manifest is None and req.url:
            if not _refresh_url_ok(req.url):
                return JSONResponse(
                    {"error": "URL must be https and resolve to a public host"}, status_code=400
                )
            try:
                from web.http_client import build_async_client

                async with build_async_client(timeout=15.0) as client:
                    resp = await client.get(req.url, follow_redirects=False)
                    resp.raise_for_status()
                    manifest = resp.json()
            except Exception as e:
                return JSONResponse({"error": f"refresh failed: {e}"}, status_code=502)
        if not isinstance(manifest, dict):
            return JSONResponse({"error": "no manifest"}, status_code=400)
        catalog.apply_overrides(manifest)
        return catalog.to_public_dict()

    # ------------------------------- keys ------------------------------- #

    @app.get("/api/keys")
    async def get_keys():
        return secret_store.status()

    @app.post("/api/keys")
    async def set_key(req: SetKeyRequest):
        try:
            secret_store.set_key(req.provider, req.api_key)
        except ValueError as e:
            return JSONResponse({"error": str(e)}, status_code=400)
        return secret_store.status()

    @app.delete("/api/keys/{provider}")
    async def delete_key(provider: str):
        try:
            secret_store.delete_key(provider)
        except ValueError as e:
            return JSONResponse({"error": str(e)}, status_code=400)
        return secret_store.status()

    @app.post("/api/keys/remove_all")
    async def remove_all_keys():
        secret_store.remove_all()
        app.state.conversations.clear()  # also drop in-memory chat history
        return secret_store.status()

    # --------------------------- Claude Code OAuth --------------------------- #

    @app.get("/api/clipboard")
    async def read_clipboard():
        """Read the OS clipboard (the embedded browser can't paste with Cmd+V).
        Loopback + token-gated, so this only exposes the local user's clipboard
        to the local user."""
        import subprocess
        import sys

        try:
            if sys.platform == "darwin":
                cmd = ["pbpaste"]
            elif sys.platform.startswith("win"):
                cmd = ["powershell", "-NoProfile", "-Command", "Get-Clipboard"]
            else:
                cmd = ["xclip", "-selection", "clipboard", "-o"]
            out = subprocess.run(cmd, capture_output=True, text=True, timeout=5)
            return {"text": (out.stdout or "").strip()}
        except Exception as e:
            return JSONResponse({"text": "", "error": str(e)}, status_code=200)

    @app.get("/api/oauth/claude_code/status")
    async def oauth_status():
        from providers.claude_code_provider import is_logged_in

        return {"logged_in": is_logged_in()}

    @app.post("/api/oauth/claude_code/start")
    async def oauth_start():
        from providers import claude_code_oauth as oauth

        verifier, challenge = oauth.generate_pkce()
        state = oauth.new_state()
        app.state.oauth_pending = {"verifier": verifier, "state": state}
        return {"authorize_url": oauth.build_authorize_url(challenge, state)}

    @app.post("/api/oauth/claude_code/complete")
    async def oauth_complete(req: OAuthCompleteRequest):
        from providers import claude_code_oauth as oauth
        from providers.claude_code_provider import save_credentials

        pending = getattr(app.state, "oauth_pending", None)
        if not pending:
            return JSONResponse(
                {"ok": False, "error": "No login in progress. Start again."}, status_code=400
            )
        try:
            creds = await oauth.exchange_code(req.code, pending["verifier"], pending["state"])
            save_credentials(creds)
        except Exception as e:
            return JSONResponse({"ok": False, "error": str(e)}, status_code=200)
        app.state.oauth_pending = None
        return {"ok": True}

    @app.post("/api/oauth/claude_code/logout")
    async def oauth_logout():
        from providers.claude_code_provider import save_credentials

        try:
            save_credentials({"claudeAiOauth": {}})
        except Exception as e:
            return JSONResponse({"ok": False, "error": str(e)}, status_code=200)
        return {"ok": True}

    # ------------------------------ models ------------------------------ #

    @app.get("/api/models")
    async def get_models(provider: str):
        info = catalog.get_provider(provider)
        fallback = [m.id for m in info.models] if info else []
        api_key = secret_store.get_key(provider)
        if not api_key:
            return {"provider": provider, "models": fallback, "source": "catalog", "default": catalog.default_model(provider)}
        try:
            prov = create_provider(provider, api_key)
            live = await prov.list_models()
            models = live or fallback
            return {
                "provider": provider,
                "models": models,
                "source": "live" if live else "catalog",
                "default": catalog.default_model(provider),
            }
        except Exception as e:
            logger.warning("list_models failed for %s: %s", provider, e)
            return {"provider": provider, "models": fallback, "source": "catalog", "default": catalog.default_model(provider)}

    @app.post("/api/providers/test")
    async def test_provider(req: TestProviderRequest):
        api_key = secret_store.get_key(req.provider)
        if not api_key:
            return JSONResponse({"ok": False, "error": "No API key stored for this provider."}, status_code=400)
        model = req.model or catalog.default_model(req.provider) or ""
        try:
            prov = create_provider(req.provider, api_key)
            await prov.validate_key(model)
            return {"ok": True}
        except AuthError as e:
            return JSONResponse({"ok": False, "error": str(e), "code": "auth"}, status_code=200)
        except ProviderError as e:
            return JSONResponse({"ok": False, "error": str(e), "code": e.code}, status_code=200)
        except Exception as e:
            return JSONResponse({"ok": False, "error": str(e), "code": "unknown"}, status_code=200)

    # ------------------------------ tools ------------------------------ #

    @app.get("/api/tools/groups")
    async def tool_groups():
        specs = registry.list_specs()
        return {
            "groups": describe_groups(specs),
            "risk": {s.name: tool_risk(s.name) for s in specs if tool_risk(s.name) != "normal"},
        }

    # ------------------------------ chat (SSE) ------------------------------ #

    @app.post("/api/chat")
    async def chat(req: ChatRequest, request: Request):
        api_key = secret_store.get_key(req.provider)
        if not api_key and req.provider not in KEYLESS_PROVIDERS:
            return JSONResponse({"error": "no_key", "provider": req.provider}, status_code=400)

        model = req.model or catalog.default_model(req.provider)
        if not model:
            return JSONResponse({"error": "no_model"}, status_code=400)

        # Single-driver: refuse a concurrent stream on the same conversation.
        if req.conversation_id in app.state.cancels:
            return JSONResponse(
                {"error": "busy", "detail": "A response is already streaming for this conversation."},
                status_code=409,
            )

        conv = app.state.conversations.get(req.conversation_id)
        if conv is None or req.reset:
            conv = Conversation()
        else:
            app.state.conversations.move_to_end(req.conversation_id)  # mark recently used
        app.state.conversations[req.conversation_id] = conv
        app.state.conversations.move_to_end(req.conversation_id)
        while len(app.state.conversations) > MAX_CONVERSATIONS:
            old_id, _ = app.state.conversations.popitem(last=False)
            if old_id == req.conversation_id:
                app.state.conversations[req.conversation_id] = conv
                break

        from providers.base import user_message

        conv.messages.append(user_message(req.message))

        policy = ToolPolicy(
            code_execution_enabled=req.code_execution_enabled,
            allow_destructive=req.allow_destructive,
            approved_tools=set(req.approved_tools),
        )
        cancel = asyncio.Event()
        app.state.cancels[req.conversation_id] = cancel

        try:
            provider = create_provider(req.provider, api_key or "")
        except Exception as e:
            return JSONResponse({"error": f"provider_init: {e}"}, status_code=500)

        system = req.system or SYSTEM_PROMPT

        async def event_gen():
            try:
                async for ev in orchestrator.run(
                    provider=provider,
                    model=model,
                    system=system,
                    messages=conv.messages,
                    loaded_groups=conv.loaded_groups,
                    policy=policy,
                    cancel=cancel,
                ):
                    if await request.is_disconnected():
                        cancel.set()
                    yield {"data": json.dumps(ev.to_dict())}
            except asyncio.CancelledError:
                cancel.set()
                raise
            finally:
                # Identity-safe: only remove our own cancel entry, never a newer
                # stream's that may have replaced it.
                if app.state.cancels.get(req.conversation_id) is cancel:
                    app.state.cancels.pop(req.conversation_id, None)

        return EventSourceResponse(event_gen())

    @app.post("/api/abort")
    async def abort(req: AbortRequest):
        ev = app.state.cancels.get(req.conversation_id)
        if ev is not None:
            ev.set()
            # The orchestrator only sees the cancel event BETWEEN tool calls;
            # also unblock a command currently waiting on the editor (it can
            # hold the connection for minutes on heavy commands).
            from tools.unreal_connection import abort_current_command

            abort_current_command()
            return {"aborted": True}
        return {"aborted": False}

    return app
