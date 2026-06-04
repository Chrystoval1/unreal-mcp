# Distributing the UnrealMCP plugin

The `UnrealMCP` plugin is self-contained and does **not** depend on the
`MCPGameProject` game module. It can be dropped into any UE 5.5 project.

## Install into another project

1. Copy the whole `Plugins/UnrealMCP` folder into `<YourProject>/Plugins/UnrealMCP`.
2. Regenerate project files and build the editor target (or just relaunch the
   editor — it will prompt to compile the new module).
3. Configure host/port if needed under **Project Settings → Plugins → Unreal MCP**
   (`UUnrealMCPSettings`: Host, Port, Auto Start Server, Command Timeout, Log Level,
   Enable Command Tracing).
4. Point the Python MCP server (`Python/`) at the same host/port (defaults
   `127.0.0.1:55557`).

## Dependencies

The plugin only depends on engine modules (declared in `UnrealMCP.Build.cs`):
core/editor modules plus `Landscape`, `Foliage`, `DataLayerEditor`, `Niagara`,
`AIModule`, `NavigationSystem`, `GameplayTags`, `CinematicCamera`, the LevelSequence/
MovieScene family, and `EngineSettings`. Optional-plugin features (Control Rig, PCG,
MetaSound, Movie Render Queue, IK Rig) are accessed purely by **runtime reflection**,
so the plugin builds and loads whether or not those plugins are enabled — the
corresponding commands return a clean error when the plugin is absent.

## Engine version

Built and verified against **Unreal Engine 5.5**. The engine version reported at
runtime is available via the `get_server_info` command. Version-sensitive code is
centralized behind `Source/UnrealMCP/Public/UnrealMCPCompat.h`
(`UE_MCP_VERSION_AT_LEAST(major, minor)`).
