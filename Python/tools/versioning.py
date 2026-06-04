"""
Central version constants for the Unreal MCP plugin (capability versioning).

These are imported by the capability/introspection tools and the doc generator
so version reporting stays consistent across the Python side.
"""

# Semantic version of the MCP plugin (Python + C++ contract as a whole).
MCP_PLUGIN_VERSION = "1.0.0"

# Version of the tool catalog/surface. Bump when tools are added/removed or
# their signatures change in a backward-incompatible way.
MCP_TOOLS_VERSION = "1.0.0"

# Version of the request/response wire schema used by tools (envelope shape,
# success/error/hint fields). Bump on breaking schema changes.
MCP_SCHEMA_VERSION = "1.0"
