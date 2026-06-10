#include "Commands/UnrealMCPBlueprintNodeCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "Engine/Blueprint.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"
#include "EdGraph/EdGraphPin.h"
#include "K2Node_Event.h"
#include "K2Node_CallFunction.h"
#include "K2Node_VariableGet.h"
#include "K2Node_InputAction.h"
#include "K2Node_Self.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "GameFramework/InputSettings.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"
#include "EdGraphSchema_K2.h"
#include "K2Node_IfThenElse.h"
#include "K2Node_ExecutionSequence.h"
#include "K2Node_MacroInstance.h"
#include "K2Node_VariableSet.h"
#include "KismetCompiler.h"
#include "EdGraphNode_Comment.h"
#include "K2Node_Knot.h"
#include "K2Node_DynamicCast.h"
#include "K2Node_MakeArray.h"
#include "K2Node_Select.h"
#include "K2Node_SwitchInteger.h"
#include "K2Node_SwitchString.h"
#include "K2Node_SwitchName.h"
#include "K2Node_Switch.h"
#include "K2Node_CommutativeAssociativeBinaryOperator.h"
#include "K2Node_MakeStruct.h"
#include "K2Node_BreakStruct.h"
#include "K2Node_AddDelegate.h"
#include "K2Node_RemoveDelegate.h"
#include "K2Node_CallDelegate.h"
#include "K2Node_AssignDelegate.h"
#include "K2Node_CustomEvent.h"
#include "K2Node_Timeline.h"
#include "Engine/TimelineTemplate.h"

// Declare the log category
DEFINE_LOG_CATEGORY_STATIC(LogUnrealMCP, Log, All);

// Locates a node by its guid string across every graph owned by the blueprint
// (ubergraphs, functions, macros, delegates and child graphs). Accepts any
// format FGuid::Parse understands (digits, hyphens, braces). All-zero ids are
// rejected: nodes saved before guids were assigned all share the zero guid,
// so matching them would pick an arbitrary node.
static UEdGraphNode* FindNodeByGuidInBlueprint(UBlueprint* Blueprint, const FString& NodeId, UEdGraph*& OutGraph,
                                               const FString& GraphScope = FString())
{
    OutGraph = nullptr;

    FGuid RequestedGuid;
    const bool bParsed = FGuid::Parse(NodeId, RequestedGuid);
    if (bParsed && !RequestedGuid.IsValid())
    {
        return nullptr;
    }

    TArray<UEdGraph*> AllGraphs;
    Blueprint->GetAllGraphs(AllGraphs);

    for (UEdGraph* Graph : AllGraphs)
    {
        if (!Graph || (!GraphScope.IsEmpty() && Graph->GetName() != GraphScope))
        {
            continue;
        }
        for (UEdGraphNode* Node : Graph->Nodes)
        {
            if (!Node)
            {
                continue;
            }
            // Non-GUID ids also match the node's object name (as reported by
            // analyze_blueprint_graph, e.g. "K2Node_VariableSet_0").
            const bool bMatches = bParsed
                ? (Node->NodeGuid == RequestedGuid)
                : (Node->NodeGuid.ToString() == NodeId || Node->GetName() == NodeId);
            if (bMatches)
            {
                OutGraph = Graph;
                return Node;
            }
        }
    }
    return nullptr;
}

