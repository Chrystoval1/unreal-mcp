#include "Commands/UnrealMCPSequencerCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "LevelSequence.h"
#include "LevelSequenceActor.h"
#include "MovieScene.h"
#include "MovieSceneSection.h"
#include "MovieSceneTrack.h"
#include "Tracks/MovieScene3DTransformTrack.h"
#include "Sections/MovieScene3DTransformSection.h"
#include "Tracks/MovieSceneCameraCutTrack.h"
#include "Sections/MovieSceneCameraCutSection.h"
#include "Tracks/MovieSceneFloatTrack.h"
#include "Sections/MovieSceneFloatSection.h"
#include "Tracks/MovieSceneBoolTrack.h"
#include "Sections/MovieSceneBoolSection.h"
#include "Tracks/MovieSceneColorTrack.h"
#include "Sections/MovieSceneColorSection.h"
#include "Tracks/MovieSceneCinematicShotTrack.h"
#include "Tracks/MovieSceneSubTrack.h"
#include "Sections/MovieSceneSubSection.h"
#include "Tracks/MovieSceneSpawnTrack.h"
#include "Sections/MovieSceneSpawnSection.h"
#include "Channels/MovieSceneChannelProxy.h"
#include "Channels/MovieSceneDoubleChannel.h"
#include "Channels/MovieSceneFloatChannel.h"
#include "Channels/MovieSceneBoolChannel.h"
#include "MovieSceneObjectBindingID.h"
#include "CineCameraActor.h"
#include "CineCameraComponent.h"
#include "CineCameraSettings.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Factories/Factory.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Editor.h"
#include "Misc/FrameRate.h"

