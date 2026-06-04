"""
Generate Markdown documentation from FastMCP tool registration.

This walks the registered tools on a :class:`FastMCP` instance and renders a
Markdown catalog of every tool's name, description, and parameters. It is
defensive about the FastMCP internals: it tries the public-ish
``_tool_manager.list_tools()`` API first, then falls back to other shapes so a
minor library change does not break documentation generation.
"""

from typing import Any, Dict, List, Optional

from tools.versioning import MCP_PLUGIN_VERSION, MCP_SCHEMA_VERSION, MCP_TOOLS_VERSION


def _extract_tools(mcp: Any) -> List[Any]:
    """Best-effort extraction of registered Tool objects from a FastMCP server.

    Returns an empty list if no introspection path succeeds.
    """
    # Preferred: FastMCP exposes a ToolManager with list_tools().
    manager = getattr(mcp, "_tool_manager", None)
    if manager is not None:
        list_tools = getattr(manager, "list_tools", None)
        if callable(list_tools):
            try:
                tools = list_tools()
                if tools is not None:
                    return list(tools)
            except Exception:
                pass
        # Fallback: raw dict of tools on the manager.
        raw = getattr(manager, "_tools", None)
        if isinstance(raw, dict):
            return list(raw.values())

    # Fallback: some versions store tools directly on the server.
    raw = getattr(mcp, "_tools", None)
    if isinstance(raw, dict):
        return list(raw.values())
    if isinstance(raw, list):
        return list(raw)

    return []


def _tool_to_record(tool: Any) -> Dict[str, Any]:
    """Normalise a FastMCP Tool (or duck-typed object) into a plain dict."""
    name = getattr(tool, "name", None) or "<unnamed>"
    description = (getattr(tool, "description", None) or "").strip()
    parameters = getattr(tool, "parameters", None)
    if not isinstance(parameters, dict):
        parameters = {}
    return {"name": name, "description": description, "parameters": parameters}


def _format_params(parameters: Dict[str, Any]) -> List[str]:
    """Render a JSON-schema-style parameters dict as Markdown table rows.

    Returns a list of Markdown lines (empty if there are no parameters).
    """
    properties = parameters.get("properties")
    if not isinstance(properties, dict) or not properties:
        return []

    required = parameters.get("required")
    required_set = set(required) if isinstance(required, list) else set()

    lines = [
        "| Parameter | Type | Required | Description |",
        "| --- | --- | --- | --- |",
    ]
    for param_name, schema in properties.items():
        schema = schema if isinstance(schema, dict) else {}
        ptype = schema.get("type")
        if not ptype:
            # Handle anyOf/$ref/enum shapes gracefully.
            if "anyOf" in schema:
                subtypes = [
                    s.get("type", "object")
                    for s in schema.get("anyOf", [])
                    if isinstance(s, dict)
                ]
                ptype = " | ".join(t for t in subtypes if t) or "any"
            elif "enum" in schema:
                ptype = "enum"
            else:
                ptype = "any"
        is_required = "yes" if param_name in required_set else "no"
        desc = str(schema.get("description", "") or "").replace("\n", " ").strip()
        default = schema.get("default")
        if default is not None and desc:
            desc = f"{desc} (default: {default!r})"
        elif default is not None:
            desc = f"default: {default!r}"
        lines.append(f"| `{param_name}` | {ptype} | {is_required} | {desc} |")
    return lines


def build_tool_docs(mcp: Any) -> str:
    """Build the full Markdown documentation string for all registered tools.

    Args:
        mcp: The FastMCP server instance.

    Returns:
        A Markdown document. If no tools can be introspected, a clear notice is
        included instead of raising.
    """
    records = [_tool_to_record(t) for t in _extract_tools(mcp)]
    records.sort(key=lambda r: r["name"])

    header = [
        "# Unreal MCP Tool Reference",
        "",
        f"- Plugin version: `{MCP_PLUGIN_VERSION}`",
        f"- Tools version: `{MCP_TOOLS_VERSION}`",
        f"- Schema version: `{MCP_SCHEMA_VERSION}`",
        f"- Total tools: {len(records)}",
        "",
    ]

    if not records:
        header.append(
            "_No tools could be introspected from the FastMCP instance. "
            "The FastMCP introspection API may have changed._"
        )
        return "\n".join(header) + "\n"

    body: List[str] = []
    for record in records:
        body.append(f"## `{record['name']}`")
        body.append("")
        body.append(record["description"] or "_No description provided._")
        body.append("")
        param_lines = _format_params(record["parameters"])
        if param_lines:
            body.append("**Parameters:**")
            body.append("")
            body.extend(param_lines)
        else:
            body.append("_No parameters._")
        body.append("")

    return "\n".join(header + body) + "\n"


def write_tool_docs(mcp: Any, output_path: Optional[str] = None) -> Dict[str, Any]:
    """Build the docs and optionally write them to ``output_path``.

    Args:
        mcp: The FastMCP server instance.
        output_path: Optional file path to write the Markdown to. If empty/None,
            the docs are only returned (not written).

    Returns:
        A dict with the rendered ``docs`` text, ``tool_count``, and (when
        written) the ``output_path``. On a write failure the docs are still
        returned with a ``write_error`` field set.
    """
    docs = build_tool_docs(mcp)
    tool_count = len(_extract_tools(mcp))
    result: Dict[str, Any] = {"docs": docs, "tool_count": tool_count}

    if output_path:
        try:
            with open(output_path, "w", encoding="utf-8") as handle:
                handle.write(docs)
            result["output_path"] = output_path
        except OSError as exc:
            result["write_error"] = f"Failed to write {output_path}: {exc}"

    return result