FUnrealMCPBlueprintNodeCommands::FUnrealMCPBlueprintNodeCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("connect_blueprint_nodes"))
    {
        return HandleConnectBlueprintNodes(Params);
    }
    else if (CommandType == TEXT("add_blueprint_get_self_component_reference"))
    {
        return HandleAddBlueprintGetSelfComponentReference(Params);
    }
    else if (CommandType == TEXT("add_blueprint_get_component_node"))
    {
        return HandleAddBlueprintGetSelfComponentReference(Params);
    }
    else if (CommandType == TEXT("add_blueprint_event_node"))
    {
        return HandleAddBlueprintEvent(Params);
    }
    else if (CommandType == TEXT("add_blueprint_function_node"))
    {
        return HandleAddBlueprintFunctionCall(Params);
    }
    else if (CommandType == TEXT("add_blueprint_variable"))
    {
        return HandleAddBlueprintVariable(Params);
    }
    else if (CommandType == TEXT("add_blueprint_input_action_node"))
    {
        return HandleAddBlueprintInputActionNode(Params);
    }
    else if (CommandType == TEXT("add_blueprint_self_reference"))
    {
        return HandleAddBlueprintSelfReference(Params);
    }
    else if (CommandType == TEXT("find_blueprint_nodes"))
    {
        return HandleFindBlueprintNodes(Params);
    }
    // Phase 1: Node maintenance
    else if (CommandType == TEXT("delete_blueprint_node"))
    {
        return HandleDeleteBlueprintNode(Params);
    }
    else if (CommandType == TEXT("set_node_pin_value"))
    {
        return HandleSetNodePinValue(Params);
    }
    else if (CommandType == TEXT("disconnect_blueprint_node_pin"))
    {
        return HandleDisconnectBlueprintNodePin(Params);
    }
    // Phase 2: Generic node creation
    else if (CommandType == TEXT("add_blueprint_generic_node"))
    {
        return HandleAddBlueprintGenericNode(Params);
    }
    else if (CommandType == TEXT("list_node_pins"))
    {
        return HandleListNodePins(Params);
    }
    else if (CommandType == TEXT("compile_blueprint_with_diagnostics"))
    {
        return HandleCompileBlueprintWithDiagnostics(Params);
    }
    // Phase 2: Node maintenance extended
    else if (CommandType == TEXT("add_blueprint_comment_node"))
    {
        return HandleAddBlueprintCommentNode(Params);
    }
    else if (CommandType == TEXT("move_blueprint_node"))
    {
        return HandleMoveBlueprintNode(Params);
    }
    else if (CommandType == TEXT("add_blueprint_reroute_node"))
    {
        return HandleAddBlueprintRerouteNode(Params);
    }
    else if (CommandType == TEXT("duplicate_blueprint_node"))
    {
        return HandleDuplicateBlueprintNode(Params);
    }
    else if (CommandType == TEXT("update_blueprint_comment_node"))
    {
        return HandleUpdateBlueprintCommentNode(Params);
    }
    else if (CommandType == TEXT("add_node_dynamic_pin"))
    {
        return HandleAddNodeDynamicPin(Params);
    }
    else if (CommandType == TEXT("remove_node_dynamic_pin"))
    {
        return HandleRemoveNodeDynamicPin(Params);
    }
    else if (CommandType == TEXT("change_pin_type"))
    {
        return HandleChangePinType(Params);
    }
    // Timers (backlog L341)
    else if (CommandType == TEXT("add_set_timer_by_function_name"))
    {
        return HandleAddSetTimerByFunctionName(Params);
    }
    else if (CommandType == TEXT("clear_timer_by_function_name"))
    {
        return HandleClearTimerByFunctionName(Params);
    }
    // Deeper graph authoring (events/timelines/delegates)
    else if (CommandType == TEXT("add_custom_event"))
    {
        return HandleAddCustomEvent(Params);
    }
    else if (CommandType == TEXT("add_timeline"))
    {
        return HandleAddTimeline(Params);
    }
    else if (CommandType == TEXT("add_delegate_bind_node"))
    {
        return HandleAddDelegateBindNode(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown blueprint node command: %s"), *CommandType));
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleConnectBlueprintNodes(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString SourceNodeId;
    if (!Params->TryGetStringField(TEXT("source_node_id"), SourceNodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'source_node_id' parameter"));
    }

    FString TargetNodeId;
    if (!Params->TryGetStringField(TEXT("target_node_id"), TargetNodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'target_node_id' parameter"));
    }

    FString SourcePinName;
    if (!Params->TryGetStringField(TEXT("source_pin"), SourcePinName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'source_pin' parameter"));
    }

    FString TargetPinName;
    if (!Params->TryGetStringField(TEXT("target_pin"), TargetPinName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'target_pin' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Optional: scope the lookup to one graph. Node object names (unlike GUIDs)
    // are only unique within a graph — e.g. every function graph has its own
    // "K2Node_FunctionEntry_0" — so pass graph_name when connecting by name.
    FString GraphScope;
    Params->TryGetStringField(TEXT("graph_name"), GraphScope);

    // Builds a "node_name (guid) [graph]" listing so a failed lookup tells the
    // model what it can actually connect.
    auto DescribeAvailableNodes = [&Blueprint, &GraphScope]() -> FString
    {
        TArray<UEdGraph*> AllGraphs;
        Blueprint->GetAllGraphs(AllGraphs);
        TArray<FString> Entries;
        for (UEdGraph* Graph : AllGraphs)
        {
            if (!Graph || (!GraphScope.IsEmpty() && Graph->GetName() != GraphScope))
            {
                continue;
            }
            for (UEdGraphNode* Node : Graph->Nodes)
            {
                if (Node && Entries.Num() < 40)
                {
                    Entries.Add(FString::Printf(TEXT("%s (%s) [%s]"),
                        *Node->GetName(), *Node->NodeGuid.ToString(), *Graph->GetName()));
                }
            }
        }
        return FString::Join(Entries, TEXT(", "));
    };

    // Find the nodes anywhere in the blueprint (event, function or macro graphs)
    UEdGraph* SourceGraph = nullptr;
    UEdGraph* TargetGraph = nullptr;
    UEdGraphNode* SourceNode = FindNodeByGuidInBlueprint(Blueprint, SourceNodeId, SourceGraph, GraphScope);
    if (!SourceNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(
            TEXT("Source node not found: %s. Available nodes: %s"), *SourceNodeId, *DescribeAvailableNodes()));
    }

    UEdGraphNode* TargetNode = FindNodeByGuidInBlueprint(Blueprint, TargetNodeId, TargetGraph, GraphScope);
    if (!TargetNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(
            TEXT("Target node not found: %s. Available nodes: %s"), *TargetNodeId, *DescribeAvailableNodes()));
    }

    if (SourceGraph != TargetGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(
            TEXT("Source and target nodes are in different graphs ('%s' vs '%s'). ")
            TEXT("Node object names repeat across graphs — pass 'graph_name' to scope the lookup, or use GUIDs."),
            *SourceGraph->GetName(), *TargetGraph->GetName()));
    }

    // Connect the nodes
    if (FUnrealMCPCommonUtils::ConnectGraphNodes(SourceGraph, SourceNode, SourcePinName, TargetNode, TargetPinName))
    {
        // Mark the blueprint as modified
        FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

        TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
        ResultObj->SetStringField(TEXT("source_node_id"), SourceNodeId);
        ResultObj->SetStringField(TEXT("target_node_id"), TargetNodeId);
        return ResultObj;
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to connect nodes"));
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintGetSelfComponentReference(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
    }

    // Get position parameters (optional)
    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Get the event graph
    UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    if (!EventGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get event graph"));
    }
    
    // We'll skip component verification since the GetAllNodes API may have changed in UE5.5
    
    // Create the variable get node directly
    UK2Node_VariableGet* GetComponentNode = NewObject<UK2Node_VariableGet>(EventGraph);
    if (!GetComponentNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create get component node"));
    }
    
    // Set up the variable reference properly for UE5.5
    FMemberReference& VarRef = GetComponentNode->VariableReference;
    VarRef.SetSelfMember(FName(*ComponentName));
    
    // Set node position
    GetComponentNode->NodePosX = NodePosition.X;
    GetComponentNode->NodePosY = NodePosition.Y;
    
    // Add to graph
    EventGraph->AddNode(GetComponentNode);
    GetComponentNode->CreateNewGuid();
    GetComponentNode->PostPlacedNewNode();
    GetComponentNode->AllocateDefaultPins();
    
    // Explicitly reconstruct node for UE5.5
    GetComponentNode->ReconstructNode();
    
    // Mark the blueprint as modified
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("node_id"), GetComponentNode->NodeGuid.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintEvent(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString EventName;
    if (!Params->TryGetStringField(TEXT("event_name"), EventName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'event_name' parameter"));
    }

    // Get position parameters (optional)
    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Get the event graph
    UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    if (!EventGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get event graph"));
    }

    // Create the event node
    UK2Node_Event* EventNode = FUnrealMCPCommonUtils::CreateEventNode(EventGraph, EventName, NodePosition);
    if (!EventNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create event node"));
    }

    // Mark the blueprint as modified
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("node_id"), EventNode->NodeGuid.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintFunctionCall(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString FunctionName;
    if (!Params->TryGetStringField(TEXT("function_name"), FunctionName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'function_name' parameter"));
    }

    // Get position parameters (optional)
    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    // Check for target parameter (optional)
    FString Target;
    Params->TryGetStringField(TEXT("target"), Target);

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Target graph: the event graph by default, or any named graph (function,
    // macro, ...) when 'graph_name' is provided.
    UEdGraph* EventGraph = nullptr;
    FString GraphName;
    if (Params->TryGetStringField(TEXT("graph_name"), GraphName) && !GraphName.IsEmpty())
    {
        TArray<UEdGraph*> AllGraphs;
        Blueprint->GetAllGraphs(AllGraphs);
        for (UEdGraph* Graph : AllGraphs)
        {
            if (Graph && Graph->GetName() == GraphName)
            {
                EventGraph = Graph;
                break;
            }
        }
        if (!EventGraph)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Graph not found: %s"), *GraphName));
        }
    }
    else
    {
        EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
        if (!EventGraph)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get event graph"));
        }
    }

    // Find the function
    UFunction* Function = nullptr;
    UK2Node_CallFunction* FunctionNode = nullptr;
    
    // Add extensive logging for debugging
    UE_LOG(LogTemp, Display, TEXT("Looking for function '%s' in target '%s'"), 
           *FunctionName, Target.IsEmpty() ? TEXT("Blueprint") : *Target);
    
    // Check if we have a target class specified
    if (!Target.IsEmpty())
    {
        // Try to find the target class
        UClass* TargetClass = nullptr;
        
        // First try without a prefix
        TargetClass = FindFirstObject<UClass>(*Target, EFindFirstObjectOptions::EnsureIfAmbiguous);
        UE_LOG(LogTemp, Display, TEXT("Tried to find class '%s': %s"), 
               *Target, TargetClass ? TEXT("Found") : TEXT("Not found"));
        
        // If not found, try with U prefix (common convention for UE classes)
        if (!TargetClass && !Target.StartsWith(TEXT("U")))
        {
            FString TargetWithPrefix = FString(TEXT("U")) + Target;
            TargetClass = FindFirstObject<UClass>(*TargetWithPrefix, EFindFirstObjectOptions::EnsureIfAmbiguous);
            UE_LOG(LogTemp, Display, TEXT("Tried to find class '%s': %s"), 
                   *TargetWithPrefix, TargetClass ? TEXT("Found") : TEXT("Not found"));
        }
        
        // If still not found, try with common component names
        if (!TargetClass)
        {
            // Try some common component class names
            TArray<FString> PossibleClassNames;
            PossibleClassNames.Add(FString(TEXT("U")) + Target + TEXT("Component"));
            PossibleClassNames.Add(Target + TEXT("Component"));
            
            for (const FString& ClassName : PossibleClassNames)
            {
                TargetClass = FindFirstObject<UClass>(*ClassName, EFindFirstObjectOptions::EnsureIfAmbiguous);
                if (TargetClass)
                {
                    UE_LOG(LogTemp, Display, TEXT("Found class using alternative name '%s'"), *ClassName);
                    break;
                }
            }
        }
        
        // Special case handling for common classes like UGameplayStatics
        if (!TargetClass && Target == TEXT("UGameplayStatics"))
        {
            // For UGameplayStatics, use a direct reference to the known class
            TargetClass = UGameplayStatics::StaticClass();
            if (!TargetClass)
            {
                // Try loading it from its known package
                TargetClass = LoadObject<UClass>(nullptr, TEXT("/Script/Engine.GameplayStatics"));
                UE_LOG(LogTemp, Display, TEXT("Explicitly loading GameplayStatics: %s"),
                       TargetClass ? TEXT("Success") : TEXT("Failed"));
            }
        }
        
        // If we found a target class, look for the function there
        if (TargetClass)
        {
            UE_LOG(LogTemp, Display, TEXT("Looking for function '%s' in class '%s'"), 
                   *FunctionName, *TargetClass->GetName());
                   
            // First try exact name
            Function = TargetClass->FindFunctionByName(*FunctionName);
            
            // If not found, try class hierarchy
            UClass* CurrentClass = TargetClass;
            while (!Function && CurrentClass)
            {
                UE_LOG(LogTemp, Display, TEXT("Searching in class: %s"), *CurrentClass->GetName());
                
                // Try exact match
                Function = CurrentClass->FindFunctionByName(*FunctionName);
                
                // Try case-insensitive match
                if (!Function)
                {
                    for (TFieldIterator<UFunction> FuncIt(CurrentClass); FuncIt; ++FuncIt)
                    {
                        UFunction* AvailableFunc = *FuncIt;
                        UE_LOG(LogTemp, Display, TEXT("  - Available function: %s"), *AvailableFunc->GetName());
                        
                        if (AvailableFunc->GetName().Equals(FunctionName, ESearchCase::IgnoreCase))
                        {
                            UE_LOG(LogTemp, Display, TEXT("  - Found case-insensitive match: %s"), *AvailableFunc->GetName());
                            Function = AvailableFunc;
                            break;
                        }
                    }
                }
                
                // Move to parent class
                CurrentClass = CurrentClass->GetSuperClass();
            }
            
            // Special handling for known functions
            if (!Function)
            {
                if (TargetClass->GetName() == TEXT("GameplayStatics") && 
                    (FunctionName == TEXT("GetActorOfClass") || FunctionName.Equals(TEXT("GetActorOfClass"), ESearchCase::IgnoreCase)))
                {
                    UE_LOG(LogTemp, Display, TEXT("Using special case handling for GameplayStatics::GetActorOfClass"));
                    
                    // Create the function node directly
                    FunctionNode = NewObject<UK2Node_CallFunction>(EventGraph);
                    if (FunctionNode)
                    {
                        // Direct setup for known function
                        FunctionNode->FunctionReference.SetExternalMember(
                            FName(TEXT("GetActorOfClass")), 
                            TargetClass
                        );
                        
                        FunctionNode->NodePosX = NodePosition.X;
                        FunctionNode->NodePosY = NodePosition.Y;
                        EventGraph->AddNode(FunctionNode);
                        FunctionNode->CreateNewGuid();
                        FunctionNode->PostPlacedNewNode();
                        FunctionNode->AllocateDefaultPins();
                        
                        UE_LOG(LogTemp, Display, TEXT("Created GetActorOfClass node directly"));
                        
                        // List all pins
                        for (UEdGraphPin* Pin : FunctionNode->Pins)
                        {
                            UE_LOG(LogTemp, Display, TEXT("  - Pin: %s, Direction: %d, Category: %s"), 
                                   *Pin->PinName.ToString(), (int32)Pin->Direction, *Pin->PinType.PinCategory.ToString());
                        }
                    }
                }
            }
        }
    }
    
    // If we still haven't found the function, try in the blueprint's class
    if (!Function && !FunctionNode)
    {
        UE_LOG(LogTemp, Display, TEXT("Trying to find function in blueprint class"));
        Function = Blueprint->GeneratedClass->FindFunctionByName(*FunctionName);
    }
    
    // Create the function call node if we found the function
    if (Function && !FunctionNode)
    {
        FunctionNode = FUnrealMCPCommonUtils::CreateFunctionCallNode(EventGraph, Function, NodePosition);
    }
    
    if (!FunctionNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function not found: %s in target %s"), *FunctionName, Target.IsEmpty() ? TEXT("Blueprint") : *Target));
    }

    // Set parameters if provided
    if (Params->HasField(TEXT("params")))
    {
        const TSharedPtr<FJsonObject>* ParamsObj;
        if (Params->TryGetObjectField(TEXT("params"), ParamsObj))
        {
            // Process parameters
            for (const TPair<FString, TSharedPtr<FJsonValue>>& Param : (*ParamsObj)->Values)
            {
                const FString& ParamName = Param.Key;
                const TSharedPtr<FJsonValue>& ParamValue = Param.Value;
                
                // Find the parameter pin
                UEdGraphPin* ParamPin = FUnrealMCPCommonUtils::FindPin(FunctionNode, ParamName, EGPD_Input);
                if (ParamPin)
                {
                    UE_LOG(LogTemp, Display, TEXT("Found parameter pin '%s' of category '%s'"), 
                           *ParamName, *ParamPin->PinType.PinCategory.ToString());
                    UE_LOG(LogTemp, Display, TEXT("  Current default value: '%s'"), *ParamPin->DefaultValue);
                    if (ParamPin->PinType.PinSubCategoryObject.IsValid())
                    {
                        UE_LOG(LogTemp, Display, TEXT("  Pin subcategory: '%s'"), 
                               *ParamPin->PinType.PinSubCategoryObject->GetName());
                    }
                    
                    // Set parameter based on type
                    if (ParamValue->Type == EJson::String)
                    {
                        FString StringVal = ParamValue->AsString();
                        UE_LOG(LogTemp, Display, TEXT("  Setting string parameter '%s' to: '%s'"), 
                               *ParamName, *StringVal);
                        
                        // Handle class reference parameters (e.g., ActorClass in GetActorOfClass)
                        if (ParamPin->PinType.PinCategory == UEdGraphSchema_K2::PC_Class)
                        {
                            // For class references, we require the exact class name with proper prefix
                            // - Actor classes must start with 'A' (e.g., ACameraActor)
                            // - Non-actor classes must start with 'U' (e.g., UObject)
                            const FString& ClassName = StringVal;
                            
                            // UE5.5: use FindFirstObject instead of the deprecated ANY_PACKAGE lookup.
                            UClass* Class = FindFirstObject<UClass>(*ClassName, EFindFirstObjectOptions::EnsureIfAmbiguous);

                            if (!Class)
                            {
                                Class = LoadObject<UClass>(nullptr, *ClassName);
                                UE_LOG(LogUnrealMCP, Display, TEXT("FindObject<UClass> failed. Assuming soft path  path: %s"), *ClassName);
                            }
                            
                            // If not found, try with Engine module path
                            if (!Class)
                            {
                                FString EngineClassName = FString::Printf(TEXT("/Script/Engine.%s"), *ClassName);
                                Class = LoadObject<UClass>(nullptr, *EngineClassName);
                                UE_LOG(LogUnrealMCP, Display, TEXT("Trying Engine module path: %s"), *EngineClassName);
                            }
                            
                            if (!Class)
                            {
                                UE_LOG(LogUnrealMCP, Error, TEXT("Failed to find class '%s'. Make sure to use the exact class name with proper prefix (A for actors, U for non-actors)"), *ClassName);
                                return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to find class '%s'"), *ClassName));
                            }

                            const UEdGraphSchema_K2* K2Schema = Cast<const UEdGraphSchema_K2>(EventGraph->GetSchema());
                            if (!K2Schema)
                            {
                                UE_LOG(LogUnrealMCP, Error, TEXT("Failed to get K2Schema"));
                                return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get K2Schema"));
                            }

                            K2Schema->TrySetDefaultObject(*ParamPin, Class);
                            if (ParamPin->DefaultObject != Class)
                            {
                                UE_LOG(LogUnrealMCP, Error, TEXT("Failed to set class reference for pin '%s' to '%s'"), *ParamPin->PinName.ToString(), *ClassName);
                                return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to set class reference for pin '%s'"), *ParamPin->PinName.ToString()));
                            }

                            UE_LOG(LogUnrealMCP, Log, TEXT("Successfully set class reference for pin '%s' to '%s'"), *ParamPin->PinName.ToString(), *ClassName);
                            continue;
                        }
                        else if (ParamPin->PinType.PinCategory == UEdGraphSchema_K2::PC_Int)
                        {
                            // Ensure we're using an integer value (no decimal)
                            int32 IntValue = FMath::RoundToInt(ParamValue->AsNumber());
                            ParamPin->DefaultValue = FString::FromInt(IntValue);
                            UE_LOG(LogTemp, Display, TEXT("  Set integer parameter '%s' to: %d (string: '%s')"), 
                                   *ParamName, IntValue, *ParamPin->DefaultValue);
                        }
                        else if (ParamPin->PinType.PinCategory == UEdGraphSchema_K2::PC_Float)
                        {
                            // For other numeric types
                            float FloatValue = ParamValue->AsNumber();
                            ParamPin->DefaultValue = FString::SanitizeFloat(FloatValue);
                            UE_LOG(LogTemp, Display, TEXT("  Set float parameter '%s' to: %f (string: '%s')"), 
                                   *ParamName, FloatValue, *ParamPin->DefaultValue);
                        }
                        else if (ParamPin->PinType.PinCategory == UEdGraphSchema_K2::PC_Boolean)
                        {
                            bool BoolValue = ParamValue->AsBool();
                            ParamPin->DefaultValue = BoolValue ? TEXT("true") : TEXT("false");
                            UE_LOG(LogTemp, Display, TEXT("  Set boolean parameter '%s' to: %s"), 
                                   *ParamName, *ParamPin->DefaultValue);
                        }
                        else if (ParamPin->PinType.PinCategory == UEdGraphSchema_K2::PC_Struct && ParamPin->PinType.PinSubCategoryObject == TBaseStructure<FVector>::Get())
                        {
                            // Handle array parameters - like Vector parameters
                            const TArray<TSharedPtr<FJsonValue>>* ArrayValue;
                            if (ParamValue->TryGetArray(ArrayValue))
                            {
                                // Check if this could be a vector (array of 3 numbers)
                                if (ArrayValue->Num() == 3)
                                {
                                    // Create a proper vector string: (X=0.0,Y=0.0,Z=1000.0)
                                    float X = (*ArrayValue)[0]->AsNumber();
                                    float Y = (*ArrayValue)[1]->AsNumber();
                                    float Z = (*ArrayValue)[2]->AsNumber();
                                    
                                    FString VectorString = FString::Printf(TEXT("(X=%f,Y=%f,Z=%f)"), X, Y, Z);
                                    ParamPin->DefaultValue = VectorString;
                                    
                                    UE_LOG(LogTemp, Display, TEXT("  Set vector parameter '%s' to: %s"), 
                                           *ParamName, *VectorString);
                                    UE_LOG(LogTemp, Display, TEXT("  Final pin value: '%s'"), 
                                           *ParamPin->DefaultValue);
                                }
                                else
                                {
                                    UE_LOG(LogTemp, Warning, TEXT("Array parameter type not fully supported yet"));
                                }
                            }
                        }
                    }
                    else if (ParamValue->Type == EJson::Number)
                    {
                        // Handle integer vs float parameters correctly
                        if (ParamPin->PinType.PinCategory == UEdGraphSchema_K2::PC_Int)
                        {
                            // Ensure we're using an integer value (no decimal)
                            int32 IntValue = FMath::RoundToInt(ParamValue->AsNumber());
                            ParamPin->DefaultValue = FString::FromInt(IntValue);
                            UE_LOG(LogTemp, Display, TEXT("  Set integer parameter '%s' to: %d (string: '%s')"), 
                                   *ParamName, IntValue, *ParamPin->DefaultValue);
                        }
                        else
                        {
                            // For other numeric types
                            float FloatValue = ParamValue->AsNumber();
                            ParamPin->DefaultValue = FString::SanitizeFloat(FloatValue);
                            UE_LOG(LogTemp, Display, TEXT("  Set float parameter '%s' to: %f (string: '%s')"), 
                                   *ParamName, FloatValue, *ParamPin->DefaultValue);
                        }
                    }
                    else if (ParamValue->Type == EJson::Boolean)
                    {
                        bool BoolValue = ParamValue->AsBool();
                        ParamPin->DefaultValue = BoolValue ? TEXT("true") : TEXT("false");
                        UE_LOG(LogTemp, Display, TEXT("  Set boolean parameter '%s' to: %s"), 
                               *ParamName, *ParamPin->DefaultValue);
                    }
                    else if (ParamValue->Type == EJson::Array)
                    {
                        UE_LOG(LogTemp, Display, TEXT("  Processing array parameter '%s'"), *ParamName);
                        // Handle array parameters - like Vector parameters
                        const TArray<TSharedPtr<FJsonValue>>* ArrayValue;
                        if (ParamValue->TryGetArray(ArrayValue))
                        {
                            // Check if this could be a vector (array of 3 numbers)
                            if (ArrayValue->Num() == 3 && 
                                (ParamPin->PinType.PinCategory == UEdGraphSchema_K2::PC_Struct) &&
                                (ParamPin->PinType.PinSubCategoryObject == TBaseStructure<FVector>::Get()))
                            {
                                // Create a proper vector string: (X=0.0,Y=0.0,Z=1000.0)
                                float X = (*ArrayValue)[0]->AsNumber();
                                float Y = (*ArrayValue)[1]->AsNumber();
                                float Z = (*ArrayValue)[2]->AsNumber();
                                
                                FString VectorString = FString::Printf(TEXT("(X=%f,Y=%f,Z=%f)"), X, Y, Z);
                                ParamPin->DefaultValue = VectorString;
                                
                                UE_LOG(LogTemp, Display, TEXT("  Set vector parameter '%s' to: %s"), 
                                       *ParamName, *VectorString);
                                UE_LOG(LogTemp, Display, TEXT("  Final pin value: '%s'"), 
                                       *ParamPin->DefaultValue);
                            }
                            else
                            {
                                UE_LOG(LogTemp, Warning, TEXT("Array parameter type not fully supported yet"));
                            }
                        }
                    }
                    // Add handling for other types as needed
                }
                else
                {
                    UE_LOG(LogTemp, Warning, TEXT("Parameter pin '%s' not found"), *ParamName);
                }
            }
        }
    }

    // Mark the blueprint as modified
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("node_id"), FunctionNode->NodeGuid.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintVariable(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString VariableName;
    if (!Params->TryGetStringField(TEXT("variable_name"), VariableName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'variable_name' parameter"));
    }

    FString VariableType;
    if (!Params->TryGetStringField(TEXT("variable_type"), VariableType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'variable_type' parameter"));
    }

    // Get optional parameters
    bool IsExposed = false;
    if (Params->HasField(TEXT("is_exposed")))
    {
        IsExposed = Params->GetBoolField(TEXT("is_exposed"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Resolve the type — supports primitives, custom structs/enums by name or
    // asset path, object refs, and "[]" array containers (e.g. "int[]",
    // "/Game/Blueprints/S_InventoryItem[]").
    FEdGraphPinType PinType = FUnrealMCPCommonUtils::ResolvePinType(VariableType);
    if (PinType.PinCategory.IsNone())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unsupported variable type: %s"), *VariableType));
    }

    // Create the variable
    if (!FBlueprintEditorUtils::AddMemberVariable(Blueprint, FName(*VariableName), PinType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to add variable '%s' (name may already be in use)"), *VariableName));
    }

    // Set variable properties
    FBPVariableDescription* NewVar = nullptr;
    for (FBPVariableDescription& Variable : Blueprint->NewVariables)
    {
        if (Variable.VarName == FName(*VariableName))
        {
            NewVar = &Variable;
            break;
        }
    }

    if (NewVar)
    {
        // Set exposure in editor
        if (IsExposed)
        {
            NewVar->PropertyFlags |= CPF_Edit;
        }
    }

    // Mark the blueprint as modified
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("variable_name"), VariableName);
    ResultObj->SetStringField(TEXT("variable_type"), VariableType);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintInputActionNode(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ActionName;
    if (!Params->TryGetStringField(TEXT("action_name"), ActionName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'action_name' parameter"));
    }

    // Get position parameters (optional)
    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Get the event graph
    UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    if (!EventGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get event graph"));
    }

    // Create the input action node
    UK2Node_InputAction* InputActionNode = FUnrealMCPCommonUtils::CreateInputActionNode(EventGraph, ActionName, NodePosition);
    if (!InputActionNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create input action node"));
    }

    // Mark the blueprint as modified
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("node_id"), InputActionNode->NodeGuid.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintSelfReference(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    // Get position parameters (optional)
    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Get the event graph
    UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    if (!EventGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get event graph"));
    }

    // Create the self node
    UK2Node_Self* SelfNode = FUnrealMCPCommonUtils::CreateSelfReferenceNode(EventGraph, NodePosition);
    if (!SelfNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create self node"));
    }

    // Mark the blueprint as modified
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("node_id"), SelfNode->NodeGuid.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleFindBlueprintNodes(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    // All filters are optional: no filter lists every node in the blueprint.
    FString NodeType, EventName, GraphName;
    Params->TryGetStringField(TEXT("node_type"), NodeType);
    Params->TryGetStringField(TEXT("event_name"), EventName);
    Params->TryGetStringField(TEXT("graph_name"), GraphName);

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    TArray<UEdGraph*> AllGraphs;
    Blueprint->GetAllGraphs(AllGraphs);

    TArray<TSharedPtr<FJsonValue>> NodeArray;
    for (UEdGraph* Graph : AllGraphs)
    {
        if (!Graph || (!GraphName.IsEmpty() && Graph->GetName() != GraphName))
        {
            continue;
        }
        for (UEdGraphNode* Node : Graph->Nodes)
        {
            if (!Node)
            {
                continue;
            }
            // node_type matches against the node class name, e.g. "Event",
            // "FunctionEntry", "FunctionResult", "VariableSet", "CallFunction".
            if (!NodeType.IsEmpty() && !Node->GetClass()->GetName().Contains(NodeType))
            {
                continue;
            }
            if (!EventName.IsEmpty())
            {
                UK2Node_Event* EventNode = Cast<UK2Node_Event>(Node);
                if (!EventNode || EventNode->EventReference.GetMemberName() != FName(*EventName))
                {
                    continue;
                }
            }
            TSharedPtr<FJsonObject> Entry = MakeShared<FJsonObject>();
            Entry->SetStringField(TEXT("node_id"), Node->NodeGuid.ToString());
            Entry->SetStringField(TEXT("node_name"), Node->GetName());
            Entry->SetStringField(TEXT("class"), Node->GetClass()->GetName());
            Entry->SetStringField(TEXT("graph"), Graph->GetName());
            Entry->SetStringField(TEXT("title"), Node->GetNodeTitle(ENodeTitleType::ListView).ToString());
            NodeArray.Add(MakeShared<FJsonValueObject>(Entry));
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("nodes"), NodeArray);
    ResultObj->SetNumberField(TEXT("count"), NodeArray.Num());
    return ResultObj;
}

// =====================================================================
// Phase 1: Node maintenance
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleDeleteBlueprintNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("node_id"), NodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_id' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node not found: %s"), *NodeId));
    }

    OwningGraph->RemoveNode(Node);
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Deleted node '%s'"), *NodeId));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleSetNodePinValue(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId, PinName, Value;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("node_id"), NodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_id' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("pin_name"), PinName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'pin_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("value"), Value))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'value' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node not found: %s"), *NodeId));
    }

    UEdGraphPin* Pin = FUnrealMCPCommonUtils::FindPin(Node, PinName, EGPD_Input);
    if (!Pin)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Pin '%s' not found on node"), *PinName));
    }

    const FName PinCategory = Pin->PinType.PinCategory;
    const UEdGraphSchema_K2* K2Schema = Cast<const UEdGraphSchema_K2>(OwningGraph->GetSchema());
    FString ResolvedAs = TEXT("default_value");

    if (PinCategory == UEdGraphSchema_K2::PC_Object || PinCategory == UEdGraphSchema_K2::PC_Interface)
    {
        // Object/interface pins use DefaultObject, not DefaultValue text.
        // Resolve the supplied string to an actual asset/object.
        UObject* ResolvedObject = StaticLoadObject(UObject::StaticClass(), nullptr, *Value);
        if (!ResolvedObject)
        {
            ResolvedObject = FindObject<UObject>(nullptr, *Value);
        }
        if (!ResolvedObject)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Failed to resolve object asset '%s' for object pin '%s'"), *Value, *PinName));
        }

        if (K2Schema)
        {
            K2Schema->TrySetDefaultObject(*Pin, ResolvedObject);
        }
        else
        {
            Pin->DefaultObject = ResolvedObject;
            Pin->DefaultValue.Empty();
        }
        ResolvedAs = TEXT("default_object");
    }
    else if (PinCategory == UEdGraphSchema_K2::PC_Class)
    {
        // Class pins use DefaultObject (a UClass), not DefaultValue text.
        UClass* ResolvedClass = LoadObject<UClass>(nullptr, *Value);
        if (!ResolvedClass)
        {
            ResolvedClass = FindObject<UClass>(nullptr, *Value);
        }
        if (!ResolvedClass)
        {
            ResolvedClass = FindFirstObject<UClass>(*Value, EFindFirstObjectOptions::EnsureIfAmbiguous);
        }
        if (!ResolvedClass)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Failed to resolve class '%s' for class pin '%s'"), *Value, *PinName));
        }

        if (K2Schema)
        {
            K2Schema->TrySetDefaultObject(*Pin, ResolvedClass);
        }
        else
        {
            Pin->DefaultObject = ResolvedClass;
            Pin->DefaultValue.Empty();
        }
        ResolvedAs = TEXT("default_object");
    }
    else if (PinCategory == UEdGraphSchema_K2::PC_SoftObject || PinCategory == UEdGraphSchema_K2::PC_SoftClass)
    {
        // Soft object/class pins store the asset path as a string in DefaultValue.
        if (K2Schema)
        {
            K2Schema->TrySetDefaultValue(*Pin, Value);
        }
        else
        {
            Pin->DefaultValue = Value;
        }
        ResolvedAs = TEXT("soft_path");
    }
    else
    {
        // Primitive / struct text pins: keep existing behavior.
        Pin->DefaultValue = Value;
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("pin_category"), PinCategory.ToString());
    ResultObj->SetStringField(TEXT("resolved_as"), ResolvedAs);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Set pin '%s' to '%s'"), *PinName, *Value));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleDisconnectBlueprintNodePin(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId, PinName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("node_id"), NodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_id' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("pin_name"), PinName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'pin_name' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node not found: %s"), *NodeId));
    }

    for (UEdGraphPin* Pin : Node->Pins)
    {
        if (Pin && Pin->PinName.ToString() == PinName)
        {
            Pin->BreakAllPinLinks();
            FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

            TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
            ResultObj->SetBoolField(TEXT("success"), true);
            ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Disconnected pin '%s'"), *PinName));
            return ResultObj;
        }
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Pin '%s' not found on node"), *PinName));
}

// =====================================================================
// Phase 2: Generic node creation
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintGenericNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeType;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("node_type"), NodeType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_type' parameter"));
    }

    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    FString GraphName;
    Params->TryGetStringField(TEXT("graph_name"), GraphName);

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Find the target graph (event graph, function graph, or macro graph)
    UEdGraph* TargetGraph = nullptr;
    if (GraphName.IsEmpty() || GraphName.Equals(TEXT("EventGraph"), ESearchCase::IgnoreCase))
    {
        TargetGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    }
    else
    {
        // Search function graphs
        for (UEdGraph* Graph : Blueprint->FunctionGraphs)
        {
            if (Graph && Graph->GetName() == GraphName)
            {
                TargetGraph = Graph;
                break;
            }
        }
        // Search macro graphs
        if (!TargetGraph)
        {
            for (UEdGraph* Graph : Blueprint->MacroGraphs)
            {
                if (Graph && Graph->GetName() == GraphName)
                {
                    TargetGraph = Graph;
                    break;
                }
            }
        }
        // Search ubergraph pages (non-default event graphs)
        if (!TargetGraph)
        {
            for (UEdGraph* Graph : Blueprint->UbergraphPages)
            {
                if (Graph && Graph->GetName() == GraphName)
                {
                    TargetGraph = Graph;
                    break;
                }
            }
        }
    }

    if (!TargetGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to find target graph"));
    }

    UEdGraphNode* NewNode = nullptr;

    // Control-flow nodes
    if (NodeType.Equals(TEXT("Branch"), ESearchCase::IgnoreCase))
    {
        UK2Node_IfThenElse* BranchNode = NewObject<UK2Node_IfThenElse>(TargetGraph);
        BranchNode->NodePosX = NodePosition.X;
        BranchNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(BranchNode);
        BranchNode->CreateNewGuid();
        BranchNode->PostPlacedNewNode();
        BranchNode->AllocateDefaultPins();
        NewNode = BranchNode;
    }
    else if (NodeType.Equals(TEXT("Sequence"), ESearchCase::IgnoreCase))
    {
        UK2Node_ExecutionSequence* SeqNode = NewObject<UK2Node_ExecutionSequence>(TargetGraph);
        SeqNode->NodePosX = NodePosition.X;
        SeqNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(SeqNode);
        SeqNode->CreateNewGuid();
        SeqNode->PostPlacedNewNode();
        SeqNode->AllocateDefaultPins();
        NewNode = SeqNode;
    }
    else if (NodeType.Equals(TEXT("DoOnce"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("Gate"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("FlipFlop"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("Delay"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("RetriggerableDelay"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("ForLoop"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("ForEachLoop"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("WhileLoop"), ESearchCase::IgnoreCase))
    {
        // These are macro library nodes - find and instantiate them
        FString MacroName = NodeType;

        // Map friendly names to macro names
        if (NodeType.Equals(TEXT("ForLoop"), ESearchCase::IgnoreCase))
        {
            MacroName = TEXT("ForLoop");
        }
        else if (NodeType.Equals(TEXT("ForEachLoop"), ESearchCase::IgnoreCase))
        {
            MacroName = TEXT("ForEachLoop");
        }
        else if (NodeType.Equals(TEXT("WhileLoop"), ESearchCase::IgnoreCase))
        {
            MacroName = TEXT("WhileLoop");
        }
        else if (NodeType.Equals(TEXT("RetriggerableDelay"), ESearchCase::IgnoreCase))
        {
            MacroName = TEXT("RetriggerableDelay");
        }

        // Try to create as a function call node (Delay, etc. are functions on UKismetSystemLibrary)
        if (NodeType.Equals(TEXT("Delay"), ESearchCase::IgnoreCase) ||
            NodeType.Equals(TEXT("RetriggerableDelay"), ESearchCase::IgnoreCase))
        {
            UClass* KismetSystemLib = FindObject<UClass>(nullptr, TEXT("/Script/Engine.KismetSystemLibrary"));
            if (KismetSystemLib)
            {
                UFunction* DelayFunc = KismetSystemLib->FindFunctionByName(FName(*MacroName));
                if (DelayFunc)
                {
                    UK2Node_CallFunction* FuncNode = NewObject<UK2Node_CallFunction>(TargetGraph);
                    FuncNode->FunctionReference.SetExternalMember(FName(*MacroName), KismetSystemLib);
                    FuncNode->NodePosX = NodePosition.X;
                    FuncNode->NodePosY = NodePosition.Y;
                    TargetGraph->AddNode(FuncNode);
                    FuncNode->CreateNewGuid();
                    FuncNode->PostPlacedNewNode();
                    FuncNode->AllocateDefaultPins();
                    NewNode = FuncNode;
                }
            }
        }
        else
        {
            // Try macro library lookup
            UEdGraph* MacroGraph = nullptr;
            for (TObjectIterator<UBlueprint> It; It; ++It)
            {
                UBlueprint* MacroBP = *It;
                if (MacroBP && MacroBP->BlueprintType == BPTYPE_MacroLibrary)
                {
                    for (UEdGraph* Graph : MacroBP->MacroGraphs)
                    {
                        if (Graph && Graph->GetName() == MacroName)
                        {
                            MacroGraph = Graph;
                            break;
                        }
                    }
                    if (MacroGraph) break;
                }
            }

            if (MacroGraph)
            {
                UK2Node_MacroInstance* MacroNode = NewObject<UK2Node_MacroInstance>(TargetGraph);
                MacroNode->SetMacroGraph(MacroGraph);
                MacroNode->NodePosX = NodePosition.X;
                MacroNode->NodePosY = NodePosition.Y;
                TargetGraph->AddNode(MacroNode);
                MacroNode->CreateNewGuid();
                MacroNode->PostPlacedNewNode();
                MacroNode->AllocateDefaultPins();
                NewNode = MacroNode;
            }
        }
    }
    // Data/utility nodes - function calls
    else if (NodeType.Equals(TEXT("PrintString"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("SpawnActor"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("DestroyActor"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("SetTimerByFunctionName"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("GetAllActorsOfClass"), ESearchCase::IgnoreCase))
    {
        // Map to the correct class and function
        UClass* OwnerClass = nullptr;
        FString FuncName = NodeType;

        if (NodeType.Equals(TEXT("PrintString"), ESearchCase::IgnoreCase))
        {
            OwnerClass = FindObject<UClass>(nullptr, TEXT("/Script/Engine.KismetSystemLibrary"));
        }
        else if (NodeType.Equals(TEXT("SpawnActor"), ESearchCase::IgnoreCase))
        {
            OwnerClass = FindObject<UClass>(nullptr, TEXT("/Script/Engine.GameplayStatics"));
            FuncName = TEXT("BeginDeferredActorSpawnFromClass");
        }
        else if (NodeType.Equals(TEXT("DestroyActor"), ESearchCase::IgnoreCase))
        {
            OwnerClass = AActor::StaticClass();
            FuncName = TEXT("K2_DestroyActor");
        }
        else if (NodeType.Equals(TEXT("SetTimerByFunctionName"), ESearchCase::IgnoreCase))
        {
            OwnerClass = FindObject<UClass>(nullptr, TEXT("/Script/Engine.KismetSystemLibrary"));
            FuncName = TEXT("K2_SetTimerDelegate");
        }
        else if (NodeType.Equals(TEXT("GetAllActorsOfClass"), ESearchCase::IgnoreCase))
        {
            OwnerClass = FindObject<UClass>(nullptr, TEXT("/Script/Engine.GameplayStatics"));
        }

        if (OwnerClass)
        {
            UFunction* Func = OwnerClass->FindFunctionByName(FName(*FuncName));
            if (Func)
            {
                UK2Node_CallFunction* FuncNode = NewObject<UK2Node_CallFunction>(TargetGraph);
                FuncNode->FunctionReference.SetExternalMember(FName(*FuncName), OwnerClass);
                FuncNode->NodePosX = NodePosition.X;
                FuncNode->NodePosY = NodePosition.Y;
                TargetGraph->AddNode(FuncNode);
                FuncNode->CreateNewGuid();
                FuncNode->PostPlacedNewNode();
                FuncNode->AllocateDefaultPins();
                NewNode = FuncNode;
            }
        }
    }
    // Variable nodes
    else if (NodeType.Equals(TEXT("VariableGet"), ESearchCase::IgnoreCase))
    {
        FString VariableName;
        if (!Params->TryGetStringField(TEXT("variable_name"), VariableName))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'variable_name' for VariableGet node"));
        }

        UK2Node_VariableGet* GetNode = NewObject<UK2Node_VariableGet>(TargetGraph);
        GetNode->VariableReference.SetSelfMember(FName(*VariableName));
        GetNode->NodePosX = NodePosition.X;
        GetNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(GetNode);
        GetNode->CreateNewGuid();
        GetNode->PostPlacedNewNode();
        GetNode->AllocateDefaultPins();
        GetNode->ReconstructNode();
        NewNode = GetNode;
    }
    else if (NodeType.Equals(TEXT("VariableSet"), ESearchCase::IgnoreCase))
    {
        FString VariableName;
        if (!Params->TryGetStringField(TEXT("variable_name"), VariableName))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'variable_name' for VariableSet node"));
        }

        UK2Node_VariableSet* SetNode = NewObject<UK2Node_VariableSet>(TargetGraph);
        SetNode->VariableReference.SetSelfMember(FName(*VariableName));
        SetNode->NodePosX = NodePosition.X;
        SetNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(SetNode);
        SetNode->CreateNewGuid();
        SetNode->PostPlacedNewNode();
        SetNode->AllocateDefaultPins();
        SetNode->ReconstructNode();
        NewNode = SetNode;
    }

    // Extended Phase 2 nodes
    else if (NodeType.Equals(TEXT("MakeArray"), ESearchCase::IgnoreCase))
    {
        UK2Node_MakeArray* ArrNode = NewObject<UK2Node_MakeArray>(TargetGraph);
        ArrNode->NodePosX = NodePosition.X;
        ArrNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(ArrNode);
        ArrNode->CreateNewGuid();
        ArrNode->PostPlacedNewNode();
        ArrNode->AllocateDefaultPins();
        NewNode = ArrNode;
    }
    else if (NodeType.Equals(TEXT("Select"), ESearchCase::IgnoreCase))
    {
        UK2Node_Select* SelNode = NewObject<UK2Node_Select>(TargetGraph);
        SelNode->NodePosX = NodePosition.X;
        SelNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(SelNode);
        SelNode->CreateNewGuid();
        SelNode->PostPlacedNewNode();
        SelNode->AllocateDefaultPins();
        NewNode = SelNode;
    }
    else if (NodeType.Equals(TEXT("Cast"), ESearchCase::IgnoreCase))
    {
        FString TargetClassPath;
        if (!Params->TryGetStringField(TEXT("target_class"), TargetClassPath))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'target_class' parameter for Cast node"));
        }
        UClass* TargetClass = LoadObject<UClass>(nullptr, *TargetClassPath);
        if (!TargetClass)
        {
            TargetClass = FindObject<UClass>(nullptr, *TargetClassPath);
        }
        if (!TargetClass)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Cast target class not found: %s"), *TargetClassPath));
        }
        UK2Node_DynamicCast* CastNode = NewObject<UK2Node_DynamicCast>(TargetGraph);
        CastNode->TargetType = TargetClass;
        CastNode->SetPurity(false);
        CastNode->NodePosX = NodePosition.X;
        CastNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(CastNode);
        CastNode->CreateNewGuid();
        CastNode->PostPlacedNewNode();
        CastNode->AllocateDefaultPins();
        NewNode = CastNode;
    }
    else if (NodeType.Equals(TEXT("SwitchInt"), ESearchCase::IgnoreCase))
    {
        UK2Node_SwitchInteger* SwNode = NewObject<UK2Node_SwitchInteger>(TargetGraph);
        SwNode->NodePosX = NodePosition.X;
        SwNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(SwNode);
        SwNode->CreateNewGuid();
        SwNode->PostPlacedNewNode();
        SwNode->AllocateDefaultPins();
        NewNode = SwNode;
    }
    else if (NodeType.Equals(TEXT("SwitchString"), ESearchCase::IgnoreCase))
    {
        UK2Node_SwitchString* SwNode = NewObject<UK2Node_SwitchString>(TargetGraph);
        SwNode->NodePosX = NodePosition.X;
        SwNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(SwNode);
        SwNode->CreateNewGuid();
        SwNode->PostPlacedNewNode();
        SwNode->AllocateDefaultPins();
        NewNode = SwNode;
    }
    else if (NodeType.Equals(TEXT("SwitchName"), ESearchCase::IgnoreCase))
    {
        UK2Node_SwitchName* SwNode = NewObject<UK2Node_SwitchName>(TargetGraph);
        SwNode->NodePosX = NodePosition.X;
        SwNode->NodePosY = NodePosition.Y;
        TargetGraph->AddNode(SwNode);
        SwNode->CreateNewGuid();
        SwNode->PostPlacedNewNode();
        SwNode->AllocateDefaultPins();
        NewNode = SwNode;
    }
    else if (NodeType.Equals(TEXT("MakeStruct"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("BreakStruct"), ESearchCase::IgnoreCase))
    {
        FString StructPath;
        if (!Params->TryGetStringField(TEXT("struct_type"), StructPath))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'struct_type' parameter for Make/BreakStruct node"));
        }
        UScriptStruct* StructType = LoadObject<UScriptStruct>(nullptr, *StructPath);
        if (!StructType)
        {
            StructType = FindObject<UScriptStruct>(nullptr, *StructPath);
        }
        if (!StructType)
        {
            // Asset/short paths ("/Game/X/S_Item") and bare names ("S_Item").
            StructType = Cast<UScriptStruct>(FUnrealMCPCommonUtils::ResolveObjectFromPath(StructPath));
        }
        if (!StructType && !StructPath.StartsWith(TEXT("/")))
        {
            StructType = FindFirstObject<UScriptStruct>(*StructPath, EFindFirstObjectOptions::None);
        }
        if (!StructType)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Struct not found: %s"), *StructPath));
        }
        if (NodeType.Equals(TEXT("MakeStruct"), ESearchCase::IgnoreCase))
        {
            UK2Node_MakeStruct* MkNode = NewObject<UK2Node_MakeStruct>(TargetGraph);
            MkNode->StructType = StructType;
            MkNode->NodePosX = NodePosition.X;
            MkNode->NodePosY = NodePosition.Y;
            TargetGraph->AddNode(MkNode);
            MkNode->CreateNewGuid();
            MkNode->PostPlacedNewNode();
            MkNode->AllocateDefaultPins();
            NewNode = MkNode;
        }
        else
        {
            UK2Node_BreakStruct* BkNode = NewObject<UK2Node_BreakStruct>(TargetGraph);
            BkNode->StructType = StructType;
            BkNode->NodePosX = NodePosition.X;
            BkNode->NodePosY = NodePosition.Y;
            TargetGraph->AddNode(BkNode);
            BkNode->CreateNewGuid();
            BkNode->PostPlacedNewNode();
            BkNode->AllocateDefaultPins();
            NewNode = BkNode;
        }
    }
    else if (NodeType.Equals(TEXT("BindEventDispatcher"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("UnbindEventDispatcher"), ESearchCase::IgnoreCase) ||
             NodeType.Equals(TEXT("CallEventDispatcher"), ESearchCase::IgnoreCase))
    {
        FString DelegateName;
        if (!Params->TryGetStringField(TEXT("delegate_name"), DelegateName))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'delegate_name' parameter for dispatcher node"));
        }

        // Find the multicast delegate property on the blueprint's generated class
        UClass* OwningClass = Blueprint->SkeletonGeneratedClass ? Blueprint->SkeletonGeneratedClass : Blueprint->GeneratedClass;
        if (!OwningClass)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint generated class is not available"));
        }

        FMulticastDelegateProperty* DelegateProp = FindFProperty<FMulticastDelegateProperty>(OwningClass, FName(*DelegateName));
        if (!DelegateProp)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Multicast delegate '%s' not found on Blueprint"), *DelegateName));
        }

        if (NodeType.Equals(TEXT("BindEventDispatcher"), ESearchCase::IgnoreCase))
        {
            UK2Node_AddDelegate* Node = NewObject<UK2Node_AddDelegate>(TargetGraph);
            Node->SetFromProperty(DelegateProp, /*bSelfContext*/ true, OwningClass);
            Node->NodePosX = NodePosition.X;
            Node->NodePosY = NodePosition.Y;
            TargetGraph->AddNode(Node);
            Node->CreateNewGuid();
            Node->PostPlacedNewNode();
            Node->AllocateDefaultPins();
            NewNode = Node;
        }
        else if (NodeType.Equals(TEXT("UnbindEventDispatcher"), ESearchCase::IgnoreCase))
        {
            UK2Node_RemoveDelegate* Node = NewObject<UK2Node_RemoveDelegate>(TargetGraph);
            Node->SetFromProperty(DelegateProp, /*bSelfContext*/ true, OwningClass);
            Node->NodePosX = NodePosition.X;
            Node->NodePosY = NodePosition.Y;
            TargetGraph->AddNode(Node);
            Node->CreateNewGuid();
            Node->PostPlacedNewNode();
            Node->AllocateDefaultPins();
            NewNode = Node;
        }
        else
        {
            UK2Node_CallDelegate* Node = NewObject<UK2Node_CallDelegate>(TargetGraph);
            Node->SetFromProperty(DelegateProp, /*bSelfContext*/ true, OwningClass);
            Node->NodePosX = NodePosition.X;
            Node->NodePosY = NodePosition.Y;
            TargetGraph->AddNode(Node);
            Node->CreateNewGuid();
            Node->PostPlacedNewNode();
            Node->AllocateDefaultPins();
            NewNode = Node;
        }
    }
    else if (NodeType.Equals(TEXT("MathFunction"), ESearchCase::IgnoreCase))
    {
        FString FuncName;
        if (!Params->TryGetStringField(TEXT("function_name"), FuncName))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'function_name' parameter for MathFunction node"));
        }
        UClass* MathLib = FindObject<UClass>(nullptr, TEXT("/Script/Engine.KismetMathLibrary"));
        if (MathLib)
        {
            UFunction* Fn = MathLib->FindFunctionByName(FName(*FuncName));
            if (Fn)
            {
                UK2Node_CallFunction* FuncNode = NewObject<UK2Node_CallFunction>(TargetGraph);
                FuncNode->FunctionReference.SetExternalMember(FName(*FuncName), MathLib);
                FuncNode->NodePosX = NodePosition.X;
                FuncNode->NodePosY = NodePosition.Y;
                TargetGraph->AddNode(FuncNode);
                FuncNode->CreateNewGuid();
                FuncNode->PostPlacedNewNode();
                FuncNode->AllocateDefaultPins();
                NewNode = FuncNode;
            }
        }
        if (!NewNode)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("KismetMathLibrary function not found: %s"), *FuncName));
        }
    }

    if (!NewNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Unknown or unsupported node type: '%s'. Supported types: Branch, Sequence, DoOnce, Gate, FlipFlop, Delay, RetriggerableDelay, ForLoop, ForEachLoop, WhileLoop, PrintString, SpawnActor, DestroyActor, SetTimerByFunctionName, GetAllActorsOfClass, VariableGet, VariableSet, MakeArray, Select, Cast, MathFunction, SwitchInt, SwitchString, SwitchName, MakeStruct, BreakStruct, BindEventDispatcher, UnbindEventDispatcher, CallEventDispatcher"), *NodeType));
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    // Build response with pin info
    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), NewNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("node_type"), NodeType);

    TArray<TSharedPtr<FJsonValue>> PinsArray;
    for (UEdGraphPin* Pin : NewNode->Pins)
    {
        if (Pin)
        {
            TSharedPtr<FJsonObject> PinObj = MakeShared<FJsonObject>();
            PinObj->SetStringField(TEXT("name"), Pin->PinName.ToString());
            PinObj->SetStringField(TEXT("direction"), Pin->Direction == EGPD_Input ? TEXT("Input") : TEXT("Output"));
            PinObj->SetStringField(TEXT("type"), Pin->PinType.PinCategory.ToString());
            PinsArray.Add(MakeShared<FJsonValueObject>(PinObj));
        }
    }
    ResultObj->SetArrayField(TEXT("pins"), PinsArray);
    return ResultObj;
}

// =====================================================================
// Phase 2: List node pins
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleListNodePins(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("node_id"), NodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_id' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node not found: %s"), *NodeId));
    }

    TArray<TSharedPtr<FJsonValue>> PinsArray;
    for (UEdGraphPin* Pin : Node->Pins)
    {
        if (!Pin) continue;

        TSharedPtr<FJsonObject> PinObj = MakeShared<FJsonObject>();
        PinObj->SetStringField(TEXT("name"), Pin->PinName.ToString());
        PinObj->SetStringField(TEXT("direction"), Pin->Direction == EGPD_Input ? TEXT("Input") : TEXT("Output"));
        PinObj->SetStringField(TEXT("type"), Pin->PinType.PinCategory.ToString());
        PinObj->SetStringField(TEXT("default_value"), Pin->DefaultValue);
        PinObj->SetBoolField(TEXT("connected"), Pin->LinkedTo.Num() > 0);
        PinObj->SetNumberField(TEXT("connection_count"), Pin->LinkedTo.Num());

        if (Pin->PinType.PinSubCategoryObject.IsValid())
        {
            PinObj->SetStringField(TEXT("sub_type"), Pin->PinType.PinSubCategoryObject->GetName());
        }

        PinsArray.Add(MakeShared<FJsonValueObject>(PinObj));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), NodeId);
    ResultObj->SetStringField(TEXT("node_title"), Node->GetNodeTitle(ENodeTitleType::FullTitle).ToString());
    ResultObj->SetStringField(TEXT("graph"), OwningGraph->GetName());
    ResultObj->SetArrayField(TEXT("pins"), PinsArray);
    return ResultObj;
}

// =====================================================================
// Phase 2: Compile with diagnostics
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleCompileBlueprintWithDiagnostics(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    FKismetEditorUtilities::CompileBlueprint(Blueprint);

    TArray<TSharedPtr<FJsonValue>> ErrorsArray, WarningsArray;

    // Collect compile results from the Blueprint's message log
    if (Blueprint->Status == BS_Error)
    {
        // Iterate through all graphs looking for nodes with errors
        TArray<UEdGraph*> AllGraphs;
        Blueprint->GetAllGraphs(AllGraphs);

        for (UEdGraph* Graph : AllGraphs)
        {
            if (!Graph) continue;
            for (UEdGraphNode* Node : Graph->Nodes)
            {
                if (!Node) continue;
                if (Node->bHasCompilerMessage)
                {
                    TSharedPtr<FJsonObject> MsgObj = MakeShared<FJsonObject>();
                    MsgObj->SetStringField(TEXT("node_id"), Node->NodeGuid.ToString());
                    MsgObj->SetStringField(TEXT("node_title"), Node->GetNodeTitle(ENodeTitleType::FullTitle).ToString());
                    MsgObj->SetStringField(TEXT("message"), Node->ErrorMsg);
                    MsgObj->SetNumberField(TEXT("error_type"), Node->ErrorType);

                    if (Node->ErrorType == EMessageSeverity::Error)
                    {
                        ErrorsArray.Add(MakeShared<FJsonValueObject>(MsgObj));
                    }
                    else
                    {
                        WarningsArray.Add(MakeShared<FJsonValueObject>(MsgObj));
                    }
                }
            }
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), Blueprint->Status != BS_Error);
    ResultObj->SetStringField(TEXT("status"),
        Blueprint->Status == BS_UpToDate ? TEXT("success") :
        Blueprint->Status == BS_Error ? TEXT("error") :
        TEXT("unknown"));
    ResultObj->SetArrayField(TEXT("errors"), ErrorsArray);
    ResultObj->SetArrayField(TEXT("warnings"), WarningsArray);
    ResultObj->SetNumberField(TEXT("error_count"), ErrorsArray.Num());
    ResultObj->SetNumberField(TEXT("warning_count"), WarningsArray.Num());
    return ResultObj;
}

// =====================================================================
// Phase 2: Comment node creation
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintCommentNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, CommentText, GraphName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("comment_text"), CommentText);
    Params->TryGetStringField(TEXT("graph_name"), GraphName);

    if (BlueprintName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name is required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* TargetGraph = nullptr;
    if (!GraphName.IsEmpty())
    {
        for (UEdGraph* Graph : Blueprint->UbergraphPages)
        {
            if (Graph && Graph->GetFName() == FName(*GraphName)) { TargetGraph = Graph; break; }
        }
        if (!TargetGraph)
        {
            for (UEdGraph* Graph : Blueprint->FunctionGraphs)
            {
                if (Graph && Graph->GetFName() == FName(*GraphName)) { TargetGraph = Graph; break; }
            }
        }
    }
    if (!TargetGraph && Blueprint->UbergraphPages.Num() > 0)
    {
        TargetGraph = Blueprint->UbergraphPages[0];
    }
    if (!TargetGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No target graph available for comment node"));
    }

    FVector2D Position(0.0f, 0.0f);
    const TArray<TSharedPtr<FJsonValue>>* PositionArray;
    if (Params->TryGetArrayField(TEXT("node_position"), PositionArray) && PositionArray->Num() >= 2)
    {
        Position.X = (*PositionArray)[0]->AsNumber();
        Position.Y = (*PositionArray)[1]->AsNumber();
    }

    FVector2D CommentSize(400.0f, 200.0f);
    const TArray<TSharedPtr<FJsonValue>>* SizeArray;
    if (Params->TryGetArrayField(TEXT("comment_size"), SizeArray) && SizeArray->Num() >= 2)
    {
        CommentSize.X = (*SizeArray)[0]->AsNumber();
        CommentSize.Y = (*SizeArray)[1]->AsNumber();
    }

    UEdGraphNode_Comment* CommentNode = NewObject<UEdGraphNode_Comment>(TargetGraph);
    if (!CommentNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create comment node"));
    }

    TargetGraph->AddNode(CommentNode, /*bFromUI*/ false, /*bSelectNewNode*/ false);
    CommentNode->CreateNewGuid();
    CommentNode->PostPlacedNewNode();
    CommentNode->AllocateDefaultPins();
    CommentNode->NodePosX = static_cast<int32>(Position.X);
    CommentNode->NodePosY = static_cast<int32>(Position.Y);
    CommentNode->NodeWidth = static_cast<int32>(CommentSize.X);
    CommentNode->NodeHeight = static_cast<int32>(CommentSize.Y);
    CommentNode->NodeComment = CommentText;

    TargetGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), CommentNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("comment_text"), CommentText);
    ResultObj->SetStringField(TEXT("graph"), TargetGraph->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleMoveBlueprintNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("node_id"), NodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_id' parameter"));
    }

    const TArray<TSharedPtr<FJsonValue>>* PositionArray = nullptr;
    if (!Params->TryGetArrayField(TEXT("node_position"), PositionArray) || !PositionArray || PositionArray->Num() < 2)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_position' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node not found: %s"), *NodeId));
    }

    Node->Modify();
    Node->NodePosX = static_cast<int32>((*PositionArray)[0]->AsNumber());
    Node->NodePosY = static_cast<int32>((*PositionArray)[1]->AsNumber());
    if (OwningGraph) OwningGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), NodeId);
    ResultObj->SetNumberField(TEXT("x"), Node->NodePosX);
    ResultObj->SetNumberField(TEXT("y"), Node->NodePosY);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddBlueprintRerouteNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, GraphName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    Params->TryGetStringField(TEXT("graph_name"), GraphName);

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* TargetGraph = nullptr;
    if (!GraphName.IsEmpty())
    {
        for (UEdGraph* Graph : Blueprint->UbergraphPages)
        {
            if (Graph && Graph->GetFName() == FName(*GraphName)) { TargetGraph = Graph; break; }
        }
        if (!TargetGraph)
        {
            for (UEdGraph* Graph : Blueprint->FunctionGraphs)
            {
                if (Graph && Graph->GetFName() == FName(*GraphName)) { TargetGraph = Graph; break; }
            }
        }
    }
    if (!TargetGraph && Blueprint->UbergraphPages.Num() > 0)
    {
        TargetGraph = Blueprint->UbergraphPages[0];
    }
    if (!TargetGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No target graph available for reroute node"));
    }

    FVector2D Position(0.0f, 0.0f);
    const TArray<TSharedPtr<FJsonValue>>* PositionArray;
    if (Params->TryGetArrayField(TEXT("node_position"), PositionArray) && PositionArray->Num() >= 2)
    {
        Position.X = (*PositionArray)[0]->AsNumber();
        Position.Y = (*PositionArray)[1]->AsNumber();
    }

    UK2Node_Knot* KnotNode = NewObject<UK2Node_Knot>(TargetGraph);
    if (!KnotNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create reroute (knot) node"));
    }
    TargetGraph->AddNode(KnotNode, /*bFromUI*/ false, /*bSelectNewNode*/ false);
    KnotNode->CreateNewGuid();
    KnotNode->PostPlacedNewNode();
    KnotNode->AllocateDefaultPins();
    KnotNode->NodePosX = static_cast<int32>(Position.X);
    KnotNode->NodePosY = static_cast<int32>(Position.Y);

    TargetGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), KnotNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("graph"), TargetGraph->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleDuplicateBlueprintNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("node_id"), NodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_id' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* SourceNode = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!SourceNode || !OwningGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node not found: %s"), *NodeId));
    }

    FVector2D Offset(40.0f, 40.0f);
    const TArray<TSharedPtr<FJsonValue>>* OffsetArray;
    if (Params->TryGetArrayField(TEXT("offset"), OffsetArray) && OffsetArray->Num() >= 2)
    {
        Offset.X = (*OffsetArray)[0]->AsNumber();
        Offset.Y = (*OffsetArray)[1]->AsNumber();
    }

    UEdGraphNode* NewNode = DuplicateObject<UEdGraphNode>(SourceNode, OwningGraph);
    if (!NewNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to duplicate node"));
    }
    OwningGraph->AddNode(NewNode, /*bFromUI*/ false, /*bSelectNewNode*/ false);
    NewNode->CreateNewGuid();
    NewNode->NodePosX = SourceNode->NodePosX + static_cast<int32>(Offset.X);
    NewNode->NodePosY = SourceNode->NodePosY + static_cast<int32>(Offset.Y);

    // Clear pin connections on the duplicate to avoid dangling links
    for (UEdGraphPin* Pin : NewNode->Pins)
    {
        if (Pin)
        {
            Pin->BreakAllPinLinks();
        }
    }

    OwningGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), NewNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("source_node_id"), NodeId);
    ResultObj->SetStringField(TEXT("graph"), OwningGraph->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleUpdateBlueprintCommentNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("node_id"), NodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'node_id' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node not found: %s"), *NodeId));
    }

    UEdGraphNode_Comment* CommentNode = Cast<UEdGraphNode_Comment>(Node);
    if (!CommentNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Target node is not a comment node"));
    }

    CommentNode->Modify();

    FString NewText;
    if (Params->TryGetStringField(TEXT("comment_text"), NewText))
    {
        CommentNode->NodeComment = NewText;
    }

    const TArray<TSharedPtr<FJsonValue>>* SizeArray;
    if (Params->TryGetArrayField(TEXT("comment_size"), SizeArray) && SizeArray->Num() >= 2)
    {
        CommentNode->NodeWidth = static_cast<int32>((*SizeArray)[0]->AsNumber());
        CommentNode->NodeHeight = static_cast<int32>((*SizeArray)[1]->AsNumber());
    }

    if (OwningGraph) OwningGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), NodeId);
    ResultObj->SetStringField(TEXT("comment_text"), CommentNode->NodeComment);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddNodeDynamicPin(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName) ||
        !Params->TryGetStringField(TEXT("node_id"), NodeId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and node_id are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node '%s' not found"), *NodeId));
    }

    const int32 PinsBefore = Node->Pins.Num();
    FString NodeKind;

    if (auto* SeqNode = Cast<UK2Node_ExecutionSequence>(Node))
    {
        SeqNode->AddInputPin();
        NodeKind = TEXT("Sequence");
    }
    else if (auto* ArrNode = Cast<UK2Node_MakeArray>(Node))
    {
        ArrNode->AddInputPin();
        NodeKind = TEXT("MakeArray");
    }
    else if (auto* SelNode = Cast<UK2Node_Select>(Node))
    {
        SelNode->AddInputPin();
        NodeKind = TEXT("Select");
    }
    else if (auto* SwNode = Cast<UK2Node_Switch>(Node))
    {
        SwNode->AddPinToSwitchNode();
        NodeKind = TEXT("Switch");
    }
    else if (auto* OpNode = Cast<UK2Node_CommutativeAssociativeBinaryOperator>(Node))
    {
        OpNode->AddInputPin();
        NodeKind = TEXT("CommutativeOp");
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node type '%s' does not support dynamic pins"), *Node->GetClass()->GetName()));
    }

    Node->ReconstructNode();
    if (OwningGraph) OwningGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), NodeId);
    ResultObj->SetStringField(TEXT("node_kind"), NodeKind);
    ResultObj->SetNumberField(TEXT("pins_before"), PinsBefore);
    ResultObj->SetNumberField(TEXT("pins_after"), Node->Pins.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleRemoveNodeDynamicPin(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId, PinName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName) ||
        !Params->TryGetStringField(TEXT("node_id"), NodeId) ||
        !Params->TryGetStringField(TEXT("pin_name"), PinName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, node_id and pin_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node '%s' not found"), *NodeId));
    }

    UEdGraphPin* TargetPin = nullptr;
    for (UEdGraphPin* Pin : Node->Pins)
    {
        if (Pin && Pin->PinName.ToString() == PinName)
        {
            TargetPin = Pin;
            break;
        }
    }

    if (!TargetPin)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Pin '%s' not found on node"), *PinName));
    }

    bool bRemoved = false;

    if (auto* SeqNode = Cast<UK2Node_ExecutionSequence>(Node))
    {
        SeqNode->RemovePinFromExecutionNode(TargetPin);
        bRemoved = true;
    }
    else if (auto* ArrNode = Cast<UK2Node_MakeArray>(Node))
    {
        ArrNode->RemoveInputPin(TargetPin);
        bRemoved = true;
    }
    else if (auto* SelNode = Cast<UK2Node_Select>(Node))
    {
        SelNode->RemoveOptionPinToNode();
        bRemoved = true;
    }
    else if (auto* SwNode = Cast<UK2Node_Switch>(Node))
    {
        SwNode->RemovePinFromSwitchNode(TargetPin);
        bRemoved = true;
    }
    else if (auto* OpNode = Cast<UK2Node_CommutativeAssociativeBinaryOperator>(Node))
    {
        OpNode->RemoveInputPin(TargetPin);
        bRemoved = true;
    }

    if (!bRemoved)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node type '%s' does not support dynamic pin removal"), *Node->GetClass()->GetName()));
    }

    Node->ReconstructNode();
    if (OwningGraph) OwningGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), NodeId);
    ResultObj->SetStringField(TEXT("removed_pin"), PinName);
    ResultObj->SetNumberField(TEXT("pins_after"), Node->Pins.Num());
    return ResultObj;
}

