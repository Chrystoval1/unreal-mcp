"""Phase 2 — SecretStore encrypted-file path (deterministic, keyring forced off)."""

import pytest

import secret_store
from secret_store import SecretStore


@pytest.fixture
def file_store(tmp_path, monkeypatch):
    monkeypatch.setattr(secret_store, "_usable_keyring", lambda: None)
    return SecretStore(config_dir=tmp_path)


def test_mode_is_encrypted_file(file_store):
    assert file_store.mode == "encrypted_file"
    assert file_store.protection == "reduced"


def test_roundtrip_and_encrypted_on_disk(file_store, tmp_path):
    file_store.set_key("openai", "sk-secret-roundtrip-123")
    assert file_store.get_key("openai") == "sk-secret-roundtrip-123"
    raw = (tmp_path / "secrets.enc").read_bytes()
    assert b"sk-secret-roundtrip-123" not in raw  # never plaintext at rest


def test_persists_across_instances(tmp_path, monkeypatch):
    monkeypatch.setattr(secret_store, "_usable_keyring", lambda: None)
    a = SecretStore(config_dir=tmp_path)
    a.set_key("gemini", "g-key-xyz")
    b = SecretStore(config_dir=tmp_path)
    assert b.get_key("gemini") == "g-key-xyz"


def test_delete_and_remove_all(file_store, tmp_path):
    file_store.set_key("gemini", "g1")
    file_store.set_key("anthropic", "a1")
    assert set(file_store.providers_with_keys()) == {"gemini", "anthropic"}
    file_store.delete_key("gemini")
    assert file_store.providers_with_keys() == ["anthropic"]
    file_store.remove_all()
    assert file_store.providers_with_keys() == []
    assert not (tmp_path / "secrets.enc").exists()
    assert not (tmp_path / "master.key").exists()


def test_unknown_provider_rejected(file_store):
    with pytest.raises(ValueError):
        file_store.set_key("bogus", "x")
    with pytest.raises(ValueError):
        file_store.get_key("bogus")


def test_empty_key_rejected(file_store):
    with pytest.raises(ValueError):
        file_store.set_key("openai", "   ")


def test_status_shape(file_store):
    st = file_store.status()
    assert st["mode"] == "encrypted_file"
    assert "protection" in st
    assert isinstance(st["providers_with_keys"], list)
