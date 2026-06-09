"""Claude Code OAuth provider adapter.

Uses the OAuth credentials stored by the Claude Code CLI at
~/.claude/.credentials.json instead of a raw API key.  The Anthropic SDK
accepts an ``auth_token`` parameter that switches the auth header to
``Authorization: Bearer <token>`` so no manual header manipulation is needed.

Token refresh is attempted automatically when the stored access token is
within TOKEN_REFRESH_MARGIN_S seconds of expiry.
"""

from __future__ import annotations

import asyncio
import json
import logging
import time
from pathlib import Path
from typing import Any, AsyncIterator, ClassVar, Dict, List, Optional

import anthropic

from providers.anthropic_provider import (
    _aclose,
    _parse_arguments,
    _to_anthropic_messages,
    _translate_error,
)
from providers.base import (
    AuthError,
    Provider,
    ProviderError,
    StreamEvent,
    TextDelta,
    ToolCall,
    ToolCallRequested,
    ToolSpec,
    TurnComplete,
    Usage,
)
from providers.catalog import get_provider
from providers.schema import to_anthropic_tools

logger = logging.getLogger("UnrealMCP")

import re
import subprocess
import sys

CREDENTIALS_PATH = Path.home() / ".claude" / ".credentials.json"
KEYCHAIN_SERVICE = "Claude Code-credentials"
TOKEN_REFRESH_MARGIN_S = 300  # refresh if expiring within 5 min
_VALIDATE_MAX_TOKENS = 1

# Which source a set of credentials came from, so a refresh is written back to
# the same place.
SOURCE_FILE = "file"
SOURCE_KEYCHAIN = "keychain"


def _decode_security_blob(blob: str) -> str:
    """Decode the output of ``security -w``.

    When a keychain item's data isn't simple single-line text (e.g. our JSON was
    stored pretty-printed with newlines), ``security`` prints it hex-encoded —
    a run of hex digits, sometimes with a ``0x`` prefix — instead of the raw
    string. A JSON credentials blob always contains non-hex characters (``{``,
    ``"``, ``:`` …), so a body that is *purely* hex can only be that encoding;
    decode it back to UTF-8. Anything else is returned unchanged.
    """
    body = blob[2:] if blob[:2].lower() == "0x" else blob
    if body and len(body) % 2 == 0 and re.fullmatch(r"[0-9a-fA-F]+", body):
        try:
            return bytes.fromhex(body).decode("utf-8")
        except (ValueError, UnicodeDecodeError):
            return blob
    return blob


def _read_keychain() -> Optional[str]:
    """Return the raw JSON blob from the macOS login keychain, or None."""
    if sys.platform != "darwin":
        return None
    try:
        out = subprocess.run(
            ["security", "find-generic-password", "-s", KEYCHAIN_SERVICE, "-w"],
            capture_output=True,
            text=True,
            timeout=10,
        )
    except (OSError, subprocess.SubprocessError) as e:
        logger.warning("Keychain read failed: %s", e)
        return None
    if out.returncode != 0:
        return None
    blob = (out.stdout or "").strip()
    if not blob:
        return None
    return _decode_security_blob(blob)


def _write_keychain(blob: str) -> None:
    """Persist the JSON blob back into the login keychain (-U updates in place)."""
    if sys.platform != "darwin":
        return
    import getpass

    try:
        subprocess.run(
            [
                "security", "add-generic-password",
                "-U",
                "-s", KEYCHAIN_SERVICE,
                "-a", getpass.getuser(),
                "-w", blob,
            ],
            capture_output=True,
            text=True,
            timeout=10,
        )
    except (OSError, subprocess.SubprocessError) as e:
        logger.warning("Could not persist refreshed token to keychain: %s", e)


def _load_credentials() -> "tuple[Dict[str, Any], str]":
    """Load Claude Code credentials, returning (data, source).

    Prefers the JSON file (Linux/Windows); falls back to the macOS keychain.
    """
    try:
        raw = CREDENTIALS_PATH.read_text(encoding="utf-8")
        return json.loads(raw), SOURCE_FILE
    except FileNotFoundError:
        pass
    except (json.JSONDecodeError, OSError) as e:
        logger.warning("Credentials file unreadable (%s); trying keychain", e)

    blob = _read_keychain()
    if blob:
        try:
            return json.loads(blob), SOURCE_KEYCHAIN
        except (json.JSONDecodeError, ValueError) as e:
            raise AuthError(f"Keychain credentials are not valid JSON: {e}")

    raise AuthError(
        "Claude Code credentials not found. Please log in with the `claude` CLI first."
    )


