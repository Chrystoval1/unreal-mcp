"""Translate canonical JSON-schema tool params into each vendor's tool format.

Pydantic/FastMCP emit standard JSON Schema (with ``$defs``/``$ref`` for nested
models, ``anyOf`` for ``Optional[...]``, cosmetic ``title``s, etc.). Each vendor
accepts a different subset:

* **Anthropic** — near-standard JSON Schema as ``input_schema`` (tolerant).
* **OpenAI** (strict function calling) — every property must be in ``required``
  and objects need ``additionalProperties: false``; optional params become
  nullable rather than forced-mandatory.
* **Gemini** — an OpenAPI-3.0 subset: no ``$ref``, no ``additionalProperties``,
  ``nullable`` instead of ``"null"`` in a type union; single string ``type``.

All functions are pure and deep-copy their inputs (the registry's schemas are
never mutated).
"""

from __future__ import annotations

import copy
from typing import Any, Dict, List, Optional

from providers.base import ToolSpec

_COSMETIC_KEYS = ("title", "$schema")


# --------------------------------------------------------------------------- #
# $ref / $defs inlining (shared by all vendors)
# --------------------------------------------------------------------------- #


def inline_defs(schema: Dict[str, Any]) -> Dict[str, Any]:
    """Return a copy of ``schema`` with all ``$ref`` inlined and ``$defs`` removed."""
    schema = copy.deepcopy(schema)
    defs = schema.pop("$defs", {}) or schema.pop("definitions", {}) or {}
    return _inline(schema, defs)


def _inline(node: Any, defs: Dict[str, Any], _depth: int = 0) -> Any:
    if _depth > 50:  # guard against pathological recursive models
        return node
    if isinstance(node, list):
        return [_inline(v, defs, _depth + 1) for v in node]
    if not isinstance(node, dict):
        return node
    if "$ref" in node:
        ref_name = str(node["$ref"]).split("/")[-1]
        target = defs.get(ref_name, {})
        merged = _inline(copy.deepcopy(target), defs, _depth + 1)
        if isinstance(merged, dict):
            for key, value in node.items():
                if key != "$ref":
                    merged[key] = _inline(value, defs, _depth + 1)
        return merged
    return {k: _inline(v, defs, _depth + 1) for k, v in node.items()}


def _strip(node: Any, keys: tuple) -> Any:
    if isinstance(node, list):
        return [_strip(v, keys) for v in node]
    if isinstance(node, dict):
        return {k: _strip(v, keys) for k, v in node.items() if k not in keys}
    return node


def _ensure_object(schema: Dict[str, Any]) -> Dict[str, Any]:
    """Guarantee a top-level object schema with a properties map."""
    if schema.get("type") != "object" and "properties" not in schema:
        return {"type": "object", "properties": {}}
    schema.setdefault("type", "object")
    schema.setdefault("properties", {})
    return schema


# --------------------------------------------------------------------------- #
# Anthropic
# --------------------------------------------------------------------------- #


def anthropic_input_schema(parameters: Dict[str, Any]) -> Dict[str, Any]:
    schema = _strip(inline_defs(parameters), _COSMETIC_KEYS)
    return _ensure_object(schema)


def to_anthropic_tools(tools: List[ToolSpec]) -> List[Dict[str, Any]]:
    return [
        {
            "name": t.name,
            "description": t.description or t.name,
            "input_schema": anthropic_input_schema(t.parameters),
        }
        for t in tools
    ]


# --------------------------------------------------------------------------- #
# OpenAI (strict function calling)
# --------------------------------------------------------------------------- #

# Keys not supported (or unhelpful) under OpenAI strict mode.
_OPENAI_DROP_KEYS = ("title", "$schema", "default", "examples", "format")


def _allow_null_enum(sub: Dict[str, Any]) -> None:
    """If a node carries enum/const, ensure null is a permitted value (strict)."""
    if "enum" in sub and isinstance(sub["enum"], list) and None not in sub["enum"]:
        sub["enum"] = list(sub["enum"]) + [None]
    if "const" in sub:
        sub["enum"] = [sub.pop("const"), None]


def _make_nullable(sub: Dict[str, Any]) -> Dict[str, Any]:
    sub = dict(sub)
    if "anyOf" in sub:
        if not any(s.get("type") == "null" for s in sub["anyOf"]):
            sub["anyOf"] = list(sub["anyOf"]) + [{"type": "null"}]
        return sub
    t = sub.get("type")
    if t is None:
        return sub
    if isinstance(t, list):
        if "null" not in t:
            sub["type"] = list(t) + ["null"]
    else:
        sub["type"] = [t, "null"]
    # A nullable type must also permit null in any sibling enum/const.
    _allow_null_enum(sub)
    return sub


