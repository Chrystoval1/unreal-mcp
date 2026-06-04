"""
Response normalization helpers for Unreal MCP tools.

All tools should use these helpers to return consistent response formats.
"""

from typing import Any, Dict, Optional


def success(message: str = "", **data: Any) -> Dict[str, Any]:
    """Build a success response.

    Args:
        message: Optional human-readable message.
        **data: Additional key/value pairs to include in the response.

    Returns:
        ``{"success": True, "message": "...", ...data}``
    """
    result: Dict[str, Any] = {"success": True}
    if message:
        result["message"] = message
    result.update(data)
    return result


def error(message: str, hint: Optional[str] = None, **context: Any) -> Dict[str, Any]:
    """Build an error response.

    Backward compatible: ``error("msg")`` still returns
    ``{"success": False, "error": "msg"}``. Supplying ``hint`` and/or extra
    keyword context enriches the payload with actionable guidance.

    Args:
        message: Human-readable error description.
        hint: Optional actionable hint (e.g. how to fix the input or which
            Unreal precondition was not met).
        **context: Optional extra key/value pairs for diagnostic context
            (e.g. ``command="spawn_actor"``). ``None`` values are dropped.

    Returns:
        ``{"success": False, "error": "...", ["hint": "...", ...context]}``
    """
    result: Dict[str, Any] = {"success": False, "error": message}
    if hint:
        result["hint"] = hint
    for key, value in context.items():
        if value is not None:
            result[key] = value
    return result


CONNECTION_ERROR = error("Failed to connect to Unreal Engine")
NO_RESPONSE_ERROR = error("No response from Unreal Engine")


def unwrap(response: Optional[Dict[str, Any]]) -> Dict[str, Any]:
    """Normalise a raw bridge response into a flat success/error dict.

    The C++ bridge wraps handler results as either:
        ``{"status": "success", "result": {...}}``
    or:
        ``{"status": "error", "error": "..."}``

    This helper strips that envelope so every tool can return a uniform shape.
    """
    if response is None:
        return NO_RESPONSE_ERROR

    # Bridge-level error
    if response.get("status") == "error":
        msg = response.get("error") or response.get("message", "Unknown error")
        return error(msg)

    # Bridge-level success with nested result
    if response.get("status") == "success" and isinstance(response.get("result"), dict):
        inner = dict(response["result"])
        # If the handler already put a success flag, respect it
        if "success" not in inner:
            inner["success"] = True
        return inner

    # Passthrough for responses that are already flat
    return response


def unwrap_list(response: Optional[Dict[str, Any]], key: str) -> list:
    """Unwrap a bridge response and extract a list field.

    Convenience for tools that return a list (actors, assets, materials, ...).
    Returns an empty list on error or missing key.
    """
    data = unwrap(response)
    if not data.get("success", True):
        return []
    return data.get(key, [])


# --------------------------------------------------------------------------- #
# Optional validation/coercion helpers (re-exported for convenient reuse).
#
# These live in tools.validation; they are re-exported here so callers can do
# ``from tools.response import coerce_vector3, require`` alongside ``error``.
# The import is guarded so response.py remains importable even if validation.py
# is unavailable for any reason.
# --------------------------------------------------------------------------- #
try:  # pragma: no cover - defensive re-export
    from tools.validation import (  # noqa: F401
        ValidationError,
        coerce_bool,
        coerce_float,
        coerce_int,
        coerce_vector3,
        coerce_vector4,
        require,
        validate_path,
    )
except ImportError:  # pragma: no cover
    pass
