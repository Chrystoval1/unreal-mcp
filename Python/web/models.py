"""Pydantic request/response models — input validation at the HTTP boundary."""

from __future__ import annotations

from typing import List, Optional

from pydantic import BaseModel, Field


class ChatRequest(BaseModel):
    """A new user turn. Conversation history + loaded groups live server-side,
    keyed by ``conversation_id`` (single-driver session)."""

    conversation_id: str = Field(min_length=1, max_length=128)
    message: str
    provider: str
    model: Optional[str] = None
    code_execution_enabled: bool = False
    allow_destructive: bool = False
    approved_tools: List[str] = Field(default_factory=list)
    system: Optional[str] = None
    reset: bool = False


class AbortRequest(BaseModel):
    conversation_id: str


class SetKeyRequest(BaseModel):
    provider: str
    api_key: str = Field(min_length=1)


class TestProviderRequest(BaseModel):
    provider: str
    model: Optional[str] = None


class OAuthCompleteRequest(BaseModel):
    # The ``code#state`` string pasted from the Claude Code callback page.
    code: str = Field(min_length=1)


class CatalogRefreshRequest(BaseModel):
    # Either a manifest URL to fetch, or an inline manifest (for offline/manual use).
    url: Optional[str] = None
    manifest: Optional[dict] = None