static FEdGraphPinType BuildBasicPinType(const FString& TypeStr)
{
    FEdGraphPinType PinType;
    if (TypeStr.Equals(TEXT("bool"), ESearchCase::IgnoreCase) || TypeStr.Equals(TEXT("boolean"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Boolean;
    else if (TypeStr.Equals(TEXT("int"), ESearchCase::IgnoreCase) || TypeStr.Equals(TEXT("integer"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Int;
    else if (TypeStr.Equals(TEXT("float"), ESearchCase::IgnoreCase) || TypeStr.Equals(TEXT("double"), ESearchCase::IgnoreCase))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Real;
        PinType.PinSubCategory = UEdGraphSchema_K2::PC_Double;
    }
    else if (TypeStr.Equals(TEXT("string"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_String;
    else if (TypeStr.Equals(TEXT("name"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Name;
    else if (TypeStr.Equals(TEXT("text"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Text;
    else if (TypeStr.Equals(TEXT("vector"), ESearchCase::IgnoreCase))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FVector>::Get();
    }
    else if (TypeStr.Equals(TEXT("rotator"), ESearchCase::IgnoreCase))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FRotator>::Get();
    }
    else if (TypeStr.Equals(TEXT("transform"), ESearchCase::IgnoreCase))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FTransform>::Get();
    }
    else
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_String;
    }
    return PinType;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleChangePinType(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, NodeId, PinName, NewType;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName) ||
        !Params->TryGetStringField(TEXT("node_id"), NodeId) ||
        !Params->TryGetStringField(TEXT("pin_name"), PinName) ||
        !Params->TryGetStringField(TEXT("new_type"), NewType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, node_id, pin_name and new_type are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* OwningGraph = nullptr;
    UEdGraphNode* Node = FindNodeByGuidInBlueprint(Blueprint, NodeId, OwningGraph);
    if (!Node)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Node '%s' not found"), *NodeId));
    }

    UEdGraphPin* TargetPin = nullptr;
    for (UEdGraphPin* Pin : Node->Pins)
    {
        if (Pin && Pin->PinName.ToString() == PinName)
        {
            TargetPin = Pin;
            break;
        }
    }
    if (!TargetPin)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Pin '%s' not found on node"), *PinName));
    }

    FEdGraphPinType NewPinType = BuildBasicPinType(NewType);

    // Break any existing links that may be incompatible
    TargetPin->BreakAllPinLinks();
    TargetPin->PinType = NewPinType;
    TargetPin->DefaultValue.Empty();
    TargetPin->DefaultObject = nullptr;

    // Let the node react (rebuilds dynamic pins if it's Select/MakeArray/etc.)
    Node->PinTypeChanged(TargetPin);
    Node->ReconstructNode();

    if (OwningGraph) OwningGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), NodeId);
    ResultObj->SetStringField(TEXT("pin_name"), PinName);
    ResultObj->SetStringField(TEXT("new_type"), NewType);
    return ResultObj;
}

// =====================================================================
// Graph resolution helper (backlog L381, L382)
// Robustly resolves the target UEdGraph for a Blueprint given an optional
// graph name. Uses UBlueprint::GetAllGraphs which recursively collects every
// graph (event/ubergraph, function, macro, delegate AND their child graphs).
// This covers function and macro graphs for all blueprint types and, for
// AnimBlueprint / WidgetBlueprint, the additional graphs they expose (since
// those are stored within the standard graph arrays and their child graphs).
// When GraphName is empty, falls back to the default event graph.
// =====================================================================
static UEdGraph* ResolveBlueprintGraph(UBlueprint* Blueprint, const FString& GraphName)
{
    if (!Blueprint)
    {
        return nullptr;
    }

    if (GraphName.IsEmpty() || GraphName.Equals(TEXT("EventGraph"), ESearchCase::IgnoreCase))
    {
        return FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    }

    TArray<UEdGraph*> AllGraphs;
    Blueprint->GetAllGraphs(AllGraphs);

    // Exact (case-insensitive) match first
    for (UEdGraph* Graph : AllGraphs)
    {
        if (Graph && Graph->GetName().Equals(GraphName, ESearchCase::IgnoreCase))
        {
            return Graph;
        }
    }

    return nullptr;
}

// =====================================================================
// Timers (backlog L341)
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddSetTimerByFunctionName(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    // Optional: which function the timer should invoke (set on the FunctionName pin).
    FString TimerFunctionName;
    Params->TryGetStringField(TEXT("timer_function_name"), TimerFunctionName);

    // Optional: timer interval; only meaningful for the repeating variant.
    double Time = 0.0;
    Params->TryGetNumberField(TEXT("time"), Time);

    // Optional: looping flag.
    bool bLooping = false;
    Params->TryGetBoolField(TEXT("looping"), bLooping);

    // Optional: use the "next tick" variant instead of timed.
    bool bNextTick = false;
    Params->TryGetBoolField(TEXT("next_tick"), bNextTick);

    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    FString GraphName;
    Params->TryGetStringField(TEXT("graph_name"), GraphName);

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* TargetGraph = ResolveBlueprintGraph(Blueprint, GraphName);
    if (!TargetGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to find target graph: %s"), *GraphName));
    }

    UClass* KismetSystemLib = FindObject<UClass>(nullptr, TEXT("/Script/Engine.KismetSystemLibrary"));
    if (!KismetSystemLib)
    {
        KismetSystemLib = LoadObject<UClass>(nullptr, TEXT("/Script/Engine.KismetSystemLibrary"));
    }
    if (!KismetSystemLib)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("KismetSystemLibrary class not found"));
    }

    // K2_SetTimer (Set Timer by Function Name) or K2_SetTimerForNextTick.
    const FName FuncName = bNextTick ? FName(TEXT("K2_SetTimerForNextTick")) : FName(TEXT("K2_SetTimer"));
    UFunction* TimerFunc = KismetSystemLib->FindFunctionByName(FuncName);
    if (!TimerFunc)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Timer function '%s' not found on KismetSystemLibrary"), *FuncName.ToString()));
    }

    UK2Node_CallFunction* FuncNode = NewObject<UK2Node_CallFunction>(TargetGraph);
    if (!FuncNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create set timer node"));
    }
    FuncNode->FunctionReference.SetExternalMember(FuncName, KismetSystemLib);
    FuncNode->NodePosX = NodePosition.X;
    FuncNode->NodePosY = NodePosition.Y;
    TargetGraph->AddNode(FuncNode);
    FuncNode->CreateNewGuid();
    FuncNode->PostPlacedNewNode();
    FuncNode->AllocateDefaultPins();

    // Set the function-name pin default value if provided (the timer's callback).
    if (!TimerFunctionName.IsEmpty())
    {
        UEdGraphPin* FunctionNamePin = FUnrealMCPCommonUtils::FindPin(FuncNode, TEXT("FunctionName"), EGPD_Input);
        if (FunctionNamePin)
        {
            FunctionNamePin->DefaultValue = TimerFunctionName;
        }
    }

    // For the timed variant, set Time and Looping defaults if provided.
    if (!bNextTick)
    {
        if (Params->HasField(TEXT("time")))
        {
            UEdGraphPin* TimePin = FUnrealMCPCommonUtils::FindPin(FuncNode, TEXT("Time"), EGPD_Input);
            if (TimePin)
            {
                TimePin->DefaultValue = FString::SanitizeFloat(static_cast<float>(Time));
            }
        }
        UEdGraphPin* LoopingPin = FUnrealMCPCommonUtils::FindPin(FuncNode, TEXT("bLooping"), EGPD_Input);
        if (LoopingPin)
        {
            LoopingPin->DefaultValue = bLooping ? TEXT("true") : TEXT("false");
        }
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), FuncNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("function"), FuncName.ToString());
    ResultObj->SetStringField(TEXT("graph"), TargetGraph->GetName());

    TArray<TSharedPtr<FJsonValue>> PinsArray;
    for (UEdGraphPin* Pin : FuncNode->Pins)
    {
        if (Pin)
        {
            TSharedPtr<FJsonObject> PinObj = MakeShared<FJsonObject>();
            PinObj->SetStringField(TEXT("name"), Pin->PinName.ToString());
            PinObj->SetStringField(TEXT("direction"), Pin->Direction == EGPD_Input ? TEXT("Input") : TEXT("Output"));
            PinObj->SetStringField(TEXT("type"), Pin->PinType.PinCategory.ToString());
            PinsArray.Add(MakeShared<FJsonValueObject>(PinObj));
        }
    }
    ResultObj->SetArrayField(TEXT("pins"), PinsArray);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleClearTimerByFunctionName(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    // Optional: which function's timer to clear (set on the FunctionName pin).
    FString TimerFunctionName;
    Params->TryGetStringField(TEXT("timer_function_name"), TimerFunctionName);

    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    FString GraphName;
    Params->TryGetStringField(TEXT("graph_name"), GraphName);

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* TargetGraph = ResolveBlueprintGraph(Blueprint, GraphName);
    if (!TargetGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to find target graph: %s"), *GraphName));
    }

    UClass* KismetSystemLib = FindObject<UClass>(nullptr, TEXT("/Script/Engine.KismetSystemLibrary"));
    if (!KismetSystemLib)
    {
        KismetSystemLib = LoadObject<UClass>(nullptr, TEXT("/Script/Engine.KismetSystemLibrary"));
    }
    if (!KismetSystemLib)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("KismetSystemLibrary class not found"));
    }

    const FName FuncName(TEXT("K2_ClearTimer"));
    UFunction* TimerFunc = KismetSystemLib->FindFunctionByName(FuncName);
    if (!TimerFunc)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Function 'K2_ClearTimer' not found on KismetSystemLibrary"));
    }

    UK2Node_CallFunction* FuncNode = NewObject<UK2Node_CallFunction>(TargetGraph);
    if (!FuncNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create clear timer node"));
    }
    FuncNode->FunctionReference.SetExternalMember(FuncName, KismetSystemLib);
    FuncNode->NodePosX = NodePosition.X;
    FuncNode->NodePosY = NodePosition.Y;
    TargetGraph->AddNode(FuncNode);
    FuncNode->CreateNewGuid();
    FuncNode->PostPlacedNewNode();
    FuncNode->AllocateDefaultPins();

    if (!TimerFunctionName.IsEmpty())
    {
        UEdGraphPin* FunctionNamePin = FUnrealMCPCommonUtils::FindPin(FuncNode, TEXT("FunctionName"), EGPD_Input);
        if (FunctionNamePin)
        {
            FunctionNamePin->DefaultValue = TimerFunctionName;
        }
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), FuncNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("function"), FuncName.ToString());
    ResultObj->SetStringField(TEXT("graph"), TargetGraph->GetName());
    return ResultObj;
}