def save_credentials(creds: Dict[str, Any]) -> None:
    """Persist credentials in the ``{"claudeAiOauth": {...}}`` shape.

    Writes to the macOS keychain when available, otherwise to the JSON file.
    """
    # Compact (single-line) JSON: a multi-line value makes `security -w` echo the
    # item back hex-encoded on read, which then fails to parse as JSON.
    blob = json.dumps(creds)
    if sys.platform == "darwin":
        _write_keychain(blob)
        return
    try:
        CREDENTIALS_PATH.parent.mkdir(parents=True, exist_ok=True)
        CREDENTIALS_PATH.write_text(blob, encoding="utf-8")
    except OSError as e:
        raise AuthError(f"Could not save credentials: {e}")


def is_logged_in() -> bool:
    """True if a usable (non-empty) access token is currently stored."""
    try:
        creds, _ = _load_credentials()
        return bool(creds.get("claudeAiOauth", {}).get("accessToken"))
    except AuthError:
        return False


_CLAUDE_CODE_IDENTITY = "You are Claude Code, Anthropic's official CLI for Claude."


def _oauth_system(system: str) -> List[Dict[str, Any]]:
    """Build the system blocks an OAuth token requires.

    The API only accepts subscription OAuth tokens when the first system block
    is the Claude Code identity line; the real system prompt follows it.
    """
    blocks: List[Dict[str, Any]] = [{"type": "text", "text": _CLAUDE_CODE_IDENTITY}]
    if system and system.strip():
        blocks.append({"type": "text", "text": system})
    return blocks


def _extract_oauth(creds: Dict[str, Any]) -> Dict[str, Any]:
    oauth = creds.get("claudeAiOauth")
    if not oauth or not oauth.get("accessToken"):
        raise AuthError(
            "No Claude Code OAuth token found. Run `claude` and complete login."
        )
    return oauth


def get_access_token() -> str:
    """Return a valid access token, raising AuthError if unavailable."""
    creds, source = _load_credentials()
    oauth = _extract_oauth(creds)
    access_token: str = oauth["accessToken"]
    expires_at_ms: Optional[int] = oauth.get("expiresAt")

    if expires_at_ms is not None:
        expires_in = (expires_at_ms / 1000) - time.time()
        if expires_in < TOKEN_REFRESH_MARGIN_S:
            logger.info("Claude Code OAuth token expiring soon (%.0fs), attempting refresh", expires_in)
            refresh_token = oauth.get("refreshToken")
            if refresh_token:
                try:
                    access_token = _refresh_token_sync(refresh_token, creds, source)
                except Exception as e:
                    logger.warning("Token refresh failed: %s — using existing token", e)

    return access_token


def _refresh_token_sync(refresh_token: str, creds: Dict[str, Any], source: str) -> str:
    """Refresh the OAuth token and persist it back to its original source."""
    import httpx

    resp = httpx.post(
        "https://console.anthropic.com/v1/oauth/token",
        json={"grant_type": "refresh_token", "refresh_token": refresh_token},
        timeout=15,
    )
    resp.raise_for_status()
    data = resp.json()

    new_token: str = data["access_token"]
    expires_in: int = data.get("expires_in", 3600)

    updated = dict(creds)
    updated["claudeAiOauth"] = {
        **creds.get("claudeAiOauth", {}),
        "accessToken": new_token,
        "expiresAt": int((time.time() + expires_in) * 1000),
    }
    if "refresh_token" in data:
        updated["claudeAiOauth"]["refreshToken"] = data["refresh_token"]

    blob = json.dumps(updated)  # compact: keep `security -w` reads parseable (see save_credentials)
    if source == SOURCE_KEYCHAIN:
        _write_keychain(blob)
    else:
        try:
            CREDENTIALS_PATH.write_text(blob, encoding="utf-8")
        except OSError as e:
            logger.warning("Could not persist refreshed token: %s", e)

    return new_token


