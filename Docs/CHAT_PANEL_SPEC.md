# In-Editor Multi-Provider MCP Chat Panel — Implementation Spec

**Project:** `unreal-mcp` · **Target:** Fab-distributed UE 5.5 (then 5.6) **editor** code plugin, usable by non-technical end users, cross-platform (Win64/Mac/Linux editor).
**Status:** Architecture locked after adversarial review. This is the build spec.

> Goal: an **in-editor side chat panel** where a non-technical user chats with an LLM
> (Claude / OpenAI / Gemini) and the LLM directly drives the Unreal MCP tools — with **no CLI**.

---

## ⚠️ Four decisions overruled by verified findings (compliance / security / feasibility)

1. **Tool count is 296, not 73** (`grep -rc "@mcp.tool" Python/tools/`). Serializing 296 schemas per
   LLM turn is infeasible (OpenAI ~128-tool cap; 50k–150k input tokens/turn). →
   **Dynamic tool-group loading is mandatory** (§2.8): a small always-on core + a `load_tool_group`
   meta-tool the model calls on demand. Never serialize all 296.

2. **Claude subscription / OAuth is PROHIBITED and DROPPED from v1.** Anthropic Consumer Terms
   (Feb 2026) forbid using Free/Pro/Max OAuth tokens — *including via the Agent SDK* — in any other
   product. Reading `~/.claude` tokens to drive a redistributed Fab product is the prohibited act,
   regardless of user consent. → **v1 is API-key-only for all three providers** (§2.5).
   Branding: "Claude" / "Powered by Claude", never "Claude Code".

3. **The existing TCP 55557 bridge is the real RCE door and is currently unauthenticated.**
   `Host` defaults to `127.0.0.1` but is `EditAnywhere` (settable to `0.0.0.0`); `bAutoStartServer=true`;
   single-client blocking accept loop; no token. → Harden **both** doors (§2.7).

4. **Two shipped tools are arbitrary code execution by design** — `execute_console_command`
   (`editor_tools.py:1195`) and `create_cpp_class` (`project_tools.py:720`). LLM-driven, these are
   local code execution. → Code-execution tier: typed-acknowledge confirm + global master toggle
   shipped **OFF** (§2.7, §5).

---

## 0. Verified facts

| Fact | Source |
|---|---|
| **296** `@mcp.tool` decorators across 12 modules (editor 90, blueprint 44, node 28, umg 21, project 20, world 17, animation 17, sequencer 16, gameplay-data 15, fx-audio 13, ai 8, advanced 7) | `Python/tools/*.py` |
| Tools import via `from unreal_mcp_server import get_unreal_connection`, centralized in a per-module `_get_connection()` helper | `Python/tools/editor_tools.py:18-22` etc. |
| `UnrealConnection` (L31-174) + `_unreal_connection` + `get_unreal_connection` (L179-205) live in the entry file | `Python/unreal_mcp_server.py` |
| Registration = 12 imports + 12 calls (L240-264); entry runs `mcp.run(transport="stdio")` (L391) | same |
| Logging is `level=logging.DEBUG`, `FileHandler("unreal_mcp.log")` — logs full commands/responses (secret-leak risk) | `unreal_mcp_server.py:17-23` |
| FastMCP reuse API: `mcp._tool_manager.list_tools()` → `.name/.description/.parameters(JSON Schema, ctx excluded)/.fn/.context_kwarg/.is_async`; `await mcp.call_tool(name, args)` injects ctx, returns `[TextContent(text=json)]` | probed, mcp==1.5.0 |
| Tool→group derivable from `t.fn.__module__` (`tools.editor_tools`, …) | probed |
| `Python/` is at repo root, outside the plugin; `mcp.json` launches `uv --directory <repo>/Python run unreal_mcp_server.py` (placeholder path) | `mcp.json` |
| Build.cs already has `Networking`,`Sockets` (Public) and `Projects` (Private) — only `WebBrowser` is new | `UnrealMCP.Build.cs` |
| TCP bind `Host`/`Port` 55557, `bAutoStartServer=true`, Host settable to 0.0.0.0; accept loop single-client/blocking | `UnrealMCPSettings.*`, `MCPServerRunnable.cpp:43-103,177-255` |
| Sibling plugin `ProceduralWeaponAnim` in same project (exclude from package) | `MCPGameProject/Plugins/` |
| Dev venv = Python 3.12.13; `pyproject requires-python=">=3.10"` | `pyvenv.cfg`, `pyproject.toml` |

