#include "UnrealMCPBridge.h"
#include "MCPServerRunnable.h"
#include "Sockets.h"
#include "SocketSubsystem.h"
#include "HAL/RunnableThread.h"
#include "Interfaces/IPv4/IPv4Address.h"
#include "Interfaces/IPv4/IPv4Endpoint.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonWriter.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/DirectionalLight.h"
#include "Engine/PointLight.h"
#include "Engine/SpotLight.h"
#include "Camera/CameraActor.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "JsonObjectConverter.h"
#include "GameFramework/Actor.h"
#include "Engine/Selection.h"
#include "Kismet/GameplayStatics.h"
#include "Async/Async.h"
// Add Blueprint related includes
#include "Engine/Blueprint.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Factories/BlueprintFactory.h"
#include "EdGraphSchema_K2.h"
#include "K2Node_Event.h"
#include "K2Node_VariableGet.h"
#include "K2Node_VariableSet.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
// UE5.5 correct includes
#include "Engine/SimpleConstructionScript.h"
#include "Engine/SCS_Node.h"
#include "UObject/Field.h"
#include "UObject/FieldPath.h"
// Blueprint Graph specific includes
#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"
#include "EdGraph/EdGraphPin.h"
#include "K2Node_CallFunction.h"
#include "K2Node_InputAction.h"
#include "K2Node_Self.h"
#include "GameFramework/InputSettings.h"
#include "EditorSubsystem.h"
#include "Subsystems/EditorActorSubsystem.h"
// Include our new command handler classes
#include "Commands/UnrealMCPEditorCommands.h"
#include "Commands/UnrealMCPBlueprintCommands.h"
#include "Commands/UnrealMCPBlueprintNodeCommands.h"
#include "Commands/UnrealMCPProjectCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "Commands/UnrealMCPUMGCommands.h"
#include "Commands/UnrealMCPSequencerCommands.h"
#include "Commands/UnrealMCPAnimationCommands.h"
#include "Commands/UnrealMCPGameplayDataCommands.h"
#include "Commands/UnrealMCPAICommands.h"
#include "Commands/UnrealMCPFXAudioCommands.h"
#include "Commands/UnrealMCPWorldCommands.h"
#include "Commands/UnrealMCPAdvancedCommands.h"
#include "UnrealMCPSettings.h"
#include "UnrealMCPCompat.h"
#include "Editor.h"

// Default settings
#define MCP_SERVER_HOST "127.0.0.1"
#define MCP_SERVER_PORT 55557

UUnrealMCPBridge::UUnrealMCPBridge()
{
    EditorCommands = MakeShared<FUnrealMCPEditorCommands>();
    BlueprintCommands = MakeShared<FUnrealMCPBlueprintCommands>();
    BlueprintNodeCommands = MakeShared<FUnrealMCPBlueprintNodeCommands>();
    ProjectCommands = MakeShared<FUnrealMCPProjectCommands>();
    UMGCommands = MakeShared<FUnrealMCPUMGCommands>();
    SequencerCommands = MakeShared<FUnrealMCPSequencerCommands>();
    AnimationCommands = MakeShared<FUnrealMCPAnimationCommands>();
    GameplayDataCommands = MakeShared<FUnrealMCPGameplayDataCommands>();
    AICommands = MakeShared<FUnrealMCPAICommands>();
    FXAudioCommands = MakeShared<FUnrealMCPFXAudioCommands>();
    WorldCommands = MakeShared<FUnrealMCPWorldCommands>();
    AdvancedCommands = MakeShared<FUnrealMCPAdvancedCommands>();
}

UUnrealMCPBridge::~UUnrealMCPBridge()
{
    EditorCommands.Reset();
    BlueprintCommands.Reset();
    BlueprintNodeCommands.Reset();
    ProjectCommands.Reset();
    UMGCommands.Reset();
    SequencerCommands.Reset();
    AnimationCommands.Reset();
    GameplayDataCommands.Reset();
    AICommands.Reset();
    FXAudioCommands.Reset();
    WorldCommands.Reset();
    AdvancedCommands.Reset();
}

// Initialize subsystem
void UUnrealMCPBridge::Initialize(FSubsystemCollectionBase& Collection)
{
    UE_LOG(LogTemp, Display, TEXT("UnrealMCPBridge: Initializing"));
    
    bIsRunning = false;
    ListenerSocket = nullptr;
    ConnectionSocket = nullptr;
    ServerThread = nullptr;

    // Host/port are configurable from project settings (Project Settings -> Plugins -> Unreal MCP),
    // falling back to the compiled defaults.
    const UUnrealMCPSettings* MCPSettings = UUnrealMCPSettings::Get();
    Port = (MCPSettings && MCPSettings->Port > 0) ? (uint16)MCPSettings->Port : MCP_SERVER_PORT;
    const FString HostString = (MCPSettings && !MCPSettings->Host.IsEmpty()) ? MCPSettings->Host : FString(TEXT(MCP_SERVER_HOST));
    if (!FIPv4Address::Parse(HostString, ServerAddress))
    {
        FIPv4Address::Parse(FString(TEXT(MCP_SERVER_HOST)), ServerAddress);
    }

    // Start the server automatically unless disabled in settings.
    if (!MCPSettings || MCPSettings->bAutoStartServer)
    {
        StartServer();
    }
}

