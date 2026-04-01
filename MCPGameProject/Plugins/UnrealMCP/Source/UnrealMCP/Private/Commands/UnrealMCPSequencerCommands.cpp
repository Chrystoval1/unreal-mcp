#include "Commands/UnrealMCPSequencerCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "LevelSequence.h"
#include "LevelSequenceActor.h"
#include "MovieScene.h"
#include "MovieSceneSection.h"
#include "MovieSceneTrack.h"
#include "Tracks/MovieScene3DTransformTrack.h"
#include "Sections/MovieScene3DTransformSection.h"
#include "Channels/MovieSceneChannelProxy.h"
#include "Channels/MovieSceneDoubleChannel.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Factories/Factory.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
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
            FFrameNumber EndFrame = FFrameNumber(FMath::RoundToInt(Duration * DisplayRate.AsDecimal()));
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
            FFrameNumber EndFrame = FFrameNumber(FMath::RoundToInt(Duration * DisplayRate.AsDecimal()));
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
    FFrameNumber FrameNumber = FFrameNumber(FMath::RoundToInt(Time * DisplayRate.AsDecimal()));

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
    FFrameNumber StartFrame(FMath::RoundToInt(StartTime * DisplayRate.AsDecimal()));
    FFrameNumber EndFrame(FMath::RoundToInt(EndTime * DisplayRate.AsDecimal()));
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