---

## 1. Architecture

```
┌──────────────── UNREAL EDITOR (5.5/5.6, editor-only) ────────────────┐
│  C++ Module UnrealMCP (existing)        Dockable Nomad Tab "MCP Chat"  │
│   • FUnrealMCPModule::StartupModule      ┌────────────────────────┐    │
│      RegisterNomadTabSpawner ───────────▶│ SWebBrowser (CEF)      │    │
│   • FPythonHostManager (NEW)             │  http://127.0.0.1:PORT │    │
│   • FMcpChatBridge (UObject, NEW)        └────────────────────────┘    │
│      getSessionToken() (pull handshake)  FALLBACK: SMcpChatStatus +    │
│                                          "Open in browser" (LaunchURL) │
│        │ CreateProc (hidden)              ▲ TCP 127.0.0.1:55557         │
└────────┼──────────────────────────────────┼──── (HARDENED: token+gate) ┘
         ▼                                    │
┌──── PLUGIN-OWNED PYTHON HOST (bundled cp312, NEW process) ───┐  ┌──────────────┐
│ Python/web_host.py — FastAPI 127.0.0.1:PORT (port-0 alloc)   │  │ UUnrealMCP   │
│ middleware: Bearer token + Host + Origin/Sec-Fetch          │  │ Bridge       │
│ GET /health · GET / (web/dist SPA, offline)                 │  │ RouteCommand │
│ POST /api/chat (SSE) · /api/providers/test · /api/keys      │  │ → 12 handlers│
│ /api/models · /api/tools/groups · /api/tools/load           │  │  (296 tools) │
│ /api/abort · /api/catalog/refresh                           │  └──────▲───────┘
│ ┌─────────────────────────────────────────────────────────┐│         │ dispatch
│ │ ChatOrchestrator (agentic loop, max-turn + budget + abort)││  (gated: PIE/busy,
│ │  ToolGatekeeper (group routing + meta-tool)              ││   single-driver lock)
│ │  Provider ABC ─ Anthropic / OpenAI / Gemini adapters    ││         │
│ │  ToolRegistry (SHARED with stdio, FastMCP introspection)─┼┼─────────┘
│ │  SecretStore (keyring + Fernet; OS-protected master key) ││
│ └─────────────────────────────────────────────────────────┘│
└──────────────────────────┬───────────────────────────────────┘
        HTTPS (key server-side only; proxy/CA-aware httpx)
   ┌─────────────┬───────────────┬────────────────┐
   │ Anthropic   │ OpenAI        │ Gemini          │
   └─────────────┴───────────────┴────────────────┘
┌───────────────────────────────────────────────────────────┐
│ Python/unreal_mcp_server.py (UNCHANGED stdio entry) imports │
│  the SAME ToolRegistry → Claude Desktop/Cursor unaffected.  │
└───────────────────────────────────────────────────────────┘
```

### Data flow (first message)
1. Window ▸ MCP Chat → nomad tab.
2. `FPythonHostManager` binds port 0 (free port), generates a ≥32-byte session token, writes it to a
   `0600` temp file, `CreateProc` launches `web_host.py --host 127.0.0.1 --port P --token-file PATH`;
   host reads then **unlinks** the file.
3. C++ polls `GET /health` (≤15s, mapped failure states §5.1). On ready, `SWebBrowser` → `http://127.0.0.1:P/`.
4. **Token handshake is PULL:** SPA bootstrap calls `window.ue.mcpBridge.getSessionToken()` before any
   fetch; if `window.ue` missing, falls back to a C++-injected JS variable. No request fires without a token.
