"""Canonical tool registry — the single source of truth for both transports.

Wraps a FastMCP instance (built from the SAME ``register_all_tools`` used by the
stdio server) and exposes a vendor-neutral view:

* :meth:`list_specs`  -> ``list[ToolSpec]`` (name, description, JSON schema, group)
* :meth:`call`        -> run a tool by name and return its result as a dict

This isolates FastMCP-internal details (``_tool_manager``, ``call_tool``'s
``TextContent`` return shape) in one place.
"""

from __future__ import annotations

import asyncio
import json
import logging
from typing import Any, Dict, List, Optional

from mcp.server.fastmcp import FastMCP

from providers.base import ToolSpec
from tools.registry import register_all_tools
from tools.tool_groups import group_for_module

logger = logging.getLogger("UnrealMCP")


class ToolRegistry:
    """Vendor-neutral view over the FastMCP tool surface."""

    def __init__(self, mcp: FastMCP) -> None:
        self._mcp = mcp
        self._specs: List[ToolSpec] = self._build_specs()
        self._by_name: Dict[str, ToolSpec] = {s.name: s for s in self._specs}

    @classmethod
    def build(cls, name: str = "UnrealMCP-host") -> "ToolRegistry":
        mcp = FastMCP(name, description="Unreal MCP chat host tool surface")
        register_all_tools(mcp)
        return cls(mcp)

    def _build_specs(self) -> List[ToolSpec]:
        specs: List[ToolSpec] = []
        for tool in self._mcp._tool_manager.list_tools():
            module = getattr(getattr(tool, "fn", None), "__module__", "") or ""
            specs.append(
                ToolSpec(
                    name=tool.name,
                    description=(tool.description or tool.name).strip(),
                    parameters=tool.parameters or {"type": "object", "properties": {}},
                    group=group_for_module(module),
                )
            )
        return specs

    # ------------------------------------------------------------------ #
    # Read API
    # ------------------------------------------------------------------ #

    def list_specs(self) -> List[ToolSpec]:
        return list(self._specs)

    def get(self, name: str) -> Optional[ToolSpec]:
        return self._by_name.get(name)

    def names(self) -> List[str]:
        return [s.name for s in self._specs]

    def groups(self) -> Dict[str, List[str]]:
        out: Dict[str, List[str]] = {}
        for s in self._specs:
            out.setdefault(s.group, []).append(s.name)
        return out

    # ------------------------------------------------------------------ #
    # Execution
    # ------------------------------------------------------------------ #

    async def call(self, name: str, arguments: Dict[str, Any]) -> Dict[str, Any]:
        """Invoke a tool and normalise its result to a dict.

        Never raises: tool/transport errors are returned as
        ``{"success": False, "error": ...}`` so the agentic loop can feed the
        message back to the model instead of crashing the stream.
        """
        if name not in self._by_name:
            return {"success": False, "error": f"Unknown tool: {name}"}
        try:
            # FastMCP runs sync tool functions inline on the event loop; a
            # blocking Unreal command would freeze SSE pings and /api/abort
            # for its whole duration (up to minutes for heavy commands). Run
            # the call on a worker thread with its own event loop so the host
            # stays responsive. Tool functions never touch FastMCP's
            # per-request Context, so a fresh loop per call is safe.
            result = await asyncio.to_thread(
                lambda: asyncio.run(self._mcp.call_tool(name, arguments or {}))
            )
        except Exception as e:  # ToolError / validation / transport
            logger.warning(f"Tool '{name}' raised: {e}")
            return {"success": False, "error": str(e)}
        return self._parse_result(result)

    @staticmethod
    def _parse_result(result: Any) -> Dict[str, Any]:
        # FastMCP returns a sequence of content blocks; tool return values are
        # JSON-serialised into TextContent.text.
        texts: List[str] = []
        if isinstance(result, (list, tuple)):
            for item in result:
                text = getattr(item, "text", None)
                if text is not None:
                    texts.append(text)
        elif isinstance(result, str):
            texts.append(result)

        joined = "".join(texts).strip()
        if not joined:
            return {"success": True}
        try:
            parsed = json.loads(joined)
        except (json.JSONDecodeError, ValueError):
            return {"success": True, "result": joined}
        if isinstance(parsed, dict):
            return parsed
        return {"success": True, "result": parsed}
