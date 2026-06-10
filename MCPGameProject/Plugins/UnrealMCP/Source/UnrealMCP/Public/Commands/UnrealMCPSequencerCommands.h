#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for Sequencer/Cinematic-related MCP commands
 */
class UNREALMCP_API FUnrealMCPSequencerCommands
{
public:
    FUnrealMCPSequencerCommands();

    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    TSharedPtr<FJsonObject> HandleCreateLevelSequence(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleBindActorToSequence(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddTransformTrack(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddKeyframe(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetSequencePlaybackRange(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetSequenceBindings(const TSharedPtr<FJsonObject>& Params);

    // Camera cut / property tracks
    TSharedPtr<FJsonObject> HandleAddCameraCutTrack(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddFloatTrack(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddBoolTrack(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddColorTrack(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddPropertyTrack(const TSharedPtr<FJsonObject>& Params);

    // Spawnable binding
    TSharedPtr<FJsonObject> HandleBindActorToSequenceSpawnable(const TSharedPtr<FJsonObject>& Params);

    // Cine camera
    TSharedPtr<FJsonObject> HandleCreateCineCameraInSequence(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetCineCameraProperties(const TSharedPtr<FJsonObject>& Params);

    // Shots / subsequences
    TSharedPtr<FJsonObject> HandleAddShotTrack(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddSubsequence(const TSharedPtr<FJsonObject>& Params);
};
