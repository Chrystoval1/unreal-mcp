"""Proxy/CA-aware async HTTP client for provider SDKs.

Corporate networks frequently sit behind an HTTPS proxy and/or a custom root CA.
``httpx`` honours ``HTTPS_PROXY``/``HTTP_PROXY``/``NO_PROXY`` via ``trust_env=True``
(the default), and we additionally respect ``REQUESTS_CA_BUNDLE``/``SSL_CERT_FILE``
and an optional explicit override so the UI can surface a fix when egress fails.
"""

from __future__ import annotations

import logging
import os
from typing import Optional

import httpx

logger = logging.getLogger("UnrealMCP")


def build_async_client(
    *,
    proxy: Optional[str] = None,
    ca_bundle: Optional[str] = None,
    timeout: float = 120.0,
) -> httpx.AsyncClient:
    """Return an AsyncClient honouring env proxy/CA settings plus overrides."""
    verify: object = True
    ca = ca_bundle or os.environ.get("REQUESTS_CA_BUNDLE") or os.environ.get("SSL_CERT_FILE")
    if ca and os.path.exists(ca):
        verify = ca

    kwargs = {"trust_env": True, "timeout": timeout, "verify": verify}
    chosen_proxy = proxy or os.environ.get("HTTPS_PROXY") or os.environ.get("https_proxy")
    if chosen_proxy:
        kwargs["proxy"] = chosen_proxy
        logger.info("HTTP client using proxy from configuration/env")
    return httpx.AsyncClient(**kwargs)