FUnrealMCPSequencerCommands::FUnrealMCPSequencerCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("create_level_sequence"))
    {
        return HandleCreateLevelSequence(Params);
    }
    else if (CommandType == TEXT("bind_actor_to_sequence"))
    {
        return HandleBindActorToSequence(Params);
    }
    else if (CommandType == TEXT("add_transform_track"))
    {
        return HandleAddTransformTrack(Params);
    }
    else if (CommandType == TEXT("add_keyframe"))
    {
        return HandleAddKeyframe(Params);
    }
    else if (CommandType == TEXT("set_sequence_playback_range"))
    {
        return HandleSetSequencePlaybackRange(Params);
    }
    else if (CommandType == TEXT("get_sequence_bindings"))
    {
        return HandleGetSequenceBindings(Params);
    }
    else if (CommandType == TEXT("add_camera_cut_track"))
    {
        return HandleAddCameraCutTrack(Params);
    }
    else if (CommandType == TEXT("add_float_track"))
    {
        return HandleAddFloatTrack(Params);
    }
    else if (CommandType == TEXT("add_bool_track"))
    {
        return HandleAddBoolTrack(Params);
    }
    else if (CommandType == TEXT("add_color_track"))
    {
        return HandleAddColorTrack(Params);
    }
    else if (CommandType == TEXT("add_property_track"))
    {
        return HandleAddPropertyTrack(Params);
    }
    else if (CommandType == TEXT("bind_actor_to_sequence_spawnable"))
    {
        return HandleBindActorToSequenceSpawnable(Params);
    }
    else if (CommandType == TEXT("create_cine_camera_in_sequence"))
    {
        return HandleCreateCineCameraInSequence(Params);
    }
    else if (CommandType == TEXT("set_cine_camera_properties"))
    {
        return HandleSetCineCameraProperties(Params);
    }
    else if (CommandType == TEXT("add_shot_track"))
    {
        return HandleAddShotTrack(Params);
    }
    else if (CommandType == TEXT("add_subsequence"))
    {
        return HandleAddSubsequence(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown sequencer command: %s"), *CommandType));
}

static ULevelSequence* FindLevelSequence(const FString& SequenceName)
{
    // Try direct path first
    ULevelSequence* Sequence = Cast<ULevelSequence>(StaticLoadObject(ULevelSequence::StaticClass(), nullptr, *SequenceName));
    if (Sequence) return Sequence;

    // Try /Game/ path
    FString GamePath = FString::Printf(TEXT("/Game/%s.%s"), *SequenceName, *FPaths::GetBaseFilename(SequenceName));
    Sequence = Cast<ULevelSequence>(StaticLoadObject(ULevelSequence::StaticClass(), nullptr, *GamePath));
    if (Sequence) return Sequence;

    // Search asset registry
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(ULevelSequence::StaticClass()->GetClassPathName(), AssetDataList);

    for (const FAssetData& AssetData : AssetDataList)
    {
        if (AssetData.AssetName.ToString() == SequenceName)
        {
            return Cast<ULevelSequence>(AssetData.GetAsset());
        }
    }

    return nullptr;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleCreateLevelSequence(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName;
    Params->TryGetStringField(TEXT("name"), SequenceName);
    if (SequenceName.IsEmpty())
    {
        Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    }

    if (SequenceName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name is required"));
    }

    FString PackagePath = TEXT("/Game/");
    FString FolderPath;
    if (Params->TryGetStringField(TEXT("folder"), FolderPath) && !FolderPath.IsEmpty())
    {
        PackagePath = FolderPath;
        if (!PackagePath.EndsWith(TEXT("/")))
            PackagePath += TEXT("/");
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    UFactory* Factory = NewObject<UFactory>(GetTransientPackage(), FindFirstObject<UClass>(TEXT("LevelSequenceFactoryNew"), EFindFirstObjectOptions::ExactClass));

    if (!Factory)
    {
        // Fallback: create manually
        FString PackageName = PackagePath + SequenceName;
        UPackage* Package = CreatePackage(*PackageName);
        if (!Package)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create package"));
        }

        ULevelSequence* NewSequence = NewObject<ULevelSequence>(Package, *SequenceName, RF_Public | RF_Standalone);
        if (!NewSequence)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create LevelSequence"));
        }

        NewSequence->Initialize();

        // Set default display rate
        UMovieScene* MovieScene = NewSequence->GetMovieScene();
        if (MovieScene)
        {
            double Duration = 5.0;
            Params->TryGetNumberField(TEXT("duration"), Duration);

            FFrameRate DisplayRate(30, 1);
            MovieScene->SetDisplayRate(DisplayRate);

            FFrameNumber StartFrame(0);
            FFrameNumber EndFrame = FFrameNumber(static_cast<int32>(FMath::RoundToInt(Duration * DisplayRate.AsDecimal())));
            MovieScene->SetPlaybackRange(TRange<FFrameNumber>(StartFrame, EndFrame));
        }

        FAssetRegistryModule::AssetCreated(NewSequence);
        NewSequence->MarkPackageDirty();

        TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
        ResultObj->SetBoolField(TEXT("success"), true);
        ResultObj->SetStringField(TEXT("name"), SequenceName);
        ResultObj->SetStringField(TEXT("path"), NewSequence->GetPathName());
        return ResultObj;
    }

    UObject* CreatedAsset = AssetTools.CreateAsset(SequenceName, PackagePath, ULevelSequence::StaticClass(), Factory);
    if (!CreatedAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create LevelSequence asset"));
    }

    ULevelSequence* NewSequence = Cast<ULevelSequence>(CreatedAsset);
    if (NewSequence)
    {
        UMovieScene* MovieScene = NewSequence->GetMovieScene();
        if (MovieScene)
        {
            double Duration = 5.0;
            Params->TryGetNumberField(TEXT("duration"), Duration);

            FFrameRate DisplayRate(30, 1);
            MovieScene->SetDisplayRate(DisplayRate);

            FFrameNumber StartFrame(0);
            FFrameNumber EndFrame = FFrameNumber(static_cast<int32>(FMath::RoundToInt(Duration * DisplayRate.AsDecimal())));
            MovieScene->SetPlaybackRange(TRange<FFrameNumber>(StartFrame, EndFrame));
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), SequenceName);
    ResultObj->SetStringField(TEXT("path"), CreatedAsset->GetPathName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleBindActorToSequence(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, ActorName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("actor_name"), ActorName);

    if (SequenceName.IsEmpty() || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name and actor_name are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found in sequence"));
    }

    // Find the actor in the world
    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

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

    // Create a possessable binding
    FGuid BindingGuid = MovieScene->AddPossessable(TargetActor->GetActorLabel(), TargetActor->GetClass());
    Sequence->BindPossessableObject(BindingGuid, *TargetActor, World);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetStringField(TEXT("binding_id"), BindingGuid.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddTransformTrack(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, BindingId;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("binding_id"), BindingId);

    if (SequenceName.IsEmpty() || BindingId.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name and binding_id are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    FGuid Guid;
    if (!FGuid::Parse(BindingId, Guid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid binding_id format"));
    }

    // Find the binding
    FMovieSceneBinding* Binding = nullptr;
    for (FMovieSceneBinding& B : MovieScene->GetBindings())
    {
        if (B.GetObjectGuid() == Guid)
        {
            Binding = &B;
            break;
        }
    }

    if (!Binding)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Binding not found for the given ID"));
    }

    // Add a 3D transform track
    UMovieScene3DTransformTrack* TransformTrack = MovieScene->AddTrack<UMovieScene3DTransformTrack>(Guid);
    if (!TransformTrack)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create transform track"));
    }

    // Add a section to the track
    UMovieSceneSection* Section = TransformTrack->CreateNewSection();
    if (Section)
    {
        TransformTrack->AddSection(*Section);
        Section->SetRange(MovieScene->GetPlaybackRange());
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("binding_id"), BindingId);
    ResultObj->SetStringField(TEXT("track_type"), TEXT("Transform"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddKeyframe(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, BindingId, TrackType;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("binding_id"), BindingId);
    Params->TryGetStringField(TEXT("track_type"), TrackType);

    double Time = 0.0;
    Params->TryGetNumberField(TEXT("time"), Time);

    if (SequenceName.IsEmpty() || BindingId.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name and binding_id are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    FGuid Guid;
    if (!FGuid::Parse(BindingId, Guid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid binding_id format"));
    }

    // Find transform track for this binding
    UMovieScene3DTransformTrack* TransformTrack = MovieScene->FindTrack<UMovieScene3DTransformTrack>(Guid);
    if (!TransformTrack)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Transform track not found for binding. Add a transform track first."));
    }

    if (TransformTrack->GetAllSections().Num() == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Transform track has no sections"));
    }

    UMovieScene3DTransformSection* TransformSection = Cast<UMovieScene3DTransformSection>(TransformTrack->GetAllSections()[0]);
    if (!TransformSection)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get transform section"));
    }

    // Get values from params
    const TArray<TSharedPtr<FJsonValue>>* LocationArray;
    const TArray<TSharedPtr<FJsonValue>>* RotationArray;
    const TArray<TSharedPtr<FJsonValue>>* ScaleArray;

    FVector Location(0.0, 0.0, 0.0);
    FRotator Rotation(0.0, 0.0, 0.0);
    FVector Scale(1.0, 1.0, 1.0);

    if (Params->TryGetArrayField(TEXT("location"), LocationArray) && LocationArray->Num() >= 3)
    {
        Location.X = (*LocationArray)[0]->AsNumber();
        Location.Y = (*LocationArray)[1]->AsNumber();
        Location.Z = (*LocationArray)[2]->AsNumber();
    }

    if (Params->TryGetArrayField(TEXT("rotation"), RotationArray) && RotationArray->Num() >= 3)
    {
        Rotation.Pitch = (*RotationArray)[0]->AsNumber();
        Rotation.Yaw = (*RotationArray)[1]->AsNumber();
        Rotation.Roll = (*RotationArray)[2]->AsNumber();
    }

    if (Params->TryGetArrayField(TEXT("scale"), ScaleArray) && ScaleArray->Num() >= 3)
    {
        Scale.X = (*ScaleArray)[0]->AsNumber();
        Scale.Y = (*ScaleArray)[1]->AsNumber();
        Scale.Z = (*ScaleArray)[2]->AsNumber();
    }

    FFrameRate DisplayRate = MovieScene->GetDisplayRate();
    FFrameNumber FrameNumber = FFrameNumber(static_cast<int32>(FMath::RoundToInt(Time * DisplayRate.AsDecimal())));

    // Access channels through the channel proxy
    TArrayView<FMovieSceneDoubleChannel*> DoubleChannels = TransformSection->GetChannelProxy().GetChannels<FMovieSceneDoubleChannel>();

    // Standard layout: TX, TY, TZ, RX, RY, RZ, SX, SY, SZ
    if (DoubleChannels.Num() >= 9)
    {
        DoubleChannels[0]->AddCubicKey(FrameNumber, Location.X);
        DoubleChannels[1]->AddCubicKey(FrameNumber, Location.Y);
        DoubleChannels[2]->AddCubicKey(FrameNumber, Location.Z);
        DoubleChannels[3]->AddCubicKey(FrameNumber, Rotation.Roll);
        DoubleChannels[4]->AddCubicKey(FrameNumber, Rotation.Pitch);
        DoubleChannels[5]->AddCubicKey(FrameNumber, Rotation.Yaw);
        DoubleChannels[6]->AddCubicKey(FrameNumber, Scale.X);
        DoubleChannels[7]->AddCubicKey(FrameNumber, Scale.Y);
        DoubleChannels[8]->AddCubicKey(FrameNumber, Scale.Z);
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unexpected channel count: %d (expected 9)"), DoubleChannels.Num()));
    }

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetNumberField(TEXT("time"), Time);
    ResultObj->SetNumberField(TEXT("frame"), FrameNumber.Value);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleSetSequencePlaybackRange(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);

    double StartTime = 0.0, EndTime = 5.0;
    Params->TryGetNumberField(TEXT("start_time"), StartTime);
    Params->TryGetNumberField(TEXT("end_time"), EndTime);

    if (SequenceName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name is required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    FFrameRate DisplayRate = MovieScene->GetDisplayRate();
    FFrameNumber StartFrame(static_cast<int32>(FMath::RoundToInt(StartTime * DisplayRate.AsDecimal())));
    FFrameNumber EndFrame(static_cast<int32>(FMath::RoundToInt(EndTime * DisplayRate.AsDecimal())));
    MovieScene->SetPlaybackRange(TRange<FFrameNumber>(StartFrame, EndFrame));

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetNumberField(TEXT("start_time"), StartTime);
    ResultObj->SetNumberField(TEXT("end_time"), EndTime);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleGetSequenceBindings(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);

    if (SequenceName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name is required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    TArray<TSharedPtr<FJsonValue>> BindingsArray;
    for (const FMovieSceneBinding& Binding : MovieScene->GetBindings())
    {
        TSharedPtr<FJsonObject> BindingObj = MakeShareable(new FJsonObject);
        BindingObj->SetStringField(TEXT("binding_id"), Binding.GetObjectGuid().ToString());
        BindingObj->SetStringField(TEXT("name"), Binding.GetName());

        TArray<TSharedPtr<FJsonValue>> TracksArray;
        for (UMovieSceneTrack* Track : Binding.GetTracks())
        {
            if (Track)
            {
                TSharedPtr<FJsonObject> TrackObj = MakeShareable(new FJsonObject);
                TrackObj->SetStringField(TEXT("type"), Track->GetClass()->GetName());
                TrackObj->SetNumberField(TEXT("section_count"), Track->GetAllSections().Num());
                TracksArray.Add(MakeShareable(new FJsonValueObject(TrackObj)));
            }
        }
        BindingObj->SetArrayField(TEXT("tracks"), TracksArray);

        BindingsArray.Add(MakeShareable(new FJsonValueObject(BindingObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("bindings"), BindingsArray);
    ResultObj->SetNumberField(TEXT("binding_count"), BindingsArray.Num());
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Camera cut track
// ---------------------------------------------------------------------------
TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddCameraCutTrack(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, BindingId;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("binding_id"), BindingId);

    if (SequenceName.IsEmpty() || BindingId.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name and binding_id (camera binding) are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    FGuid CameraGuid;
    if (!FGuid::Parse(BindingId, CameraGuid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid binding_id format"));
    }

    // Find or create the camera cut track (one per movie scene, not bound to a guid)
    UMovieSceneCameraCutTrack* CutTrack = Cast<UMovieSceneCameraCutTrack>(MovieScene->FindTrack(UMovieSceneCameraCutTrack::StaticClass()));
    if (!CutTrack)
    {
        CutTrack = Cast<UMovieSceneCameraCutTrack>(MovieScene->AddTrack(UMovieSceneCameraCutTrack::StaticClass()));
    }
    if (!CutTrack)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create camera cut track"));
    }

    // Determine start frame for the cut
    double Time = 0.0;
    Params->TryGetNumberField(TEXT("time"), Time);
    FFrameRate TickResolution = MovieScene->GetTickResolution();
    FFrameNumber StartFrame = TickResolution.AsFrameNumber(Time);

    FMovieSceneObjectBindingID CameraBindingID{ UE::MovieScene::FRelativeObjectBindingID(CameraGuid) };
    UMovieSceneCameraCutSection* CutSection = CutTrack->AddNewCameraCut(CameraBindingID, StartFrame);
    if (!CutSection)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add camera cut section"));
    }

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("binding_id"), BindingId);
    ResultObj->SetStringField(TEXT("track_type"), TEXT("CameraCut"));
    ResultObj->SetNumberField(TEXT("start_frame"), StartFrame.Value);
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Property track helper (float / bool / color)
// ---------------------------------------------------------------------------
namespace
{
    // Locates a binding on a movie scene by GUID. Returns true if found.
    bool FindBindingByGuid(UMovieScene* MovieScene, const FGuid& Guid)
    {
        for (const FMovieSceneBinding& B : MovieScene->GetBindings())
        {
            if (B.GetObjectGuid() == Guid)
            {
                return true;
            }
        }
        return false;
    }
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddFloatTrack(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, BindingId, PropertyName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("binding_id"), BindingId);
    Params->TryGetStringField(TEXT("property_name"), PropertyName);

    double Value = 0.0;
    Params->TryGetNumberField(TEXT("value"), Value);
    double Time = 0.0;
    Params->TryGetNumberField(TEXT("time"), Time);

    if (SequenceName.IsEmpty() || BindingId.IsEmpty() || PropertyName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name, binding_id and property_name are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    FGuid Guid;
    if (!FGuid::Parse(BindingId, Guid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid binding_id format"));
    }
    if (!FindBindingByGuid(MovieScene, Guid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Binding not found for the given ID"));
    }

    UMovieSceneFloatTrack* Track = MovieScene->AddTrack<UMovieSceneFloatTrack>(Guid);
    if (!Track)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create float track"));
    }
    Track->SetPropertyNameAndPath(*PropertyName, PropertyName);

    UMovieSceneFloatSection* Section = Cast<UMovieSceneFloatSection>(Track->CreateNewSection());
    if (!Section)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create float section"));
    }
    Track->AddSection(*Section);
    Section->SetRange(MovieScene->GetPlaybackRange());

    FFrameRate TickResolution = MovieScene->GetTickResolution();
    FFrameNumber Frame = TickResolution.AsFrameNumber(Time);
    Section->GetChannel().AddCubicKey(Frame, static_cast<float>(Value));

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("binding_id"), BindingId);
    ResultObj->SetStringField(TEXT("property_name"), PropertyName);
    ResultObj->SetStringField(TEXT("track_type"), TEXT("Float"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddBoolTrack(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, BindingId, PropertyName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("binding_id"), BindingId);
    Params->TryGetStringField(TEXT("property_name"), PropertyName);

    bool bValue = false;
    Params->TryGetBoolField(TEXT("value"), bValue);
    double Time = 0.0;
    Params->TryGetNumberField(TEXT("time"), Time);

    if (SequenceName.IsEmpty() || BindingId.IsEmpty() || PropertyName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name, binding_id and property_name are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    FGuid Guid;
    if (!FGuid::Parse(BindingId, Guid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid binding_id format"));
    }
    if (!FindBindingByGuid(MovieScene, Guid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Binding not found for the given ID"));
    }

    UMovieSceneBoolTrack* Track = MovieScene->AddTrack<UMovieSceneBoolTrack>(Guid);
    if (!Track)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create bool track"));
    }
    Track->SetPropertyNameAndPath(*PropertyName, PropertyName);

    UMovieSceneBoolSection* Section = Cast<UMovieSceneBoolSection>(Track->CreateNewSection());
    if (!Section)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create bool section"));
    }
    Track->AddSection(*Section);
    Section->SetRange(MovieScene->GetPlaybackRange());

    FFrameRate TickResolution = MovieScene->GetTickResolution();
    FFrameNumber Frame = TickResolution.AsFrameNumber(Time);
    Section->GetChannel().SetDefault(bValue);
    Section->GetChannel().GetData().AddKey(Frame, bValue);

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("binding_id"), BindingId);
    ResultObj->SetStringField(TEXT("property_name"), PropertyName);
    ResultObj->SetStringField(TEXT("track_type"), TEXT("Bool"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddColorTrack(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, BindingId, PropertyName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("binding_id"), BindingId);
    Params->TryGetStringField(TEXT("property_name"), PropertyName);

    double Time = 0.0;
    Params->TryGetNumberField(TEXT("time"), Time);

    if (SequenceName.IsEmpty() || BindingId.IsEmpty() || PropertyName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name, binding_id and property_name are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    FGuid Guid;
    if (!FGuid::Parse(BindingId, Guid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid binding_id format"));
    }
    if (!FindBindingByGuid(MovieScene, Guid))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Binding not found for the given ID"));
    }

    // Read RGBA values (default opaque white)
    float R = 1.0f, G = 1.0f, B = 1.0f, A = 1.0f;
    const TArray<TSharedPtr<FJsonValue>>* ColorArray = nullptr;
    if (Params->TryGetArrayField(TEXT("color"), ColorArray) && ColorArray->Num() >= 3)
    {
        R = static_cast<float>((*ColorArray)[0]->AsNumber());
        G = static_cast<float>((*ColorArray)[1]->AsNumber());
        B = static_cast<float>((*ColorArray)[2]->AsNumber());
        if (ColorArray->Num() >= 4)
        {
            A = static_cast<float>((*ColorArray)[3]->AsNumber());
        }
    }

    UMovieSceneColorTrack* Track = MovieScene->AddTrack<UMovieSceneColorTrack>(Guid);
    if (!Track)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create color track"));
    }
    Track->SetPropertyNameAndPath(*PropertyName, PropertyName);

    UMovieSceneColorSection* Section = Cast<UMovieSceneColorSection>(Track->CreateNewSection());
    if (!Section)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create color section"));
    }
    Track->AddSection(*Section);
    Section->SetRange(MovieScene->GetPlaybackRange());

    FFrameRate TickResolution = MovieScene->GetTickResolution();
    FFrameNumber Frame = TickResolution.AsFrameNumber(Time);
    Section->GetRedChannel().AddCubicKey(Frame, R);
    Section->GetGreenChannel().AddCubicKey(Frame, G);
    Section->GetBlueChannel().AddCubicKey(Frame, B);
    Section->GetAlphaChannel().AddCubicKey(Frame, A);

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("binding_id"), BindingId);
    ResultObj->SetStringField(TEXT("property_name"), PropertyName);
    ResultObj->SetStringField(TEXT("track_type"), TEXT("Color"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddPropertyTrack(const TSharedPtr<FJsonObject>& Params)
{
    // Dispatch to the typed handler based on track_type
    FString TrackType;
    Params->TryGetStringField(TEXT("track_type"), TrackType);
    TrackType = TrackType.ToLower();

    if (TrackType == TEXT("float"))
    {
        return HandleAddFloatTrack(Params);
    }
    if (TrackType == TEXT("bool"))
    {
        return HandleAddBoolTrack(Params);
    }
    if (TrackType == TEXT("color"))
    {
        return HandleAddColorTrack(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("track_type must be one of: float, bool, color"));
}

// ---------------------------------------------------------------------------
// Spawnable binding
// ---------------------------------------------------------------------------
TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleBindActorToSequenceSpawnable(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, ActorName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("actor_name"), ActorName);

    if (SequenceName.IsEmpty() || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name and actor_name are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found in sequence"));
    }

    if (!Sequence->AllowsSpawnableObjects())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("This sequence does not allow spawnable objects"));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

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

    // Create a spawnable template from the actor instance.
    const FName TemplateName = MakeUniqueObjectName(MovieScene, TargetActor->GetClass(), *ActorName);
    UObject* SpawnableTemplate = Sequence->MakeSpawnableTemplateFromInstance(*TargetActor, TemplateName);
    if (!SpawnableTemplate)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create spawnable template from actor"));
    }

    FGuid SpawnableGuid = MovieScene->AddSpawnable(ActorName, *SpawnableTemplate);
    if (!SpawnableGuid.IsValid())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add spawnable to movie scene"));
    }

    // Add a spawn track so the spawnable actually spawns when the sequence plays.
    UMovieSceneSpawnTrack* SpawnTrack = MovieScene->AddTrack<UMovieSceneSpawnTrack>(SpawnableGuid);
    if (SpawnTrack)
    {
        SpawnTrack->SetObjectId(SpawnableGuid);
        UMovieSceneSpawnSection* SpawnSection = Cast<UMovieSceneSpawnSection>(SpawnTrack->CreateNewSection());
        if (SpawnSection)
        {
            SpawnTrack->AddSection(*SpawnSection);
            SpawnSection->SetRange(TRange<FFrameNumber>::All());
            // Default the spawn state to "spawned" over the whole range.
            // UMovieSceneSpawnSection derives from UMovieSceneBoolSection.
            SpawnSection->GetChannel().SetDefault(true);
        }
    }

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetStringField(TEXT("binding_id"), SpawnableGuid.ToString());
    ResultObj->SetStringField(TEXT("binding_type"), TEXT("Spawnable"));
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Cine camera
// ---------------------------------------------------------------------------
TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleCreateCineCameraInSequence(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    // Optional transform
    FVector Location(0.0, 0.0, 0.0);
    FRotator Rotation(0.0, 0.0, 0.0);
    const TArray<TSharedPtr<FJsonValue>>* LocArr = nullptr;
    if (Params->TryGetArrayField(TEXT("location"), LocArr) && LocArr->Num() >= 3)
    {
        Location.X = (*LocArr)[0]->AsNumber();
        Location.Y = (*LocArr)[1]->AsNumber();
        Location.Z = (*LocArr)[2]->AsNumber();
    }
    const TArray<TSharedPtr<FJsonValue>>* RotArr = nullptr;
    if (Params->TryGetArrayField(TEXT("rotation"), RotArr) && RotArr->Num() >= 3)
    {
        Rotation.Pitch = (*RotArr)[0]->AsNumber();
        Rotation.Yaw = (*RotArr)[1]->AsNumber();
        Rotation.Roll = (*RotArr)[2]->AsNumber();
    }

    FActorSpawnParameters SpawnParams;
    ACineCameraActor* CameraActor = World->SpawnActor<ACineCameraActor>(ACineCameraActor::StaticClass(), Location, Rotation, SpawnParams);
    if (!CameraActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to spawn CineCameraActor"));
    }

    FString CameraLabel;
    if (Params->TryGetStringField(TEXT("camera_name"), CameraLabel) && !CameraLabel.IsEmpty())
    {
        CameraActor->SetActorLabel(CameraLabel);
    }

    // Apply optional camera properties up front.
    UCineCameraComponent* CineComp = CameraActor->GetCineCameraComponent();
    if (CineComp)
    {
        double FocalLength = 0.0;
        if (Params->TryGetNumberField(TEXT("focal_length"), FocalLength) && FocalLength > 0.0)
        {
            CineComp->CurrentFocalLength = static_cast<float>(FocalLength);
        }
        double Aperture = 0.0;
        if (Params->TryGetNumberField(TEXT("aperture"), Aperture) && Aperture > 0.0)
        {
            CineComp->CurrentAperture = static_cast<float>(Aperture);
        }
        double FocusDistance = 0.0;
        if (Params->TryGetNumberField(TEXT("focus_distance"), FocusDistance) && FocusDistance > 0.0)
        {
            CineComp->FocusSettings.FocusMethod = ECameraFocusMethod::Manual;
            CineComp->FocusSettings.ManualFocusDistance = static_cast<float>(FocusDistance);
        }
    }

    // Optionally bind the camera to a sequence (possessable) and add a camera cut.
    FString SequenceName;
    FString BindingIdStr;
    if (Params->TryGetStringField(TEXT("sequence_name"), SequenceName) && !SequenceName.IsEmpty())
    {
        ULevelSequence* Sequence = FindLevelSequence(SequenceName);
        if (Sequence && Sequence->GetMovieScene())
        {
            UMovieScene* MovieScene = Sequence->GetMovieScene();
            FGuid CameraGuid = MovieScene->AddPossessable(CameraActor->GetActorLabel(), CameraActor->GetClass());
            Sequence->BindPossessableObject(CameraGuid, *CameraActor, World);
            BindingIdStr = CameraGuid.ToString();

            bool bAddCut = true;
            Params->TryGetBoolField(TEXT("add_camera_cut"), bAddCut);
            if (bAddCut)
            {
                UMovieSceneCameraCutTrack* CutTrack = Cast<UMovieSceneCameraCutTrack>(MovieScene->FindTrack(UMovieSceneCameraCutTrack::StaticClass()));
                if (!CutTrack)
                {
                    CutTrack = Cast<UMovieSceneCameraCutTrack>(MovieScene->AddTrack(UMovieSceneCameraCutTrack::StaticClass()));
                }
                if (CutTrack)
                {
                    FMovieSceneObjectBindingID CameraBindingID{ UE::MovieScene::FRelativeObjectBindingID(CameraGuid) };
                    TRange<FFrameNumber> PlaybackRange = MovieScene->GetPlaybackRange();
                    FFrameNumber CutStart = PlaybackRange.HasLowerBound() ? PlaybackRange.GetLowerBoundValue() : FFrameNumber(0);
                    CutTrack->AddNewCameraCut(CameraBindingID, CutStart);
                }
            }
            Sequence->MarkPackageDirty();
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), CameraActor->GetActorLabel());
    if (!BindingIdStr.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("binding_id"), BindingIdStr);
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleSetCineCameraProperties(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    Params->TryGetStringField(TEXT("actor_name"), ActorName);
    if (ActorName.IsEmpty())
    {
        Params->TryGetStringField(TEXT("camera_name"), ActorName);
    }
    if (ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    ACineCameraActor* CameraActor = nullptr;
    for (TActorIterator<ACineCameraActor> It(World); It; ++It)
    {
        if (It->GetActorLabel() == ActorName || It->GetName() == ActorName)
        {
            CameraActor = *It;
            break;
        }
    }

    if (!CameraActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("CineCameraActor '%s' not found"), *ActorName));
    }

    UCineCameraComponent* CineComp = CameraActor->GetCineCameraComponent();
    if (!CineComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("CineCameraComponent not found on actor"));
    }

    double FocalLength = 0.0;
    if (Params->TryGetNumberField(TEXT("focal_length"), FocalLength) && FocalLength > 0.0)
    {
        CineComp->CurrentFocalLength = static_cast<float>(FocalLength);
    }
    double Aperture = 0.0;
    if (Params->TryGetNumberField(TEXT("aperture"), Aperture) && Aperture > 0.0)
    {
        CineComp->CurrentAperture = static_cast<float>(Aperture);
    }
    double FocusDistance = 0.0;
    if (Params->TryGetNumberField(TEXT("focus_distance"), FocusDistance) && FocusDistance > 0.0)
    {
        CineComp->FocusSettings.FocusMethod = ECameraFocusMethod::Manual;
        CineComp->FocusSettings.ManualFocusDistance = static_cast<float>(FocusDistance);
    }

    double SensorWidth = 0.0, SensorHeight = 0.0;
    bool bFilmbackChanged = false;
    FCameraFilmbackSettings Filmback = CineComp->Filmback;
    if (Params->TryGetNumberField(TEXT("sensor_width"), SensorWidth) && SensorWidth > 0.0)
    {
        Filmback.SensorWidth = static_cast<float>(SensorWidth);
        bFilmbackChanged = true;
    }
    if (Params->TryGetNumberField(TEXT("sensor_height"), SensorHeight) && SensorHeight > 0.0)
    {
        Filmback.SensorHeight = static_cast<float>(SensorHeight);
        bFilmbackChanged = true;
    }
    if (bFilmbackChanged)
    {
        CineComp->SetFilmback(Filmback);
    }

    CameraActor->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), CameraActor->GetActorLabel());
    ResultObj->SetNumberField(TEXT("focal_length"), CineComp->CurrentFocalLength);
    ResultObj->SetNumberField(TEXT("aperture"), CineComp->CurrentAperture);
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Shots / subsequences
// ---------------------------------------------------------------------------
TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddShotTrack(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, ShotSequenceName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("shot_sequence_name"), ShotSequenceName);

    if (SequenceName.IsEmpty() || ShotSequenceName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name and shot_sequence_name are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    ULevelSequence* ShotSequence = FindLevelSequence(ShotSequenceName);
    if (!ShotSequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Shot LevelSequence '%s' not found"), *ShotSequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    UMovieSceneCinematicShotTrack* ShotTrack = Cast<UMovieSceneCinematicShotTrack>(MovieScene->FindTrack(UMovieSceneCinematicShotTrack::StaticClass()));
    if (!ShotTrack)
    {
        ShotTrack = Cast<UMovieSceneCinematicShotTrack>(MovieScene->AddTrack(UMovieSceneCinematicShotTrack::StaticClass()));
    }
    if (!ShotTrack)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create cinematic shot track"));
    }

    double StartTime = 0.0;
    Params->TryGetNumberField(TEXT("start_time"), StartTime);
    FFrameRate TickResolution = MovieScene->GetTickResolution();
    FFrameNumber StartFrame = TickResolution.AsFrameNumber(StartTime);

    // Compute the shot duration from the shot sequence's own playback range.
    int32 Duration = 0;
    if (UMovieScene* ShotMovieScene = ShotSequence->GetMovieScene())
    {
        TRange<FFrameNumber> ShotRange = ShotMovieScene->GetPlaybackRange();
        if (ShotRange.HasLowerBound() && ShotRange.HasUpperBound())
        {
            Duration = (ShotRange.GetUpperBoundValue() - ShotRange.GetLowerBoundValue()).Value;
        }
    }
    if (Duration <= 0)
    {
        Duration = TickResolution.AsFrameNumber(1.0).Value; // 1 second fallback
    }

    UMovieSceneSubSection* Section = ShotTrack->AddSequence(ShotSequence, StartFrame, Duration);
    if (!Section)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add shot section"));
    }

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("shot_sequence"), ShotSequenceName);
    ResultObj->SetStringField(TEXT("track_type"), TEXT("CinematicShot"));
    ResultObj->SetNumberField(TEXT("start_frame"), StartFrame.Value);
    ResultObj->SetNumberField(TEXT("duration"), Duration);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPSequencerCommands::HandleAddSubsequence(const TSharedPtr<FJsonObject>& Params)
{
    FString SequenceName, SubSequenceName;
    Params->TryGetStringField(TEXT("sequence_name"), SequenceName);
    Params->TryGetStringField(TEXT("sub_sequence_name"), SubSequenceName);

    if (SequenceName.IsEmpty() || SubSequenceName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_name and sub_sequence_name are required"));
    }

    ULevelSequence* Sequence = FindLevelSequence(SequenceName);
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("LevelSequence '%s' not found"), *SequenceName));
    }

    ULevelSequence* SubSequence = FindLevelSequence(SubSequenceName);
    if (!SubSequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Sub LevelSequence '%s' not found"), *SubSequenceName));
    }

    UMovieScene* MovieScene = Sequence->GetMovieScene();
    if (!MovieScene)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieScene not found"));
    }

    UMovieSceneSubTrack* SubTrack = Cast<UMovieSceneSubTrack>(MovieScene->AddTrack(UMovieSceneSubTrack::StaticClass()));
    if (!SubTrack)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create sub track"));
    }

    double StartTime = 0.0;
    Params->TryGetNumberField(TEXT("start_time"), StartTime);
    FFrameRate TickResolution = MovieScene->GetTickResolution();
    FFrameNumber StartFrame = TickResolution.AsFrameNumber(StartTime);

    int32 Duration = 0;
    if (UMovieScene* SubMovieScene = SubSequence->GetMovieScene())
    {
        TRange<FFrameNumber> SubRange = SubMovieScene->GetPlaybackRange();
        if (SubRange.HasLowerBound() && SubRange.HasUpperBound())
        {
            Duration = (SubRange.GetUpperBoundValue() - SubRange.GetLowerBoundValue()).Value;
        }
    }
    if (Duration <= 0)
    {
        Duration = TickResolution.AsFrameNumber(1.0).Value;
    }

    UMovieSceneSubSection* Section = SubTrack->AddSequence(SubSequence, StartFrame, Duration);
    if (!Section)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add subsequence section"));
    }

    Sequence->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("sub_sequence"), SubSequenceName);
    ResultObj->SetStringField(TEXT("track_type"), TEXT("Sub"));
    ResultObj->SetNumberField(TEXT("start_frame"), StartFrame.Value);
    ResultObj->SetNumberField(TEXT("duration"), Duration);
    return ResultObj;
}
