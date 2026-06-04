#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for Animation-related MCP commands
 */
class UNREALMCP_API FUnrealMCPAnimationCommands
{
public:
    FUnrealMCPAnimationCommands();

    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    TSharedPtr<FJsonObject> HandleSetSkeletalMesh(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetAnimationAsset(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateAnimBlueprint(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetAnimBlueprintClass(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListSkeletalMeshes(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListAnimationAssets(const TSharedPtr<FJsonObject>& Params);

    // Montage (L514)
    TSharedPtr<FJsonObject> HandleCreateMontage(const TSharedPtr<FJsonObject>& Params);

    // Blend spaces (L515)
    TSharedPtr<FJsonObject> HandleCreateBlendSpace(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateBlendSpace1D(const TSharedPtr<FJsonObject>& Params);

    // Skeleton sockets (L516)
    TSharedPtr<FJsonObject> HandleAddSkeletonSocket(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListSkeletonSockets(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRemoveSkeletonSocket(const TSharedPtr<FJsonObject>& Params);

    // Anim graph inspection (L511 best-effort)
    TSharedPtr<FJsonObject> HandleListAnimGraphNodes(const TSharedPtr<FJsonObject>& Params);

    // State machine authoring (L511 / contributes to L381)
    TSharedPtr<FJsonObject> HandleAddAnimStateMachine(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddAnimState(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddAnimStateTransition(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetAnimStateSequence(const TSharedPtr<FJsonObject>& Params);
};
