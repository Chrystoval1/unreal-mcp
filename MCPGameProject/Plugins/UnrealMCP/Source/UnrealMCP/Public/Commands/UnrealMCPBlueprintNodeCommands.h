#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for Blueprint Node-related MCP commands
 */
class UNREALMCP_API FUnrealMCPBlueprintNodeCommands
{
public:
    FUnrealMCPBlueprintNodeCommands();

    // Handle blueprint node commands
    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    // Specific blueprint node command handlers
    TSharedPtr<FJsonObject> HandleConnectBlueprintNodes(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBlueprintGetSelfComponentReference(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBlueprintEvent(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBlueprintFunctionCall(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBlueprintVariable(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBlueprintInputActionNode(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBlueprintSelfReference(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleFindBlueprintNodes(const TSharedPtr<FJsonObject>& Params);

    // Node maintenance (Phase 1)
    TSharedPtr<FJsonObject> HandleDeleteBlueprintNode(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetNodePinValue(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleDisconnectBlueprintNodePin(const TSharedPtr<FJsonObject>& Params);

    // Generic node creation and graph utilities (Phase 2)
    TSharedPtr<FJsonObject> HandleAddBlueprintGenericNode(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListNodePins(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCompileBlueprintWithDiagnostics(const TSharedPtr<FJsonObject>& Params);

    // Node maintenance extended (Phase 2)
    TSharedPtr<FJsonObject> HandleAddBlueprintCommentNode(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleMoveBlueprintNode(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBlueprintRerouteNode(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleDuplicateBlueprintNode(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleUpdateBlueprintCommentNode(const TSharedPtr<FJsonObject>& Params);

    // Dynamic pin editing (Phase 2)
    TSharedPtr<FJsonObject> HandleAddNodeDynamicPin(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRemoveNodeDynamicPin(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleChangePinType(const TSharedPtr<FJsonObject>& Params);

    // Timers (backlog L341)
    TSharedPtr<FJsonObject> HandleAddSetTimerByFunctionName(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleClearTimerByFunctionName(const TSharedPtr<FJsonObject>& Params);

    // Deeper graph authoring (Phase: events/timelines/delegates)
    TSharedPtr<FJsonObject> HandleAddCustomEvent(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddTimeline(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddDelegateBindNode(const TSharedPtr<FJsonObject>& Params);
};