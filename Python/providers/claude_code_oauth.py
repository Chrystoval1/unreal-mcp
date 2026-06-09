"""Claude Code OAuth 2.0 (PKCE) login flow.

Implements the authorization-code-with-PKCE flow used by the Claude Code CLI so
the in-editor chat can log a user into their Claude subscription without an API
key.  The user opens the authorize URL in a browser, approves, and pastes back
the ``code#state`` string shown on the callback page; we exchange it for an
access/refresh token pair and persist it where the provider reads it.

The client id, endpoints and redirect URI below are the public Claude Code OAuth
client values (a PKCE public client carries no secret).
"""

from __future__ import annotations

import base64
import hashlib
import json
import logging
import secrets
import time
from typing import Any, Dict, Tuple

import httpx

logger = logging.getLogger("UnrealMCP")

CLIENT_ID = "9d1c250a-e61b-44d9-88ed-5944d1962f5e"
AUTHORIZE_URL = "https://claude.ai/oauth/authorize"
TOKEN_URL = "https://console.anthropic.com/v1/oauth/token"
REDIRECT_URI = "https://console.anthropic.com/oauth/code/callback"
SCOPES = "org:create_api_key user:profile user:inference"


def _b64url(raw: bytes) -> str:
    return base64.urlsafe_b64encode(raw).rstrip(b"=").decode("ascii")


def generate_pkce() -> Tuple[str, str]:
    """Return (verifier, challenge) for an S256 PKCE exchange."""
    verifier = _b64url(secrets.token_bytes(32))
    challenge = _b64url(hashlib.sha256(verifier.encode("ascii")).digest())
    return verifier, challenge


def new_state() -> str:
    return _b64url(secrets.token_bytes(32))


def build_authorize_url(challenge: str, state: str) -> str:
    from urllib.parse import urlencode

    params = {
        "code": "true",
        "client_id": CLIENT_ID,
        "response_type": "code",
        "redirect_uri": REDIRECT_URI,
        "scope": SCOPES,
        "code_challenge": challenge,
        "code_challenge_method": "S256",
        "state": state,
    }
    return AUTHORIZE_URL + "?" + urlencode(params)


def _split_pasted_code(pasted: str) -> Tuple[str, str]:
    """The callback page shows ``code#state``; accept either that or a bare code."""
    pasted = (pasted or "").strip()
    if "#" in pasted:
        code, _, state = pasted.partition("#")
        return code.strip(), state.strip()
    return pasted, ""


async def exchange_code(pasted_code: str, verifier: str, expected_state: str) -> Dict[str, Any]:
    """Swap the pasted authorization code for tokens; return creds in the
    ``{"claudeAiOauth": {...}}`` shape the provider reads. Raises on failure."""
    code, state = _split_pasted_code(pasted_code)
    if not code:
        raise ValueError("No authorization code provided.")
    # The state from the paste (if present) must match what we issued.
    if state and expected_state and state != expected_state:
        raise ValueError("State mismatch — restart the login.")

    payload = {
        "grant_type": "authorization_code",
        "code": code,
        "state": state or expected_state,
        "client_id": CLIENT_ID,
        "redirect_uri": REDIRECT_URI,
        "code_verifier": verifier,
    }
    async with httpx.AsyncClient(timeout=30) as client:
        resp = await client.post(TOKEN_URL, json=payload)
    if resp.status_code != 200:
        raise ValueError(f"Token exchange failed ({resp.status_code}): {resp.text[:300]}")
    data = resp.json()

    access = data.get("access_token")
    if not access:
        raise ValueError("Token response did not include an access_token.")
    expires_in = data.get("expires_in", 3600)

    return {
        "claudeAiOauth": {
            "accessToken": access,
            "refreshToken": data.get("refresh_token", ""),
            "expiresAt": int((time.time() + expires_in) * 1000),
            "scopes": (data.get("scope") or SCOPES).split(),
            "subscriptionType": data.get("subscription_type", ""),
        }
    }
