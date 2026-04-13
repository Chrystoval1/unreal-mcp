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
}

// Initialize subsystem
void UUnrealMCPBridge::Initialize(FSubsystemCollectionBase& Collection)
{
    UE_LOG(LogTemp, Display, TEXT("UnrealMCPBridge: Initializing"));
    
    bIsRunning = false;
    ListenerSocket = nullptr;
    ConnectionSocket = nullptr;
    ServerThread = nullptr;
    Port = MCP_SERVER_PORT;
    FIPv4Address::Parse(MCP_SERVER_HOST, ServerAddress);

    // Start the server automatically
    StartServer();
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

    // Start listening
    if (!NewListenerSocket->Listen(5))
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
        
        try
        {
            TSharedPtr<FJsonObject> ResultJson;
            
            if (CommandType == TEXT("ping"))
            {
                ResultJson = MakeShareable(new FJsonObject);
                ResultJson->SetStringField(TEXT("message"), TEXT("pong"));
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
                     CommandType == TEXT("create_asset"))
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
                     CommandType == TEXT("implement_interface_function"))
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
                     CommandType == TEXT("change_pin_type"))
            {
                ResultJson = BlueprintNodeCommands->HandleCommand(CommandType, Params);
            }
            // Project Commands
            else if (CommandType == TEXT("create_input_mapping")
                  || CommandType == TEXT("setup_enhanced_input"))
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
                     CommandType == TEXT("set_widget_slot_properties"))
            {
                ResultJson = UMGCommands->HandleCommand(CommandType, Params);
            }
            // AI Commands
            else if (CommandType == TEXT("create_behavior_tree") ||
                     CommandType == TEXT("create_blackboard") ||
                     CommandType == TEXT("add_blackboard_key") ||
                     CommandType == TEXT("get_blackboard_keys") ||
                     CommandType == TEXT("build_navigation_ai") ||
                     CommandType == TEXT("list_behavior_trees"))
            {
                ResultJson = AICommands->HandleCommand(CommandType, Params);
            }
            // Gameplay Data Commands
            else if (CommandType == TEXT("create_data_table") ||
                     CommandType == TEXT("add_data_table_row") ||
                     CommandType == TEXT("get_data_table_rows") ||
                     CommandType == TEXT("list_data_tables"))
            {
                ResultJson = GameplayDataCommands->HandleCommand(CommandType, Params);
            }
            // Animation Commands
            else if (CommandType == TEXT("set_skeletal_mesh") ||
                     CommandType == TEXT("set_animation_asset") ||
                     CommandType == TEXT("create_anim_blueprint") ||
                     CommandType == TEXT("set_anim_blueprint_class") ||
                     CommandType == TEXT("list_skeletal_meshes") ||
                     CommandType == TEXT("list_animation_assets"))
            {
                ResultJson = AnimationCommands->HandleCommand(CommandType, Params);
            }
            // Sequencer Commands
            else if (CommandType == TEXT("create_level_sequence") ||
                     CommandType == TEXT("bind_actor_to_sequence") ||
                     CommandType == TEXT("add_transform_track") ||
                     CommandType == TEXT("add_keyframe") ||
                     CommandType == TEXT("set_sequence_playback_range") ||
                     CommandType == TEXT("get_sequence_bindings"))
            {
                ResultJson = SequencerCommands->HandleCommand(CommandType, Params);
            }
            // FX / Audio Commands (Niagara + audio assets)
            else if (CommandType == TEXT("list_audio_assets") ||
                     CommandType == TEXT("list_niagara_systems") ||
                     CommandType == TEXT("spawn_niagara_at_location") ||
                     CommandType == TEXT("set_niagara_parameter") ||
                     CommandType == TEXT("spawn_sound_at_location") ||
                     CommandType == TEXT("play_sound_2d"))
            {
                ResultJson = FXAudioCommands->HandleCommand(CommandType, Params);
            }
            else
            {
                ResponseJson->SetStringField(TEXT("status"), TEXT("error"));
                ResponseJson->SetStringField(TEXT("error"), FString::Printf(TEXT("Unknown command: %s"), *CommandType));
                
                FString ResultString;
                TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&ResultString);
                FJsonSerializer::Serialize(ResponseJson.ToSharedRef(), Writer);
                Promise.SetValue(ResultString);
                return;
            }
            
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
    
    return Future.Get();
}
