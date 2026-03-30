# Unreal MCP - Project Instructions

## Overview

This project is an **MCP (Model Context Protocol) bridge** between AI assistants (Claude) and Unreal Engine 5.5. It allows AI to create, modify, and manage Unreal Engine content programmatically via a TCP socket connection.

## Architecture

```
Claude (AI)
    ↓ MCP Protocol (stdio)
Python MCP Server (unreal_mcp_server.py)
    ↓ TCP Socket (127.0.0.1:55557, JSON messages)
C++ Unreal Plugin (UnrealMCP)
    ↓ Unreal Engine API
Editor (Blueprints, Actors, Materials, etc.)
```

### Communication Flow
1. Claude calls an MCP tool (e.g. `set_static_mesh_properties`)
2. Python server formats JSON: `{"type": "command_name", "params": {...}}`
3. Sends via TCP to C++ plugin listening on port 55557
4. C++ plugin executes on Game Thread via `AsyncTask`
5. Returns JSON response: `{"status": "success/error", "result": {...}}`

## Project Structure

```
tools/unreal-mcp/
├── Python/                              # MCP Server
│   ├── unreal_mcp_server.py             # Main server + tool definitions
│   ├── tools/                           # Tool modules
│   │   ├── actor_tools.py               # Actor manipulation
│   │   ├── blueprint_tools.py           # Blueprint creation/modification
│   │   ├── blueprint_node_tools.py      # Blueprint graph node manipulation
│   │   ├── project_tools.py             # Input mappings, enhanced input
│   │   └── umg_tools.py                 # UMG widget tools
│   └── scripts/                         # Test scripts
├── MCPGameProject/                      # Unreal Engine Project
│   ├── Plugins/
│   │   ├── UnrealMCP/                   # Main MCP Plugin
│   │   │   ├── Source/UnrealMCP/
│   │   │   │   ├── Public/
│   │   │   │   │   ├── UnrealMCPBridge.h
│   │   │   │   │   ├── MCPServerRunnable.h
│   │   │   │   │   └── Commands/       # Command handler headers
│   │   │   │   └── Private/
│   │   │   │       ├── UnrealMCPBridge.cpp
│   │   │   │       ├── MCPServerRunnable.cpp
│   │   │   │       └── Commands/       # Command handler implementations
│   │   │   └── UnrealMCP.Build.cs
│   │   └── ProceduralWeaponAnim/        # Weapon sway plugin (separate)
│   ├── Content/
│   │   ├── Blueprints/                  # Game blueprints
│   │   ├── Imported/                    # Imported FBX assets
│   │   └── Input/                       # Enhanced Input assets
│   └── Source/                          # Game C++ code
```

## C++ Plugin Commands

### Command Routing (UnrealMCPBridge.cpp)

Commands are routed to handler classes based on command name:

| Handler Class | Commands |
|---|---|
| `FUnrealMCPEditorCommands` | get_actors_in_level, find_actors_by_name, spawn_actor, create_actor, delete_actor, set_actor_transform, get_actor_properties, set_actor_property, spawn_blueprint_actor, focus_viewport, take_screenshot, set_world_settings |
| `FUnrealMCPBlueprintCommands` | create_blueprint, add_component_to_blueprint, set_component_property, set_physics_properties, compile_blueprint, set_blueprint_property, set_static_mesh_properties, set_pawn_properties, attach_blueprint_component |
| `FUnrealMCPBlueprintNodeCommands` | connect_blueprint_nodes, add_blueprint_get_self_component_reference, add_blueprint_self_reference, find_blueprint_nodes, add_blueprint_event_node, add_blueprint_input_action_node, add_blueprint_function_node, add_blueprint_get_component_node, add_blueprint_variable |
| `FUnrealMCPProjectCommands` | create_input_mapping, setup_enhanced_input |
| `FUnrealMCPUMGCommands` | create_umg_widget_blueprint, add_text_block_to_widget, add_button_to_widget, bind_widget_event, set_text_block_binding, add_widget_to_viewport |