def _strictify(node: Any) -> Any:
    if isinstance(node, list):
        return [_strictify(v) for v in node]
    if not isinstance(node, dict):
        return node
    node = {k: v for k, v in node.items() if k not in _OPENAI_DROP_KEYS}

    if "anyOf" in node:
        node["anyOf"] = [_strictify(s) for s in node["anyOf"]]
    if "items" in node:
        node["items"] = _strictify(node["items"])

    if node.get("type") == "object" or "properties" in node:
        orig_required = set(node.get("required", []))
        props = node.get("properties", {}) or {}
        new_props: Dict[str, Any] = {}
        for key, sub in props.items():
            strict_sub = _strictify(sub)
            if key not in orig_required:
                strict_sub = _make_nullable(strict_sub)
            new_props[key] = strict_sub
        node["properties"] = new_props
        node["required"] = list(new_props.keys())  # strict: ALL keys required
        node["additionalProperties"] = False
        node.setdefault("type", "object")
    return node


def _has_free_form_map(node: Any) -> bool:
    """True if the schema contains an open-ended map (``additionalProperties`` as a
    value-schema), which OpenAI strict mode cannot represent."""
    if isinstance(node, list):
        return any(_has_free_form_map(x) for x in node)
    if not isinstance(node, dict):
        return False
    if isinstance(node.get("additionalProperties"), dict):
        return True
    if "items" in node and _has_free_form_map(node["items"]):
        return True
    for sub in (node.get("properties") or {}).values():
        if _has_free_form_map(sub):
            return True
    for sub in node.get("anyOf", []):
        if _has_free_form_map(sub):
            return True
    return False


def _lenient_openai(schema: Dict[str, Any]) -> Dict[str, Any]:
    """Non-strict cleanup: inline + drop cosmetic keys but PRESERVE map value-schemas."""
    return _strip(schema, ("title", "$schema"))


def openai_function_parameters(parameters: Dict[str, Any]) -> Dict[str, Any]:
    schema = _ensure_object(inline_defs(parameters))
    return _strictify(schema)


def to_openai_tools(tools: List[ToolSpec], *, strict: bool = True) -> List[Dict[str, Any]]:
    """Chat Completions tool format.

    Strict mode is applied per-tool. Tools whose params contain a free-form map
    (e.g. ``Dict[str, float]``) cannot be expressed under strict mode without
    silently dropping the value schema, so those tools fall back to ``strict:false``
    with the map preserved — otherwise the model could never populate them.
    """
    out: List[Dict[str, Any]] = []
    for t in tools:
        inlined = _ensure_object(inline_defs(t.parameters))
        if strict and not _has_free_form_map(inlined):
            params = _strictify(inlined)
            strict_flag = True
        else:
            params = _lenient_openai(inlined)
            strict_flag = False
        out.append(
            {
                "type": "function",
                "function": {
                    "name": t.name,
                    "description": t.description or t.name,
                    "parameters": params,
                    "strict": strict_flag,
                },
            }
        )
    return out


# --------------------------------------------------------------------------- #
# Gemini (OpenAPI 3.0 subset)
# --------------------------------------------------------------------------- #

_GEMINI_DROP_KEYS = (
    "title",
    "$schema",
    "default",
    "examples",
    "additionalProperties",
    "const",
    "$defs",
    "definitions",
)


def _sanitize_gemini(node: Any) -> Any:
    if isinstance(node, list):
        return [_sanitize_gemini(v) for v in node]
    if not isinstance(node, dict):
        return node
    node = {k: v for k, v in node.items() if k not in _GEMINI_DROP_KEYS}

    # anyOf -> drop the null member, mark nullable; collapse a single remaining type.
    if "anyOf" in node:
        subs = node.pop("anyOf")
        non_null = [s for s in subs if isinstance(s, dict) and s.get("type") != "null"]
        had_null = any(isinstance(s, dict) and s.get("type") == "null" for s in subs)
        if len(non_null) == 1:
            merged = _sanitize_gemini(non_null[0])
            if isinstance(merged, dict):
                if had_null:
                    merged["nullable"] = True
                if "description" in node and "description" not in merged:
                    merged["description"] = node["description"]
            return merged
        node["anyOf"] = [_sanitize_gemini(s) for s in non_null]
        if had_null:
            node["nullable"] = True

    # JSON-schema type union -> single string type + nullable.
    t = node.get("type")
    if isinstance(t, list):
        non_null = [x for x in t if x != "null"]
        node["type"] = non_null[0] if non_null else "string"
        if "null" in t:
            node["nullable"] = True

    if "properties" in node:
        node["properties"] = {k: _sanitize_gemini(v) for k, v in node["properties"].items()}
    if "items" in node:
        node["items"] = _sanitize_gemini(node["items"])
    return node


def gemini_function_parameters(parameters: Dict[str, Any]) -> Optional[Dict[str, Any]]:
    """Return a Gemini-safe parameter schema, or ``None`` for a no-arg tool."""
    schema = _sanitize_gemini(_ensure_object(inline_defs(parameters)))
    if schema.get("type") == "object" and not schema.get("properties"):
        return None  # Gemini rejects empty-object params; omit instead.
    return schema


def to_gemini_tools(tools: List[ToolSpec]) -> List[Dict[str, Any]]:
    """A single Gemini ``Tool`` containing all function declarations."""
    declarations: List[Dict[str, Any]] = []
    for t in tools:
        decl: Dict[str, Any] = {"name": t.name, "description": t.description or t.name}
        params = gemini_function_parameters(t.parameters)
        if params is not None:
            decl["parameters"] = params
        declarations.append(decl)
    return [{"function_declarations": declarations}]
