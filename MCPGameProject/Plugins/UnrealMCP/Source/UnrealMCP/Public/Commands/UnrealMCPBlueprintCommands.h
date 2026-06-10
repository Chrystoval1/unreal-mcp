#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for Blueprint-related MCP commands
 */
class UNREALMCP_API FUnrealMCPBlueprintCommands
{
public:
    FUnrealMCPBlueprintCommands();

    // Handle blueprint commands
    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    // Specific blueprint command handlers
    TSharedPtr<FJsonObject> HandleCreateBlueprint(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddComponentToBlueprint(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetComponentProperty(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetPhysicsProperties(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCompileBlueprint(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSpawnBlueprintActor(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetBlueprintProperty(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetStaticMeshProperties(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleApplyMaterialToBlueprint(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetPawnProperties(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAttachBlueprintComponent(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleReadBlueprintContent(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAnalyzeBlueprintGraph(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetBlueprintVariableDetails(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetBlueprintFunctionDetails(const TSharedPtr<FJsonObject>& Params);

    // Blueprint function lifecycle (Phase 1)
    TSharedPtr<FJsonObject> HandleCreateBlueprintFunction(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleDeleteBlueprintFunction(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRenameBlueprintFunction(const TSharedPtr<FJsonObject>& Params);

    // Blueprint variable metadata (Phase 1)
    TSharedPtr<FJsonObject> HandleSetBlueprintVariableProperties(const TSharedPtr<FJsonObject>& Params);

    // Function parameter management (Phase 2)
    TSharedPtr<FJsonObject> HandleAddFunctionParameter(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRemoveFunctionParameter(const TSharedPtr<FJsonObject>& Params);

    // Variable lifecycle (Phase 2)
    TSharedPtr<FJsonObject> HandleRenameBlueprintVariable(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleChangeBlueprintVariableType(const TSharedPtr<FJsonObject>& Params);

    // Interface support (Phase 2)
    TSharedPtr<FJsonObject> HandleAddBlueprintInterface(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRemoveBlueprintInterface(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Variable default values and event dispatchers
    TSharedPtr<FJsonObject> HandleSetBlueprintVariableDefaultValue(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateEventDispatcher(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Local variables
    TSharedPtr<FJsonObject> HandleAddBlueprintLocalVariable(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Graph discovery
    TSharedPtr<FJsonObject> HandleListBlueprintGraphs(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Macro graph creation
    TSharedPtr<FJsonObject> HandleCreateBlueprintMacro(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Function return type
    TSharedPtr<FJsonObject> HandleAddFunctionReturnValue(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Interface function stub
    TSharedPtr<FJsonObject> HandleImplementInterfaceFunction(const TSharedPtr<FJsonObject>& Params);

    // Phase 3: Macro graph editing
    TSharedPtr<FJsonObject> HandleAddMacroInput(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddMacroOutput(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleInspectMacroGraph(const TSharedPtr<FJsonObject>& Params);

    // Phase 3: Event dispatcher node (call / bind / unbind)
    TSharedPtr<FJsonObject> HandleAddDispatcherNode(const TSharedPtr<FJsonObject>& Params);

    // Phase 3: Reparent a Blueprint to a new parent class
    TSharedPtr<FJsonObject> HandleReparentBlueprint(const TSharedPtr<FJsonObject>& Params);

    // Helper functions
    TSharedPtr<FJsonObject> AddComponentToBlueprint(const FString& BlueprintName, const FString& ComponentType,
                                                   const FString& ComponentName, const FString& MeshType,
                                                   const TArray<float>& Location, const TArray<float>& Rotation,
                                                   const TArray<float>& Scale, const TSharedPtr<FJsonObject>& ComponentProperties);
}; 
