"""Risk classification + confirmation policy for tool calls.

Three tiers:

* ``code_execution`` — runs arbitrary code on the user's machine (console/raw
  commands, in-editor Python, C++ class generation). Hard-gated behind a master
  toggle that ships **OFF**; the SPA additionally requires a typed acknowledgement.
* ``destructive`` — deletes/removes editor data. One-click confirmation in the SPA.
* ``normal`` — everything else.

The orchestrator enforces the code-execution master toggle server-side (the real
safety net); the SPA enforces the interactive confirmations for UX.
"""

from __future__ import annotations

from dataclasses import dataclass, field
from typing import Literal, Optional, Set

RiskTier = Literal["normal", "destructive", "code_execution"]

# Arbitrary local code execution — the highest tier.
CODE_EXECUTION_TOOLS: Set[str] = {
    "execute_console_command",
    "execute_raw_command",
    "run_editor_python",
    "create_cpp_class",
}

# Irreversible editor-data mutations — one-click confirm tier.
DESTRUCTIVE_TOOLS: Set[str] = {
    "delete_actor",
    "delete_asset",
    "delete_folder",
    "delete_blueprint_function",
    "delete_blueprint_node",
    "remove_blueprint_interface",
    "remove_component_from_actor",
    "remove_foliage_instances",
    "remove_function_parameter",
    "remove_node_dynamic_pin",
    "remove_skeleton_socket",
    "remove_sublevel",
    "remove_widget_from_tree",
    "clear_timer_by_function_name",
}


def tool_risk(name: str) -> RiskTier:
    if name in CODE_EXECUTION_TOOLS:
        return "code_execution"
    if name in DESTRUCTIVE_TOOLS:
        return "destructive"
    return "normal"


@dataclass
class ToolPolicy:
    """Server-side enforcement state for a chat session.

    Both risky tiers are gated server-side (the real safety net — the UI's
    confirmation dialogs are convenience on top). A tool is allowed when its tier
    is globally enabled OR it appears in ``approved_tools`` (per-action approval).
    """

    # Master toggle for code-execution tools (console/raw/python/C++). Ships OFF.
    code_execution_enabled: bool = False
    # Whether ordinary destructive (delete/remove) tools may run without per-action approval.
    allow_destructive: bool = False
    # Tool names the user explicitly approved for this turn (per-action confirm).
    approved_tools: Set[str] = field(default_factory=set)

    def blocked_reason(self, name: str) -> Optional[str]:
        """Return a human-readable reason if the call must NOT run, else None."""
        if name in self.approved_tools:
            return None
        tier = tool_risk(name)
        if tier == "code_execution" and not self.code_execution_enabled:
            return (
                "Blocked: code-execution tools are disabled. Ask the user to enable "
                "'Allow code-execution tools' (and confirm) before this can run."
            )
        if tier == "destructive" and not self.allow_destructive:
            return (
                "Blocked: this action deletes or removes data and needs the user's "
                "confirmation. Ask the user to approve it or enable 'Allow delete/remove actions'."
            )
        return None

    def requires_confirmation(self, name: str) -> bool:
        return tool_risk(name) in ("destructive", "code_execution")
