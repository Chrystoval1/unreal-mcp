"""Phase 1 — vendor schema serialization (the riskiest translation layer)."""

from providers import schema as S
from providers.base import ToolSpec

OPTIONAL = {
    "type": "object",
    "title": "Args",
    "properties": {
        "name": {"title": "Name", "type": "string"},
        "count": {
            "anyOf": [{"type": "integer"}, {"type": "null"}],
            "default": None,
            "title": "Count",
        },
    },
    "required": ["name"],
}

NESTED_REF = {
    "type": "object",
    "properties": {"loc": {"$ref": "#/$defs/Vec"}},
    "required": ["loc"],
    "$defs": {
        "Vec": {
            "type": "object",
            "title": "Vec",
            "properties": {"x": {"type": "number"}, "y": {"type": "number"}},
            "required": ["x", "y"],
        }
    },
}

TYPE_UNION = {
    "type": "object",
    "properties": {"p": {"type": ["string", "null"]}},
    "required": [],
}

EMPTY = {"type": "object", "properties": {}}


# --------------------------- ref inlining --------------------------- #

def test_inline_defs_removes_refs():
    inlined = S.inline_defs(NESTED_REF)
    assert "$defs" not in inlined
    loc = inlined["properties"]["loc"]
    assert "$ref" not in loc
    assert loc["type"] == "object"
    assert set(loc["properties"]) == {"x", "y"}


def test_inline_defs_does_not_mutate_input():
    before = {"properties": {"a": {"$ref": "#/$defs/Z"}}, "$defs": {"Z": {"type": "string"}}}
    snapshot = repr(before)
    S.inline_defs(before)
    assert repr(before) == snapshot


# --------------------------- anthropic --------------------------- #

def test_anthropic_strips_cosmetic_keeps_structure():
    out = S.anthropic_input_schema(OPTIONAL)
    assert "title" not in out
    assert out["type"] == "object"
    assert set(out["properties"]) == {"name", "count"}
    assert out["required"] == ["name"]  # unchanged


def test_to_anthropic_tools_shape():
    tools = [ToolSpec("spawn", "Spawn an actor", OPTIONAL, "editor")]
    out = S.to_anthropic_tools(tools)
    assert out[0]["name"] == "spawn"
    assert out[0]["description"] == "Spawn an actor"
    assert "input_schema" in out[0]


# --------------------------- openai strict --------------------------- #

def test_openai_strict_all_required_and_no_additional():
    out = S.openai_function_parameters(OPTIONAL)
    assert out["additionalProperties"] is False
    assert set(out["required"]) == {"name", "count"}  # ALL keys required under strict


def test_openai_strict_makes_optional_nullable():
    out = S.openai_function_parameters(OPTIONAL)
    count = out["properties"]["count"]
    # count was optional -> must accept null
    types = []
    if "anyOf" in count:
        types = [s.get("type") for s in count["anyOf"]]
    assert "null" in types
    # name was required -> not forced nullable
    assert out["properties"]["name"]["type"] == "string"


def test_openai_strict_recurses_into_nested_objects():
    out = S.openai_function_parameters(NESTED_REF)
    loc = out["properties"]["loc"]
    assert loc["additionalProperties"] is False
    assert set(loc["required"]) == {"x", "y"}


def test_openai_strict_drops_default_and_title():
    out = S.openai_function_parameters(OPTIONAL)
    assert "title" not in out
    assert "default" not in out["properties"]["count"]


def test_to_openai_tools_shape():
    tools = [ToolSpec("spawn", "Spawn", OPTIONAL, "editor")]
    out = S.to_openai_tools(tools)
    assert out[0]["type"] == "function"
    assert out[0]["function"]["name"] == "spawn"
    assert out[0]["function"]["strict"] is True


# --------------------------- gemini --------------------------- #

def test_gemini_collapses_anyof_null_to_nullable():
    out = S.gemini_function_parameters(OPTIONAL)
    count = out["properties"]["count"]
    assert count["type"] == "integer"
    assert count.get("nullable") is True
    assert "anyOf" not in count


def test_gemini_type_union_to_nullable():
    out = S.gemini_function_parameters(TYPE_UNION)
    p = out["properties"]["p"]
    assert p["type"] == "string"
    assert p.get("nullable") is True


def test_gemini_strips_unsupported_keys():
    out = S.gemini_function_parameters(OPTIONAL)
    assert "title" not in out
    assert "additionalProperties" not in out
    assert "default" not in out["properties"]["count"]


def test_gemini_empty_params_returns_none():
    assert S.gemini_function_parameters(EMPTY) is None


def test_to_gemini_tools_omits_params_for_noarg_tool():
    tools = [ToolSpec("ping", "no args", EMPTY, "core")]
    out = S.to_gemini_tools(tools)
    decl = out[0]["function_declarations"][0]
    assert decl["name"] == "ping"
    assert "parameters" not in decl  # empty object omitted


def test_to_gemini_tools_inlines_refs():
    tools = [ToolSpec("move", "move", NESTED_REF, "editor")]
    out = S.to_gemini_tools(tools)
    decl = out[0]["function_declarations"][0]
    loc = decl["parameters"]["properties"]["loc"]
    assert "$ref" not in loc
    assert loc["type"] == "object"