// =====================================================================
// Deeper graph authoring: custom events, timelines, delegate binds
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddCustomEvent(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, EventName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("event_name"), EventName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'event_name' parameter"));
    }

    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    if (!EventGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get event graph"));
    }

    // Create the custom event node via FGraphNodeCreator so the node is properly
    // registered with the graph and gets a fresh GUID.
    FGraphNodeCreator<UK2Node_CustomEvent> NodeCreator(*EventGraph);
    UK2Node_CustomEvent* CustomEventNode = NodeCreator.CreateNode();
    if (!CustomEventNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create custom event node"));
    }

    CustomEventNode->CustomFunctionName = FName(*EventName);
    CustomEventNode->NodePosX = NodePosition.X;
    CustomEventNode->NodePosY = NodePosition.Y;
    NodeCreator.Finalize();

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), CustomEventNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("event_name"), EventName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddTimeline(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString TimelineName;
    Params->TryGetStringField(TEXT("timeline_name"), TimelineName);

    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    if (!FBlueprintEditorUtils::DoesSupportTimelines(Blueprint))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Blueprint '%s' does not support timelines"), *BlueprintName));
    }

    UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    if (!EventGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get event graph"));
    }

    // Determine a unique timeline variable name. If a name was supplied but it is
    // already taken, fall back to a generated unique name.
    FName TimelineVarName;
    if (!TimelineName.IsEmpty())
    {
        TimelineVarName = FName(*TimelineName);
        if (Blueprint->FindTimelineTemplateByVariableName(TimelineVarName) != nullptr)
        {
            TimelineVarName = FBlueprintEditorUtils::FindUniqueTimelineName(Blueprint);
        }
    }
    else
    {
        TimelineVarName = FBlueprintEditorUtils::FindUniqueTimelineName(Blueprint);
    }

    // Create the backing timeline template on the Blueprint.
    UTimelineTemplate* Template = FBlueprintEditorUtils::AddNewTimeline(Blueprint, TimelineVarName);
    if (!Template)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to create timeline template '%s'"), *TimelineVarName.ToString()));
    }

    // Create the UK2Node_Timeline that references the template.
    FGraphNodeCreator<UK2Node_Timeline> NodeCreator(*EventGraph);
    UK2Node_Timeline* TimelineNode = NodeCreator.CreateNode();
    if (!TimelineNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create timeline node"));
    }

    TimelineNode->TimelineName = TimelineVarName;
    TimelineNode->TimelineGuid = Template->TimelineGuid;
    TimelineNode->bAutoPlay = Template->bAutoPlay;
    TimelineNode->bLoop = Template->bLoop;
    TimelineNode->bReplicated = Template->bReplicated;
    TimelineNode->bIgnoreTimeDilation = Template->bIgnoreTimeDilation;
    TimelineNode->NodePosX = NodePosition.X;
    TimelineNode->NodePosY = NodePosition.Y;
    NodeCreator.Finalize();

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), TimelineNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("timeline_name"), TimelineVarName.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintNodeCommands::HandleAddDelegateBindNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, DelegateName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("delegate_name"), DelegateName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'delegate_name' parameter"));
    }

    // Optional: choose a bind variant. Default is the plain Add/Bind node.
    // "assign" creates a UK2Node_AssignDelegate (Bind + auto custom event).
    FString BindType;
    Params->TryGetStringField(TEXT("bind_type"), BindType);

    FVector2D NodePosition(0.0f, 0.0f);
    if (Params->HasField(TEXT("node_position")))
    {
        NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    if (!EventGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get event graph"));
    }

    // Resolve the multicast delegate (event dispatcher) property on the Blueprint.
    UClass* OwningClass = Blueprint->SkeletonGeneratedClass ? Blueprint->SkeletonGeneratedClass : Blueprint->GeneratedClass;
    if (!OwningClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint generated class is not available"));
    }

    FMulticastDelegateProperty* DelegateProp = FindFProperty<FMulticastDelegateProperty>(OwningClass, FName(*DelegateName));
    if (!DelegateProp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Multicast delegate '%s' not found on Blueprint"), *DelegateName));
    }

    // UK2Node_AssignDelegate derives from UK2Node_AddDelegate, so both share
    // SetFromProperty / DelegateReference wiring.
    UK2Node_AddDelegate* BindNode = nullptr;
    if (BindType.Equals(TEXT("assign"), ESearchCase::IgnoreCase))
    {
        FGraphNodeCreator<UK2Node_AssignDelegate> NodeCreator(*EventGraph);
        UK2Node_AssignDelegate* AssignNode = NodeCreator.CreateNode();
        if (!AssignNode)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create assign delegate node"));
        }
        AssignNode->SetFromProperty(DelegateProp, /*bSelfContext*/ true, OwningClass);
        AssignNode->NodePosX = NodePosition.X;
        AssignNode->NodePosY = NodePosition.Y;
        NodeCreator.Finalize();
        BindNode = AssignNode;
    }
    else
    {
        FGraphNodeCreator<UK2Node_AddDelegate> NodeCreator(*EventGraph);
        UK2Node_AddDelegate* AddNode = NodeCreator.CreateNode();
        if (!AddNode)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create delegate bind node"));
        }
        AddNode->SetFromProperty(DelegateProp, /*bSelfContext*/ true, OwningClass);
        AddNode->NodePosX = NodePosition.X;
        AddNode->NodePosY = NodePosition.Y;
        NodeCreator.Finalize();
        BindNode = AddNode;
    }

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("node_id"), BindNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("delegate_name"), DelegateName);
    ResultObj->SetStringField(TEXT("bind_type"), BindType.Equals(TEXT("assign"), ESearchCase::IgnoreCase) ? TEXT("assign") : TEXT("add"));
    return ResultObj;
}

