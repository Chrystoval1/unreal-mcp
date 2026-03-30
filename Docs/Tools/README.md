# Unreal MCP Tools

This document is an index to all the tools supported.

## Tool Categories

- [Editor Tools](editor_tools.md) - Actor management, viewport, asset operations, levels, runtime control
- [Blueprint Tools](blueprint_tools.md) - Blueprint creation, components, properties, functions, variables
- [Node Tools](node_tools.md) - Blueprint graph node manipulation and connections
- [UMG Tools](umg_tools.md) - UMG Widget Blueprint creation and editing
- [Project Tools](project_tools.md) - Input configuration, Enhanced Input, capability introspection

## Tool Count Summary

| Category | Count | Description |
|---|---|---|
| Editor | 34 | Actors, viewport, assets, materials, levels, PIE |
| Blueprints | 18 | Creation, components, properties, functions |
| Blueprint Nodes | 12 | Graph nodes, connections, pins |
| UMG | 6 | Widget Blueprints, text blocks, buttons |
| Project | 3 | Input mappings, capabilities |
| **Total** | **73** | |

## Response Contract

All tools return a consistent response format:

**Success:**
```json
{
  "success": true,
  "message": "Operation completed",
  ...additional data fields
}
```

**Error:**
```json
{
  "success": false,
  "error": "Description of what went wrong"
}
```

**List tools** return `[]` on error instead of an error object.