5. SPA `GET /api/keys`; no key → onboarding (§5).
6. Prompt → `POST /api/chat` (SSE). `ToolGatekeeper` exposes core tools + only loaded groups (never 296).
7. tool_use → canonical `ToolCall` → dispatch gate (editor state) → hardened TCP → handler → `ToolResult`
   → back to LLM. Code-exec-tier tools require typed-ack confirm first.
8. SSE streams text + tool chips + turn/cost meter + abort.

---

## 2. Key decisions

- **2.1 Reuse vs custom → custom lean FastAPI host.** LibreChat (Mongo+Meili+Node) / AnythingLLM
  (Electron, CLI-launched MCP) are unshippable inside an embedded `SWebBrowser`; others copyleft.
  `fastapi`+`uvicorn` already deps; the 296-tool surface already exists. Borrow components, not platforms.
- **2.2 Web embed → built-in engine `WebBrowser`/`SWebBrowser` in a nomad tab + native-Slate + system-browser fallback.**
  CEF is reliable in the **editor** on all three OSes for 5.5/5.6 (severe Linux CEF breakage is
  packaged-builds only). Use `SWebBrowser` (UMG `UWebBrowser` lacks `ExecuteJavascript`/`BindUObject`).
  All chat/tool traffic over HTTP/SSE; `window.ue` used **only** for token handshake (dual path; if both
  fail → system browser with loopback handshake, never silent 401-loop).
- **2.3 Python bundling → pre-built per-platform cp312 `--onedir` tree (uv + python-build-standalone), no first-run pip, no `--onefile`.**
  Pin cp312 (matches dev/test). macOS: deep-sign every Mach-O (interpreter + every `.so`) + notarize +
  staple. Checksummed CDN "repair" download = recovery only.
- **2.4 Provider abstraction → one canonical tool spec + `Provider` ABC + 3 adapters + one StreamEvent union.**
  Serializers: Anthropic `parameters→input_schema`; OpenAI Responses `{type:function,name,description,parameters,strict:true}`+`additionalProperties:false`;
  Gemini `FunctionDeclaration` (OpenAPI subset sanitizer, no `oneOf`/`allOf`; disable auto function calling).
  Normalize calls→`ToolCall{id,name,args}` (OpenAI args are a JSON string → `json.loads`), results→`ToolResult{id,output}`.
  OpenAI strict is lossy → nullable-aware strict rewriter + golden ≥30-tool call test.
  Config-driven catalog + `/api/catalog/refresh`; unknown model IDs degrade, never hard-fail.
  Onboarding default = **Gemini Flash (free tier)**.
