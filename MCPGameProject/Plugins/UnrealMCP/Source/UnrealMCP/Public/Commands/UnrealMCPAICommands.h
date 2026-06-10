#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for AI-related MCP commands
 * BehaviorTrees, Blackboards, Navigation
 */
class UNREALMCP_API FUnrealMCPAICommands
{
public:
    FUnrealMCPAICommands();

    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    TSharedPtr<FJsonObject> HandleCreateBehaviorTree(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateBlackboard(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBlackboardKey(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetBlackboardKeys(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleBuildNavigation(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListBehaviorTrees(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateAIControllerBlueprint(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleQueryNavigationPath(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleProjectPointToNavigation(const TSharedPtr<FJsonObject>& Params);
};
