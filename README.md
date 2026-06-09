<div align="center">

# Unreal MCP

**Control Unreal Engine with AI through natural language.**

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](https://opensource.org/licenses/MIT)
[![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-5.5%2B-orange)](https://www.unrealengine.com)
[![Python](https://img.shields.io/badge/Python-3.12%2B-yellow)](https://www.python.org)

</div>

---

MCP bridge between AI assistants (Claude, Cursor, Windsurf) and Unreal Engine 5.5+. Create actors, build Blueprints, manipulate the editor — all through natural language via the [Model Context Protocol](https://modelcontextprotocol.io).

> **New: in-editor chat panel.** A dockable **Window ▸ MCP Chat** panel lets you chat with Claude,
> ChatGPT, or Gemini and have the model drive the Unreal tools directly — **no CLI, no external MCP
> client required**. It runs a local, loopback-only web host embedded in the editor. Bring your own API
> key (Gemini has a free tier). See [`Docs/CHAT_PANEL_SPEC.md`](Docs/CHAT_PANEL_SPEC.md) and
> [`Docs/CHAT_PANEL_DISTRIBUTION.md`](Docs/CHAT_PANEL_DISTRIBUTION.md).
>
> Dev quickstart for the panel backend: `cd Python && uv sync && uv run pytest` (97 tests), then
> `uv run python web_host.py --port 8765 --token dev` and open `http://127.0.0.1:8765/?token=dev`.

## Architecture

```
AI Assistant (Claude, Cursor, Windsurf...)
    ↓  MCP Protocol (stdio)
Python MCP Server
    ↓  TCP Socket (127.0.0.1:55557, JSON)
C++ Unreal Plugin (UnrealMCP)
    ↓  Unreal Engine API
Editor (Actors, Blueprints, Materials, Widgets...)
```

## Features

| Category | What you can do |
|----------|----------------|
| **Actors** | Create, delete, transform, query actors (meshes, lights, cameras...) |
| **Blueprints** | Create classes, add components, set properties, compile, spawn |
| **Blueprint Nodes** | Add events, function calls, variables, connect nodes in the graph |
| **UMG Widgets** | Create widget blueprints, add text/buttons, bind events |
| **Editor** | Focus viewport, take screenshots, control camera |
| **Project** | Input mappings, Enhanced Input setup |

## Quick Start

### Prerequisites

- Unreal Engine 5.5+
- Python 3.12+
- [uv](https://docs.astral.sh/uv/) (Python package manager)
- An MCP client (Claude Desktop, Cursor, Windsurf)

### 1. Set up the Unreal Plugin

**Option A — Use the sample project:**

Open `MCPGameProject/MCPGameProject.uproject`, generate project files, and build.

**Option B — Add to your existing project:**

Copy `MCPGameProject/Plugins/UnrealMCP/` into your project's `Plugins/` folder, then rebuild.

> The plugin auto-starts a TCP server on port 55557 when the editor opens.

### 2. Configure your MCP client

Add this to your MCP client config:

```json
{
  "mcpServers": {
    "unrealMCP": {
      "command": "uv",
      "args": [
        "--directory",
        "/absolute/path/to/this/repo/Python",
        "run",
        "unreal_mcp_server.py"
      ]
    }
  }
}
```

| Client | Config location |
|--------|----------------|
| Claude Desktop | `~/.config/claude-desktop/mcp.json` |
| Cursor | `.cursor/mcp.json` (project root) |
| Windsurf | `~/.config/windsurf/mcp.json` |

### 3. Use it

Open Unreal Editor, then ask your AI assistant things like:

- *"Create a cube at position (0, 0, 100)"*
- *"Make a Blueprint called BP_Enemy with a static mesh component"*
- *"Add a BeginPlay event to BP_Enemy"*
- *"Focus the viewport on the player start"*

## Project Structure

```
├── MCPGameProject/              # Sample Unreal Engine 5.5 project
│   └── Plugins/UnrealMCP/       # C++ plugin (TCP server + command handlers)
├── Python/                      # Python MCP server
│   ├── unreal_mcp_server.py     # Main server entry point
│   └── tools/                   # Tool modules
│       ├── blueprint_tools.py   # Blueprint creation/modification
│       ├── editor_tools.py      # Actor & editor operations
│       ├── node_tools.py        # Blueprint graph manipulation
│       ├── project_tools.py     # Input mappings, Enhanced Input
│       └── umg_tools.py         # UMG widget tools
└── Docs/                        # Documentation
```

## Building the Plugin

> **Important:** Build the **Editor** target, not the Game target.

```bash
# macOS example
"/Users/Shared/Epic Games/UE_5.5/Engine/Build/BatchFiles/Mac/Build.sh" \
    YourProjectEditor Mac Development \
    "/path/to/YourProject.uproject"
```

## License

MIT

## Author

**Chrystoval** — [@Chrystoval](https://github.com/Chrystoval)