### Blueprint Lookup

`FUnrealMCPCommonUtils::FindBlueprintByName()` resolves blueprints in this order:
1. If the name starts with `/`, treat as full path
2. Try `/Game/Blueprints/<name>` (legacy default)
3. Search the Asset Registry project-wide by asset name

This allows both `"BP_MyCharacter"` and `"/Game/SomeFolder/BP_MyCharacter"` to work.

## Building the Plugin

**CRITICAL: Must build the EDITOR target, not the Game target.**

```bash
# CORRECT - builds the editor plugin (.dylib)
"/Users/Shared/Epic Games/UE_5.5/Engine/Build/BatchFiles/Mac/Build.sh" \
    MCPGameProjectEditor Mac Development \
    "/path/to/MCPGameProject/MCPGameProject.uproject"

# WRONG - builds the game executable, NOT the plugin
# Build.sh MCPGameProject Mac Development ...
```

After building, close and reopen Unreal Editor to load the new plugin.

## Using the Plugin in a New Project

### Option 1: Copy Plugin Folder
1. Copy `Plugins/UnrealMCP/` into your project's `Plugins/` folder
2. Add required modules to your `.uproject` file if not auto-detected
3. Open your project - the plugin auto-starts a TCP server on port 55557

### Option 2: Symlink (Development)
```bash
ln -s /path/to/UnrealMCP /path/to/YourProject/Plugins/UnrealMCP
```

### Plugin Dependencies (UnrealMCP.Build.cs)
Public: Core, CoreUObject, Engine, InputCore, Networking, Sockets, HTTP, Json, JsonUtilities, DeveloperSettings, EnhancedInput
Private: UnrealEd, EditorScriptingUtilities, EditorSubsystem, Slate, SlateCore, UMG, Kismet, KismetCompiler, BlueprintGraph, Projects, AssetRegistry

## Importing FBX Assets for Use with MCP

### From Blender
Export settings for Unreal compatibility:
```python
bpy.ops.export_scene.fbx(
    filepath="SM_MyAsset.fbx",
    use_selection=True,
    global_scale=1.0,
    apply_unit_scale=True,
    apply_scale_options='FBX_SCALE_ALL',
    axis_forward='-Y',
    axis_up='Z',
    object_types={'MESH'},
    mesh_smooth_type='OFF',       # Low-poly flat shading
    use_tspace=True,
    embed_textures=False,
)
```

### In Unreal
1. Import via Content Browser > Import
2. **Enable "Combine Meshes"** in import options (otherwise each Blender object becomes a separate mesh)
3. Note the asset path (e.g., `/Game/Imported/SM_MyAsset.SM_MyAsset`)

### Via MCP Tool
```
set_static_mesh_properties(
    blueprint_name="BP_MyCharacter",
    component_name="WeaponMesh",
    static_mesh="/Game/Imported/SM_MyAsset.SM_MyAsset"
)
```

## Known Issues & Fixes Applied

### 1. set_static_mesh_properties silently fails (FIXED)
**Problem:** The C++ handler returned "success" even when the mesh asset couldn't be loaded.
**Fix:** Added proper error reporting - returns the failed path and actual asset type on failure. Also auto-compiles the blueprint after changes.
**File:** `Commands/UnrealMCPBlueprintCommands.cpp` (HandleSetStaticMeshProperties)

### 2. FindBlueprint hardcodes /Game/Blueprints/ (FIXED)
**Problem:** Blueprints had to be in `/Game/Blueprints/` folder.
**Fix:** Now searches: full path → `/Game/Blueprints/` → Asset Registry project-wide search.
**File:** `Commands/UnrealMCPCommonUtils.cpp` (FindBlueprintByName)

### 3. Building wrong target (DOCUMENTED)
**Problem:** `Build.sh MCPGameProject` builds the game, not the editor plugin.
**Fix:** Must use `MCPGameProjectEditor` target for plugin changes to take effect.

