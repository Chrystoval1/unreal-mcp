# In-Editor Chat Panel — Distribution & Packaging (Fab)

How to package the in-editor MCP chat panel as a Fab code plugin that a
non-technical buyer can install and use with **no terminal, ever**.

> Status of the feature in this repo:
> - **Backend (Python)**: complete + tested (`Python/`, 97 passing tests). Run `cd Python && uv run pytest`.
> - **Web SPA**: complete, dependency-free, served from `Python/web/dist/` (no build step).
> - **C++ editor panel + host lifecycle + bridge hardening**: written under
>   `MCPGameProject/Plugins/UnrealMCP/Source/UnrealMCP/Private/{Host,UI}/` and module/bridge/settings.
>   **Must be compiled inside Unreal Engine 5.5+** (cannot be compiled outside the engine).
> - **Packaging/signing**: documented here; the build scripts are skeletons to complete on the build machines.

---

## 1. Runtime layout (what ships in the plugin)

```
UnrealMCP/
├── UnrealMCP.uplugin                     # + WebBrowserWidget dependency
├── Source/UnrealMCP/...                   # C++ (compiled to Binaries per engine version)
├── Python/                                # the host + tools + SPA (see §2 relocation)
│   ├── web_host.py, web/, providers/, tools/, ...
│   └── web/dist/                          # the built SPA (index.html + assets/)
└── Binaries/
    └── <Platform>/PythonHost/             # bundled, self-contained cp312 interpreter + deps
```

At runtime `FPythonHostManager` (C++) resolves the interpreter in this order:
1. `Binaries/<Platform>/PythonHost/...` (the shipped self-contained interpreter) — **production**,
2. `Python/.venv/...` (a developer virtualenv) — **dev**,
3. `python3`/`python` on PATH — **dev fallback**.

It picks a free loopback port, writes a `0600` token file (`{session_token, bridge_token}`),
launches `web_host.py --host 127.0.0.1 --port <P> --token-file <path>`, installs the bridge token on
`UUnrealMCPBridge`, and the `SWebBrowser` panel navigates to `http://127.0.0.1:<P>`.

---

## 2. Relocate Python into the plugin (Phase 0.5)

The source repo keeps `Python/` at the **repo root** (so `uv run pytest` and the stdio MCP server work in
dev). For a Fab build, the packaging step must place a copy at `UnrealMCP/Python/`.

- **Dev (test the C++ panel in-editor without packaging):** create a symlink so the manager finds it:
  ```bash
  ln -s ../../../Python MCPGameProject/Plugins/UnrealMCP/Python
  ```
- **Packaging:** copy `Python/` into the staged plugin (see `build/` below), excluding `.venv`,
  `__pycache__`, `tests/`, `*.log`, and `scripts/`.
- Update `mcp.json` (stdio launch path) only if you also relocate the source permanently.

---

## 3. Bundle a self-contained Python (no first-run pip)

Non-technical users have no Python/uv. Ship a **pre-built, relocatable cp312 tree** per platform.

Recommended: [`uv`](https://docs.astral.sh/uv/) + python-build-standalone.

```bash
# build/build_python_host.sh  (skeleton — run on each target OS / CI runner)
set -euo pipefail
PLATFORM="$1"   # Win64 | Mac | Linux
DEST="MCPGameProject/Plugins/UnrealMCP/Binaries/${PLATFORM}/PythonHost"
uv venv --python 3.12 "${DEST}"
uv pip install --python "${DEST}" -r <(cd Python && uv export --no-dev --format requirements-txt)
# prune to shrink the package:
find "${DEST}" -name '__pycache__' -type d -prune -exec rm -rf {} +
find "${DEST}" -name 'tests' -type d -prune -exec rm -rf {} +
```

- **Pin cp312** (matches the dev/test interpreter; avoids `pydantic-core` ABI drift).
- Do **not** use PyInstaller `--onefile` (slow startup, antivirus false positives).
- **Size budget:** measure the staged plugin; three interpreters + SPA can be large. Document the total
  and prune aggressively (strip `.dist-info`, tests, docs). Fail the build if over your chosen ceiling.

---

## 4. Code signing (mandatory for "no scary prompts")

- **macOS:** deep-sign **every** Mach-O in the interpreter tree (the interpreter + every `.so`/`.dylib`
  from pydantic-core, cryptography, etc.), then notarize + staple. A single unsigned `.so` fails Gatekeeper.
  ```bash
  find "${DEST}" -type f \( -name '*.so' -o -name '*.dylib' -o -name 'python3*' \) \
    -exec codesign --force --options runtime --timestamp -s "Developer ID Application: ..." {} +
  # then: ditto -c -k --keepParent ... ; xcrun notarytool submit ... ; xcrun stapler staple ...
  ```
- **Windows:** Authenticode-sign the host `python.exe` (OV/EV cert) to avoid SmartScreen.
- **Linux:** no signing, but document EDR allow-listing (below).

---

## 5. Fab submission essentials

- **Ship prebuilt binaries per engine version** (5.5, then 5.6). A Fab code plugin compiles on first open,
  which **fails for buyers without a C++ toolchain** — defeating "usable by anyone". The source path is
  dev-only; the engine-version matrix is a first-class maintenance cost.
- **Isolate the package:** build from a clean copy of only `Plugins/UnrealMCP/`. Exclude the sibling
  `ProceduralWeaponAnim` plugin and the host game project.
- `Config/FilterPlugin.ini` — include `Python/**`, `Binaries/<Platform>/PythonHost/**`,
  `Python/web/dist/**`, and `Resources/**`.
- `LICENSES/` — PSF (Python) + every bundled wheel (MIT/BSD/Apache) + CEF/Chromium notices.
- **Data-egress disclosure** (listing + first-run notice): prompts and referenced editor context
  (asset names, blueprint graphs, possibly proprietary IP) are sent to the chosen LLM provider with the
  user's own API key. Link each provider's zero-retention / training-opt-out settings.
- **EDR/AV guidance** for studio IT: the editor spawns a Python interpreter that listens on a loopback
  socket and makes outbound HTTPS — behavioral EDR (CrowdStrike/SentinelOne/Defender ASR) may flag it.
  Provide signing details + an allow-listing guide.
- **Uninstall:** the SPA's Settings → "Remove my data" deletes stored keys (keychain/encrypted file),
  config dir, and temp tokens. Note that removing the plugin folder removes the bundled binaries.

---

## 6. Security model recap (already implemented)

- LLM auth is **API-key-only** for all three providers (Anthropic Consumer Terms forbid using a Claude
  subscription/OAuth token in a redistributed product — no `~/.claude` reading).
- The new FastAPI host binds **127.0.0.1 only**, requires a per-session Bearer token on every `/api/*`
  call, and validates Host/Origin (DNS-rebinding/CSRF).
- The existing TCP bridge (`55557`) now supports a **shared-secret token** handshake (set by the panel;
  legacy stdio clients with no token still work) and warns loudly if `Host` is set to a non-loopback
  address.
- **Code-execution tools** (`execute_console_command`, `execute_raw_command`, `run_editor_python`,
  `create_cpp_class`) are gated behind a master toggle that ships **OFF** + a typed-acknowledge dialog.
  **Destructive** tools require confirmation/approval. Both are enforced server-side, not just in the UI.
- The bridge refuses MCP commands while Play/Simulate-In-Editor is running (configurable; default on).

See `Docs/CHAT_PANEL_SPEC.md` for the full architecture and the 26-row risk register.
