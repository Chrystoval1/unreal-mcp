#include "Commands/UnrealMCPFXAudioCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundWave.h"
#include "Sound/SoundCue.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Editor.h"
#include "EngineUtils.h"

FUnrealMCPFXAudioCommands::FUnrealMCPFXAudioCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("list_audio_assets"))
    {
        return HandleListAudioAssets(Params);
    }
    else if (CommandType == TEXT("list_niagara_systems"))
    {
        return HandleListNiagaraSystems(Params);
    }
    else if (CommandType == TEXT("spawn_niagara_at_location"))
    {
        return HandleSpawnNiagaraAtLocation(Params);
    }
    else if (CommandType == TEXT("set_niagara_parameter"))
    {
        return HandleSetNiagaraParameter(Params);
    }
    else if (CommandType == TEXT("spawn_sound_at_location"))
    {
        return HandleSpawnSoundAtLocation(Params);
    }
    else if (CommandType == TEXT("play_sound_2d"))
    {
        return HandlePlaySound2D(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown FX/Audio command: %s"), *CommandType));
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleListAudioAssets(const TSharedPtr<FJsonObject>& Params)
{
    FString PathFilter, TypeFilter;
    Params->TryGetStringField(TEXT("path"), PathFilter);
    Params->TryGetStringField(TEXT("type"), TypeFilter);

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");

    // Default to SoundWave, but support SoundCue too
    TArray<FAssetData> AssetDataList;

    if (TypeFilter == TEXT("SoundCue"))
    {
        AssetRegistryModule.Get().GetAssetsByClass(USoundCue::StaticClass()->GetClassPathName(), AssetDataList);
    }
    else
    {
        // Get all SoundBase assets (SoundWave + SoundCue)
        AssetRegistryModule.Get().GetAssetsByClass(USoundWave::StaticClass()->GetClassPathName(), AssetDataList);

        TArray<FAssetData> CueAssets;
        AssetRegistryModule.Get().GetAssetsByClass(USoundCue::StaticClass()->GetClassPathName(), CueAssets);
        AssetDataList.Append(CueAssets);
    }

    TArray<TSharedPtr<FJsonValue>> AssetsArray;
    for (const FAssetData& AssetData : AssetDataList)
    {
        FString AssetPath = AssetData.GetObjectPathString();
        if (!PathFilter.IsEmpty() && !AssetPath.Contains(PathFilter))
        {
            continue;
        }

        TSharedPtr<FJsonObject> AssetObj = MakeShareable(new FJsonObject);
        AssetObj->SetStringField(TEXT("name"), AssetData.AssetName.ToString());
        AssetObj->SetStringField(TEXT("path"), AssetPath);
        AssetObj->SetStringField(TEXT("class"), AssetData.AssetClassPath.GetAssetName().ToString());
        AssetsArray.Add(MakeShareable(new FJsonValueObject(AssetObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("audio_assets"), AssetsArray);
    ResultObj->SetNumberField(TEXT("count"), AssetsArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleListNiagaraSystems(const TSharedPtr<FJsonObject>& Params)
{
    FString PathFilter;
    Params->TryGetStringField(TEXT("path"), PathFilter);

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UNiagaraSystem::StaticClass()->GetClassPathName(), AssetDataList);

    TArray<TSharedPtr<FJsonValue>> AssetsArray;
    for (const FAssetData& AssetData : AssetDataList)
    {
        FString AssetPath = AssetData.GetObjectPathString();
        if (!PathFilter.IsEmpty() && !AssetPath.Contains(PathFilter))
        {
            continue;
        }

        TSharedPtr<FJsonObject> AssetObj = MakeShareable(new FJsonObject);
        AssetObj->SetStringField(TEXT("name"), AssetData.AssetName.ToString());
        AssetObj->SetStringField(TEXT("path"), AssetPath);
        AssetsArray.Add(MakeShareable(new FJsonValueObject(AssetObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("niagara_systems"), AssetsArray);
    ResultObj->SetNumberField(TEXT("count"), AssetsArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleSpawnNiagaraAtLocation(const TSharedPtr<FJsonObject>& Params)
{
    FString SystemPath;
    Params->TryGetStringField(TEXT("system_path"), SystemPath);

    if (SystemPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("system_path is required"));
    }

    UNiagaraSystem* NiagaraSystem = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, *SystemPath));
    if (!NiagaraSystem)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Niagara system not found: %s"), *SystemPath));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FVector Location(0.0, 0.0, 0.0);
    FRotator Rotation(0.0, 0.0, 0.0);

    const TArray<TSharedPtr<FJsonValue>>* LocationArray;
    if (Params->TryGetArrayField(TEXT("location"), LocationArray) && LocationArray->Num() >= 3)
    {
        Location.X = (*LocationArray)[0]->AsNumber();
        Location.Y = (*LocationArray)[1]->AsNumber();
        Location.Z = (*LocationArray)[2]->AsNumber();
    }

    const TArray<TSharedPtr<FJsonValue>>* RotationArray;
    if (Params->TryGetArrayField(TEXT("rotation"), RotationArray) && RotationArray->Num() >= 3)
    {
        Rotation.Pitch = (*RotationArray)[0]->AsNumber();
        Rotation.Yaw = (*RotationArray)[1]->AsNumber();
        Rotation.Roll = (*RotationArray)[2]->AsNumber();
    }

    bool bAutoDestroy = true;
    Params->TryGetBoolField(TEXT("auto_destroy"), bAutoDestroy);

    UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
        World, NiagaraSystem, Location, Rotation, FVector(1.0f), bAutoDestroy
    );

    if (!NiagaraComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to spawn Niagara system"));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("system"), SystemPath);
    ResultObj->SetStringField(TEXT("actor"), NiagaraComp->GetOwner() ? NiagaraComp->GetOwner()->GetName() : TEXT(""));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleSetNiagaraParameter(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName, ParameterName;
    Params->TryGetStringField(TEXT("actor_name"), ActorName);
    Params->TryGetStringField(TEXT("parameter_name"), ParameterName);

    if (ActorName.IsEmpty() || ParameterName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name and parameter_name are required"));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    // Find actor
    AActor* TargetActor = nullptr;
    for (TActorIterator<AActor> It(World); It; ++It)
    {
        if (It->GetActorLabel() == ActorName || It->GetName() == ActorName)
        {
            TargetActor = *It;
            break;
        }
    }

    if (!TargetActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

    UNiagaraComponent* NiagaraComp = TargetActor->FindComponentByClass<UNiagaraComponent>();
    if (!NiagaraComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Actor does not have a NiagaraComponent"));
    }

    // Set parameter based on provided type
    double FloatValue;
    if (Params->TryGetNumberField(TEXT("float_value"), FloatValue))
    {
        NiagaraComp->SetVariableFloat(FName(*ParameterName), (float)FloatValue);
    }

    bool BoolValue;
    if (Params->TryGetBoolField(TEXT("bool_value"), BoolValue))
    {
        NiagaraComp->SetVariableBool(FName(*ParameterName), BoolValue);
    }

    const TArray<TSharedPtr<FJsonValue>>* VectorArray;
    if (Params->TryGetArrayField(TEXT("vector_value"), VectorArray) && VectorArray->Num() >= 3)
    {
        FVector VecValue(
            (*VectorArray)[0]->AsNumber(),
            (*VectorArray)[1]->AsNumber(),
            (*VectorArray)[2]->AsNumber()
        );
        NiagaraComp->SetVariableVec3(FName(*ParameterName), VecValue);
    }

    const TArray<TSharedPtr<FJsonValue>>* ColorArray;
    if (Params->TryGetArrayField(TEXT("color_value"), ColorArray) && ColorArray->Num() >= 4)
    {
        FLinearColor ColorValue(
            (*ColorArray)[0]->AsNumber(),
            (*ColorArray)[1]->AsNumber(),
            (*ColorArray)[2]->AsNumber(),
            (*ColorArray)[3]->AsNumber()
        );
        NiagaraComp->SetVariableLinearColor(FName(*ParameterName), ColorValue);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("parameter"), ParameterName);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleSpawnSoundAtLocation(const TSharedPtr<FJsonObject>& Params)
{
    FString SoundPath;
    Params->TryGetStringField(TEXT("sound_path"), SoundPath);
    if (SoundPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sound_path is required"));
    }

    USoundBase* Sound = Cast<USoundBase>(StaticLoadObject(USoundBase::StaticClass(), nullptr, *SoundPath));
    if (!Sound)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Sound not found: %s"), *SoundPath));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FVector Location(0.0, 0.0, 0.0);
    const TArray<TSharedPtr<FJsonValue>>* LocationArray;
    if (Params->TryGetArrayField(TEXT("location"), LocationArray) && LocationArray->Num() >= 3)
    {
        Location.X = (*LocationArray)[0]->AsNumber();
        Location.Y = (*LocationArray)[1]->AsNumber();
        Location.Z = (*LocationArray)[2]->AsNumber();
    }

    double VolumeMultiplier = 1.0;
    Params->TryGetNumberField(TEXT("volume"), VolumeMultiplier);

    double PitchMultiplier = 1.0;
    Params->TryGetNumberField(TEXT("pitch"), PitchMultiplier);

    double StartTime = 0.0;
    Params->TryGetNumberField(TEXT("start_time"), StartTime);

    UGameplayStatics::PlaySoundAtLocation(
        World, Sound, Location, VolumeMultiplier, PitchMultiplier, StartTime
    );

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("sound"), SoundPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandlePlaySound2D(const TSharedPtr<FJsonObject>& Params)
{
    FString SoundPath;
    Params->TryGetStringField(TEXT("sound_path"), SoundPath);
    if (SoundPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sound_path is required"));
    }

    USoundBase* Sound = Cast<USoundBase>(StaticLoadObject(USoundBase::StaticClass(), nullptr, *SoundPath));
    if (!Sound)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Sound not found: %s"), *SoundPath));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    double VolumeMultiplier = 1.0;
    Params->TryGetNumberField(TEXT("volume"), VolumeMultiplier);
    double PitchMultiplier = 1.0;
    Params->TryGetNumberField(TEXT("pitch"), PitchMultiplier);
    double StartTime = 0.0;
    Params->TryGetNumberField(TEXT("start_time"), StartTime);

    UGameplayStatics::PlaySound2D(World, Sound, VolumeMultiplier, PitchMultiplier, StartTime);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("sound"), SoundPath);
    return ResultObj;
}