// Clean up resources when subsystem is destroyed
void UUnrealMCPBridge::Deinitialize()
{
    UE_LOG(LogTemp, Display, TEXT("UnrealMCPBridge: Shutting down"));
    StopServer();
}

// Start the MCP server
void UUnrealMCPBridge::StartServer()
{
    if (bIsRunning)
    {
        UE_LOG(LogTemp, Warning, TEXT("UnrealMCPBridge: Server is already running"));
        return;
    }

    // Create socket subsystem
    ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
    if (!SocketSubsystem)
    {
        UE_LOG(LogTemp, Error, TEXT("UnrealMCPBridge: Failed to get socket subsystem"));
        return;
    }

    // Create listener socket
    TSharedPtr<FSocket> NewListenerSocket = MakeShareable(SocketSubsystem->CreateSocket(NAME_Stream, TEXT("UnrealMCPListener"), false));
    if (!NewListenerSocket.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("UnrealMCPBridge: Failed to create listener socket"));
        return;
    }

    // Allow address reuse for quick restarts
    NewListenerSocket->SetReuseAddr(true);
    NewListenerSocket->SetNonBlocking(true);

    // Bind to address
    FIPv4Endpoint Endpoint(ServerAddress, Port);
    if (!NewListenerSocket->Bind(*Endpoint.ToInternetAddr()))
    {
        UE_LOG(LogTemp, Error, TEXT("UnrealMCPBridge: Failed to bind listener socket to %s:%d"), *ServerAddress.ToString(), Port);
        return;
    }

    // Start listening. A long-running command stalls the single server
    // thread; a small backlog made retrying clients hit "connection refused"
    // during such stalls.
    if (!NewListenerSocket->Listen(16))
    {
        UE_LOG(LogTemp, Error, TEXT("UnrealMCPBridge: Failed to start listening"));
        return;
    }

    ListenerSocket = NewListenerSocket;
    bIsRunning = true;
    UE_LOG(LogTemp, Display, TEXT("UnrealMCPBridge: Server started on %s:%d"), *ServerAddress.ToString(), Port);

    // Start server thread
    ServerThread = FRunnableThread::Create(
        new FMCPServerRunnable(this, ListenerSocket),
        TEXT("UnrealMCPServerThread"),
        0, TPri_Normal
    );

    if (!ServerThread)
    {
        UE_LOG(LogTemp, Error, TEXT("UnrealMCPBridge: Failed to create server thread"));
        StopServer();
        return;
    }
}

// Stop the MCP server
void UUnrealMCPBridge::StopServer()
{
    if (!bIsRunning)
    {
        return;
    }

    bIsRunning = false;

    // Clean up thread
    if (ServerThread)
    {
        ServerThread->Kill(true);
        delete ServerThread;
        ServerThread = nullptr;
    }

    // Close sockets
    if (ConnectionSocket.IsValid())
    {
        ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM)->DestroySocket(ConnectionSocket.Get());
        ConnectionSocket.Reset();
    }

    if (ListenerSocket.IsValid())
    {
        ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM)->DestroySocket(ListenerSocket.Get());
        ListenerSocket.Reset();
    }

    UE_LOG(LogTemp, Display, TEXT("UnrealMCPBridge: Server stopped"));
}

