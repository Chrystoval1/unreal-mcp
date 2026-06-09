"""Phase 2 — the secured FastAPI host: auth, keys, catalog, tools, SSE chat, abort."""

import json

import pytest
from fastapi.testclient import TestClient

import secret_store
import web.app as web_app
from chat_orchestrator import ChatOrchestrator
from secret_store import SecretStore
from tests.conftest_helpers import FakeProvider, make_turn
from tool_registry import ToolRegistry
from providers.base import ToolCall

TOKEN = "test-session-token-abcdefghijklmnop"


@pytest.fixture
def client(tmp_path, monkeypatch):
    monkeypatch.setattr(secret_store, "_usable_keyring", lambda: None)
    store = SecretStore(config_dir=tmp_path)
    registry = ToolRegistry.build()
    orch = ChatOrchestrator(registry)
    app = web_app.create_app(token=TOKEN, secret_store=store, registry=registry, orchestrator=orch)
    # base_url 127.0.0.1 so the Host header passes the loopback check.
    c = TestClient(app, base_url="http://127.0.0.1")
    c._store = store  # expose for tests
    return c


def auth():
    return {"Authorization": f"Bearer {TOKEN}"}


# ------------------------------- auth ------------------------------- #

def test_health_is_unauthenticated(client):
    r = client.get("/health")
    assert r.status_code == 200
    assert r.json()["status"] == "ok"


def test_api_requires_token(client):
    r = client.get("/api/keys")
    assert r.status_code == 401


def test_api_rejects_bad_host(client):
    r = client.get("/api/keys", headers={**auth(), "Host": "evil.example.com"})
    assert r.status_code == 403


def test_api_rejects_cross_site_origin(client):
    r = client.get("/api/keys", headers={**auth(), "Origin": "http://evil.example.com"})
    assert r.status_code == 403


def test_api_accepts_valid_token(client):
    r = client.get("/api/keys", headers=auth())
    assert r.status_code == 200


# ------------------------------- keys ------------------------------- #

def test_key_roundtrip(client):
    r = client.post("/api/keys", headers=auth(), json={"provider": "openai", "api_key": "sk-abc123"})
    assert r.status_code == 200
    assert "openai" in r.json()["providers_with_keys"]
    r2 = client.delete("/api/keys/openai", headers=auth())
    assert "openai" not in r2.json()["providers_with_keys"]


def test_set_key_unknown_provider(client):
    r = client.post("/api/keys", headers=auth(), json={"provider": "bogus", "api_key": "x"})
    assert r.status_code == 400


# ------------------------------- catalog + tools ------------------------------- #

def test_catalog(client):
    r = client.get("/api/catalog", headers=auth())
    body = r.json()
    assert body["default_provider"] == "gemini"
    keys = {p["key"] for p in body["providers"]}
    assert keys == {"gemini", "anthropic", "openai"}


def test_tool_groups_and_risk(client):
    r = client.get("/api/tools/groups", headers=auth())
    body = r.json()
    group_keys = {g["key"] for g in body["groups"]}
    assert "editor" in group_keys and "blueprint" in group_keys
    # code-exec + destructive tools surfaced
    assert body["risk"].get("execute_console_command") == "code_execution"
    assert body["risk"].get("delete_actor") == "destructive"


# ------------------------------- chat (SSE) ------------------------------- #

def _sse_events(text: str):
    events = []
    for line in text.splitlines():
        if line.startswith("data:"):
            try:
                events.append(json.loads(line[len("data:"):].strip()))
            except json.JSONDecodeError:
                pass
    return events


def test_chat_streams_events_with_injected_provider(client, monkeypatch):
    client._store.set_key("gemini", "g-key")

    fake = FakeProvider([
        make_turn(tool_calls=[ToolCall("c1", "load_tool_group", {"group": "blueprint"})]),
        make_turn(text="Done — blueprint tools are ready."),
    ])
    monkeypatch.setattr(web_app, "create_provider", lambda *a, **k: fake)

    r = client.post(
        "/api/chat",
        headers=auth(),
        json={"conversation_id": "c-1", "message": "load blueprint tools", "provider": "gemini"},
    )
    assert r.status_code == 200
    events = _sse_events(r.text)
    types = [e["type"] for e in events]
    assert "tool_result" in types
    assert "groups_loaded" in types
    assert "text" in types
    done = [e for e in events if e["type"] == "done"][-1]
    assert done["reason"] == "end_turn"


def test_chat_without_key_returns_400(client, monkeypatch):
    r = client.post(
        "/api/chat",
        headers=auth(),
        json={"conversation_id": "c-x", "message": "hi", "provider": "openai"},
    )
    assert r.status_code == 400
    assert r.json()["error"] == "no_key"


def test_abort_unknown_conversation(client):
    r = client.post("/api/abort", headers=auth(), json={"conversation_id": "nope"})
    assert r.json()["aborted"] is False


def test_chat_single_flight_returns_409(client):
    import asyncio
    client._store.set_key("gemini", "g")
    client.app.state.cancels["c-busy"] = asyncio.Event()
    r = client.post("/api/chat", headers=auth(),
                    json={"conversation_id": "c-busy", "message": "hi", "provider": "gemini"})
    assert r.status_code == 409


def test_catalog_refresh_rejects_ssrf_and_non_https(client):
    r1 = client.post("/api/catalog/refresh", headers=auth(),
                     json={"url": "http://169.254.169.254/latest/meta-data"})
    assert r1.status_code == 400
    r2 = client.post("/api/catalog/refresh", headers=auth(), json={"url": "http://example.com/x"})
    assert r2.status_code == 400  # not https


def test_catalog_refresh_inline_manifest(client):
    r = client.post("/api/catalog/refresh", headers=auth(), json={"manifest": {
        "providers": [{"key": "openai", "default_model": "gpt-x", "models": [{"id": "gpt-x", "label": "X"}]}]
    }})
    assert r.status_code == 200
