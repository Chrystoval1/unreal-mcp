"""
Optional input validation and type coercion helpers for Unreal MCP tools.

These are OPTIONAL utilities. Existing tools are not required to use them, but
new tools (and refactors) can adopt them for consistent, fail-fast validation
of parameters before they are sent to the C++ bridge.

All coercion helpers raise ``ValidationError`` on bad input so callers can
translate the failure into a uniform error response via ``response.error``.

Example:
    from tools.validation import coerce_vector3, require, ValidationError
    from tools.response import error

    try:
        require(params, ["actor_name"])
        loc = coerce_vector3(location, default=[0.0, 0.0, 0.0])
    except ValidationError as exc:
        return error(str(exc), hint="Provide location as [X, Y, Z] floats.")
"""

from typing import Any, Dict, Iterable, List, Optional, Sequence


class ValidationError(ValueError):
    """Raised when an MCP tool parameter fails validation or coercion."""


# --------------------------------------------------------------------------- #
# Scalar coercion
# --------------------------------------------------------------------------- #

_TRUE_STRINGS = {"true", "1", "yes", "on", "y", "t"}
_FALSE_STRINGS = {"false", "0", "no", "off", "n", "f"}


def coerce_bool(value: Any, *, field: str = "value") -> bool:
    """Coerce a loosely-typed value into a ``bool``.

    Accepts native bools, common truthy/falsy strings, and 0/1 numerics.

    Raises:
        ValidationError: if the value cannot be interpreted as a boolean.
    """
    if isinstance(value, bool):
        return value
    if isinstance(value, (int, float)) and not isinstance(value, bool):
        if value in (0, 1):
            return bool(value)
        raise ValidationError(f"{field}: cannot coerce number {value!r} to bool")
    if isinstance(value, str):
        token = value.strip().lower()
        if token in _TRUE_STRINGS:
            return True
        if token in _FALSE_STRINGS:
            return False
        raise ValidationError(f"{field}: cannot coerce string {value!r} to bool")
    raise ValidationError(f"{field}: cannot coerce {type(value).__name__} to bool")


def coerce_float(value: Any, *, field: str = "value") -> float:
    """Coerce a value into a ``float``.

    Raises:
        ValidationError: if the value cannot be parsed as a float.
    """
    if isinstance(value, bool):
        raise ValidationError(f"{field}: bool is not a valid float")
    if isinstance(value, (int, float)):
        return float(value)
    if isinstance(value, str):
        try:
            return float(value.strip())
        except ValueError as exc:
            raise ValidationError(
                f"{field}: cannot coerce string {value!r} to float"
            ) from exc
    raise ValidationError(f"{field}: cannot coerce {type(value).__name__} to float")


def coerce_int(value: Any, *, field: str = "value") -> int:
    """Coerce a value into an ``int``.

    Floats with a fractional part are rejected.

    Raises:
        ValidationError: if the value cannot be parsed as an integer.
    """
    if isinstance(value, bool):
        raise ValidationError(f"{field}: bool is not a valid int")
    if isinstance(value, int):
        return value
    if isinstance(value, float):
        if value.is_integer():
            return int(value)
        raise ValidationError(f"{field}: float {value!r} is not an integer")
    if isinstance(value, str):
        try:
            return int(value.strip())
        except ValueError as exc:
            raise ValidationError(
                f"{field}: cannot coerce string {value!r} to int"
            ) from exc
    raise ValidationError(f"{field}: cannot coerce {type(value).__name__} to int")


# --------------------------------------------------------------------------- #
# Vector / list coercion
# --------------------------------------------------------------------------- #

def _coerce_float_list(value: Any, length: int, field: str) -> List[float]:
    if value is None:
        raise ValidationError(f"{field}: expected {length} numbers, got None")
    if not isinstance(value, Sequence) or isinstance(value, (str, bytes)):
        raise ValidationError(
            f"{field}: expected a sequence of {length} numbers, "
            f"got {type(value).__name__}"
        )
    seq = list(value)
    if len(seq) != length:
        raise ValidationError(
            f"{field}: expected {length} numbers, got {len(seq)}"
        )
    return [coerce_float(v, field=f"{field}[{i}]") for i, v in enumerate(seq)]


def coerce_vector3(
    value: Any,
    *,
    default: Optional[Sequence[float]] = None,
    field: str = "vector",
) -> List[float]:
    """Coerce a value into a 3-element list of floats ``[X, Y, Z]``.

    Args:
        value: The incoming value (list/tuple of 3 numbers, or None).
        default: Optional fallback returned (as a new list) when ``value`` is None.
        field: Field name used in error messages.

    Raises:
        ValidationError: if the value is not a 3-element numeric sequence and no
            default is supplied.
    """
    if value is None:
        if default is not None:
            return _coerce_float_list(default, 3, field)
        raise ValidationError(f"{field}: expected [X, Y, Z], got None")
    return _coerce_float_list(value, 3, field)


def coerce_vector4(
    value: Any,
    *,
    default: Optional[Sequence[float]] = None,
    field: str = "vector4",
) -> List[float]:
    """Coerce a value into a 4-element list of floats (e.g. an RGBA color).

    Raises:
        ValidationError: if the value is not a 4-element numeric sequence and no
            default is supplied.
    """
    if value is None:
        if default is not None:
            return _coerce_float_list(default, 4, field)
        raise ValidationError(f"{field}: expected 4 numbers, got None")
    return _coerce_float_list(value, 4, field)


# --------------------------------------------------------------------------- #
# Required-keys and path validation
# --------------------------------------------------------------------------- #

def require(params: Dict[str, Any], keys: Iterable[str]) -> None:
    """Ensure that all ``keys`` are present and non-empty in ``params``.

    A value is considered missing if it is absent, ``None``, or an empty string.

    Raises:
        ValidationError: listing every missing key.
    """
    if not isinstance(params, dict):
        raise ValidationError(
            f"params must be a dict, got {type(params).__name__}"
        )
    missing = [
        key
        for key in keys
        if key not in params
        or params[key] is None
        or (isinstance(params[key], str) and params[key].strip() == "")
    ]
    if missing:
        raise ValidationError(
            "Missing required parameter(s): " + ", ".join(missing)
        )


def validate_path(
    value: Any,
    *,
    field: str = "path",
    require_game_root: bool = False,
) -> str:
    """Validate and normalise an Unreal content/object path.

    Trims surrounding whitespace and rejects empty values. Optionally enforces
    that the path begins with a recognised Unreal mount root.

    Args:
        value: The path string to validate.
        field: Field name used in error messages.
        require_game_root: If True, the path must start with a known mount
            root (``/Game/``, ``/Engine/``, ``/Script/``, or ``/Plugins/``).

    Returns:
        The trimmed path string.

    Raises:
        ValidationError: if the path is empty or fails the root check.
    """
    if not isinstance(value, str):
        raise ValidationError(
            f"{field}: expected a string path, got {type(value).__name__}"
        )
    path = value.strip()
    if not path:
        raise ValidationError(f"{field}: path must not be empty")
    if require_game_root:
        roots = ("/Game/", "/Engine/", "/Script/", "/Plugins/")
        if not path.startswith(roots):
            raise ValidationError(
                f"{field}: path {path!r} must start with one of "
                + ", ".join(roots)
            )
    return path
