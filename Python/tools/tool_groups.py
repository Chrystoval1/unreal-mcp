"""Tool grouping + dynamic-loading meta-tools (the 296-tool scaling strategy).

The full surface is 296 tools — far past provider tool-count caps and far too
many input tokens to serialise every turn. Instead the model sees:

  * the two **meta-tools** (``list_tool_groups`` / ``load_tool_group``),
  * a small set of always-on **core** tools, and
  * the tools of any **groups it has explicitly loaded** this conversation.

Groups map 1:1 to the existing tool modules (``t.fn.__module__``).
"""

from __future__ import annotations

from dataclasses import dataclass
from typing import Dict, List, Set

from providers.base import ToolSpec


@dataclass(frozen=True)
class GroupDef:
    key: str
    title: str
    description: str
    module: str


# Ordered 1:1 with the 12 tool modules.
GROUPS: List[GroupDef] = [
    GroupDef("editor", "Editor & Actors",
             "Spawn/transform/query actors, viewport & screenshots, levels, assets, materials.",
             "tools.editor_tools"),
    GroupDef("blueprint", "Blueprints",
             "Create/compile Blueprints, add components, set properties, variables, functions.",
             "tools.blueprint_tools"),
    GroupDef("node", "Blueprint Graphs",
             "Add/connect/delete Blueprint graph nodes (events, function calls, variables, pins).",
             "tools.node_tools"),
    GroupDef("project", "Project & Input",
             "Capabilities, input mappings, Enhanced Input, C++ class generation, build, raw commands.",
             "tools.project_tools"),
    GroupDef("umg", "UMG / Widgets",
             "Create widget Blueprints; add text, buttons, bindings; show widgets in the viewport.",
             "tools.umg_tools"),
    GroupDef("sequencer", "Sequencer",
             "Create level sequences, tracks, keyframes, camera cuts for cinematics.",
             "tools.sequencer_tools"),
    GroupDef("animation", "Animation",
             "Animation Blueprints, blend spaces, state machines, skeleton sockets.",
             "tools.animation_tools"),
    GroupDef("gameplay_data", "Gameplay Data",
             "Data tables, curve tables, enums, and structs.",
             "tools.gameplay_data_tools"),
    GroupDef("ai", "AI & Behavior",
             "Behavior trees, blackboards, and AI-related assets.",
             "tools.ai_tools"),
    GroupDef("fx_audio", "FX & Audio",
             "Niagara particle systems and audio playback.",
             "tools.fx_audio_tools"),
    GroupDef("world", "World Building",
             "Landscapes, splines, data layers, and foliage.",
             "tools.world_tools"),
    GroupDef("advanced", "Advanced",
             "Control Rig, IK Rig, PCG graphs, and Movie Render Queue rendering.",
             "tools.advanced_tools"),
]

MODULE_TO_GROUP: Dict[str, str] = {g.module: g.key for g in GROUPS}
GROUP_BY_KEY: Dict[str, GroupDef] = {g.key: g for g in GROUPS}


def group_for_module(module: str) -> str:
    """Map a tool's ``fn.__module__`` to its group key (fallback ``'other'``)."""
    return MODULE_TO_GROUP.get(module, "other")


# Always-on starter tools (must exist in the registry). Kept small so the
# baseline per-turn tool schema stays well under provider caps.
CORE_TOOL_NAMES: List[str] = [
    "get_capabilities",
    "get_actors_in_level",
    "find_actors_by_name",
    "spawn_actor",
    "delete_actor",
    "set_actor_transform",
    "get_actor_properties",
    "take_screenshot",
    "list_assets",
    "create_blueprint",
    "compile_blueprint",
    "open_level",
]

# --------------------------------------------------------------------------- #
# Meta-tools (handled by the orchestrator, never dispatched to Unreal)
# --------------------------------------------------------------------------- #

LIST_GROUPS_TOOL = ToolSpec(
    name="list_tool_groups",
    description=(
        "List the Unreal tool groups available to load on demand. Call this first "
        "to discover capabilities beyond the always-available core tools."
    ),
    parameters={"type": "object", "properties": {}},
    group="meta",
)

LOAD_GROUP_TOOL = ToolSpec(
    name="load_tool_group",
    description=(
        "Load every tool in a named group so you can call them for the rest of this "
        "conversation. Use list_tool_groups first to see valid group keys."
    ),
    parameters={
        "type": "object",
        "properties": {
            "group": {
                "type": "string",
                "description": "Group key to load, e.g. 'blueprint', 'umg', 'sequencer'.",
            }
        },
        "required": ["group"],
    },
    group="meta",
)

META_TOOLS: List[ToolSpec] = [LIST_GROUPS_TOOL, LOAD_GROUP_TOOL]
META_TOOL_NAMES: Set[str] = {t.name for t in META_TOOLS}


def active_tools(specs: List[ToolSpec], loaded_groups: Set[str]) -> List[ToolSpec]:
    """Return the tool set exposed to the model: meta + core + loaded groups."""
    by_name = {s.name: s for s in specs}
    active: List[ToolSpec] = list(META_TOOLS)
    seen: Set[str] = set(META_TOOL_NAMES)

    for name in CORE_TOOL_NAMES:
        spec = by_name.get(name)
        if spec is not None and spec.name not in seen:
            active.append(spec)
            seen.add(spec.name)

    for spec in specs:
        if spec.group in loaded_groups and spec.name not in seen:
            active.append(spec)
            seen.add(spec.name)

    return active


def describe_groups(specs: List[ToolSpec]) -> List[Dict[str, object]]:
    """Group metadata + live tool counts/names for the UI and list_tool_groups."""
    counts: Dict[str, int] = {}
    names: Dict[str, List[str]] = {}
    for s in specs:
        counts[s.group] = counts.get(s.group, 0) + 1
        names.setdefault(s.group, []).append(s.name)
    out: List[Dict[str, object]] = []
    for g in GROUPS:
        out.append(
            {
                "key": g.key,
                "title": g.title,
                "description": g.description,
                "tool_count": counts.get(g.key, 0),
                "tools": sorted(names.get(g.key, [])),
            }
        )
    return out
