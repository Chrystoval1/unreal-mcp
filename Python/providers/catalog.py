"""Static model catalog: curated defaults, pricing estimates, onboarding metadata.

This is the **offline fallback / initial default** only. The real model dropdown
is populated from each provider's live ``list_models()`` when a key is present;
unknown IDs degrade gracefully (the UI asks the user to pick a model) rather than
hard-failing mid-chat. Pricing is a rough estimate used solely for the cost meter.

Catalog can be refreshed at runtime from a signed manifest via the host's
``/api/catalog/refresh`` endpoint (see Phase 2); ``apply_overrides`` merges it.
"""

from __future__ import annotations

import copy
from dataclasses import dataclass, field
from typing import Dict, List, Optional

# Default onboarding provider — Gemini has a free tier, lowering the barrier for
# users with no billing account set up.
DEFAULT_PROVIDER = "gemini"


@dataclass(frozen=True)
class ModelInfo:
    id: str
    label: str
    input_per_mtok: float = 0.0   # USD per 1M input tokens (estimate)
    output_per_mtok: float = 0.0  # USD per 1M output tokens (estimate)


@dataclass(frozen=True)
class ProviderInfo:
    key: str
    label: str
    default_model: str
    models: List[ModelInfo]
    get_key_url: str
    free_tier: bool = False
    notes: str = ""
    keyless: bool = False  # authenticates via external credentials, no stored API key


# NOTE: Anthropic IDs are authoritative (current model family). OpenAI/Gemini IDs
# are best-effort defaults; live list_models() corrects them when a key is set.
_CATALOG: Dict[str, ProviderInfo] = {
    "gemini": ProviderInfo(
        key="gemini",
        label="Google Gemini",
        default_model="gemini-3.5-flash",
        free_tier=True,
        get_key_url="https://aistudio.google.com/apikey",
        notes="Has a free tier — recommended if you don't have billing set up.",
        models=[
            ModelInfo("gemini-3.5-flash", "Gemini 3.5 Flash", 0.30, 2.50),
            ModelInfo("gemini-3.1-flash-lite", "Gemini 3.1 Flash-Lite", 0.10, 0.40),
            ModelInfo("gemini-3.5-pro", "Gemini 3.5 Pro", 2.50, 15.0),
        ],
    ),
    "anthropic": ProviderInfo(
        key="anthropic",
        label="Claude",
        default_model="claude-sonnet-4-6",
        get_key_url="https://console.anthropic.com/settings/keys",
        notes="Powered by Claude. Uses an Anthropic API key (not a Claude.ai subscription).",
        models=[
            ModelInfo("claude-sonnet-4-6", "Claude Sonnet 4.6", 3.0, 15.0),
            ModelInfo("claude-opus-4-8", "Claude Opus 4.8", 15.0, 75.0),
            ModelInfo("claude-haiku-4-5-20251001", "Claude Haiku 4.5", 1.0, 5.0),
        ],
    ),
    "openai": ProviderInfo(
        key="openai",
        label="OpenAI (ChatGPT)",
        default_model="gpt-5.5",
        get_key_url="https://platform.openai.com/api-keys",
        notes="Uses an OpenAI API key (not a ChatGPT Plus subscription).",
        models=[
            ModelInfo("gpt-5.5", "GPT-5.5", 1.25, 10.0),
            ModelInfo("gpt-5.4-mini", "GPT-5.4 mini", 0.25, 2.0),
        ],
    ),
    "claude_code": ProviderInfo(
        key="claude_code",
        label="Claude (Claude Code)",
        default_model="claude-sonnet-4-6",
        get_key_url="",
        free_tier=False,
        keyless=True,
        notes="Uses your Claude Code OAuth session — no API key required.",
        models=[
            ModelInfo("claude-sonnet-4-6", "Claude Sonnet 4.6", 3.0, 15.0),
            ModelInfo("claude-opus-4-8", "Claude Opus 4.8", 15.0, 75.0),
            ModelInfo("claude-haiku-4-5-20251001", "Claude Haiku 4.5", 1.0, 5.0),
        ],
    ),
}


def all_providers() -> List[ProviderInfo]:
    return [_CATALOG[k] for k in ("gemini", "anthropic", "openai", "claude_code")]


def get_provider(key: str) -> Optional[ProviderInfo]:
    return _CATALOG.get(key)


def default_model(key: str) -> Optional[str]:
    info = _CATALOG.get(key)
    return info.default_model if info else None


def model_pricing(provider_key: str, model_id: str) -> Optional[ModelInfo]:
    info = _CATALOG.get(provider_key)
    if not info:
        return None
    for m in info.models:
        if m.id == model_id:
            return m
    return None


def estimate_cost_usd(provider_key: str, model_id: str, input_tokens: int, output_tokens: int) -> float:
    m = model_pricing(provider_key, model_id)
    if not m:
        return 0.0
    return (input_tokens / 1_000_000) * m.input_per_mtok + (output_tokens / 1_000_000) * m.output_per_mtok


def to_public_dict() -> Dict[str, object]:
    """Catalog shape consumed by the SPA (no secrets)."""
    return {
        "default_provider": DEFAULT_PROVIDER,
        "providers": [
            {
                "key": p.key,
                "label": p.label,
                "default_model": p.default_model,
                "free_tier": p.free_tier,
                "keyless": p.keyless,
                "get_key_url": p.get_key_url,
                "notes": p.notes,
                "models": [
                    {
                        "id": m.id,
                        "label": m.label,
                        "input_per_mtok": m.input_per_mtok,
                        "output_per_mtok": m.output_per_mtok,
                    }
                    for m in p.models
                ],
            }
            for p in all_providers()
        ],
    }


def apply_overrides(manifest: Dict[str, object]) -> None:
    """Merge a refreshed manifest (same shape as ``to_public_dict``) into the catalog.

    Best-effort and defensive: malformed entries are ignored so a bad refresh can
    never break the running host.
    """
    providers = manifest.get("providers") if isinstance(manifest, dict) else None
    if not isinstance(providers, list):
        return
    for entry in providers:
        if not isinstance(entry, dict):
            continue
        key = entry.get("key")
        if key not in _CATALOG:
            continue
        try:
            models = [
                ModelInfo(
                    id=str(m["id"]),
                    label=str(m.get("label", m["id"])),
                    input_per_mtok=float(m.get("input_per_mtok", 0.0)),
                    output_per_mtok=float(m.get("output_per_mtok", 0.0)),
                )
                for m in entry.get("models", [])
                if isinstance(m, dict) and m.get("id")
            ]
            base = _CATALOG[key]
            _CATALOG[key] = ProviderInfo(
                key=base.key,
                label=str(entry.get("label", base.label)),
                default_model=str(entry.get("default_model", base.default_model)),
                models=models or base.models,
                get_key_url=str(entry.get("get_key_url", base.get_key_url)),
                free_tier=bool(entry.get("free_tier", base.free_tier)),
                notes=str(entry.get("notes", base.notes)),
            )
        except (KeyError, TypeError, ValueError):
            continue
