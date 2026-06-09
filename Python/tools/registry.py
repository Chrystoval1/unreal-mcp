"""
Single registration entry point for all Unreal MCP tools.

Both the stdio server (``unreal_mcp_server.py``) and the web chat host build
their tool surface by calling :func:`register_all_tools` against a FastMCP
instance. This guarantees both transports expose the EXACT same 296 tools with
no duplication.
"""

from mcp.server.fastmcp import FastMCP

from tools.editor_tools import register_editor_tools
from tools.blueprint_tools import register_blueprint_tools
from tools.node_tools import register_blueprint_node_tools
from tools.project_tools import register_project_tools
from tools.umg_tools import register_umg_tools
from tools.sequencer_tools import register_sequencer_tools
from tools.animation_tools import register_animation_tools
from tools.gameplay_data_tools import register_gameplay_data_tools
from tools.ai_tools import register_ai_tools
from tools.fx_audio_tools import register_fx_audio_tools
from tools.world_tools import register_world_tools
from tools.advanced_tools import register_advanced_tools

# Order is preserved for stable tool listing. Each entry is (label, register_fn).
_REGISTRARS = (
    ("editor", register_editor_tools),
    ("blueprint", register_blueprint_tools),
    ("node", register_blueprint_node_tools),
    ("project", register_project_tools),
    ("umg", register_umg_tools),
    ("sequencer", register_sequencer_tools),
    ("animation", register_animation_tools),
    ("gameplay_data", register_gameplay_data_tools),
    ("ai", register_ai_tools),
    ("fx_audio", register_fx_audio_tools),
    ("world", register_world_tools),
    ("advanced", register_advanced_tools),
)


def register_all_tools(mcp: FastMCP) -> None:
    """Register every tool module with the given FastMCP instance."""
    for _label, register in _REGISTRARS:
        register(mcp)