// Execute a command received from a client
FString UUnrealMCPBridge::ExecuteCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    UE_LOG(LogTemp, Display, TEXT("UnrealMCPBridge: Executing command: %s"), *CommandType);
    
    // Create a promise to wait for the result
    TPromise<FString> Promise;
    TFuture<FString> Future = Promise.GetFuture();
    
    // Queue execution on Game Thread
    AsyncTask(ENamedThreads::GameThread, [this, CommandType, Params, Promise = MoveTemp(Promise)]() mutable
    {
        TSharedPtr<FJsonObject> ResponseJson = MakeShareable(new FJsonObject);

        // Editor-state gate: refuse work while Play/Simulate-In-Editor is active
        // (mutating the editor world then is unsafe). Configurable; defaults on.
        {
            const UUnrealMCPSettings* GateSettings = UUnrealMCPSettings::Get();
            FString BusyReason;
            if (GateSettings && GateSettings->bBlockCommandsDuringPlay && IsEditorBusy(BusyReason))
            {
                ResponseJson->SetStringField(TEXT("status"), TEXT("error"));
                ResponseJson->SetStringField(TEXT("error"),
                    FString::Printf(TEXT("Editor busy: %s. Stop Play-In-Editor and try again."), *BusyReason));
                FString BusyString;
                TSharedRef<TJsonWriter<>> BusyWriter = TJsonWriterFactory<>::Create(&BusyString);
                FJsonSerializer::Serialize(ResponseJson.ToSharedRef(), BusyWriter);
                Promise.SetValue(BusyString);
                return;
            }
        }

        try
        {
            TSharedPtr<FJsonObject> ResultJson = DispatchWithMeta(CommandType, Params);
            
            // Check if the result contains an error
            bool bSuccess = true;
            FString ErrorMessage;
            
            if (ResultJson->HasField(TEXT("success")))
            {
                bSuccess = ResultJson->GetBoolField(TEXT("success"));
                if (!bSuccess && ResultJson->HasField(TEXT("error")))
                {
                    ErrorMessage = ResultJson->GetStringField(TEXT("error"));
                }
            }
            
            if (bSuccess)
            {
                // Set success status and include the result
                ResponseJson->SetStringField(TEXT("status"), TEXT("success"));
                ResponseJson->SetObjectField(TEXT("result"), ResultJson);
            }
            else
            {
                // Set error status and include the error message
                ResponseJson->SetStringField(TEXT("status"), TEXT("error"));
                ResponseJson->SetStringField(TEXT("error"), ErrorMessage);
            }
        }
        catch (const std::exception& e)
        {
            ResponseJson->SetStringField(TEXT("status"), TEXT("error"));
            ResponseJson->SetStringField(TEXT("error"), UTF8_TO_TCHAR(e.what()));
        }
        
        FString ResultString;
        TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&ResultString);
        FJsonSerializer::Serialize(ResponseJson.ToSharedRef(), Writer);
        Promise.SetValue(ResultString);
    });
    
    // Optional command timeout from project settings (0 = wait indefinitely).
    const UUnrealMCPSettings* MCPSettings = UUnrealMCPSettings::Get();
    const float TimeoutSeconds = MCPSettings ? MCPSettings->CommandTimeoutSeconds : 0.0f;
    if (TimeoutSeconds > 0.0f)
    {
        if (Future.WaitFor(FTimespan::FromSeconds(TimeoutSeconds)))
        {
            return Future.Get();
        }
        UE_LOG(LogTemp, Warning, TEXT("UnrealMCPBridge: Command '%s' timed out after %.1fs"), *CommandType, TimeoutSeconds);
        return FString::Printf(TEXT("{\"status\":\"error\",\"error\":\"Command '%s' timed out after %.1f seconds\"}"), *CommandType, TimeoutSeconds);
    }
    return Future.Get();
}


// -----------------------------------------------------------------------------
// Hardening (Phase 4): bridge token + editor-state gate.
// -----------------------------------------------------------------------------
void UUnrealMCPBridge::SetBridgeToken(const FString& InToken)
{
    FScopeLock Lock(&BridgeTokenLock);
    BridgeToken = InToken;
}

bool UUnrealMCPBridge::IsBridgeTokenValid(const FString& InToken) const
{
    FScopeLock Lock(&BridgeTokenLock);
    if (BridgeToken.IsEmpty())
    {
        return true; // Legacy: no token configured (e.g. stdio MCP clients).
    }
    return FCString::Strcmp(*BridgeToken, *InToken) == 0;
}

bool UUnrealMCPBridge::IsEditorBusy(FString& OutReason) const
{
    if (GEditor && GEditor->PlayWorld != nullptr)
    {
        OutReason = TEXT("Play-In-Editor is running");
        return true;
    }
    if (GEditor && GEditor->bIsSimulatingInEditor)
    {
        OutReason = TEXT("Simulate-In-Editor is running");
        return true;
    }
    return false;
}

