#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for FX (Niagara) and Audio MCP commands
 */
class UNREALMCP_API FUnrealMCPFXAudioCommands
{
public:
    FUnrealMCPFXAudioCommands();

    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    TSharedPtr<FJsonObject> HandleListAudioAssets(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListNiagaraSystems(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSpawnNiagaraAtLocation(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetNiagaraParameter(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSpawnSoundAtLocation(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandlePlaySound2D(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddNiagaraComponentToActor(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddAudioComponentToActor(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleStopActorAudio(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandlePlayActorAudio(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListSoundAssetsByClass(const TSharedPtr<FJsonObject>& Params);

    // Niagara authoring (Backlog L534)
    TSharedPtr<FJsonObject> HandleCreateNiagaraSystem(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddNiagaraEmitter(const TSharedPtr<FJsonObject>& Params);
};