### 4. MCPFPSCharacter hardcodes AK47 weapon mesh (FIXED)
**Problem:** The C++ character class `AMCPFPSCharacter` hardcoded the AK47 mesh in both its constructor AND BeginPlay, overriding any Blueprint changes.
**Fix:** Removed ALL hardcoded mesh paths from the C++ character. The weapon mesh, transforms, and visual setup are now done entirely in the child Blueprint (`BP_FPSTestCharacter`). Only `ProceduralSwayComponent` remains as C++ logic.
**Files:** `Source/MCPGameProject/MCPFPSCharacter.cpp`, `MCPFPSCharacter.h`

### 5. MCPFPSGameMode hardcodes C++ pawn class (FIXED)
**Problem:** `AMCPFPSGameMode` always used `AMCPFPSCharacter::StaticClass()` directly, ignoring Blueprints.
**Fix:** Now tries to load `BP_FPSTestCharacter` Blueprint as the default pawn, falls back to C++ class if not found.
**File:** `Source/MCPGameProject/MCPFPSGameMode.cpp`

## Architecture Principle

**Everything in Blueprint, except the ActorComponent.**

- `ProceduralSwayComponent` (C++) - the only C++ actor component, handles weapon bob/sway
- `AMCPFPSCharacter` (C++) - minimal scaffolding: camera, empty weapon mesh slot, input bindings
- `BP_FPSTestCharacter` (Blueprint, child of AMCPFPSCharacter) - weapon mesh, transforms, materials, all visual setup
- `MCPFPSGameMode` (C++) - uses `BP_FPSTestCharacter` as default pawn

**To change the weapon:** Set the Static Mesh on the `WeaponMesh` component in `BP_FPSTestCharacter` via Blueprint editor or MCP tool. No C++ recompilation needed.

## Remaining Work (TODO)

### High Priority
- [ ] **Set SM_Axe on BP_FPSTestCharacter WeaponMesh** - after reopening Unreal, use MCP `set_static_mesh_properties` or set manually in Blueprint
- [ ] **Adjust WeaponMesh transform** in BP_FPSTestCharacter to fit the axe (location, rotation, scale)
- [ ] **Verify SM_Axe import** - confirm the FBX import created a valid StaticMesh (check import with "Combine Meshes" enabled)
- [ ] **Clean up duplicate assets** in Content/Blueprints/ (BladeEdge_001, duplicate materials DarkMetal vs M_DarkMetal, Wood vs M_Wood)
- [ ] **Remove MCPDamageTestZone spawn** from character (was in old C++ BeginPlay, now removed - may need Blueprint equivalent if still wanted)

### Medium Priority
- [ ] **Fix ANY_PACKAGE deprecation warnings** in UnrealMCPBlueprintCommands.cpp (lines ~240, ~251) - replace with full path class lookup
- [ ] **Add asset import tool** to MCP - ability to import FBX directly via MCP command instead of manual import
- [ ] **Make plugin editor-only** guard - wrap all editor-specific code with `#if WITH_EDITOR` guards for shipping builds
- [ ] **Buffer overflow risk** in MCPServerRunnable.cpp line 72 - `Buffer[BytesRead] = '\0'` can write past 8192 if BytesRead == 8192

### Low Priority
- [ ] **Decouple from MCPGameProject** - make UnrealMCP a standalone plugin that can be distributed independently
- [ ] **Add configuration** - make port, host configurable via Project Settings instead of #define
- [ ] **Add FBX import command** to Python MCP server for programmatic asset import
- [ ] **Improve ProceduralWeaponAnim plugin** - currently separate from MCP, could be integrated or documented

## Quick Reference: Running the System

1. Open Unreal project (plugin auto-starts TCP server on 55557)
2. Start Python MCP server: configured via Claude's MCP settings
3. Claude can now call tools like `set_static_mesh_properties`, `create_blueprint`, etc.

## Debugging

- Check Unreal Output Log for `UnrealMCP:` and `MCPServerRunnable:` prefixed messages
- Python server logs to stderr
- TCP connection: `nc -z 127.0.0.1 55557` to check if server is listening
