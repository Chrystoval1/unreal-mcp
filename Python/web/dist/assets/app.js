/* Unreal MCP Chat — dependency-free SPA (ES2017, offline, CEF-safe).
 * Talks to the local FastAPI host over fetch + SSE. The session token is pulled
 * from the Unreal WebBrowser bridge (window.ue.mcpBridge.getSessionToken), with
 * an injected-variable fallback and a ?token= dev fallback. */
(function () {
  "use strict";

  var $ = function (id) { return document.getElementById(id); };
  var sleep = function (ms) { return new Promise(function (r) { setTimeout(r, ms); }); };
  var esc = function (s) {
    return String(s == null ? "" : s)
      .replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
  };

  var state = {
    token: null,
    catalog: null,
    keys: { providers_with_keys: [], mode: "", protection: "" },
    provider: null,
    model: null,
    models: [],
    conversationId: "conv-" + Date.now(),
    allowDestructive: false,
    codeExecEnabled: false,
    busy: false,
    abort: null,
    totals: { input: 0, output: 0 },
    activeGroups: [],
    onboardingProvider: null,
  };

  /* ----------------------------- token + api ----------------------------- */

  async function acquireToken() {
    try {
      if (window.ue && window.ue.mcpBridge && typeof window.ue.mcpBridge.getSessionToken === "function") {
        var t = await Promise.resolve(window.ue.mcpBridge.getSessionToken());
        if (t) return String(t);
      }
    } catch (e) { /* bridge not ready */ }
    if (window.__MCP_SESSION_TOKEN__) return String(window.__MCP_SESSION_TOKEN__);
    var q = new URLSearchParams(location.search).get("token");
    if (q) return q;
    for (var i = 0; i < 50; i++) {
      await sleep(100);
      if (window.__MCP_SESSION_TOKEN__) return String(window.__MCP_SESSION_TOKEN__);
    }
    return null;
  }

  function headers(extra) {
    var h = { "Authorization": "Bearer " + state.token };
    if (extra) for (var k in extra) h[k] = extra[k];
    return h;
  }

  async function api(path, opts) {
    opts = opts || {};
    opts.headers = headers(opts.headers);
    if (opts.body && typeof opts.body !== "string") {
      opts.headers["Content-Type"] = "application/json";
      opts.body = JSON.stringify(opts.body);
    }
    var res = await fetch(path, opts);
    var txt = await res.text();
    var data; try { data = txt ? JSON.parse(txt) : {}; } catch (e) { data = { raw: txt }; }
    if (!res.ok) { var err = new Error((data && data.error) || res.status); err.data = data; err.status = res.status; throw err; }
    return data;
  }

  /* ----------------------------- SSE chat ----------------------------- */

  // NOTE: uses XMLHttpRequest, not fetch()+ReadableStream. Unreal's embedded
  // browser (CEF) does not pipe a streamed/SSE response body to fetch's reader —
  // the reader completes with zero bytes and no error, so nothing renders. XHR's
  // incremental `responseText` is delivered reliably in CEF (and real browsers),
  // so we parse SSE frames out of it as they arrive.
  function streamChat(body, onEvent, signal) {
    return new Promise(function (resolve, reject) {
      var xhr = new XMLHttpRequest();
      xhr.open("POST", "/api/chat", true);
      xhr.setRequestHeader("Authorization", "Bearer " + state.token);
      xhr.setRequestHeader("Content-Type", "application/json");

      var seen = 0;   // chars of responseText already consumed
      var buf = "";
      var BOUNDARY = /\r?\n\r?\n/;   // SSE frames are separated by a blank line — sse_starlette emits CRLF (\r\n\r\n)
      function pump() {
        var txt = xhr.responseText;
        if (txt.length <= seen) return;
        buf += txt.slice(seen);
        seen = txt.length;
        var m;
        while ((m = BOUNDARY.exec(buf))) {
          var block = buf.slice(0, m.index); buf = buf.slice(m.index + m[0].length);
          var lines = block.split(/\r?\n/);
          for (var i = 0; i < lines.length; i++) {
            var line = lines[i];
            if (line.indexOf("data:") === 0) {
              var payload = line.slice(5).trim();
              if (payload) { try { onEvent(JSON.parse(payload)); } catch (e) { /* ignore */ } }
            }
          }
        }
      }

      xhr.onreadystatechange = function () {
        if (xhr.readyState >= 3) pump();
        if (xhr.readyState === 4) {
          if (xhr.status >= 200 && xhr.status < 300) { resolve(); return; }
          if (xhr.status === 0) return;  // aborted — handled by onabort
          var d; try { d = JSON.parse(xhr.responseText); } catch (e) { d = {}; }
          var err = new Error(d.error || ("HTTP " + xhr.status));
          err.data = d; err.status = xhr.status; reject(err);
        }
      };
      xhr.onerror = function () { reject(new Error("Network error")); };
      xhr.onabort = function () { var e = new Error("Aborted"); e.name = "AbortError"; reject(e); };

      if (signal) {
        if (signal.aborted) { xhr.abort(); return; }
        signal.addEventListener("abort", function () { try { xhr.abort(); } catch (e) {} });
      }
      xhr.send(JSON.stringify(body));
    });
  }

  /* ----------------------------- screens ----------------------------- */

  function show(screen) {
    ["boot", "onboarding", "chat"].forEach(function (s) { $(s).classList.toggle("hidden", s !== screen); });
  }

  function bootMsg(msg, opts) {
    opts = opts || {};
    $("boot-msg").textContent = msg;
    $("boot-retry").classList.toggle("hidden", !opts.retry);
    $("boot-browser").classList.toggle("hidden", !opts.browser);
    show("boot");
  }

  function toast(msg) {
    var el = $("toast"); el.textContent = msg; el.classList.remove("hidden");
    clearTimeout(el._t); el._t = setTimeout(function () { el.classList.add("hidden"); }, 2600);
  }

  /* ----------------------------- onboarding ----------------------------- */

  function renderOnboarding() {
    var wrap = $("provider-cards"); wrap.innerHTML = "";
    state.catalog.providers.forEach(function (p) {
      var have = state.keys.providers_with_keys.indexOf(p.key) >= 0;
      var card = document.createElement("div");
      card.className = "provider-card";
      var badge = have ? '<span class="badge have">Key set</span>'
        : (p.keyless ? '<span class="badge">Sign in</span>'
          : (p.free_tier ? '<span class="badge">Free tier</span>' : ""));
      card.innerHTML =
        '<div><div class="pc-title">' + esc(p.label) + "</div>" +
        '<div class="pc-note">' + esc(p.notes || "") + "</div></div>" + badge;
      card.onclick = function () {
        if (p.keyless) { openOAuthForm(p); }
        else { openKeyForm(p); }
      };
      wrap.appendChild(card);
    });
    $("storage-mode").textContent = storageLabel();
    $("key-form").classList.add("hidden");
    show("onboarding");
  }

  function storageLabel() {
    if (state.keys.protection === "os_keychain") return "system keychain";
    if (state.keys.protection === "reduced") return "encrypted file (keychain unavailable)";
    return state.keys.mode || "local";
  }

  function openKeyForm(p) {
    state.onboardingProvider = p;
    $("key-label").textContent = p.label + " API key";
    $("key-link").href = p.get_key_url; $("key-link").textContent = "Get a " + p.label + " key →";
    $("key-input").value = "";
    $("key-status").textContent = ""; $("key-status").className = "key-status";
    $("key-form").classList.remove("hidden");
    $("key-input").focus();
  }

  async function testAndSaveKey() {
    var p = state.onboardingProvider;
    var key = $("key-input").value.trim();
    if (!key) { setKeyStatus("Enter your API key.", false); return; }
    setKeyStatus("Saving…", null);
    try {
      await api("/api/keys", { method: "POST", body: { provider: p.key, api_key: key } });
      setKeyStatus("Testing connection…", null);
      var r = await api("/api/providers/test", { method: "POST", body: { provider: p.key } });
      if (r.ok) {
        setKeyStatus("Connected ✓", true);
        await refreshKeys();
        await sleep(400);
        state.provider = p.key;
        await enterChat();
      } else {
        setKeyStatus(r.error || "Connection failed.", false);
      }
    } catch (e) {
      setKeyStatus(e.message || "Failed to save key.", false);
    }
  }

  function setKeyStatus(msg, ok) {
    var el = $("key-status"); el.textContent = msg;
    el.className = "key-status" + (ok === true ? " ok" : ok === false ? " err" : "");
  }

  /* ----------------------------- OAuth login ----------------------------- */

  function setOAuthStatus(msg, ok) {
    var el = $("oauth-status"); el.textContent = msg || "";
    el.className = "key-status" + (ok === true ? " ok" : ok === false ? " err" : "");
  }

  async function openOAuthForm(p) {
    state.onboardingProvider = p;
    $("key-form").classList.add("hidden");
    $("oauth-form").classList.remove("hidden");
    $("oauth-step2").classList.add("hidden");
    $("oauth-continue").classList.add("hidden");
    $("oauth-code").value = "";
    setOAuthStatus("", null);
    show("onboarding");
    // If a token is already stored, OFFER to continue — but never auto-jump.
    try {
      var st = await api("/api/oauth/claude_code/status");
      if (st.logged_in) {
        $("oauth-continue").classList.remove("hidden");
        setOAuthStatus("You appear to be signed in already.", null);
      }
    } catch (e) { /* ignore; user can still sign in */ }
  }

  async function continueOAuth() {
    setOAuthStatus("Opening chat…", true);
    state.provider = state.onboardingProvider.key;
    await refreshKeys();
    await enterChat();
  }

  async function startOAuth() {
    setOAuthStatus("Opening Claude authorization page…", null);
    try {
      var r = await api("/api/oauth/claude_code/start", { method: "POST" });
      state.oauthUrl = r.authorize_url;
      openExternal(r.authorize_url);
      $("oauth-step2").classList.remove("hidden");
      setOAuthStatus("Approve in your browser, then paste the code below.", null);
      $("oauth-code").focus();
    } catch (e) {
      setOAuthStatus(e.message || "Could not start sign-in.", false);
    }
  }

  function openExternal(url) {
    try {
      if (window.ue && window.ue.mcpBridge && typeof window.ue.mcpBridge.openUrl === "function") {
        window.ue.mcpBridge.openUrl(url); return;
      }
    } catch (e) {}
    try { window.open(url, "_blank"); } catch (e) {}
  }

  async function pasteCode() {
    // Try the browser clipboard first (works in a real browser), then fall back
    // to the host's OS clipboard reader (embedded view can't do Cmd+V).
    try {
      if (navigator.clipboard && navigator.clipboard.readText) {
        var t = await navigator.clipboard.readText();
        if (t) { $("oauth-code").value = t.trim(); setOAuthStatus("Pasted.", true); return; }
      }
    } catch (e) { /* fall through to host clipboard */ }
    try {
      var r = await api("/api/clipboard");
      if (r.text) { $("oauth-code").value = r.text.trim(); setOAuthStatus("Pasted.", true); }
      else { setOAuthStatus("Clipboard is empty.", false); }
    } catch (e) {
      setOAuthStatus("Couldn't read clipboard — type the code manually.", false);
    }
  }

  async function completeOAuth() {
    var code = $("oauth-code").value.trim();
    if (!code) { setOAuthStatus("Paste the code from the browser first.", false); return; }
    setOAuthStatus("Finishing sign-in…", null);
    try {
      var r = await api("/api/oauth/claude_code/complete", { method: "POST", body: { code: code } });
      if (r.ok) {
        setOAuthStatus("Signed in ✓", true);
        await sleep(300);
        state.provider = state.onboardingProvider.key;
        await refreshKeys();
        await enterChat();
      } else {
        setOAuthStatus(r.error || "Sign-in failed.", false);
      }
    } catch (e) {
      setOAuthStatus(e.message || "Sign-in failed.", false);
    }
  }

  /* ----------------------------- chat UI ----------------------------- */

  async function enterChat() {
    if (!state.provider) state.provider = state.keys.providers_with_keys[0] || state.catalog.default_provider;
    buildProviderSelect();
    await loadModels();
    renderGroups([]);
    $("messages").innerHTML = "";
    addSystemHint();
    show("chat");
    $("input").focus();
  }

  function buildProviderSelect() {
    var sel = $("provider-select"); sel.innerHTML = "";
    // Selectable = providers with a stored key, plus keyless providers.
    var selectable = state.keys.providers_with_keys.slice();
    state.catalog.providers.forEach(function (p) {
      if (p.keyless && selectable.indexOf(p.key) < 0) selectable.push(p.key);
    });
    selectable.forEach(function (k) {
      var info = state.catalog.providers.filter(function (p) { return p.key === k; })[0];
      var o = document.createElement("option"); o.value = k; o.textContent = info ? info.label : k;
      if (k === state.provider) o.selected = true;
      sel.appendChild(o);
    });
  }

  async function loadModels() {
    var data;
    try { data = await api("/api/models?provider=" + encodeURIComponent(state.provider)); }
    catch (e) { data = { models: [], default: null }; }
    state.models = data.models || [];
    var sel = $("model-select"); sel.innerHTML = "";
    if (!state.models.length && data.default) state.models = [data.default];
    state.models.forEach(function (m) {
      var o = document.createElement("option"); o.value = m; o.textContent = m; sel.appendChild(o);
    });
    state.model = (data.default && state.models.indexOf(data.default) >= 0) ? data.default : (state.models[0] || null);
    if (state.model) sel.value = state.model;
  }

  function renderGroups(active) {
    state.activeGroups = active || [];
    var bar = $("groups-bar"); bar.innerHTML = "";
    var label = document.createElement("span");
    label.className = "group-chip"; label.textContent = "core tools";
    label.classList.add("active"); bar.appendChild(label);
    state.activeGroups.forEach(function (g) {
      var c = document.createElement("span"); c.className = "group-chip active"; c.textContent = g; bar.appendChild(c);
    });
  }

  function addSystemHint() {
    var el = document.createElement("div");
    el.className = "msg assistant";
    el.innerHTML = "Hi! Tell me what to build in the editor — e.g. <code>spawn a cube at 0,0,100</code> or " +
      "<code>create a Blueprint called BP_Door</code>. I'll load the right tools as needed.";
    $("messages").appendChild(el);
  }

  function addMessage(role, text) {
    var el = document.createElement("div");
    el.className = "msg " + role;
    el.textContent = text;
    $("messages").appendChild(el);
    scrollDown();
    return el;
  }

  function scrollDown() { var m = $("messages"); m.scrollTop = m.scrollHeight; }

  var toolChips = {};
  function toolChip(id, name, args) {
    var el = document.createElement("div");
    el.className = "tool-chip";
    var argstr = "";
    try { argstr = JSON.stringify(args || {}); } catch (e) {}
    if (argstr.length > 80) argstr = argstr.slice(0, 80) + "…";
    el.innerHTML =
      '<div class="tc-head"><span class="tc-name">' + esc(name) + "</span>" +
      '<span class="tc-args muted">' + esc(argstr) + "</span>" +
      '<span class="tc-state">running…</span></div>';
    el.querySelector(".tc-head").onclick = function () {
      var pre = el.querySelector("pre"); if (pre) pre.classList.toggle("hidden");
    };
    $("messages").appendChild(el); scrollDown();
    toolChips[id] = el;
    return el;
  }

  function toolChipResult(id, name, result, isError) {
    var el = toolChips[id];
    if (!el) el = toolChip(id, name, {});
    if (isError) el.classList.add("err");
    el.querySelector(".tc-state").textContent = isError ? "error" : "done";
    var pre = document.createElement("pre"); pre.classList.add("hidden");
    try { pre.textContent = JSON.stringify(result, null, 2); } catch (e) { pre.textContent = String(result); }
    el.appendChild(pre);
    scrollDown();
  }

  function updateMeter(reason) {
    var t = state.totals;
    var cost = estimateCost(t.input, t.output);
    var parts = [t.input + " in / " + t.output + " out tokens"];
    if (cost > 0) parts.push("~$" + cost.toFixed(4));
    if (reason) parts.push("(" + reason + ")");
    $("meter").textContent = parts.join("  ·  ");
  }

  function estimateCost(inTok, outTok) {
    var info = state.catalog.providers.filter(function (p) { return p.key === state.provider; })[0];
    if (!info) return 0;
    var m = info.models.filter(function (x) { return x.id === state.model; })[0];
    if (!m) return 0;
    return (inTok / 1e6) * (m.input_per_mtok || 0) + (outTok / 1e6) * (m.output_per_mtok || 0);
  }

  /* ----------------------------- send ----------------------------- */

  async function send() {
    if (state.busy) return;
    var text = $("input").value.trim();
    if (!text) return;
    $("input").value = ""; autoSize();
    addMessage("user", text);
    setBusy(true);
    $("banner").classList.add("hidden");

    var assistantEl = null;
    function ensureAssistant() { if (!assistantEl) assistantEl = addMessage("assistant", ""); return assistantEl; }

    state.abort = new AbortController();
    var body = {
      conversation_id: state.conversationId,
      message: text,
      provider: state.provider,
      model: state.model,
      code_execution_enabled: state.codeExecEnabled,
      allow_destructive: state.allowDestructive,
    };

    try {
      await streamChat(body, function (ev) {
        if (ev.type === "text") { ensureAssistant().textContent += ev.text; scrollDown(); }
        else if (ev.type === "tool_call") { toolChip(ev.id, ev.name, ev.arguments); }
        else if (ev.type === "tool_result") {
          toolChipResult(ev.id, ev.name, ev.result, ev.is_error);
          if (ev.is_error && ev.result && /confirm|disabled|deletes/i.test(ev.result.error || "")) {
            showBanner(ev.result.error + "  Open Settings → Safety to allow.", true);
          }
        }
        else if (ev.type === "groups_loaded") { renderGroups(ev.loaded); }
        else if (ev.type === "usage") { state.totals.input += ev.input_tokens || 0; state.totals.output += ev.output_tokens || 0; updateMeter(); }
        else if (ev.type === "error") { showBanner(ev.message || "Provider error", true); }
        else if (ev.type === "done") {
          state.totals.input = ev.input_tokens || state.totals.input;
          state.totals.output = ev.output_tokens || state.totals.output;
          updateMeter(ev.reason !== "end_turn" ? ev.reason : null);
        }
      }, state.abort.signal);
    } catch (e) {
      if (e.name === "AbortError") showBanner("Stopped.", false);
      else if (e.status === 400 && e.data && e.data.error === "no_key") { renderOnboarding(); }
      else showBanner(e.message || "Request failed", true);
    } finally {
      setBusy(false);
      state.abort = null;
    }
  }

  function setBusy(b) {
    state.busy = b;
    $("send").classList.toggle("hidden", b);
    $("abort").classList.toggle("hidden", !b);
    $("input").disabled = b;
  }

  function showBanner(msg, isErr) {
    var el = $("banner"); el.textContent = msg;
    el.className = "banner" + (isErr ? " err" : "");
    el.classList.remove("hidden");
  }

  /* ----------------------------- settings ----------------------------- */

  function openSettings() {
    renderKeysList();
    $("allow-destructive").checked = state.allowDestructive;
    $("allow-codeexec").checked = state.codeExecEnabled;
    $("storage-mode-2").textContent = storageLabel();
    $("settings").classList.remove("hidden");
  }

  function renderKeysList() {
    var wrap = $("keys-list"); wrap.innerHTML = "";
    state.catalog.providers.forEach(function (p) {
      var have = state.keys.providers_with_keys.indexOf(p.key) >= 0;
      var row = document.createElement("div"); row.className = "key-row";
      row.innerHTML = '<span class="kr-name">' + esc(p.label) + "</span>" +
        (have ? '<span class="kr-have">key set</span>'
          : (p.keyless ? '<span class="kr-have">OAuth session</span>' : '<span class="muted">no key</span>'));
      if (p.keyless) { wrap.appendChild(row); return; }  // nothing to configure
      var btn = document.createElement("button"); btn.className = "btn ghost";
      btn.textContent = have ? "Replace / remove" : "Add key";
      btn.onclick = function () { $("settings").classList.add("hidden"); openKeyForm(p); show("onboarding"); $("key-form").classList.remove("hidden"); };
      row.appendChild(btn);
      if (have) {
        var del = document.createElement("button"); del.className = "btn danger ghost"; del.textContent = "Delete";
        del.onclick = async function () { await api("/api/keys/" + p.key, { method: "DELETE" }); await refreshKeys(); renderKeysList(); };
        row.appendChild(del);
      }
      wrap.appendChild(row);
    });
  }

  function bindSafetyToggles() {
    $("allow-destructive").onchange = function () { state.allowDestructive = this.checked; };
    $("allow-codeexec").onchange = function () {
      if (this.checked) { this.checked = false; openAck(); }
      else { state.codeExecEnabled = false; }
    };
  }

  function openAck() { $("ack-input").value = ""; $("ack").classList.remove("hidden"); $("ack-input").focus(); }
  function confirmAck() {
    if ($("ack-input").value.trim().toUpperCase() === "ENABLE") {
      state.codeExecEnabled = true; $("allow-codeexec").checked = true; $("ack").classList.add("hidden");
      toast("Code-execution tools enabled");
    } else { toast('Type ENABLE to confirm'); }
  }

  /* ----------------------------- data ----------------------------- */

  async function refreshKeys() { state.keys = await api("/api/keys"); }

  /* ----------------------------- boot ----------------------------- */

  async function boot() {
    bootMsg("Connecting to the chat engine…");
    // wait for the host /health (it may still be starting)
    var healthy = false;
    for (var i = 0; i < 40; i++) {
      try { var h = await fetch("/health"); if (h.ok) { healthy = true; break; } } catch (e) {}
      await sleep(300);
    }
    if (!healthy) { bootMsg("The chat engine isn't responding. It may have been blocked by antivirus.", { retry: true, browser: true }); return; }

    state.token = await acquireToken();
    if (!state.token) { bootMsg("Couldn't get a secure session token from the editor.", { retry: true, browser: true }); return; }

    try {
      state.catalog = await api("/api/catalog");
      await refreshKeys();
    } catch (e) {
      if (e.status === 401) { bootMsg("Session token rejected. Try reopening the panel.", { retry: true }); return; }
      bootMsg("Failed to load configuration: " + (e.message || e), { retry: true, browser: true }); return;
    }

    if (!state.keys.providers_with_keys.length) { renderOnboarding(); }
    else { state.provider = state.keys.providers_with_keys[0]; await enterChat(); }
  }

  function autoSize() { var el = $("input"); el.style.height = "auto"; el.style.height = Math.min(el.scrollHeight, 160) + "px"; }

  function wire() {
    $("send").onclick = send;
    $("abort").onclick = function () { if (state.abort) { state.abort.abort(); } api("/api/abort", { method: "POST", body: { conversation_id: state.conversationId } }).catch(function () {}); };
    $("input").addEventListener("input", autoSize);
    $("input").addEventListener("keydown", function (e) { if (e.key === "Enter" && !e.shiftKey) { e.preventDefault(); send(); } });
    $("provider-select").onchange = async function () { state.provider = this.value; await loadModels(); state.conversationId = "conv-" + Date.now(); renderGroups([]); };
    $("model-select").onchange = function () { state.model = this.value; };
    $("settings-btn").onclick = openSettings;
    $("settings-close").onclick = function () { $("settings").classList.add("hidden"); };
    $("remove-data").onclick = async function () { await api("/api/keys/remove_all", { method: "POST" }); await refreshKeys(); toast("Your data was removed"); $("settings").classList.add("hidden"); renderOnboarding(); };
    $("key-test").onclick = testAndSaveKey;
    $("key-cancel").onclick = function () { $("key-form").classList.add("hidden"); };
    $("oauth-login").onclick = startOAuth;
    $("oauth-continue").onclick = continueOAuth;
    $("oauth-open").onclick = function () { if (state.oauthUrl) openExternal(state.oauthUrl); };
    $("oauth-paste").onclick = pasteCode;
    $("oauth-reopen").onclick = function () { if (state.oauthUrl) openExternal(state.oauthUrl); };
    $("oauth-complete").onclick = completeOAuth;
    $("oauth-cancel").onclick = function () { $("oauth-form").classList.add("hidden"); };
    $("oauth-code").addEventListener("keydown", function (e) { if (e.key === "Enter") completeOAuth(); });
    $("key-input").addEventListener("keydown", function (e) { if (e.key === "Enter") testAndSaveKey(); });
    $("ack-confirm").onclick = confirmAck;
    $("ack-cancel").onclick = function () { $("ack").classList.add("hidden"); };
    $("boot-retry").onclick = boot;
    $("boot-browser").onclick = function () { try { window.open(location.href, "_blank"); } catch (e) {} };
    bindSafetyToggles();
  }

  document.addEventListener("DOMContentLoaded", function () { wire(); boot(); });
})();