- **2.5 Provider auth → API-key-only, all three. No subscription/OAuth in v1** (see banner #2).
- **2.6 Secret storage → `keyring` (OS keychain) + guaranteed Fernet fallback; master key OS-protected
  (keychain / DPAPI / 0600 last resort), never beside ciphertext, never `keyrings.alt` plaintext.**
  Full Linux error coverage (`KeyringError`, `SecretStorageError`, locked-collection). Keys live only in
  the Python process, never sent to the browser.
- **2.7 Host security → defend BOTH doors.** FastAPI: bind 127.0.0.1 only, refuse 0.0.0.0, reject bad
  `Host`, require `Bearer` on every request incl. SSE, validate `Origin`/`Sec-Fetch-Site`. TCP bridge:
  add optional shared-secret handshake (token via temp-file channel; legacy stdio unchanged if unset, but
  panel default sets a token), warn on 0.0.0.0, document `bAutoStartServer`. Code-exec tier = typed-ack +
  master toggle OFF. Logging INFO + secret-scrub filter.
- **2.8 Tool scaling → tool groups + meta-tool dynamic loading.** ~12 groups aligned to modules; each
  turn exposes ~10–20 always-on core tools + `list_tool_groups`/`load_tool_group(name)` + already-loaded
  groups. Optional embedding-RAG retrieval behind a flag (v2).
- **2.9 Editor-state gate + single-driver lock.** Before mutating tools, check PIE
  (`GEditor->IsPlaySessionInProgress`/`PlayWorld`), compile/cook, modal windows → structured "editor busy".
  Single active driver (panel acquires session lock; stdio client conflict surfaced). Multiplex = v2.
- **2.10 Cross-platform token handoff → 0600 temp file, read-once-then-unlink** (not POSIX FD passing).
- **2.11 Conversation/cost controls → max_turns (default 12) + token budget + live meter + abort kill-switch
  + same-tool-loop breaker.**

---

## 3. Phase 0 — Shared tool-registry refactor (keep stdio green)

**Add:** `Python/tools/unreal_connection.py` (extract `UnrealConnection` + `UNREAL_HOST/PORT` + singleton +
`get_unreal_connection`; **no FastMCP import**); `Python/tools/registry.py` (`register_all_tools(mcp)` =
the 12 calls); `Python/secret_store.py` (stub, real in Phase 2); `Python/log_setup.py` (INFO + scrub filter).
**Change:** `unreal_mcp_server.py` to import from the two new modules + use scrubbing logging, keep
`mcp.run(transport="stdio")`. Repoint each `tools/*.py` `_get_connection` import to `tools.unreal_connection`.
**DoD:** stdio still drives all 296 tools; pytest registers all 12 modules against a dummy FastMCP, no
circular import; `response.py` envelope untouched.

## 3.5 Phase 0.5 — Relocate Python into the plugin
Move `Python/` → `MCPGameProject/Plugins/UnrealMCP/Python/` (keep `tools.*` top-level package); update
`mcp.json` + docs; host sets CWD/PYTHONPATH to plugin `Python/`; verify stdio from new path.

## 4. Phases 1–5
See the BUILD ORDER below; each phase has DoD in the task list (Tasks #1–#6).

---

## 5. Onboarding (first-time non-technical Fab user)
1. Install from Fab → **prebuilt binaries, no compile step** (source/compile path is dev-only).
2. Window ▸ MCP Chat → "Starting…" while `/health` polls; CEF fail → native fallback + "Open in browser".
3. First-run welcome: provider cards **Gemini (recommended, free tier) / Claude / OpenAI**, each with
   "Paste API key" + "Get a key here →". **No Claude-subscription option.**
4. "Test connection" → one cheap call → green/plain-language error.
5. Key stored via `SecretStore`; UI shows storage mode (keychain / encrypted file).
6. Model dropdown per provider; unknown IDs degrade gracefully.
7. First message streams tokens + tool chips + active groups + cost meter + Abort. Delete = one-click
   confirm; code-exec = typed-ack confirm, OFF by default.
8. One-time privacy notice (what's sent, keys stay local, provider opt-out links).

### 5.1 Failure-state catalog
Port in use → auto-retry next port. Host won't start / AV killed → AV allow-list guide + retry + status
panel. Offline → "providers need internet". Proxy → proxy/CA config UI. Invalid model → force re-pick.
Rate limit/402 → billing link + backoff. Another MCP client connected → "close it". Keychain prompt loop →
"switch to encrypted file".

---

## 6. Top risks (see task descriptions for the full 26-row table)
296-tool overflow (→ groups), Claude-OAuth ToS (→ dropped), unauth TCP bridge (→ token+gate), LLM code-exec
(→ typed-ack+OFF), first-open compile fails for non-devs (→ prebuilt binaries per engine version), macOS
nested-`.so` notarization, Windows SmartScreen/EDR, pydantic-core ABI (→ pin cp312), token-injection race
(→ pull handshake), `window.ue` fragility (→ dual path + browser fallback), OpenAI strict schema rewrite,
secret leakage (→ INFO+scrub, keys server-side), bridge concurrency (→ single-driver), PIE/compile races
(→ editor-state gate), runaway loop bill-shock (→ caps+meter+abort), stale catalog vs offline, corporate
proxy, sibling-plugin contamination, package size, uninstall/cleanup, IP exfiltration disclosure, i18n/a11y,
per-engine maintenance.

---

## 7. BUILD ORDER
Phase 0 → 0.5 → 1 (providers+groups) → 2 (web host) → 3 (SPA) → 4 (C++ panel+host+bridge hardening) →
5 (package+sign+Fab). Tracked as Tasks #1–#6.
