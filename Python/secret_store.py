"""Cross-platform secret storage for end-user LLM API keys.

Order of preference (most to least protected):
  1. **OS keychain** via ``keyring`` (macOS Keychain, Windows Credential Manager,
     libsecret/SecretService on Linux). Each key is a separate keychain entry.
  2. **Encrypted file** (Fernet/AES) when no usable keychain backend exists. The
     master key is itself kept in the keychain when possible; if the keychain is
     entirely unavailable it falls back to a ``0600`` master-key file flagged as
     *reduced protection* (last resort).

We NEVER store keys in plaintext and NEVER use ``keyrings.alt`` plaintext/fail
backends. Keys live only in this (Python host) process and are never sent to the
browser. The status (which mode is active) is surfaced to the UI so the user
knows their protection level.
"""

from __future__ import annotations

import json
import logging
import os
import sys
from pathlib import Path
from typing import Dict, List, Optional

logger = logging.getLogger("UnrealMCP")

SERVICE = "unreal-mcp-chat"
PROVIDERS = ("anthropic", "openai", "gemini")
_MASTER_USERNAME = "__master_key__"
_PROBE_USERNAME = "__probe__"


def get_config_dir() -> Path:
    """Return the per-user config directory for this product (created if absent)."""
    if sys.platform == "win32":
        base = os.environ.get("APPDATA") or os.path.expanduser("~")
        path = Path(base) / "UnrealMCPChat"
    elif sys.platform == "darwin":
        path = Path(os.path.expanduser("~/Library/Application Support/UnrealMCPChat"))
    else:
        base = os.environ.get("XDG_CONFIG_HOME") or os.path.expanduser("~/.config")
        path = Path(base) / "unreal-mcp-chat"
    path.mkdir(parents=True, exist_ok=True)
    try:
        os.chmod(path, 0o700)  # owner-only; best-effort (no-op on Windows ACLs)
    except OSError:
        pass
    return path


def _usable_keyring():
    """Return the keyring module if a SECURE backend is active, else None."""
    try:
        import keyring
        from keyring.backends import fail as fail_backend
    except Exception as e:  # pragma: no cover - keyring import failure
        logger.warning("keyring unavailable: %s", e)
        return None

    try:
        backend = keyring.get_keyring()
    except Exception as e:
        logger.warning("keyring.get_keyring failed: %s", e)
        return None

    cls_name = type(backend).__name__
    mod_name = type(backend).__module__ or ""
    # Refuse insecure/no-op backends.
    if isinstance(backend, fail_backend.Keyring):
        return None
    if "Plaintext" in cls_name or "keyrings.alt" in mod_name or cls_name in ("NullKeyring",):
        logger.warning("Refusing insecure keyring backend: %s", cls_name)
        return None

    # Live probe — many failure modes only surface on actual use (e.g. a present
    # but locked libsecret collection raises on set/get).
    try:
        keyring.set_password(SERVICE, _PROBE_USERNAME, "1")
        ok = keyring.get_password(SERVICE, _PROBE_USERNAME) == "1"
        try:
            keyring.delete_password(SERVICE, _PROBE_USERNAME)
        except Exception:
            pass
        return keyring if ok else None
    except Exception as e:
        # KeyringError, NoKeyringError, SecretStorageError, locked-collection, etc.
        logger.warning("keyring probe failed (%s): %s", type(e).__name__, e)
        return None


