"""Construct a Provider adapter by key. Adapters are imported lazily so a missing
or broken single adapter never prevents the host from starting."""

from __future__ import annotations

from typing import Any

from providers.base import Provider

_KNOWN = ("anthropic", "openai", "gemini", "claude_code")

# Providers that authenticate via an external credential source rather than a
# stored API key.  The chat endpoint skips the "no key" guard for these.
KEYLESS_PROVIDERS = frozenset({"claude_code"})


def create_provider(key: str, api_key: str = "", *, http_client: Any = None) -> Provider:
    if key == "anthropic":
        from providers.anthropic_provider import AnthropicProvider

        return AnthropicProvider(api_key, http_client=http_client)
    if key == "openai":
        from providers.openai_provider import OpenAIProvider

        return OpenAIProvider(api_key, http_client=http_client)
    if key == "gemini":
        from providers.gemini_provider import GeminiProvider

        return GeminiProvider(api_key, http_client=http_client)
    if key == "claude_code":
        from providers.claude_code_provider import ClaudeCodeProvider

        return ClaudeCodeProvider(http_client=http_client)
    raise ValueError(f"Unknown provider '{key}'. Valid: {_KNOWN}")
