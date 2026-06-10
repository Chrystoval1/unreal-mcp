"""
Centralized logging configuration shared by the stdio server and the web host.

Two goals:
  1. Default to INFO (the original DEBUG level logged full commands/responses).
  2. Scrub secrets (API keys, bearer tokens) from every log record so the
     ``unreal_mcp.log`` file can never leak a user's provider credentials.

IMPORTANT: never attach a StreamHandler to stdout for the stdio MCP server —
stdout is the MCP protocol channel. Logging goes to a file only.
"""

import logging
import os
import re
from typing import List, Pattern

# Patterns that match common secret shapes. Each must have exactly one capturing
# group (the secret) OR be handled specially in ``_scrub``.
_SECRET_PATTERNS: List[Pattern[str]] = [
    re.compile(r"sk-ant-[A-Za-z0-9_\-]{6,}"),            # Anthropic
    re.compile(r"sk-[A-Za-z0-9_\-]{12,}"),               # OpenAI-style
    re.compile(r"AIza[A-Za-z0-9_\-]{20,}"),              # Google API key
    re.compile(r"(?i)bearer\s+[A-Za-z0-9._\-]{8,}"),     # Authorization headers
]

# key="value" / key: value forms for sensitive field names.
_KV_PATTERN = re.compile(
    r'(?i)("?(?:api[_-]?key|authorization|access[_-]?token|token|secret|password)"?\s*[:=]\s*"?)'
    r'([^"\s,}]+)'
)

_REDACTED = "***REDACTED***"


def scrub(text: str) -> str:
    """Return ``text`` with any detected secrets replaced by ``***REDACTED***``."""
    if not text:
        return text
    redacted = _KV_PATTERN.sub(lambda m: m.group(1) + _REDACTED, text)
    for pat in _SECRET_PATTERNS:
        redacted = pat.sub(_REDACTED, redacted)
    return redacted


class SecretScrubFilter(logging.Filter):
    """Logging filter that redacts secrets from the final formatted message."""

    def filter(self, record: logging.LogRecord) -> bool:
        try:
            message = record.getMessage()
        except Exception:
            return True
        cleaned = scrub(message)
        if cleaned != message:
            record.msg = cleaned
            record.args = ()
        return True


def configure_logging(
    log_file: str = "unreal_mcp.log",
    level: int = logging.INFO,
    logger_name: str = "UnrealMCP",
) -> logging.Logger:
    """Configure file-only, secret-scrubbing logging. Idempotent."""
    # Anchor relative log paths next to this module: the host is launched by the
    # editor with an arbitrary CWD (e.g. Engine/Binaries), not the plugin dir.
    if not os.path.isabs(log_file):
        log_file = os.path.join(os.path.dirname(os.path.abspath(__file__)), log_file)
    fmt = "%(asctime)s - %(name)s - %(levelname)s - [%(filename)s:%(lineno)d] - %(message)s"
    formatter = logging.Formatter(fmt)
    scrub_filter = SecretScrubFilter()

    root = logging.getLogger()
    root.setLevel(level)

    # Avoid stacking duplicate handlers if called more than once.
    already = any(
        isinstance(h, logging.FileHandler)
        and getattr(h, "_unreal_mcp_handler", False)
        for h in root.handlers
    )
    if not already:
        handler = logging.FileHandler(log_file)
        handler.setFormatter(formatter)
        handler.addFilter(scrub_filter)
        handler._unreal_mcp_handler = True  # type: ignore[attr-defined]
        root.addHandler(handler)

    logger = logging.getLogger(logger_name)
    logger.setLevel(level)
    logger.addFilter(scrub_filter)
    return logger