// -----------------------------------------------------------------------------
// Synchronous command routing (Game Thread). Extracted so batch grouping can
// re-enter the dispatch without re-queuing onto the Game Thread.
// -----------------------------------------------------------------------------
TSharedPtr<FJsonObject> UUnrealMCPBridge::RouteCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    TSharedPtr<FJsonObject> ResultJson;
    if (CommandType == TEXT("ping"))
            {
                ResultJson = MakeShareable(new FJsonObject);
                ResultJson->SetStringField(TEXT("message"), TEXT("pong"));
            }
            // Server / version introspection (capability versioning + multi-version awareness)
            else if (CommandType == TEXT("get_server_info"))
            {
                ResultJson = MakeShareable(new FJsonObject);
                ResultJson->SetBoolField(TEXT("success"), true);
                ResultJson->SetStringField(TEXT("plugin_version"), UE_MCP_PLUGIN_VERSION);
                ResultJson->SetStringField(TEXT("schema_version"), UE_MCP_SCHEMA_VERSION);
                ResultJson->SetStringField(TEXT("engine_version"), UE_MCP_ENGINE_VERSION_STRING);
                ResultJson->SetStringField(TEXT("host"), ServerAddress.ToString());
                ResultJson->SetNumberField(TEXT("port"), Port);
                ResultJson->SetBoolField(TEXT("server_running"), bIsRunning);
            }
            // Editor Commands (including actor manipulation)
            else if (CommandType == TEXT("get_actors_in_level") || 
                     CommandType == TEXT("find_actors_by_name") ||
                     CommandType == TEXT("spawn_actor") ||
                     CommandType == TEXT("create_actor") ||
                     CommandType == TEXT("delete_actor") || 
                     CommandType == TEXT("set_actor_transform") ||
                     CommandType == TEXT("get_actor_properties") ||
                     CommandType == TEXT("set_actor_property") ||
                     CommandType == TEXT("spawn_blueprint_actor") ||
                     CommandType == TEXT("focus_viewport") ||
                     CommandType == TEXT("take_screenshot") ||
                     CommandType == TEXT("import_asset") ||
                     CommandType == TEXT("list_assets") ||
                     CommandType == TEXT("inspect_asset") ||
                     CommandType == TEXT("get_available_materials") ||
                     CommandType == TEXT("duplicate_asset") ||
                     CommandType == TEXT("create_material_instance") ||
                     CommandType == TEXT("set_material_instance_parameter") ||
                     CommandType == TEXT("apply_material_to_actor") ||
                     CommandType == TEXT("set_world_settings") ||
                     // Phase 1: Content Browser operations
                     CommandType == TEXT("rename_asset") ||
                     CommandType == TEXT("delete_asset") ||
                     CommandType == TEXT("save_asset") ||
                     CommandType == TEXT("save_all_dirty_assets") ||
                     // Phase 1: Level operations
                     CommandType == TEXT("open_level") ||
                     CommandType == TEXT("save_current_level") ||
                     CommandType == TEXT("create_level") ||
                     // Phase 1: Editor/runtime control
                     CommandType == TEXT("start_pie") ||
                     CommandType == TEXT("stop_pie") ||
                     CommandType == TEXT("execute_console_command") ||
                     // Phase 1: Actor labels/folders/tags
                     CommandType == TEXT("set_actor_label") ||
                     CommandType == TEXT("set_actor_folder") ||
                     CommandType == TEXT("set_actor_tags") ||
                     // Phase 1: Actor queries
                     CommandType == TEXT("find_actors_by_class") ||
                     CommandType == TEXT("find_actors_by_tag") ||
                     // Phase 2: Content Browser
                     CommandType == TEXT("move_asset") ||
                     CommandType == TEXT("create_folder") ||
                     CommandType == TEXT("delete_folder") ||
                     CommandType == TEXT("reimport_asset") ||
                     // Phase 2: Actor attachment
                     CommandType == TEXT("attach_actor") ||
                     CommandType == TEXT("detach_actor") ||
                     // Phase 2: Actor selection
                     CommandType == TEXT("select_actors") ||
                     CommandType == TEXT("get_selected_actors") ||
                     // Phase 2: Level operations
                     CommandType == TEXT("save_all_levels") ||
                     CommandType == TEXT("add_sublevel") ||
                     CommandType == TEXT("remove_sublevel") ||
                     CommandType == TEXT("toggle_level_visibility") ||
                     // Phase 2: Material tools
                     CommandType == TEXT("create_material") ||
                     CommandType == TEXT("query_material_parameters") ||
                     CommandType == TEXT("batch_apply_material") ||
                     // Phase 2: Project/runtime control
                     CommandType == TEXT("build_lighting") ||
                     CommandType == TEXT("build_navigation") ||
                     CommandType == TEXT("open_asset_editor") ||
                     CommandType == TEXT("get_project_settings") ||
                     // Phase 2: Mesh socket introspection
                     CommandType == TEXT("list_mesh_sockets") ||
                     // Phase 2: Generic asset property editing
                     CommandType == TEXT("set_asset_property") ||
                     // Phase 3: Generic asset creation
                     CommandType == TEXT("create_asset") ||
                     // Wave A: in-level component management
                     CommandType == TEXT("add_component_to_actor") ||
                     CommandType == TEXT("remove_component_from_actor") ||
                     CommandType == TEXT("find_actor_components") ||
                     CommandType == TEXT("set_actor_component_transform") ||
                     // Wave A: actor queries / selection
                     CommandType == TEXT("find_actors_by_folder") ||
                     CommandType == TEXT("find_actors_by_level") ||
                     CommandType == TEXT("frame_selected_viewport") ||
                     CommandType == TEXT("open_actor_details") ||
                     // Wave A: level + material + texture tools
                     CommandType == TEXT("duplicate_level") ||
                     CommandType == TEXT("create_decal_material") ||
                     CommandType == TEXT("create_postprocess_material") ||
                     CommandType == TEXT("copy_material_instance_parameters") ||
                     CommandType == TEXT("set_texture_properties") ||
                     // Wave B1: material graph + material functions
                     CommandType == TEXT("add_material_expression") ||
                     CommandType == TEXT("connect_material_expressions") ||
                     CommandType == TEXT("set_material_expression_parameter") ||
                     CommandType == TEXT("recompile_material") ||
                     CommandType == TEXT("create_material_function") ||
                     CommandType == TEXT("add_material_function_input") ||
                     CommandType == TEXT("add_material_function_output") ||
                     // Wave C1: import pipeline + asset export
                     CommandType == TEXT("import_gltf") ||
                     CommandType == TEXT("import_usd") ||
                     CommandType == TEXT("export_static_mesh") ||
                     CommandType == TEXT("export_skeletal_mesh") ||
                     CommandType == TEXT("export_selected_assets") ||
                     CommandType == TEXT("export_level_manifest") ||
                     // Wave E: generic create-any-asset
                     CommandType == TEXT("create_asset_of_class") ||
                     // Wave F: asset QoL
                     CommandType == TEXT("migrate_asset") ||
                     CommandType == TEXT("fixup_redirectors") ||
                     CommandType == TEXT("generate_thumbnail") ||
                     CommandType == TEXT("create_material_instance_dynamic"))
            {
                ResultJson = EditorCommands->HandleCommand(CommandType, Params);
            }
            // Blueprint Commands
            else if (CommandType == TEXT("create_blueprint") || 
                     CommandType == TEXT("add_component_to_blueprint") || 
                     CommandType == TEXT("set_component_property") ||
                     CommandType == TEXT("set_physics_properties") || 
                     CommandType == TEXT("compile_blueprint") || 
                     CommandType == TEXT("set_blueprint_property") || 
                     CommandType == TEXT("set_static_mesh_properties") ||
                     CommandType == TEXT("set_pawn_properties") ||
                     CommandType == TEXT("read_blueprint_content") ||
                     CommandType == TEXT("analyze_blueprint_graph") ||
                     CommandType == TEXT("get_blueprint_variable_details") ||
                     CommandType == TEXT("get_blueprint_function_details") ||
                     CommandType == TEXT("attach_blueprint_component") ||
                     CommandType == TEXT("apply_material_to_blueprint") ||
                     // Phase 1: Blueprint function lifecycle
                     CommandType == TEXT("create_blueprint_function") ||
                     CommandType == TEXT("delete_blueprint_function") ||
                     CommandType == TEXT("rename_blueprint_function") ||
                     // Phase 1: Blueprint variable metadata
                     CommandType == TEXT("set_blueprint_variable_properties") ||
                     // Phase 2: Function parameter management
                     CommandType == TEXT("add_function_parameter") ||
                     CommandType == TEXT("remove_function_parameter") ||
                     // Phase 2: Variable lifecycle
                     CommandType == TEXT("rename_blueprint_variable") ||
                     CommandType == TEXT("change_blueprint_variable_type") ||
                     // Phase 2: Interface support
                     CommandType == TEXT("add_blueprint_interface") ||
                     CommandType == TEXT("remove_blueprint_interface") ||
                     // Phase 2: Variable default + event dispatchers
                     CommandType == TEXT("set_blueprint_variable_default_value") ||
                     CommandType == TEXT("create_event_dispatcher") ||
                     CommandType == TEXT("add_blueprint_local_variable") ||
                     CommandType == TEXT("list_blueprint_graphs") ||
                     CommandType == TEXT("create_blueprint_macro") ||
                     CommandType == TEXT("add_function_return_value") ||
                     CommandType == TEXT("implement_interface_function") ||
                     // Wave A: macro IO + dispatcher helpers
                     CommandType == TEXT("add_macro_input") ||
                     CommandType == TEXT("add_macro_output") ||
                     CommandType == TEXT("inspect_macro_graph") ||
                     CommandType == TEXT("add_dispatcher_node") ||
                     // Wave E: reparent
                     CommandType == TEXT("reparent_blueprint"))
            {
                ResultJson = BlueprintCommands->HandleCommand(CommandType, Params);
            }
            // Blueprint Node Commands
            else if (CommandType == TEXT("connect_blueprint_nodes") || 
                     CommandType == TEXT("add_blueprint_get_self_component_reference") ||
                     CommandType == TEXT("add_blueprint_self_reference") ||
                     CommandType == TEXT("find_blueprint_nodes") ||
                     CommandType == TEXT("add_blueprint_event_node") ||
                     CommandType == TEXT("add_blueprint_input_action_node") ||
                     CommandType == TEXT("add_blueprint_function_node") ||
                     CommandType == TEXT("add_blueprint_get_component_node") ||
                     CommandType == TEXT("add_blueprint_variable") ||
                     // Phase 1: Node maintenance
                     CommandType == TEXT("delete_blueprint_node") ||
                     CommandType == TEXT("set_node_pin_value") ||
                     CommandType == TEXT("disconnect_blueprint_node_pin") ||
                     // Phase 2: Generic node creation and graph utilities
                     CommandType == TEXT("add_blueprint_generic_node") ||
                     CommandType == TEXT("list_node_pins") ||
                     CommandType == TEXT("compile_blueprint_with_diagnostics") ||
                     // Phase 2: Comment nodes
                     CommandType == TEXT("add_blueprint_comment_node") ||
                     CommandType == TEXT("move_blueprint_node") ||
                     CommandType == TEXT("add_blueprint_reroute_node") ||
                     CommandType == TEXT("duplicate_blueprint_node") ||
                     CommandType == TEXT("update_blueprint_comment_node") ||
                     CommandType == TEXT("add_node_dynamic_pin") ||
                     CommandType == TEXT("remove_node_dynamic_pin") ||
                     CommandType == TEXT("change_pin_type") ||
                     // Wave A: timer nodes
                     CommandType == TEXT("add_set_timer_by_function_name") ||
                     CommandType == TEXT("clear_timer_by_function_name") ||
                     // Wave F: deeper graph authoring
                     CommandType == TEXT("add_custom_event") ||
                     CommandType == TEXT("add_timeline") ||
                     CommandType == TEXT("add_delegate_bind_node"))
            {
                ResultJson = BlueprintNodeCommands->HandleCommand(CommandType, Params);
            }
            // Project Commands
            else if (CommandType == TEXT("create_input_mapping")
                  || CommandType == TEXT("setup_enhanced_input")
                  // Wave A: runtime / project control
                  || CommandType == TEXT("simulate_in_editor")
                  || CommandType == TEXT("build_all")
                  || CommandType == TEXT("toggle_game_view")
                  || CommandType == TEXT("enable_plugin")
                  || CommandType == TEXT("disable_plugin")
                  // Wave D: developer-settings/config editing + packaging
                  || CommandType == TEXT("get_developer_setting")
                  || CommandType == TEXT("set_developer_setting")
                  || CommandType == TEXT("package_project")
                  // Wave E: create-anything (plugin / C++ class / editor python)
                  || CommandType == TEXT("create_plugin")
                  || CommandType == TEXT("create_cpp_class")
                  || CommandType == TEXT("run_editor_python"))
            {
                ResultJson = ProjectCommands->HandleCommand(CommandType, Params);
            }
            // UMG Commands
            else if (CommandType == TEXT("create_umg_widget_blueprint") ||
                     CommandType == TEXT("add_text_block_to_widget") ||
                     CommandType == TEXT("add_button_to_widget") ||
                     CommandType == TEXT("bind_widget_event") ||
                     CommandType == TEXT("set_text_block_binding") ||
                     CommandType == TEXT("add_widget_to_viewport") ||
                     // Phase 1: Additional widget types and management
                     CommandType == TEXT("add_widget_to_widget") ||
                     CommandType == TEXT("get_widget_tree") ||
                     CommandType == TEXT("remove_widget_from_tree") ||
                     CommandType == TEXT("set_widget_properties") ||
                     CommandType == TEXT("set_widget_slot_properties") ||
                     // Wave A: styling, queries, functions, animations
                     CommandType == TEXT("set_widget_style") ||
                     CommandType == TEXT("find_widgets_in_blueprint") ||
                     CommandType == TEXT("create_widget_function") ||
                     CommandType == TEXT("create_widget_animation") ||
                     CommandType == TEXT("list_widget_animations") ||
                     // Wave B1: widget animation tracks/keyframes, bindings, slot size rules
                     CommandType == TEXT("add_widget_animation_track") ||
                     CommandType == TEXT("add_widget_animation_keyframe") ||
                     CommandType == TEXT("create_widget_property_binding") ||
                     CommandType == TEXT("set_widget_slot_size_rule") ||
                     // Wave D: widget animation play/stop/pause node generation
                     CommandType == TEXT("add_widget_animation_play_node"))
            {
                ResultJson = UMGCommands->HandleCommand(CommandType, Params);
            }
            // AI Commands
            else if (CommandType == TEXT("create_behavior_tree") ||
                     CommandType == TEXT("create_blackboard") ||
                     CommandType == TEXT("add_blackboard_key") ||
                     CommandType == TEXT("get_blackboard_keys") ||
                     CommandType == TEXT("build_navigation_ai") ||
                     CommandType == TEXT("list_behavior_trees") ||
                     // Wave A: AIController + nav query helpers
                     CommandType == TEXT("create_ai_controller_blueprint") ||
                     CommandType == TEXT("query_navigation_path") ||
                     CommandType == TEXT("project_point_to_navigation"))
            {
                ResultJson = AICommands->HandleCommand(CommandType, Params);
            }
            // Gameplay Data Commands
            else if (CommandType == TEXT("create_data_table") ||
                     CommandType == TEXT("add_data_table_row") ||
                     CommandType == TEXT("update_data_table_row") ||
                     CommandType == TEXT("remove_data_table_row") ||
                     CommandType == TEXT("get_data_table_rows") ||
                     CommandType == TEXT("list_data_tables") ||
                     // Wave A: curve tables, struct/enum authoring, data assets, gameplay tags
                     CommandType == TEXT("create_curve_table") ||
                     CommandType == TEXT("add_curve_table_row") ||
                     CommandType == TEXT("get_curve_table_rows") ||
                     CommandType == TEXT("list_curve_tables") ||
                     CommandType == TEXT("create_struct") ||
                     CommandType == TEXT("add_struct_variable") ||
                     CommandType == TEXT("rename_struct_field") ||
                     CommandType == TEXT("get_struct_fields") ||
                     CommandType == TEXT("create_enum") ||
                     CommandType == TEXT("add_enum_value") ||
                     CommandType == TEXT("create_primary_data_asset") ||
                     CommandType == TEXT("list_gameplay_tags") ||
                     CommandType == TEXT("validate_gameplay_tag"))
            {
                ResultJson = GameplayDataCommands->HandleCommand(CommandType, Params);
            }
            // Animation Commands
            else if (CommandType == TEXT("set_skeletal_mesh") ||
                     CommandType == TEXT("set_animation_asset") ||
                     CommandType == TEXT("create_anim_blueprint") ||
                     CommandType == TEXT("set_anim_blueprint_class") ||
                     CommandType == TEXT("list_skeletal_meshes") ||
                     CommandType == TEXT("list_animation_assets") ||
                     // Wave A: montage, blendspace, skeleton sockets, anim graph nodes
                     CommandType == TEXT("create_montage") ||
                     CommandType == TEXT("create_blend_space") ||
                     CommandType == TEXT("create_blend_space_1d") ||
                     CommandType == TEXT("add_skeleton_socket") ||
                     CommandType == TEXT("list_skeleton_sockets") ||
                     CommandType == TEXT("remove_skeleton_socket") ||
                     CommandType == TEXT("list_anim_graph_nodes") ||
                     // Wave D: anim blueprint state machine authoring
                     CommandType == TEXT("add_anim_state_machine") ||
                     CommandType == TEXT("add_anim_state") ||
                     CommandType == TEXT("add_anim_state_transition") ||
                     CommandType == TEXT("set_anim_state_sequence"))
            {
                ResultJson = AnimationCommands->HandleCommand(CommandType, Params);
            }
            // Sequencer Commands
            else if (CommandType == TEXT("create_level_sequence") ||
                     CommandType == TEXT("bind_actor_to_sequence") ||
                     CommandType == TEXT("add_transform_track") ||
                     CommandType == TEXT("add_keyframe") ||
                     CommandType == TEXT("set_sequence_playback_range") ||
                     CommandType == TEXT("get_sequence_bindings") ||
                     // Wave A: camera cuts, property tracks, spawnable, cine camera, shots
                     CommandType == TEXT("add_camera_cut_track") ||
                     CommandType == TEXT("add_float_track") ||
                     CommandType == TEXT("add_bool_track") ||
                     CommandType == TEXT("add_color_track") ||
                     CommandType == TEXT("add_property_track") ||
                     CommandType == TEXT("bind_actor_to_sequence_spawnable") ||
                     CommandType == TEXT("create_cine_camera_in_sequence") ||
                     CommandType == TEXT("set_cine_camera_properties") ||
                     CommandType == TEXT("add_shot_track") ||
                     CommandType == TEXT("add_subsequence"))
            {
                ResultJson = SequencerCommands->HandleCommand(CommandType, Params);
            }
            // FX / Audio Commands (Niagara + audio assets)
            else if (CommandType == TEXT("list_audio_assets") ||
                     CommandType == TEXT("list_niagara_systems") ||
                     CommandType == TEXT("spawn_niagara_at_location") ||
                     CommandType == TEXT("set_niagara_parameter") ||
                     CommandType == TEXT("spawn_sound_at_location") ||
                     CommandType == TEXT("play_sound_2d") ||
                     // Wave A: components + playback control + class listing
                     CommandType == TEXT("add_niagara_component_to_actor") ||
                     CommandType == TEXT("add_audio_component_to_actor") ||
                     CommandType == TEXT("stop_actor_audio") ||
                     CommandType == TEXT("play_actor_audio") ||
                     CommandType == TEXT("list_sound_assets_by_class") ||
                     // Wave D: niagara system/emitter creation
                     CommandType == TEXT("create_niagara_system") ||
                     CommandType == TEXT("add_niagara_emitter"))
            {
                ResultJson = FXAudioCommands->HandleCommand(CommandType, Params);
            }
            // World Commands (landscape, foliage, splines, data layers, world partition)
            else if (CommandType == TEXT("create_landscape") ||
                     CommandType == TEXT("set_landscape_material") ||
                     CommandType == TEXT("list_foliage_types") ||
                     CommandType == TEXT("add_foliage_instances") ||
                     CommandType == TEXT("remove_foliage_instances") ||
                     CommandType == TEXT("create_spline_actor") ||
                     CommandType == TEXT("add_spline_point") ||
                     CommandType == TEXT("set_spline_points") ||
                     CommandType == TEXT("get_spline_points") ||
                     CommandType == TEXT("list_data_layers") ||
                     CommandType == TEXT("create_data_layer") ||
                     CommandType == TEXT("assign_actor_to_data_layer") ||
                     CommandType == TEXT("set_data_layer_state") ||
                     CommandType == TEXT("get_world_partition_info") ||
                     CommandType == TEXT("list_world_partition_cells") ||
                     // Wave D: landscape sculpt / paint
                     CommandType == TEXT("sculpt_landscape") ||
                     CommandType == TEXT("paint_landscape_layer"))
            {
                ResultJson = WorldCommands->HandleCommand(CommandType, Params);
            }
            // Advanced Commands (optional-plugin asset creation via reflection: ControlRig, PCG, MetaSound, MRQ, EQS, IK Rig)
            else if (CommandType == TEXT("create_control_rig") ||
                     CommandType == TEXT("create_pcg_graph") ||
                     CommandType == TEXT("create_metasound_source") ||
                     CommandType == TEXT("render_sequence_mrq") ||
                     CommandType == TEXT("create_eqs_query") ||
                     CommandType == TEXT("create_ik_rig") ||
                     CommandType == TEXT("create_ik_retargeter"))
            {
                ResultJson = AdvancedCommands->HandleCommand(CommandType, Params);
            }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown command: %s"), *CommandType));
    }
    return ResultJson;
}

