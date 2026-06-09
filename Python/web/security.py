"""Request authentication + origin hardening for the local host.

The host listens on 127.0.0.1 only, but any local process or a malicious web page
could still try to reach it (DNS-rebinding, CSRF). Defenses, all required on
``/api/*``:

* **Bearer token** — a per-session secret the C++ panel hands to the SPA via the
  ``window.ue`` bridge; compared in constant time.
* **Host header** — must be ``127.0.0.1[:port]`` or ``localhost[:port]`` (blocks
  DNS-rebinding).
* **Origin / Sec-Fetch-Site** — if present, must be same-origin/localhost (blocks
  cross-site requests from other pages).

``/`` and static SPA assets are intentionally unauthenticated (a browser cannot
attach an Authorization header to a navigation); the token gates every API call.
"""

from __future__ import annotations

import hmac
import logging
from typing import Optional
from urllib.parse import urlparse

from fastapi import Request
from fastapi.responses import JSONResponse

logger = logging.getLogger("UnrealMCP")

_LOCAL_HOSTS = {"127.0.0.1", "localhost", "::1"}


def _host_ok(host_header: Optional[str]) -> bool:
    if not host_header:
        return False
    hostname = host_header.rsplit(":", 1)[0].strip("[]")
    return hostname in _LOCAL_HOSTS


def _origin_ok(origin: Optional[str]) -> bool:
    if not origin or origin == "null":
        return True  # same-origin fetches often omit Origin
    try:
        hostname = urlparse(origin).hostname
    except ValueError:
        return False
    return hostname in _LOCAL_HOSTS


def _sec_fetch_ok(site: Optional[str]) -> bool:
    if site is None:
        return True
    return site in ("same-origin", "none")


def _bearer_ok(auth_header: Optional[str], expected: str) -> bool:
    if not auth_header or not expected:
        return False
    parts = auth_header.split(" ", 1)
    if len(parts) != 2 or parts[0].lower() != "bearer":
        return False
    return hmac.compare_digest(parts[1].strip(), expected)


def auth_failure(request: Request, expected_token: str) -> Optional[JSONResponse]:
    """Return a JSONResponse if the request should be rejected, else None."""
    if not _host_ok(request.headers.get("host")):
        logger.warning("Rejected request with bad Host header")
        return JSONResponse({"error": "Bad Host header"}, status_code=403)
    if not _origin_ok(request.headers.get("origin")):
        logger.warning("Rejected request with cross-site Origin")
        return JSONResponse({"error": "Cross-site Origin not allowed"}, status_code=403)
    if not _sec_fetch_ok(request.headers.get("sec-fetch-site")):
        logger.warning("Rejected request with cross-site Sec-Fetch-Site")
        return JSONResponse({"error": "Cross-site request not allowed"}, status_code=403)
    if not _bearer_ok(request.headers.get("authorization"), expected_token):
        return JSONResponse({"error": "Missing or invalid session token"}, status_code=401)
    return None


class AuthMiddleware:
    """ASGI middleware enforcing auth on protected path prefixes."""

    def __init__(self, app, *, token: str, protected_prefix: str = "/api") -> None:
        self.app = app
        self.token = token
        self.protected_prefix = protected_prefix

    async def __call__(self, scope, receive, send):
        if scope["type"] != "http":
            await self.app(scope, receive, send)
            return
        path = scope.get("path", "")
        if path.startswith(self.protected_prefix):
            request = Request(scope, receive=receive)
            failure = auth_failure(request, self.token)
            if failure is not None:
                await failure(scope, receive, send)
                return
        await self.app(scope, receive, send)