class ClaudeCodeProvider(Provider):
    """Anthropic Messages API authenticated via Claude Code OAuth credentials."""

    name: ClassVar[str] = "claude_code"

    def __init__(self, api_key: str = "", *, http_client: Any = None) -> None:
        super().__init__(api_key or "", http_client=http_client)
        self._http_client = http_client
        self._build_client()

    def _build_client(self) -> None:
        token = get_access_token()
        kwargs: Dict[str, Any] = {
            "auth_token": token,
            # OAuth (subscription) tokens require this beta opt-in header.
            "default_headers": {"anthropic-beta": "oauth-2025-04-20"},
        }
        if self._http_client is not None:
            kwargs["http_client"] = self._http_client
        self._client = anthropic.AsyncAnthropic(**kwargs)

    async def stream_turn(
        self,
        *,
        model: str,
        system: str,
        messages: List[Dict[str, Any]],
        tools: List[ToolSpec],
        max_tokens: int = 4096,
        cancel: Optional[asyncio.Event] = None,
    ) -> AsyncIterator[StreamEvent]:
        # Rebuild client each turn so an expired token is refreshed transparently.
        try:
            self._build_client()
        except AuthError:
            raise

        vendor_messages = _to_anthropic_messages(messages)
        request: Dict[str, Any] = {
            "model": model,
            "messages": vendor_messages,
            "max_tokens": max_tokens,
            "stream": True,
        }
        request["system"] = _oauth_system(system)
        if tools:
            request["tools"] = to_anthropic_tools(tools)

        tool_blocks: Dict[int, Dict[str, Any]] = {}
        json_fragments: Dict[int, str] = {}
        text_parts: List[str] = []
        tool_calls: List[ToolCall] = []
        stop_reason = "end_turn"
        input_tokens = 0
        output_tokens = 0
        aborted = False

        try:
            stream = await self._client.messages.create(**request)
        except anthropic.APIError as exc:
            raise _translate_error(exc) from exc

        try:
            async for event in stream:
                if cancel is not None and cancel.is_set():
                    aborted = True
                    break

                etype = getattr(event, "type", None)

                if etype == "message_start":
                    usage = getattr(getattr(event, "message", None), "usage", None)
                    if usage is not None:
                        input_tokens = getattr(usage, "input_tokens", 0) or 0
                        output_tokens = getattr(usage, "output_tokens", 0) or 0

                elif etype == "content_block_start":
                    block = getattr(event, "content_block", None)
                    index = getattr(event, "index", 0)
                    if getattr(block, "type", None) == "tool_use":
                        tool_blocks[index] = {
                            "id": getattr(block, "id", ""),
                            "name": getattr(block, "name", ""),
                        }
                        json_fragments[index] = ""

                elif etype == "content_block_delta":
                    index = getattr(event, "index", 0)
                    delta = getattr(event, "delta", None)
                    dtype = getattr(delta, "type", None)
                    if dtype == "text_delta":
                        text = getattr(delta, "text", "") or ""
                        if text:
                            text_parts.append(text)
                            yield TextDelta(text=text)
                    elif dtype == "input_json_delta":
                        fragment = getattr(delta, "partial_json", "") or ""
                        json_fragments[index] = json_fragments.get(index, "") + fragment

                elif etype == "content_block_stop":
                    index = getattr(event, "index", 0)
                    if index in tool_blocks:
                        info = tool_blocks[index]
                        arguments = _parse_arguments(json_fragments.get(index, ""))
                        call = ToolCall(id=info["id"], name=info["name"], arguments=arguments)
                        tool_calls.append(call)
                        yield ToolCallRequested(call=call)

                elif etype == "message_delta":
                    delta = getattr(event, "delta", None)
                    reason = getattr(delta, "stop_reason", None)
                    if reason:
                        stop_reason = reason
                    usage = getattr(event, "usage", None)
                    if usage is not None:
                        out = getattr(usage, "output_tokens", None)
                        if out is not None:
                            output_tokens = out
                        inp = getattr(usage, "input_tokens", None)
                        if inp:
                            input_tokens = inp

        except anthropic.APIError as exc:
            raise _translate_error(exc) from exc
        finally:
            await _aclose(stream)

        if input_tokens or output_tokens:
            yield Usage(input_tokens=input_tokens, output_tokens=output_tokens)

        if aborted:
            yield TurnComplete(
                stop_reason="aborted",
                text="".join(text_parts),
                tool_calls=[],
                input_tokens=input_tokens,
                output_tokens=output_tokens,
            )
            return

        from providers.anthropic_provider import _STOP_REASON_MAP
        canonical_stop = _STOP_REASON_MAP.get(stop_reason, "end_turn")
        if tool_calls:
            canonical_stop = "tool_use"

        yield TurnComplete(
            stop_reason=canonical_stop,
            text="".join(text_parts),
            tool_calls=tool_calls,
            input_tokens=input_tokens,
            output_tokens=output_tokens,
        )

    async def validate_key(self, model: str) -> None:
        try:
            self._build_client()
            await self._client.messages.create(
                model=model,
                max_tokens=_VALIDATE_MAX_TOKENS,
                system=_oauth_system(""),
                messages=[{"role": "user", "content": "ping"}],
            )
        except anthropic.APIError as exc:
            raise _translate_error(exc) from exc

    async def list_models(self) -> List[str]:
        try:
            self._build_client()
            page = await self._client.models.list()
            ids = [m.id async for m in page if getattr(m, "id", None)]
            if ids:
                return ids
        except Exception:
            pass
        info = get_provider("anthropic")
        return [m.id for m in info.models] if info else []
