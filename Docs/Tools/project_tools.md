# Unreal MCP Project Tools

Tools for project-wide settings, input configuration, and capability introspection.

## Input Configuration

### create_input_mapping

Create an input mapping for the project.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `action_name` | string | yes | | Name of the input action |
| `key` | string | yes | | Key to bind (`SpaceBar`, `LeftMouseButton`, etc.) |
| `input_type` | string | no | `"Action"` | `Action` or `Axis` |

### setup_enhanced_input

Create a minimal Enhanced Input asset set (move, look, jump, default mapping context).

**Parameters:** None

## Capability Introspection

### get_capabilities

Get the list of all supported MCP commands, grouped by category.

**Parameters:** None

**Returns:** Version info, connection status, and a full tool catalog organized by category:
- `editor` - Actor and viewport management
- `assets` - Content Browser and asset management
- `materials` - Material and material instance tools
- `blueprints` - Blueprint creation and component management
- `blueprint_nodes` - Blueprint graph node manipulation
- `umg` - UMG Widget Blueprint tools
- `project` - Project settings and input configuration
- `levels` - Level management
- `runtime` - Play-In-Editor and console control

Also returns the list of supported `actor_types` aliases.