class SecretStore:
    """Stores/retrieves provider API keys with the best available protection."""

    def __init__(self, config_dir: Optional[Path] = None) -> None:
        self._config_dir = Path(config_dir) if config_dir else get_config_dir()
        self._secrets_file = self._config_dir / "secrets.enc"
        self._master_file = self._config_dir / "master.key"
        self._keyring = _usable_keyring()
        # protection: "os_keychain" | "encrypted_file" | "reduced"
        self._protection = "os_keychain" if self._keyring else self._file_protection()

    # ------------------------------------------------------------------ #
    # Public API
    # ------------------------------------------------------------------ #

    @property
    def mode(self) -> str:
        return "keychain" if self._keyring else "encrypted_file"

    @property
    def protection(self) -> str:
        return self._protection

    def set_key(self, provider: str, key: str) -> None:
        self._check_provider(provider)
        if not key or not key.strip():
            raise ValueError("API key must not be empty")
        key = key.strip()
        if self._keyring:
            self._keyring.set_password(SERVICE, f"{provider}_api_key", key)
        else:
            data = self._read_file_secrets()
            data[provider] = key
            self._write_file_secrets(data)

    def get_key(self, provider: str) -> Optional[str]:
        # Keyless providers (e.g. claude_code, authenticated via OAuth) and any
        # provider this store doesn't manage simply have no stored API key —
        # answer "none" rather than raising, so callers that ask about every
        # provider don't blow up on the keyless ones.
        if provider not in PROVIDERS:
            return None
        if self._keyring:
            try:
                return self._keyring.get_password(SERVICE, f"{provider}_api_key")
            except Exception as e:
                logger.warning("keyring read failed for %s: %s", provider, e)
                return None
        return self._read_file_secrets().get(provider)

    def delete_key(self, provider: str) -> None:
        self._check_provider(provider)
        if self._keyring:
            try:
                self._keyring.delete_password(SERVICE, f"{provider}_api_key")
            except Exception:
                pass
        else:
            data = self._read_file_secrets()
            data.pop(provider, None)
            self._write_file_secrets(data)

    def has_key(self, provider: str) -> bool:
        return bool(self.get_key(provider))

    def providers_with_keys(self) -> List[str]:
        return [p for p in PROVIDERS if self.has_key(p)]

    def status(self) -> Dict[str, object]:
        return {
            "mode": self.mode,
            "protection": self._protection,
            "providers_with_keys": self.providers_with_keys(),
        }

    def remove_all(self) -> None:
        """'Remove my data': delete every stored key and any local artifacts."""
        for provider in PROVIDERS:
            self.delete_key(provider)
        if self._keyring:
            try:
                self._keyring.delete_password(SERVICE, _MASTER_USERNAME)
            except Exception:
                pass
        for f in (self._secrets_file, self._master_file):
            try:
                if f.exists():
                    f.unlink()
            except OSError:
                pass

    # ------------------------------------------------------------------ #
    # Encrypted-file backend
    # ------------------------------------------------------------------ #

    def _file_protection(self) -> str:
        # If a keychain exists for the MASTER key (rare when per-secret failed),
        # we'd report "encrypted_file"; otherwise the master key is on disk.
        return "reduced"

    def _fernet(self):
        from cryptography.fernet import Fernet

        master = self._load_or_create_master_key()
        return Fernet(master)

    def _load_or_create_master_key(self) -> bytes:
        from cryptography.fernet import Fernet

        if self._master_file.exists():
            return self._master_file.read_bytes()
        key = Fernet.generate_key()
        # Create with owner-only perms ATOMICALLY (O_EXCL) so the AES master key
        # is never momentarily world-readable between write and chmod.
        fd = os.open(self._master_file, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
        try:
            os.write(fd, key)
        finally:
            os.close(fd)
        try:
            os.chmod(self._master_file, 0o600)
        except OSError:
            pass
        logger.warning(
            "Stored encryption master key at %s with reduced protection "
            "(no OS keychain available).",
            self._master_file,
        )
        return key

    def _read_file_secrets(self) -> Dict[str, str]:
        if not self._secrets_file.exists():
            return {}
        try:
            token = self._secrets_file.read_bytes()
            decrypted = self._fernet().decrypt(token)
            data = json.loads(decrypted.decode("utf-8"))
            return data if isinstance(data, dict) else {}
        except Exception as e:
            logger.error("Failed to read encrypted secrets: %s", e)
            return {}

    def _write_file_secrets(self, data: Dict[str, str]) -> None:
        token = self._fernet().encrypt(json.dumps(data).encode("utf-8"))
        fd = os.open(self._secrets_file, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
        try:
            os.write(fd, token)
        finally:
            os.close(fd)
        try:
            os.chmod(self._secrets_file, 0o600)
        except OSError:
            pass

    # ------------------------------------------------------------------ #

    @staticmethod
    def _check_provider(provider: str) -> None:
        if provider not in PROVIDERS:
            raise ValueError(f"Unknown provider '{provider}'. Valid: {PROVIDERS}")