TSharedPtr<FJsonObject> UUnrealMCPBridge::DispatchWithMeta(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    // Optional command tracing controlled from project settings.
    const UUnrealMCPSettings* MCPSettings = UUnrealMCPSettings::Get();
    if (MCPSettings && MCPSettings->bEnableCommandTracing)
    {
        UE_LOG(LogTemp, Display, TEXT("UnrealMCPBridge[trace]: %s"), *CommandType);
    }

    // Dry-run: validate without executing (skip for batch, which applies dry_run per sub-command).
    bool bDryRun = false;
    if (Params.IsValid())
    {
        Params->TryGetBoolField(TEXT("dry_run"), bDryRun);
    }
    if (bDryRun && CommandType != TEXT("batch"))
    {
        TSharedPtr<FJsonObject> Preview = MakeShareable(new FJsonObject);
        Preview->SetBoolField(TEXT("success"), true);
        Preview->SetBoolField(TEXT("dry_run"), true);
        Preview->SetStringField(TEXT("command"), CommandType);
        Preview->SetStringField(TEXT("message"), TEXT("Dry run: command accepted; not executed."));
        return Preview;
    }

    // Undo / redo transaction integration.
    if (CommandType == TEXT("undo"))
    {
        if (!GEditor) { return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor available")); }
        GEditor->UndoTransaction();
        TSharedPtr<FJsonObject> R = MakeShareable(new FJsonObject);
        R->SetBoolField(TEXT("success"), true);
        R->SetStringField(TEXT("message"), TEXT("Undo performed"));
        return R;
    }
    if (CommandType == TEXT("redo"))
    {
        if (!GEditor) { return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor available")); }
        GEditor->RedoTransaction();
        TSharedPtr<FJsonObject> R = MakeShareable(new FJsonObject);
        R->SetBoolField(TEXT("success"), true);
        R->SetStringField(TEXT("message"), TEXT("Redo performed"));
        return R;
    }

    // Batch grouping.
    if (CommandType == TEXT("batch"))
    {
        return HandleBatch(Params);
    }

    return RouteCommand(CommandType, Params);
}

TSharedPtr<FJsonObject> UUnrealMCPBridge::HandleBatch(const TSharedPtr<FJsonObject>& Params)
{
    const TArray<TSharedPtr<FJsonValue>>* Commands = nullptr;
    if (!Params.IsValid() || !Params->TryGetArrayField(TEXT("commands"), Commands) || !Commands)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("batch requires a 'commands' array of {type, params}"));
    }

    bool bTransaction = false; Params->TryGetBoolField(TEXT("transaction"), bTransaction);
    bool bStopOnError = true;  Params->TryGetBoolField(TEXT("stop_on_error"), bStopOnError);
    bool bDryRun = false;      Params->TryGetBoolField(TEXT("dry_run"), bDryRun);

    const bool bUseTransaction = bTransaction && GEditor && !bDryRun;
    if (bUseTransaction)
    {
        GEditor->BeginTransaction(FText::FromString(TEXT("MCP Batch")));
    }

    TArray<TSharedPtr<FJsonValue>> Results;
    int32 Succeeded = 0;
    int32 Failed = 0;

    for (const TSharedPtr<FJsonValue>& CmdValue : *Commands)
    {
        const TSharedPtr<FJsonObject>* CmdObjPtr = nullptr;
        if (!CmdValue.IsValid() || !CmdValue->TryGetObject(CmdObjPtr) || !CmdObjPtr || !(*CmdObjPtr).IsValid())
        {
            ++Failed;
            Results.Add(MakeShared<FJsonValueObject>(FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid batch entry (expected object)"))));
            if (bStopOnError) break; else continue;
        }
        const TSharedPtr<FJsonObject> CmdObj = *CmdObjPtr;
        FString SubType;
        if (!CmdObj->TryGetStringField(TEXT("type"), SubType))
        {
            ++Failed;
            Results.Add(MakeShared<FJsonValueObject>(FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Batch entry missing 'type'"))));
            if (bStopOnError) break; else continue;
        }
        TSharedPtr<FJsonObject> SubParams = MakeShareable(new FJsonObject);
        if (CmdObj->HasTypedField<EJson::Object>(TEXT("params")))
        {
            SubParams = CmdObj->GetObjectField(TEXT("params"));
        }

        TSharedPtr<FJsonObject> SubResult;
        if (bDryRun)
        {
            SubResult = MakeShareable(new FJsonObject);
            SubResult->SetBoolField(TEXT("success"), true);
            SubResult->SetBoolField(TEXT("dry_run"), true);
            SubResult->SetStringField(TEXT("command"), SubType);
        }
        else
        {
            SubResult = RouteCommand(SubType, SubParams);
        }

        bool bOk = true;
        if (SubResult.IsValid() && SubResult->HasField(TEXT("success")))
        {
            bOk = SubResult->GetBoolField(TEXT("success"));
        }
        if (bOk) { ++Succeeded; } else { ++Failed; }
        Results.Add(MakeShared<FJsonValueObject>(SubResult.IsValid() ? SubResult : FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("null result"))));

        if (!bOk && bStopOnError)
        {
            break;
        }
    }

    if (bUseTransaction)
    {
        GEditor->EndTransaction();
    }

    TSharedPtr<FJsonObject> Result = MakeShareable(new FJsonObject);
    Result->SetBoolField(TEXT("success"), Failed == 0);
    Result->SetBoolField(TEXT("transaction"), bUseTransaction);
    Result->SetBoolField(TEXT("dry_run"), bDryRun);
    Result->SetNumberField(TEXT("succeeded"), Succeeded);
    Result->SetNumberField(TEXT("failed"), Failed);
    Result->SetArrayField(TEXT("results"), Results);
    return Result;
}
