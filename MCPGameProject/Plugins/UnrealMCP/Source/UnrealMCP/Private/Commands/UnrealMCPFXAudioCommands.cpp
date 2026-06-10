#include "Commands/UnrealMCPFXAudioCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundWave.h"
#include "Sound/SoundCue.h"
#include "NiagaraSystem.h"
#include "NiagaraEmitter.h"
#include "NiagaraEmitterHandle.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "AssetToolsModule.h"
#include "IAssetTools.h"
#include "Factories/Factory.h"
#include "UObject/Package.h"
#include "UObject/UObjectGlobals.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Actor.h"
#include "Engine/EngineTypes.h"
#include "UObject/TopLevelAssetPath.h"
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
    else if (CommandType == TEXT("add_niagara_component_to_actor"))
    {
        return HandleAddNiagaraComponentToActor(Params);
    }
    else if (CommandType == TEXT("add_audio_component_to_actor"))
    {
        return HandleAddAudioComponentToActor(Params);
    }
    else if (CommandType == TEXT("stop_actor_audio"))
    {
        return HandleStopActorAudio(Params);
    }
    else if (CommandType == TEXT("play_actor_audio"))
    {
        return HandlePlayActorAudio(Params);
    }
    else if (CommandType == TEXT("list_sound_assets_by_class"))
    {
        return HandleListSoundAssetsByClass(Params);
    }
    else if (CommandType == TEXT("create_niagara_system"))
    {
        return HandleCreateNiagaraSystem(Params);
    }
    else if (CommandType == TEXT("add_niagara_emitter"))
    {
        return HandleAddNiagaraEmitter(Params);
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

namespace
{
    // Find a placed actor in the editor world by label or internal name.
    AActor* FindActorByLabelOrName(UWorld* World, const FString& ActorName)
    {
        if (!World)
        {
            return nullptr;
        }
        for (TActorIterator<AActor> It(World); It; ++It)
        {
            if (It->GetActorLabel() == ActorName || It->GetName() == ActorName)
            {
                return *It;
            }
        }
        return nullptr;
    }
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleAddNiagaraComponentToActor(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    Params->TryGetStringField(TEXT("actor_name"), ActorName);
    if (ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    AActor* TargetActor = FindActorByLabelOrName(World, ActorName);
    if (!TargetActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

    UNiagaraComponent* NiagaraComp = NewObject<UNiagaraComponent>(TargetActor);
    if (!NiagaraComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create NiagaraComponent"));
    }

    // Optionally assign a Niagara system asset.
    FString SystemPath;
    if (Params->TryGetStringField(TEXT("system_path"), SystemPath) && !SystemPath.IsEmpty())
    {
        UNiagaraSystem* NiagaraSystem = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, *SystemPath));
        if (!NiagaraSystem)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Niagara system not found: %s"), *SystemPath));
        }
        NiagaraComp->SetAsset(NiagaraSystem);
    }

    // Attach to the actor's root, creating a root if needed.
    USceneComponent* RootComp = TargetActor->GetRootComponent();
    if (RootComp)
    {
        NiagaraComp->AttachToComponent(RootComp, FAttachmentTransformRules::KeepRelativeTransform);
    }
    else
    {
        TargetActor->SetRootComponent(NiagaraComp);
    }

    NiagaraComp->RegisterComponent();
    TargetActor->AddInstanceComponent(NiagaraComp);
    NiagaraComp->Activate(true);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetStringField(TEXT("component"), NiagaraComp->GetName());
    if (!SystemPath.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("system"), SystemPath);
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleAddAudioComponentToActor(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    Params->TryGetStringField(TEXT("actor_name"), ActorName);
    if (ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    AActor* TargetActor = FindActorByLabelOrName(World, ActorName);
    if (!TargetActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

    UAudioComponent* AudioComp = NewObject<UAudioComponent>(TargetActor);
    if (!AudioComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create AudioComponent"));
    }

    bool bAutoActivate = false;
    Params->TryGetBoolField(TEXT("auto_activate"), bAutoActivate);
    AudioComp->bAutoActivate = bAutoActivate;

    // Optionally assign a sound asset.
    FString SoundPath;
    if (Params->TryGetStringField(TEXT("sound_path"), SoundPath) && !SoundPath.IsEmpty())
    {
        USoundBase* Sound = Cast<USoundBase>(StaticLoadObject(USoundBase::StaticClass(), nullptr, *SoundPath));
        if (!Sound)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Sound not found: %s"), *SoundPath));
        }
        AudioComp->SetSound(Sound);
    }

    // Attach to the actor's root, creating a root if needed.
    USceneComponent* RootComp = TargetActor->GetRootComponent();
    if (RootComp)
    {
        AudioComp->AttachToComponent(RootComp, FAttachmentTransformRules::KeepRelativeTransform);
    }
    else
    {
        TargetActor->SetRootComponent(AudioComp);
    }

    AudioComp->RegisterComponent();
    TargetActor->AddInstanceComponent(AudioComp);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetStringField(TEXT("component"), AudioComp->GetName());
    ResultObj->SetBoolField(TEXT("auto_activate"), bAutoActivate);
    if (!SoundPath.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("sound"), SoundPath);
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleStopActorAudio(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    Params->TryGetStringField(TEXT("actor_name"), ActorName);
    if (ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    AActor* TargetActor = FindActorByLabelOrName(World, ActorName);
    if (!TargetActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

    TArray<UAudioComponent*> AudioComps;
    TargetActor->GetComponents<UAudioComponent>(AudioComps);
    if (AudioComps.Num() == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Actor does not have an AudioComponent"));
    }

    int32 StoppedCount = 0;
    for (UAudioComponent* Comp : AudioComps)
    {
        if (Comp)
        {
            Comp->Stop();
            ++StoppedCount;
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetNumberField(TEXT("stopped_components"), StoppedCount);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandlePlayActorAudio(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    Params->TryGetStringField(TEXT("actor_name"), ActorName);
    if (ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    AActor* TargetActor = FindActorByLabelOrName(World, ActorName);
    if (!TargetActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

    UAudioComponent* AudioComp = TargetActor->FindComponentByClass<UAudioComponent>();
    if (!AudioComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Actor does not have an AudioComponent"));
    }

    double StartTime = 0.0;
    Params->TryGetNumberField(TEXT("start_time"), StartTime);

    AudioComp->Play((float)StartTime);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetStringField(TEXT("component"), AudioComp->GetName());
    ResultObj->SetBoolField(TEXT("is_playing"), AudioComp->IsPlaying());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleListSoundAssetsByClass(const TSharedPtr<FJsonObject>& Params)
{
    FString ClassPath, PathFilter;
    Params->TryGetStringField(TEXT("class_path"), ClassPath);
    Params->TryGetStringField(TEXT("path"), PathFilter);

    if (ClassPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("class_path is required (e.g. /Script/MetasoundEngine.MetaSoundSource)"));
    }

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");

    bool bSearchSubClasses = true;
    Params->TryGetBoolField(TEXT("search_subclasses"), bSearchSubClasses);

    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(FTopLevelAssetPath(ClassPath), AssetDataList, bSearchSubClasses);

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
    ResultObj->SetStringField(TEXT("class_path"), ClassPath);
    ResultObj->SetArrayField(TEXT("audio_assets"), AssetsArray);
    ResultObj->SetNumberField(TEXT("count"), AssetsArray.Num());
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Niagara authoring (Backlog L534)
//
// The Niagara RUNTIME module (UNiagaraSystem / UNiagaraEmitter) is a build
// dependency, but the editor FACTORY (UNiagaraSystemFactoryNew) lives in the
// NiagaraEditor plugin-editor module which we deliberately do NOT add to
// Build.cs. We therefore resolve the factory UClass via reflection
// (FindObject / LoadObject of "/Script/NiagaraEditor.NiagaraSystemFactoryNew"),
// instantiate it with NewObject, and create the asset through IAssetTools so the
// factory's FactoryCreateNew path (which initialises the system graph and
// requests a compile) runs exactly as it does from the Content Browser. Note
// that IAssetTools::CreateAsset does NOT invoke UFactory::ConfigureProperties()
// (only CreateAssetWithDialog does), so no modal window is opened.
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleCreateNiagaraSystem(const TSharedPtr<FJsonObject>& Params)
{
    FString Name;
    if (!Params->TryGetStringField(TEXT("name"), Name) || Name.IsEmpty())
    {
        Name = TEXT("NewNiagaraSystem");
    }

    FString PackagePath;
    if (!Params->TryGetStringField(TEXT("package_path"), PackagePath) || PackagePath.IsEmpty())
    {
        // Backwards-friendly: also accept "path".
        if (!Params->TryGetStringField(TEXT("path"), PackagePath) || PackagePath.IsEmpty())
        {
            PackagePath = TEXT("/Game");
        }
    }

    FAssetToolsModule& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools");
    IAssetTools& AssetTools = AssetToolsModule.Get();

    // Optional template/parent system to copy from.
    //
    // NOTE: UNiagaraSystemFactoryNew::SystemToCopy is a plain C++ member, NOT a
    // UPROPERTY, so it cannot be set reflectively. To support a template robustly
    // we instead duplicate the existing system via the exported
    // IAssetTools::DuplicateAsset (the same call the Content Browser uses), which
    // is exactly what the factory's duplicate path does internally.
    FString TemplateSystemPath;
    UObject* Created = nullptr;
    bool bUsedTemplate = false;
    if (Params->TryGetStringField(TEXT("template_system_path"), TemplateSystemPath) && !TemplateSystemPath.IsEmpty())
    {
        UNiagaraSystem* TemplateSystem = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, *TemplateSystemPath));
        if (!TemplateSystem)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Template Niagara system not found: %s"), *TemplateSystemPath));
        }

        Created = AssetTools.DuplicateAsset(Name, PackagePath, TemplateSystem);
        if (!Created)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Failed to duplicate template Niagara system to '%s/%s'"), *PackagePath, *Name));
        }
        bUsedTemplate = true;
    }
    else
    {
        // IMPORTANT: creating a truly EMPTY Niagara system via UNiagaraSystemFactoryNew
        // asserts in headless/editor use (BitArray index check on a system that has zero
        // emitters). Instead we duplicate the engine's known-valid DefaultSystem as the
        // base, which is robust and yields a fully-initialized, editable system.
        const TCHAR* DefaultSystemPaths[] = {
            TEXT("/Niagara/DefaultAssets/DefaultSystem.DefaultSystem"),
            TEXT("/Niagara/DefaultAssets/Templates/Systems/MinimalLightweight.MinimalLightweight"),
            TEXT("/Niagara/DefaultAssets/Templates/Systems/FountainLightweight.FountainLightweight"),
        };
        UNiagaraSystem* BaseSystem = nullptr;
        for (const TCHAR* BasePath : DefaultSystemPaths)
        {
            BaseSystem = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, BasePath));
            if (BaseSystem)
            {
                break;
            }
        }
        if (!BaseSystem)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                TEXT("Could not find a base Niagara system to create from. Pass 'template_system_path' to an existing NiagaraSystem asset."));
        }

        Created = AssetTools.DuplicateAsset(Name, PackagePath, BaseSystem);
        if (!Created)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Failed to create Niagara System asset '%s' at '%s'"), *Name, *PackagePath));
        }
    }

    UNiagaraSystem* NewSystem = Cast<UNiagaraSystem>(Created);
    if (NewSystem)
    {
        NewSystem->MarkPackageDirty();
        UEditorAssetLibrary::SaveLoadedAsset(NewSystem, false);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Created->GetName());
    ResultObj->SetStringField(TEXT("path"), Created->GetPathName());
    ResultObj->SetStringField(TEXT("class"), TEXT("/Script/Niagara.NiagaraSystem"));
    ResultObj->SetBoolField(TEXT("from_template"), bUsedTemplate);
    if (bUsedTemplate)
    {
        ResultObj->SetStringField(TEXT("template_system"), TemplateSystemPath);
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPFXAudioCommands::HandleAddNiagaraEmitter(const TSharedPtr<FJsonObject>& Params)
{
#if WITH_EDITORONLY_DATA
    FString SystemPath;
    Params->TryGetStringField(TEXT("system_path"), SystemPath);
    if (SystemPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("system_path is required"));
    }

    FString EmitterPath;
    Params->TryGetStringField(TEXT("emitter_path"), EmitterPath);
    if (EmitterPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("emitter_path is required (path to a parent/template UNiagaraEmitter asset)"));
    }

    UNiagaraSystem* TargetSystem = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, *SystemPath));
    if (!TargetSystem)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Niagara system not found: %s"), *SystemPath));
    }

    UNiagaraEmitter* SourceEmitter = Cast<UNiagaraEmitter>(StaticLoadObject(UNiagaraEmitter::StaticClass(), nullptr, *EmitterPath));
    if (!SourceEmitter)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Niagara emitter not found: %s"), *EmitterPath));
    }

    // Determine the emitter name for the new handle.
    FString EmitterName;
    if (!Params->TryGetStringField(TEXT("emitter_name"), EmitterName) || EmitterName.IsEmpty())
    {
        EmitterName = SourceEmitter->GetName();
    }

    // The exposed version is what the editor uses when adding an emitter to a
    // system. GetExposedVersion()/AddEmitterHandle() are both NIAGARA_API and
    // editor-only, which is fine here (WITH_EDITOR module).
    const FGuid EmitterVersion = SourceEmitter->GetExposedVersion().VersionGuid;

    FNiagaraEmitterHandle NewHandle = TargetSystem->AddEmitterHandle(*SourceEmitter, FName(*EmitterName), EmitterVersion);
    if (!NewHandle.IsValid())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("Failed to add emitter handle to the Niagara system"));
    }

    // Recompile so the system is in a consistent, runnable state, then persist.
    TargetSystem->RequestCompile(false);
    TargetSystem->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(TargetSystem, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("system"), SystemPath);
    ResultObj->SetStringField(TEXT("emitter"), EmitterPath);
    ResultObj->SetStringField(TEXT("emitter_handle_name"), NewHandle.GetName().ToString());
    ResultObj->SetStringField(TEXT("emitter_handle_id"), NewHandle.GetId().ToString());
    ResultObj->SetNumberField(TEXT("emitter_count"), TargetSystem->GetNumEmitters());
    return ResultObj;
#else
    return FUnrealMCPCommonUtils::CreateErrorResponse(
        TEXT("add_niagara_emitter requires editor-only data and is unavailable in this build configuration"));
#endif
}
