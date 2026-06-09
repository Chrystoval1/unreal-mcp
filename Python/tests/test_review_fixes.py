"""Regression tests locking in the adversarial-review fixes."""

import asyncio
import json
import os
import stat
import sys

import pytest

import secret_store
from chat_orchestrator import ChatOrchestrator
from providers import schema as S
from providers.base import ToolCall, ToolSpec, TurnComplete, user_message
from secret_store import SecretStore
from tests.conftest_helpers import FakeProvider, FakeRegistry, make_turn
from tool_policy import ToolPolicy

EMPTY = {"type": "object", "properties": {}}


def _specs():
    return [ToolSpec("spawn_actor", "spawn", EMPTY, "editor")]


async def _drain(orch, provider, messages, **kw):
    out = []
    async for ev in orch.run(provider=provider, model="m", system="s", messages=messages,
                             loaded_groups=set(), policy=ToolPolicy(), **kw):
        out.append(ev)
    return out


# --------------------- orchestrator history integrity --------------------- #

async def test_abort_with_toolcalls_leaves_no_dangling_tool_use():
    reg = FakeRegistry(_specs())
    orch = ChatOrchestrator(reg)
    cancel = asyncio.Event(); cancel.set()
    provider = FakeProvider([make_turn(tool_calls=[
        ToolCall("c1", "spawn_actor", {}), ToolCall("c2", "spawn_actor", {})
    ])])
    messages = [user_message("x")]
    await _drain(orch, provider, messages, cancel=cancel)

    assistant = [m for m in messages if m["role"] == "assistant" and m.get("tool_calls")]
    tool_ids = {m["tool_call_id"] for m in messages if m["role"] == "tool"}
    for a in assistant:
        for tc in a["tool_calls"]:
            assert tc["id"] in tool_ids, "every tool_use must have a matching tool_result"
    assert reg.called == []  # nothing actually dispatched after abort


async def test_empty_assistant_turn_not_persisted():
    reg = FakeRegistry(_specs())
    orch = ChatOrchestrator(reg)
    provider = FakeProvider([make_turn(text="")])  # no text, no tools
    messages = [user_message("x")]
    await _drain(orch, provider, messages)
    empties = [m for m in messages
               if m["role"] == "assistant" and not (m.get("content") or "").strip() and not m.get("tool_calls")]
    assert empties == []


# --------------------- schema strict / map / enum --------------------- #

def test_openai_preserves_free_form_map_and_drops_strict():
    params = {
        "type": "object",
        "properties": {
            "scalar_params": {
                "anyOf": [{"type": "object", "additionalProperties": {"type": "number"}}, {"type": "null"}],
                "default": None,
            }
        },
        "required": [],
    }
    out = S.to_openai_tools([ToolSpec("set_params", "", params, "editor")])
    fn = out[0]["function"]
    assert fn["strict"] is False
    blob = json.dumps(fn["parameters"])
    assert '"additionalProperties"' in blob and '"number"' in blob  # value-schema survived


def test_openai_plain_tool_stays_strict():
    params = {"type": "object", "properties": {"name": {"type": "string"}}, "required": ["name"]}
    out = S.to_openai_tools([ToolSpec("simple", "", params, "editor")])
    assert out[0]["function"]["strict"] is True


def test_openai_optional_enum_allows_null():
    params = {"type": "object", "properties": {"mode": {"type": "string", "enum": ["a", "b"]}}, "required": []}
    out = S.openai_function_parameters(params)
    mode = out["properties"]["mode"]
    types = mode["type"] if isinstance(mode["type"], list) else [mode["type"]]
    assert "null" in types
    assert None in mode["enum"]


# --------------------- secret store permissions --------------------- #

@pytest.mark.skipif(sys.platform == "win32", reason="POSIX permission bits")
def test_master_key_created_owner_only(tmp_path, monkeypatch):
    monkeypatch.setattr(secret_store, "_usable_keyring", lambda: None)
    store = SecretStore(config_dir=tmp_path)
    store.set_key("openai", "sk-trigger-master")
    mode = stat.S_IMODE(os.stat(tmp_path / "master.key").st_mode)
    assert mode == 0o600
    smode = stat.S_IMODE(os.stat(tmp_path / "secrets.enc").st_mode)
    assert smode == 0o600
