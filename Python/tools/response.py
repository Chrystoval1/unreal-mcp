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


def error(message: str) -> Dict[str, Any]:
    """Build an error response.

    Args:
        message: Human-readable error description.

    Returns:
        ``{"success": False, "error": "..."}``
    """
    return {"success": False, "error": message}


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
