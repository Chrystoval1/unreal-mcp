#include "Commands/UnrealMCPEditorCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "Editor.h"
#include "EditorViewportClient.h"
#include "LevelEditorViewport.h"
#include "ImageUtils.h"
#include "HighResScreenshot.h"
#include "Engine/GameViewportClient.h"
#include "Misc/FileHelper.h"
#include "GameFramework/Actor.h"
#include "Engine/Selection.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/DirectionalLight.h"
#include "Engine/PointLight.h"
#include "Engine/SpotLight.h"
#include "Camera/CameraActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshSocket.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/SkeletalMeshSocket.h"
#include "EditorSubsystem.h"
#include "Subsystems/EditorActorSubsystem.h"
#include "Engine/Blueprint.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "GameFramework/WorldSettings.h"
#include "GameFramework/GameModeBase.h"
#include "AssetImportTask.h"
#include "AssetRegistry/AssetData.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Components/MeshComponent.h"
#include "EditorAssetLibrary.h"
#include "Factories/FbxImportUI.h"
#include "Factories/FbxStaticMeshImportData.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/Skeleton.h"
#include "Factories/FbxStaticMeshImportData.h"
#include "Factories/MaterialInstanceConstantFactoryNew.h"
#include "MaterialEditingLibrary.h"
#include "Materials/MaterialInstanceConstant.h"
#include "Materials/MaterialInterface.h"
#include "Misc/Paths.h"
#include "Misc/PackageName.h"
#include "Engine/Texture.h"
#include "UObject/SoftObjectPath.h"
#include "UObject/UObjectIterator.h"
// Phase 2 includes
#include "Engine/LevelStreaming.h"
#include "EditorLevelUtils.h"
#include "Materials/Material.h"
#include "Factories/MaterialFactoryNew.h"
#include "Toolkits/AssetEditorManager.h"
#include "Engine/NavigationObjectBase.h"

namespace
{
AActor* FindActorByNameExact(const FString& ActorName)
{
    if (!GWorld)
    {
        return nullptr;
    }

    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GWorld, AActor::StaticClass(), AllActors);
    for (AActor* Actor : AllActors)
    {
        if (!Actor)
        {
            continue;
        }

        if (Actor->GetName() == ActorName)
        {
            return Actor;
        }

#if WITH_EDITOR
        if (Actor->GetActorLabel() == ActorName)
        {
            return Actor;
        }
#endif
    }

    return nullptr;
}

UMeshComponent* FindMeshComponentByName(AActor* Actor, const FString& ComponentName)
{
    if (!Actor)
    {
        return nullptr;
    }

    TInlineComponentArray<UMeshComponent*> MeshComponents(Actor);
    for (UMeshComponent* MeshComponent : MeshComponents)
    {
        if (MeshComponent && MeshComponent->GetName() == ComponentName)
        {
            return MeshComponent;
        }
    }

    return nullptr;
}

UMeshComponent* FindFirstMeshComponent(AActor* Actor)
{
    if (!Actor)
    {
        return nullptr;
    }

    TInlineComponentArray<UMeshComponent*> MeshComponents(Actor);
    for (UMeshComponent* MeshComponent : MeshComponents)
    {
        if (MeshComponent)
        {
            return MeshComponent;
        }
    }

    return nullptr;
}

UClass* ResolveActorClass(const FString& ActorType, const FString& ClassPath)
{
    auto TryLoadActorClass = [](const FString& CandidatePath) -> UClass*
    {
        return CandidatePath.IsEmpty() ? nullptr : LoadClass<AActor>(nullptr, *CandidatePath);
    };

    auto NormalizeGameClassPath = [](const FString& CandidatePath) -> FString
    {
        if (!CandidatePath.StartsWith(TEXT("/Game/")) || CandidatePath.EndsWith(TEXT("_C")))
        {
            return CandidatePath;
        }

        if (CandidatePath.Contains(TEXT(".")))
        {
            return CandidatePath + TEXT("_C");
        }

        const FString AssetName = FPackageName::GetLongPackageAssetName(CandidatePath);
        return CandidatePath + TEXT(".") + AssetName + TEXT("_C");
    };

    if (!ClassPath.IsEmpty())
    {
        if (UClass* ExplicitClass = TryLoadActorClass(ClassPath))
        {
            return ExplicitClass;
        }

        if (UClass* NormalizedGameClass = TryLoadActorClass(NormalizeGameClassPath(ClassPath)))
        {
            return NormalizedGameClass;
        }
    }

    struct FActorAlias
    {
        const TCHAR* Alias;
        const TCHAR* ClassPath;
    };

    static const FActorAlias ActorAliases[] = {
        {TEXT("Actor"), TEXT("/Script/Engine.Actor")},
        {TEXT("StaticMeshActor"), TEXT("/Script/Engine.StaticMeshActor")},
        {TEXT("PointLight"), TEXT("/Script/Engine.PointLight")},
        {TEXT("SpotLight"), TEXT("/Script/Engine.SpotLight")},
        {TEXT("DirectionalLight"), TEXT("/Script/Engine.DirectionalLight")},
        {TEXT("CameraActor"), TEXT("/Script/Engine.CameraActor")},
        {TEXT("SkyLight"), TEXT("/Script/Engine.SkyLight")},
        {TEXT("ExponentialHeightFog"), TEXT("/Script/Engine.ExponentialHeightFog")},
        {TEXT("SkyAtmosphere"), TEXT("/Script/Engine.SkyAtmosphere")},
        {TEXT("DecalActor"), TEXT("/Script/Engine.DecalActor")},
        {TEXT("PostProcessVolume"), TEXT("/Script/Engine.PostProcessVolume")},
        {TEXT("CineCameraActor"), TEXT("/Script/CinematicCamera.CineCameraActor")},
    };

    if (ActorType.IsEmpty())
    {
        return AActor::StaticClass();
    }

    for (const FActorAlias& Alias : ActorAliases)
    {
        if (ActorType.Equals(Alias.Alias, ESearchCase::IgnoreCase))
        {
            if (UClass* AliasedClass = TryLoadActorClass(Alias.ClassPath))
            {
                return AliasedClass;
            }
        }
    }

    if (ActorType.StartsWith(TEXT("/Script/")) || ActorType.StartsWith(TEXT("/Game/")))
    {
        if (UClass* PathClass = TryLoadActorClass(ActorType))
        {
            return PathClass;
        }

        if (UClass* NormalizedPathClass = TryLoadActorClass(NormalizeGameClassPath(ActorType)))
        {
            return NormalizedPathClass;
        }
    }

    TArray<FString> CandidateNames;
    CandidateNames.Add(ActorType);
    if (!ActorType.StartsWith(TEXT("A")))
    {
        CandidateNames.Add(TEXT("A") + ActorType);
    }

    for (const FString& CandidateName : CandidateNames)
    {
        for (TObjectIterator<UClass> It; It; ++It)
        {
            UClass* CandidateClass = *It;
            if (CandidateClass
                && CandidateClass->IsChildOf(AActor::StaticClass())
                && CandidateClass->GetName().Equals(CandidateName, ESearchCase::IgnoreCase))
            {
                return CandidateClass;
            }
        }
    }

    return nullptr;
}
}

FUnrealMCPEditorCommands::FUnrealMCPEditorCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    // Actor manipulation commands
    if (CommandType == TEXT("get_actors_in_level"))
    {
        return HandleGetActorsInLevel(Params);
    }
    else if (CommandType == TEXT("find_actors_by_name"))
    {
        return HandleFindActorsByName(Params);
    }
    else if (CommandType == TEXT("spawn_actor") || CommandType == TEXT("create_actor"))
    {
        if (CommandType == TEXT("create_actor"))
        {
            UE_LOG(LogTemp, Warning, TEXT("'create_actor' command is deprecated and will be removed in a future version. Please use 'spawn_actor' instead."));
        }
        return HandleSpawnActor(Params);
    }
    else if (CommandType == TEXT("delete_actor"))
    {
        return HandleDeleteActor(Params);
    }
    else if (CommandType == TEXT("set_actor_transform"))
    {
        return HandleSetActorTransform(Params);
    }
    else if (CommandType == TEXT("get_actor_properties"))
    {
        return HandleGetActorProperties(Params);
    }
    else if (CommandType == TEXT("set_actor_property"))
    {
        return HandleSetActorProperty(Params);
    }
    // Blueprint actor spawning
    else if (CommandType == TEXT("spawn_blueprint_actor"))
    {
        return HandleSpawnBlueprintActor(Params);
    }
    // Editor viewport commands
    else if (CommandType == TEXT("focus_viewport"))
    {
        return HandleFocusViewport(Params);
    }
    else if (CommandType == TEXT("take_screenshot"))
    {
        return HandleTakeScreenshot(Params);
    }
    else if (CommandType == TEXT("import_asset"))
    {
        return HandleImportAsset(Params);
    }
    else if (CommandType == TEXT("list_assets"))
    {
        return HandleListAssets(Params);
    }
    else if (CommandType == TEXT("inspect_asset"))
    {
        return HandleInspectAsset(Params);
    }
    else if (CommandType == TEXT("get_available_materials"))
    {
        return HandleGetAvailableMaterials(Params);
    }
    else if (CommandType == TEXT("duplicate_asset"))
    {
        return HandleDuplicateAsset(Params);
    }
    else if (CommandType == TEXT("create_material_instance"))
    {
        return HandleCreateMaterialInstance(Params);
    }
    else if (CommandType == TEXT("set_material_instance_parameter"))
    {
        return HandleSetMaterialInstanceParameter(Params);
    }
    else if (CommandType == TEXT("apply_material_to_actor"))
    {
        return HandleApplyMaterialToActor(Params);
    }
    // World settings commands
    else if (CommandType == TEXT("set_world_settings"))
    {
        return HandleSetWorldSettings(Params);
    }
    // Phase 1: Content Browser operations
    else if (CommandType == TEXT("rename_asset"))
    {
        return HandleRenameAsset(Params);
    }
    else if (CommandType == TEXT("delete_asset"))
    {
        return HandleDeleteAsset(Params);
    }
    else if (CommandType == TEXT("save_asset"))
    {
        return HandleSaveAsset(Params);
    }
    else if (CommandType == TEXT("save_all_dirty_assets"))
    {
        return HandleSaveAllDirtyAssets(Params);
    }
    // Phase 1: Level operations
    else if (CommandType == TEXT("open_level"))
    {
        return HandleOpenLevel(Params);
    }
    else if (CommandType == TEXT("save_current_level"))
    {
        return HandleSaveCurrentLevel(Params);
    }
    else if (CommandType == TEXT("create_level"))
    {
        return HandleCreateLevel(Params);
    }
    // Phase 1: Editor/runtime control
    else if (CommandType == TEXT("start_pie"))
    {
        return HandleStartPIE(Params);
    }
    else if (CommandType == TEXT("stop_pie"))
    {
        return HandleStopPIE(Params);
    }
    else if (CommandType == TEXT("execute_console_command"))
    {
        return HandleExecuteConsoleCommand(Params);
    }
    // Phase 1: Actor labels/folders/tags
    else if (CommandType == TEXT("set_actor_label"))
    {
        return HandleSetActorLabel(Params);
    }
    else if (CommandType == TEXT("set_actor_folder"))
    {
        return HandleSetActorFolder(Params);
    }
    else if (CommandType == TEXT("set_actor_tags"))
    {
        return HandleSetActorTags(Params);
    }
    // Phase 1: Actor queries
    else if (CommandType == TEXT("find_actors_by_class"))
    {
        return HandleFindActorsByClass(Params);
    }
    else if (CommandType == TEXT("find_actors_by_tag"))
    {
        return HandleFindActorsByTag(Params);
    }
    // Phase 2: Content Browser
    else if (CommandType == TEXT("move_asset"))
    {
        return HandleMoveAsset(Params);
    }
    else if (CommandType == TEXT("create_folder"))
    {
        return HandleCreateFolder(Params);
    }
    else if (CommandType == TEXT("delete_folder"))
    {
        return HandleDeleteFolder(Params);
    }
    else if (CommandType == TEXT("reimport_asset"))
    {
        return HandleReimportAsset(Params);
    }
    // Phase 2: Actor attachment
    else if (CommandType == TEXT("attach_actor"))
    {
        return HandleAttachActor(Params);
    }
    else if (CommandType == TEXT("detach_actor"))
    {
        return HandleDetachActor(Params);
    }
    // Phase 2: Actor selection
    else if (CommandType == TEXT("select_actors"))
    {
        return HandleSelectActors(Params);
    }
    else if (CommandType == TEXT("get_selected_actors"))
    {
        return HandleGetSelectedActors(Params);
    }
    // Phase 2: Level operations
    else if (CommandType == TEXT("save_all_levels"))
    {
        return HandleSaveAllLevels(Params);
    }
    else if (CommandType == TEXT("add_sublevel"))
    {
        return HandleAddSublevel(Params);
    }
    else if (CommandType == TEXT("remove_sublevel"))
    {
        return HandleRemoveSublevel(Params);
    }
    else if (CommandType == TEXT("toggle_level_visibility"))
    {
        return HandleToggleLevelVisibility(Params);
    }
    // Phase 2: Material tools
    else if (CommandType == TEXT("create_material"))
    {
        return HandleCreateMaterial(Params);
    }
    else if (CommandType == TEXT("query_material_parameters"))
    {
        return HandleQueryMaterialParameters(Params);
    }
    else if (CommandType == TEXT("batch_apply_material"))
    {
        return HandleBatchApplyMaterial(Params);
    }
    // Phase 2: Project/runtime control
    else if (CommandType == TEXT("build_lighting"))
    {
        return HandleBuildLighting(Params);
    }
    else if (CommandType == TEXT("build_navigation"))
    {
        return HandleBuildNavigation(Params);
    }
    else if (CommandType == TEXT("open_asset_editor"))
    {
        return HandleOpenAssetEditor(Params);
    }
    else if (CommandType == TEXT("get_project_settings"))
    {
        return HandleGetProjectSettings(Params);
    }
    else if (CommandType == TEXT("list_mesh_sockets"))
    {
        return HandleListMeshSockets(Params);
    }
    else if (CommandType == TEXT("set_asset_property"))
    {
        return HandleSetAssetProperty(Params);
    }
    else if (CommandType == TEXT("create_asset"))
    {
        return HandleCreateAsset(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown editor command: %s"), *CommandType));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleListAssets(const TSharedPtr<FJsonObject>& Params)
{
    FString SearchPath = TEXT("/Game");
    Params->TryGetStringField(TEXT("search_path"), SearchPath);

    FString ClassName;
    Params->TryGetStringField(TEXT("class_name"), ClassName);

    bool bRecursive = true;
    Params->TryGetBoolField(TEXT("recursive"), bRecursive);

    bool bIncludeEngineAssets = false;
    Params->TryGetBoolField(TEXT("include_engine_assets"), bIncludeEngineAssets);

    FARFilter Filter;
    Filter.bRecursivePaths = bRecursive;

    if (!SearchPath.IsEmpty())
    {
        Filter.PackagePaths.Add(*SearchPath);
    }

    if (bIncludeEngineAssets && !SearchPath.StartsWith(TEXT("/Engine")))
    {
        Filter.PackagePaths.Add(TEXT("/Engine"));
    }

    FAssetRegistryModule& AssetRegistryModule =
        FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));

    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetDataList);

    TArray<TSharedPtr<FJsonValue>> AssetArray;
    for (const FAssetData& AssetData : AssetDataList)
    {
        const FString AssetClassName = AssetData.AssetClassPath.GetAssetName().ToString();
        if (!ClassName.IsEmpty() && !AssetClassName.Equals(ClassName, ESearchCase::IgnoreCase))
        {
            continue;
        }

        TSharedPtr<FJsonObject> AssetObject = MakeShared<FJsonObject>();
        AssetObject->SetStringField(TEXT("name"), AssetData.AssetName.ToString());
        AssetObject->SetStringField(TEXT("path"), AssetData.GetSoftObjectPath().ToString());
        AssetObject->SetStringField(TEXT("asset_path"), AssetData.PackageName.ToString());
        AssetObject->SetStringField(TEXT("package_name"), AssetData.PackageName.ToString());
        AssetObject->SetStringField(TEXT("class"), AssetClassName);
        AssetObject->SetStringField(TEXT("class_path"), AssetData.AssetClassPath.ToString());
        AssetArray.Add(MakeShared<FJsonValueObject>(AssetObject));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetArrayField(TEXT("assets"), AssetArray);
    ResultObj->SetNumberField(TEXT("count"), AssetArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleInspectAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    if (!AssetPath.Contains(TEXT(".")))
    {
        const FString AssetName = FPackageName::GetLongPackageAssetName(AssetPath);
        AssetPath = AssetPath + TEXT(".") + AssetName;
    }

    FAssetRegistryModule& AssetRegistryModule =
        FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));

    const FAssetData AssetData = AssetRegistryModule.Get().GetAssetByObjectPath(FSoftObjectPath(AssetPath));
    if (!AssetData.IsValid())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset not found: %s"), *AssetPath));
    }

    UObject* LoadedAsset = UEditorAssetLibrary::LoadAsset(AssetPath);
    if (!LoadedAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to load asset: %s"), *AssetPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("name"), AssetData.AssetName.ToString());
    ResultObj->SetStringField(TEXT("path"), AssetData.GetSoftObjectPath().ToString());
    ResultObj->SetStringField(TEXT("asset_path"), AssetData.PackageName.ToString());
    ResultObj->SetStringField(TEXT("package_name"), AssetData.PackageName.ToString());
    ResultObj->SetStringField(TEXT("class"), AssetData.AssetClassPath.GetAssetName().ToString());
    ResultObj->SetStringField(TEXT("class_path"), AssetData.AssetClassPath.ToString());
    ResultObj->SetStringField(TEXT("loaded_class"), LoadedAsset->GetClass()->GetName());

    TSharedPtr<FJsonObject> TagsObject = MakeShared<FJsonObject>();
    for (const auto& TagPair : AssetData.TagsAndValues)
    {
        TagsObject->SetStringField(TagPair.Key.ToString(), TagPair.Value.AsString());
    }
    ResultObj->SetObjectField(TEXT("tags"), TagsObject);

    TArray<FName> Dependencies;
    AssetRegistryModule.Get().GetDependencies(AssetData.PackageName, Dependencies);
    TArray<TSharedPtr<FJsonValue>> DependencyArray;
    for (const FName& Dependency : Dependencies)
    {
        DependencyArray.Add(MakeShared<FJsonValueString>(Dependency.ToString()));
    }
    ResultObj->SetArrayField(TEXT("dependencies"), DependencyArray);

    TArray<FName> Referencers;
    AssetRegistryModule.Get().GetReferencers(AssetData.PackageName, Referencers);
    TArray<TSharedPtr<FJsonValue>> ReferencerArray;
    for (const FName& Referencer : Referencers)
    {
        ReferencerArray.Add(MakeShared<FJsonValueString>(Referencer.ToString()));
    }
    ResultObj->SetArrayField(TEXT("referencers"), ReferencerArray);

    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleGetAvailableMaterials(const TSharedPtr<FJsonObject>& Params)
{
    FString SearchPath = TEXT("/Game");
    Params->TryGetStringField(TEXT("search_path"), SearchPath);

    bool bIncludeEngineMaterials = false;
    Params->TryGetBoolField(TEXT("include_engine_materials"), bIncludeEngineMaterials);

    FARFilter Filter;
    Filter.bRecursiveClasses = true;
    Filter.bRecursivePaths = true;
    Filter.ClassPaths.Add(UMaterialInterface::StaticClass()->GetClassPathName());

    if (!SearchPath.IsEmpty())
    {
        Filter.PackagePaths.Add(*SearchPath);
    }

    if (bIncludeEngineMaterials && !SearchPath.StartsWith(TEXT("/Engine")))
    {
        Filter.PackagePaths.Add(TEXT("/Engine"));
    }

    FAssetRegistryModule& AssetRegistryModule =
        FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));

    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetDataList);

    TArray<TSharedPtr<FJsonValue>> MaterialArray;
    for (const FAssetData& AssetData : AssetDataList)
    {
        TSharedPtr<FJsonObject> MaterialObject = MakeShared<FJsonObject>();
        MaterialObject->SetStringField(TEXT("name"), AssetData.AssetName.ToString());
        MaterialObject->SetStringField(TEXT("path"), AssetData.GetSoftObjectPath().ToString());
        MaterialObject->SetStringField(TEXT("asset_path"), AssetData.PackageName.ToString());
        MaterialObject->SetStringField(TEXT("class"), AssetData.AssetClassPath.ToString());
        MaterialArray.Add(MakeShared<FJsonValueObject>(MaterialObject));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetArrayField(TEXT("materials"), MaterialArray);
    ResultObj->SetNumberField(TEXT("count"), MaterialArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleDuplicateAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString SourcePath;
    if (!Params->TryGetStringField(TEXT("source_path"), SourcePath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'source_path' parameter"));
    }

    FString DestinationPath;
    if (!Params->TryGetStringField(TEXT("destination_path"), DestinationPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'destination_path' parameter"));
    }

    FString DestinationName;
    if (!Params->TryGetStringField(TEXT("destination_name"), DestinationName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'destination_name' parameter"));
    }

    if (!UEditorAssetLibrary::DoesAssetExist(SourcePath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Source asset not found: %s"), *SourcePath));
    }

    UEditorAssetLibrary::MakeDirectory(DestinationPath);
    const FString DestinationAssetPath = DestinationPath + TEXT("/") + DestinationName;

    if (!UEditorAssetLibrary::DuplicateAsset(SourcePath, DestinationAssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to duplicate asset to: %s"), *DestinationAssetPath));
    }

    UEditorAssetLibrary::SaveAsset(DestinationAssetPath, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("source_path"), SourcePath);
    ResultObj->SetStringField(TEXT("asset_path"), DestinationAssetPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateMaterialInstance(const TSharedPtr<FJsonObject>& Params)
{
    FString SourceMaterialPath;
    if (!Params->TryGetStringField(TEXT("source_material_path"), SourceMaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'source_material_path' parameter"));
    }

    FString DestinationPath;
    if (!Params->TryGetStringField(TEXT("destination_path"), DestinationPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'destination_path' parameter"));
    }

    FString DestinationName;
    if (!Params->TryGetStringField(TEXT("destination_name"), DestinationName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'destination_name' parameter"));
    }

    UObject* ParentAsset = UEditorAssetLibrary::LoadAsset(SourceMaterialPath);
    UMaterialInterface* ParentMaterial = Cast<UMaterialInterface>(ParentAsset);
    if (!ParentMaterial)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a material interface: %s"), *SourceMaterialPath));
    }

    UEditorAssetLibrary::MakeDirectory(DestinationPath);

    UMaterialInstanceConstantFactoryNew* Factory = NewObject<UMaterialInstanceConstantFactoryNew>();
    Factory->InitialParent = ParentMaterial;

    FAssetToolsModule& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools"));
    UObject* CreatedAsset = AssetToolsModule.Get().CreateAsset(
        DestinationName,
        DestinationPath,
        UMaterialInstanceConstant::StaticClass(),
        Factory);

    UMaterialInstanceConstant* MaterialInstance = Cast<UMaterialInstanceConstant>(CreatedAsset);
    if (!MaterialInstance)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create material instance"));
    }

    const FString AssetPath = DestinationPath + TEXT("/") + DestinationName;
    UEditorAssetLibrary::SaveAsset(AssetPath, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("material_instance_path"), MaterialInstance->GetPathName());
    ResultObj->SetStringField(TEXT("parent_material_path"), SourceMaterialPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetMaterialInstanceParameter(const TSharedPtr<FJsonObject>& Params)
{
    FString MaterialInstancePath;
    if (!Params->TryGetStringField(TEXT("material_instance_path"), MaterialInstancePath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_instance_path' parameter"));
    }

    FString ParameterName;
    if (!Params->TryGetStringField(TEXT("parameter_name"), ParameterName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'parameter_name' parameter"));
    }

    FString ParameterType;
    if (!Params->TryGetStringField(TEXT("parameter_type"), ParameterType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'parameter_type' parameter"));
    }

    UObject* MaterialAsset = UEditorAssetLibrary::LoadAsset(MaterialInstancePath);
    UMaterialInstanceConstant* MaterialInstance = Cast<UMaterialInstanceConstant>(MaterialAsset);
    if (!MaterialInstance)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a material instance constant: %s"), *MaterialInstancePath));
    }

    const FName ParamFName(*ParameterName);
    const FString LowerType = ParameterType.ToLower();

    if (LowerType == TEXT("scalar"))
    {
        double ScalarValue = 0.0;
        if (!Params->TryGetNumberField(TEXT("value"), ScalarValue))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing numeric 'value' for scalar parameter"));
        }

        UMaterialEditingLibrary::SetMaterialInstanceScalarParameterValue(MaterialInstance, ParamFName, (float)ScalarValue);
    }
    else if (LowerType == TEXT("vector") || LowerType == TEXT("color"))
    {
        const TArray<TSharedPtr<FJsonValue>>* ColorArray = nullptr;
        if (!Params->TryGetArrayField(TEXT("value"), ColorArray) || ColorArray->Num() < 3)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Vector parameter 'value' must be an array of 3 or 4 numbers"));
        }

        const float R = (float)(*ColorArray)[0]->AsNumber();
        const float G = (float)(*ColorArray)[1]->AsNumber();
        const float B = (float)(*ColorArray)[2]->AsNumber();
        const float A = ColorArray->Num() > 3 ? (float)(*ColorArray)[3]->AsNumber() : 1.0f;

        UMaterialEditingLibrary::SetMaterialInstanceVectorParameterValue(MaterialInstance, ParamFName, FLinearColor(R, G, B, A));
    }
    else if (LowerType == TEXT("texture"))
    {
        FString TexturePath;
        if (!Params->TryGetStringField(TEXT("texture_path"), TexturePath))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'texture_path' for texture parameter"));
        }

        UObject* TextureAsset = UEditorAssetLibrary::LoadAsset(TexturePath);
        UTexture* Texture = Cast<UTexture>(TextureAsset);
        if (!Texture)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Asset is not a texture: %s"), *TexturePath));
        }

        UMaterialEditingLibrary::SetMaterialInstanceTextureParameterValue(MaterialInstance, ParamFName, Texture);
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("parameter_type must be one of: scalar, vector, texture"));
    }

    MaterialInstance->PostEditChange();
    MaterialInstance->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(MaterialInstance, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("material_instance_path"), MaterialInstancePath);
    ResultObj->SetStringField(TEXT("parameter_name"), ParameterName);
    ResultObj->SetStringField(TEXT("parameter_type"), LowerType);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleApplyMaterialToActor(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_name' parameter"));
    }

    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_path' parameter"));
    }

    int32 MaterialSlot = 0;
    Params->TryGetNumberField(TEXT("material_slot"), MaterialSlot);

    FString ComponentName;
    Params->TryGetStringField(TEXT("component_name"), ComponentName);

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    UObject* MaterialAsset = UEditorAssetLibrary::LoadAsset(MaterialPath);
    UMaterialInterface* Material = Cast<UMaterialInterface>(MaterialAsset);
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a material interface: %s"), *MaterialPath));
    }

    UMeshComponent* MeshComponent = ComponentName.IsEmpty()
        ? FindFirstMeshComponent(Actor)
        : FindMeshComponentByName(Actor, ComponentName);

    if (!MeshComponent)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No matching mesh component found on actor"));
    }

    MeshComponent->Modify();
    MeshComponent->SetMaterial(MaterialSlot, Material);
    MeshComponent->MarkRenderStateDirty();
    Actor->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor_name"), ActorName);
    ResultObj->SetStringField(TEXT("component_name"), MeshComponent->GetName());
    ResultObj->SetStringField(TEXT("material_path"), MaterialPath);
    ResultObj->SetNumberField(TEXT("material_slot"), MaterialSlot);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleImportAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString SourceFilename;
    if (!Params->TryGetStringField(TEXT("source_filename"), SourceFilename))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'source_filename' parameter"));
    }

    FString DestinationPath = TEXT("/Game/Imported");
    Params->TryGetStringField(TEXT("destination_path"), DestinationPath);

    FString DestinationName;
    Params->TryGetStringField(TEXT("destination_name"), DestinationName);

    bool bReplaceExisting = true;
    Params->TryGetBoolField(TEXT("replace_existing"), bReplaceExisting);

    if (!FPaths::FileExists(SourceFilename))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Source file does not exist: %s"), *SourceFilename));
    }

    if (!DestinationPath.StartsWith(TEXT("/Game")))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("destination_path must start with /Game"));
    }

    UEditorAssetLibrary::MakeDirectory(DestinationPath);

    UAssetImportTask* ImportTask = NewObject<UAssetImportTask>();
    ImportTask->Filename = SourceFilename;
    ImportTask->DestinationPath = DestinationPath;
    ImportTask->bAutomated = true;
    ImportTask->bSave = true;
    ImportTask->bReplaceExisting = bReplaceExisting;
    ImportTask->bReplaceExistingSettings = bReplaceExisting;

    if (!DestinationName.IsEmpty())
    {
        ImportTask->DestinationName = DestinationName;
    }

    const FString FileExtension = FPaths::GetExtension(SourceFilename).ToLower();
    if (FileExtension == TEXT("fbx"))
    {
        // Determine import type: "static_mesh" (default), "skeletal_mesh", "animation"
        FString ImportTypeStr = TEXT("static_mesh");
        Params->TryGetStringField(TEXT("import_type"), ImportTypeStr);
        ImportTypeStr = ImportTypeStr.ToLower();

        UFbxImportUI* FbxImportOptions = NewObject<UFbxImportUI>();
        FbxImportOptions->bAutomatedImportShouldDetectType = false;

        bool bImportMaterials = true;
        Params->TryGetBoolField(TEXT("import_materials"), bImportMaterials);
        FbxImportOptions->bImportMaterials = bImportMaterials;

        bool bImportTextures = true;
        Params->TryGetBoolField(TEXT("import_textures"), bImportTextures);
        FbxImportOptions->bImportTextures = bImportTextures;

        if (ImportTypeStr == TEXT("skeletal_mesh"))
        {
            FbxImportOptions->MeshTypeToImport = FBXIT_SkeletalMesh;
            FbxImportOptions->bImportMesh = true;
            FbxImportOptions->bImportAsSkeletal = true;
            FbxImportOptions->bImportAnimations = false;
            FbxImportOptions->bCreatePhysicsAsset = true;

            bool bCreatePhysicsAsset = true;
            if (Params->TryGetBoolField(TEXT("create_physics_asset"), bCreatePhysicsAsset))
            {
                FbxImportOptions->bCreatePhysicsAsset = bCreatePhysicsAsset;
            }

            // Optional skeleton reference
            FString SkeletonPath;
            if (Params->TryGetStringField(TEXT("skeleton"), SkeletonPath) && !SkeletonPath.IsEmpty())
            {
                FbxImportOptions->Skeleton = LoadObject<USkeleton>(nullptr, *SkeletonPath);
            }
        }
        else if (ImportTypeStr == TEXT("animation"))
        {
            FbxImportOptions->MeshTypeToImport = FBXIT_Animation;
            FbxImportOptions->bImportMesh = false;
            FbxImportOptions->bImportAsSkeletal = false;
            FbxImportOptions->bImportAnimations = true;
            FbxImportOptions->bCreatePhysicsAsset = false;

            FString SkeletonPath;
            if (Params->TryGetStringField(TEXT("skeleton"), SkeletonPath) && !SkeletonPath.IsEmpty())
            {
                FbxImportOptions->Skeleton = LoadObject<USkeleton>(nullptr, *SkeletonPath);
            }
            else
            {
                return FUnrealMCPCommonUtils::CreateErrorResponse(
                    TEXT("Animation import requires a 'skeleton' parameter (asset path to USkeleton)"));
            }
        }
        else
        {
            FbxImportOptions->MeshTypeToImport = FBXIT_StaticMesh;
            FbxImportOptions->bImportMesh = true;
            FbxImportOptions->bImportAsSkeletal = false;
            FbxImportOptions->bImportAnimations = false;
            FbxImportOptions->bCreatePhysicsAsset = false;

            if (FbxImportOptions->StaticMeshImportData)
            {
                FbxImportOptions->StaticMeshImportData->bCombineMeshes = true;
                FbxImportOptions->StaticMeshImportData->bAutoGenerateCollision = false;

                bool bCombineMeshes = true;
                if (Params->TryGetBoolField(TEXT("combine_meshes"), bCombineMeshes))
                {
                    FbxImportOptions->StaticMeshImportData->bCombineMeshes = bCombineMeshes;
                }
                bool bGenerateCollision = false;
                if (Params->TryGetBoolField(TEXT("generate_collision"), bGenerateCollision))
                {
                    FbxImportOptions->StaticMeshImportData->bAutoGenerateCollision = bGenerateCollision;
                }
            }
        }

        ImportTask->Options = FbxImportOptions;
    }

    FAssetToolsModule& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools"));
    TArray<UAssetImportTask*> Tasks;
    Tasks.Add(ImportTask);
    AssetToolsModule.Get().ImportAssetTasks(Tasks);

    TArray<TSharedPtr<FJsonValue>> ImportedPaths;
    for (const FString& ImportedObjectPath : ImportTask->ImportedObjectPaths)
    {
        ImportedPaths.Add(MakeShared<FJsonValueString>(ImportedObjectPath));
    }

    if (ImportedPaths.Num() == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Import finished but no assets were reported as imported"));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("source_filename"), SourceFilename);
    ResultObj->SetStringField(TEXT("destination_path"), DestinationPath);
    ResultObj->SetArrayField(TEXT("imported_object_paths"), ImportedPaths);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleGetActorsInLevel(const TSharedPtr<FJsonObject>& Params)
{
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GWorld, AActor::StaticClass(), AllActors);
    
    TArray<TSharedPtr<FJsonValue>> ActorArray;
    for (AActor* Actor : AllActors)
    {
        if (Actor)
        {
            ActorArray.Add(FUnrealMCPCommonUtils::ActorToJson(Actor));
        }
    }
    
    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetArrayField(TEXT("actors"), ActorArray);
    
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFindActorsByName(const TSharedPtr<FJsonObject>& Params)
{
    FString Pattern;
    if (!Params->TryGetStringField(TEXT("pattern"), Pattern))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'pattern' parameter"));
    }
    
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GWorld, AActor::StaticClass(), AllActors);
    
    TArray<TSharedPtr<FJsonValue>> MatchingActors;
    for (AActor* Actor : AllActors)
    {
        if (Actor && Actor->GetName().Contains(Pattern))
        {
            MatchingActors.Add(FUnrealMCPCommonUtils::ActorToJson(Actor));
        }
    }
    
    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetArrayField(TEXT("actors"), MatchingActors);
    
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSpawnActor(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString ActorType;
    if (!Params->TryGetStringField(TEXT("type"), ActorType))
    {
        ActorType = TEXT("Actor");
    }

    FString ClassPath;
    Params->TryGetStringField(TEXT("class_path"), ClassPath);

    // Get actor name (required parameter)
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    // Get optional transform parameters
    FVector Location(0.0f, 0.0f, 0.0f);
    FRotator Rotation(0.0f, 0.0f, 0.0f);
    FVector Scale(1.0f, 1.0f, 1.0f);

    if (Params->HasField(TEXT("location")))
    {
        Location = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("location"));
    }
    if (Params->HasField(TEXT("rotation")))
    {
        Rotation = FUnrealMCPCommonUtils::GetRotatorFromJson(Params, TEXT("rotation"));
    }
    if (Params->HasField(TEXT("scale")))
    {
        Scale = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("scale"));
    }

    // Create the actor based on type
    AActor* NewActor = nullptr;
    UWorld* World = GEditor->GetEditorWorldContext().World();

    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get editor world"));
    }

    // Check if an actor with this name already exists
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(World, AActor::StaticClass(), AllActors);
    for (AActor* Actor : AllActors)
    {
        if (Actor && Actor->GetName() == ActorName)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor with name '%s' already exists"), *ActorName));
        }
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.Name = *ActorName;

    // Read optional static_mesh parameter (defaults to Cube for StaticMeshActor)
    FString StaticMeshPath;
    if (!Params->TryGetStringField(TEXT("static_mesh"), StaticMeshPath))
    {
        StaticMeshPath = TEXT("/Engine/BasicShapes/Cube.Cube");
    }

    UClass* ResolvedActorClass = ResolveActorClass(ActorType, ClassPath);
    if (!ResolvedActorClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Unknown actor type or class path: type='%s', class_path='%s'"), *ActorType, *ClassPath));
    }

    if (ResolvedActorClass->IsChildOf(AStaticMeshActor::StaticClass()))
    {
        NewActor = World->SpawnActor<AActor>(ResolvedActorClass, Location, Rotation, SpawnParams);
        if (NewActor)
        {
            AStaticMeshActor* MeshActor = Cast<AStaticMeshActor>(NewActor);
            if (MeshActor && MeshActor->GetStaticMeshComponent())
            {
                UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *StaticMeshPath);
                if (Mesh)
                {
                    MeshActor->GetStaticMeshComponent()->SetStaticMesh(Mesh);
                }
            }
        }
    }
    else
    {
        NewActor = World->SpawnActor<AActor>(ResolvedActorClass, Location, Rotation, SpawnParams);
    }

    if (NewActor)
    {
        // Set scale (since SpawnActor only takes location and rotation)
        FTransform Transform = NewActor->GetTransform();
        Transform.SetScale3D(Scale);
        NewActor->SetActorTransform(Transform);

        // Return the created actor's details
        return FUnrealMCPCommonUtils::ActorToJsonObject(NewActor, true);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create actor"));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleDeleteActor(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GWorld, AActor::StaticClass(), AllActors);
    
    for (AActor* Actor : AllActors)
    {
        if (Actor && Actor->GetName() == ActorName)
        {
            // Store actor info before deletion for the response
            TSharedPtr<FJsonObject> ActorInfo = FUnrealMCPCommonUtils::ActorToJsonObject(Actor);
            
            // Delete the actor
            Actor->Destroy();
            
            TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
            ResultObj->SetObjectField(TEXT("deleted_actor"), ActorInfo);
            return ResultObj;
        }
    }
    
    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor not found: %s"), *ActorName));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetActorTransform(const TSharedPtr<FJsonObject>& Params)
{
    // Get actor name
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    // Find the actor
    AActor* TargetActor = nullptr;
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GWorld, AActor::StaticClass(), AllActors);
    
    for (AActor* Actor : AllActors)
    {
        if (Actor && Actor->GetName() == ActorName)
        {
            TargetActor = Actor;
            break;
        }
    }

    if (!TargetActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    // Get transform parameters
    FTransform NewTransform = TargetActor->GetTransform();

    if (Params->HasField(TEXT("location")))
    {
        NewTransform.SetLocation(FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("location")));
    }
    if (Params->HasField(TEXT("rotation")))
    {
        NewTransform.SetRotation(FQuat(FUnrealMCPCommonUtils::GetRotatorFromJson(Params, TEXT("rotation"))));
    }
    if (Params->HasField(TEXT("scale")))
    {
        NewTransform.SetScale3D(FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("scale")));
    }

    // Set the new transform
    TargetActor->SetActorTransform(NewTransform);

    // Return updated actor info
    return FUnrealMCPCommonUtils::ActorToJsonObject(TargetActor, true);
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleGetActorProperties(const TSharedPtr<FJsonObject>& Params)
{
    // Get actor name
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    // Find the actor
    AActor* TargetActor = nullptr;
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GWorld, AActor::StaticClass(), AllActors);
    
    for (AActor* Actor : AllActors)
    {
        if (Actor && Actor->GetName() == ActorName)
        {
            TargetActor = Actor;
            break;
        }
    }

    if (!TargetActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    // Always return detailed properties for this command
    return FUnrealMCPCommonUtils::ActorToJsonObject(TargetActor, true);
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetActorProperty(const TSharedPtr<FJsonObject>& Params)
{
    // Get actor name
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    // Find the actor
    AActor* TargetActor = nullptr;
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GWorld, AActor::StaticClass(), AllActors);
    
    for (AActor* Actor : AllActors)
    {
        if (Actor && Actor->GetName() == ActorName)
        {
            TargetActor = Actor;
            break;
        }
    }

    if (!TargetActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    // Get property name
    FString PropertyName;
    if (!Params->TryGetStringField(TEXT("property_name"), PropertyName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_name' parameter"));
    }

    // Get property value
    if (!Params->HasField(TEXT("property_value")))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_value' parameter"));
    }
    
    TSharedPtr<FJsonValue> PropertyValue = Params->Values.FindRef(TEXT("property_value"));
    
    // Set the property using our utility function
    FString ErrorMessage;
    if (FUnrealMCPCommonUtils::SetObjectProperty(TargetActor, PropertyName, PropertyValue, ErrorMessage))
    {
        // Property set successfully
        TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
        ResultObj->SetStringField(TEXT("actor"), ActorName);
        ResultObj->SetStringField(TEXT("property"), PropertyName);
        ResultObj->SetBoolField(TEXT("success"), true);
        
        // Also include the full actor details
        ResultObj->SetObjectField(TEXT("actor_details"), FUnrealMCPCommonUtils::ActorToJsonObject(TargetActor, true));
        return ResultObj;
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(ErrorMessage);
    }
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSpawnBlueprintActor(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_name' parameter"));
    }

    // Find the blueprint
    if (BlueprintName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint name is empty"));
    }

    FString Root      = TEXT("/Game/Blueprints/");
    FString AssetPath = Root + BlueprintName;

    if (!FPackageName::DoesPackageExist(AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found – it must reside under /Game/Blueprints"), *BlueprintName));
    }

    UBlueprint* Blueprint = LoadObject<UBlueprint>(nullptr, *AssetPath);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Get transform parameters
    FVector Location(0.0f, 0.0f, 0.0f);
    FRotator Rotation(0.0f, 0.0f, 0.0f);
    FVector Scale(1.0f, 1.0f, 1.0f);

    if (Params->HasField(TEXT("location")))
    {
        Location = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("location"));
    }
    if (Params->HasField(TEXT("rotation")))
    {
        Rotation = FUnrealMCPCommonUtils::GetRotatorFromJson(Params, TEXT("rotation"));
    }
    if (Params->HasField(TEXT("scale")))
    {
        Scale = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("scale"));
    }

    // Spawn the actor
    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get editor world"));
    }

    FTransform SpawnTransform;
    SpawnTransform.SetLocation(Location);
    SpawnTransform.SetRotation(FQuat(Rotation));
    SpawnTransform.SetScale3D(Scale);

    FActorSpawnParameters SpawnParams;
    SpawnParams.Name = *ActorName;

    AActor* NewActor = World->SpawnActor<AActor>(Blueprint->GeneratedClass, SpawnTransform, SpawnParams);
    if (NewActor)
    {
        return FUnrealMCPCommonUtils::ActorToJsonObject(NewActor, true);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to spawn blueprint actor"));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFocusViewport(const TSharedPtr<FJsonObject>& Params)
{
    // Get target actor name if provided
    FString TargetActorName;
    bool HasTargetActor = Params->TryGetStringField(TEXT("target"), TargetActorName);

    // Get location if provided
    FVector Location(0.0f, 0.0f, 0.0f);
    bool HasLocation = false;
    if (Params->HasField(TEXT("location")))
    {
        Location = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("location"));
        HasLocation = true;
    }

    // Get distance
    float Distance = 1000.0f;
    if (Params->HasField(TEXT("distance")))
    {
        Distance = Params->GetNumberField(TEXT("distance"));
    }

    // Get orientation if provided
    FRotator Orientation(0.0f, 0.0f, 0.0f);
    bool HasOrientation = false;
    if (Params->HasField(TEXT("orientation")))
    {
        Orientation = FUnrealMCPCommonUtils::GetRotatorFromJson(Params, TEXT("orientation"));
        HasOrientation = true;
    }

    FLevelEditorViewportClient* ViewportClient = GCurrentLevelEditingViewportClient;
    if (!ViewportClient && GEditor && GEditor->GetActiveViewport())
    {
        ViewportClient = static_cast<FLevelEditorViewportClient*>(GEditor->GetActiveViewport()->GetClient());
    }

    if (!ViewportClient)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get active viewport"));
    }

    // If we have a target actor, focus on it
    if (HasTargetActor)
    {
        // Find the actor
        AActor* TargetActor = FindActorByNameExact(TargetActorName);

        if (!TargetActor)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor not found: %s"), *TargetActorName));
        }

        FVector BoundsOrigin = TargetActor->GetActorLocation();
        FVector BoundsExtent(0.0f);
        TargetActor->GetActorBounds(false, BoundsOrigin, BoundsExtent);
        Location = BoundsOrigin;
        HasLocation = true;
    }

    if (HasLocation)
    {
        const FRotator ViewRotation = HasOrientation ? Orientation : ViewportClient->GetViewRotation();
        ViewportClient->SetViewLocation(Location - ViewRotation.Vector() * Distance);
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Either 'target' or 'location' must be provided"));
    }

    // Set orientation if provided
    if (HasOrientation)
    {
        ViewportClient->SetViewRotation(Orientation);
    }

    // Force viewport to redraw
    ViewportClient->Invalidate();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleTakeScreenshot(const TSharedPtr<FJsonObject>& Params)
{
    // Get file path parameter
    FString FilePath;
    if (!Params->TryGetStringField(TEXT("filepath"), FilePath)
        && !Params->TryGetStringField(TEXT("filename"), FilePath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'filepath' parameter"));
    }
    
    // Ensure the file path has a proper extension
    if (!FilePath.EndsWith(TEXT(".png")))
    {
        FilePath += TEXT(".png");
    }

    if (FPaths::IsRelative(FilePath))
    {
        FilePath = FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir() / TEXT("Screenshots") / FilePath);
    }

    // Get the active viewport
    if (GEditor && GEditor->GetActiveViewport())
    {
        FViewport* Viewport = GEditor->GetActiveViewport();
        TArray<FColor> Bitmap;
        FIntRect ViewportRect(0, 0, Viewport->GetSizeXY().X, Viewport->GetSizeXY().Y);
        
        if (Viewport->ReadPixels(Bitmap, FReadSurfaceDataFlags(), ViewportRect))
        {
            TArray<uint8> CompressedBitmap;
            FImageUtils::CompressImageArray(Viewport->GetSizeXY().X, Viewport->GetSizeXY().Y, Bitmap, CompressedBitmap);
            
            if (FFileHelper::SaveArrayToFile(CompressedBitmap, *FilePath))
            {
                TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
                ResultObj->SetStringField(TEXT("filepath"), FilePath);
                return ResultObj;
            }
        }
    }
    
    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to take screenshot"));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetWorldSettings(const TSharedPtr<FJsonObject>& Params)
{
    FString GameModeOverride;
    if (!Params->TryGetStringField(TEXT("game_mode_override"), GameModeOverride))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'game_mode_override' parameter"));
    }

    // Get the current editor world
    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get editor world"));
    }

    AWorldSettings* WorldSettings = World->GetWorldSettings();
    if (!WorldSettings)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get world settings"));
    }

    // Build the Blueprint path: /Game/Blueprints/<name>.<name>_C
    FString BlueprintPath = FString::Printf(TEXT("/Game/Blueprints/%s.%s_C"), *GameModeOverride, *GameModeOverride);

    UClass* GameModeClass = LoadClass<AGameModeBase>(nullptr, *BlueprintPath);
    if (!GameModeClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to load GameMode class from: %s"), *BlueprintPath));
    }

    WorldSettings->DefaultGameMode = GameModeClass;

    // Mark the level as dirty so it can be saved
    World->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Set DefaultGameMode to %s"), *GameModeOverride));
    ResultObj->SetStringField(TEXT("game_mode_class"), *GameModeClass->GetName());
    return ResultObj;
}

// =====================================================================
// Phase 1: Content Browser operations
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleRenameAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath, NewName;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("new_name"), NewName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'new_name' parameter"));
    }

    FString PackagePath = FPackageName::GetLongPackagePath(AssetPath);
    FString NewPath = PackagePath / NewName;

    if (!UEditorAssetLibrary::RenameAsset(AssetPath, NewPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to rename asset '%s' to '%s'"), *AssetPath, *NewName));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Renamed asset to '%s'"), *NewPath));
    ResultObj->SetStringField(TEXT("new_path"), NewPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleDeleteAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    if (!UEditorAssetLibrary::DeleteAsset(AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to delete asset '%s'"), *AssetPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Deleted asset '%s'"), *AssetPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSaveAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    if (!UEditorAssetLibrary::SaveAsset(AssetPath, false))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to save asset '%s'"), *AssetPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Saved asset '%s'"), *AssetPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSaveAllDirtyAssets(const TSharedPtr<FJsonObject>& Params)
{
    bool bPromptUserToSave = false;
    bool bSaveMapPackages = true;
    bool bSaveContentPackages = true;
    FEditorFileUtils::SaveDirtyPackages(bPromptUserToSave, bSaveMapPackages, bSaveContentPackages);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Saved all dirty assets"));
    return ResultObj;
}

// =====================================================================
// Phase 1: Level operations
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleOpenLevel(const TSharedPtr<FJsonObject>& Params)
{
    FString LevelPath;
    if (!Params->TryGetStringField(TEXT("level_path"), LevelPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'level_path' parameter"));
    }

    if (!FPackageName::DoesPackageExist(LevelPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Level '%s' does not exist"), *LevelPath));
    }

    FString MapFileName;
    if (!FPackageName::TryConvertLongPackageNameToFilename(LevelPath, MapFileName, FPackageName::GetMapPackageExtension()))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Cannot resolve level path '%s'"), *LevelPath));
    }

    FEditorFileUtils::LoadMap(MapFileName, false, true);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Opened level '%s'"), *LevelPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSaveCurrentLevel(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FEditorFileUtils::SaveCurrentLevel();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Saved current level"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateLevel(const TSharedPtr<FJsonObject>& Params)
{
    FString LevelPath;
    if (!Params->TryGetStringField(TEXT("level_path"), LevelPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'level_path' parameter"));
    }

    FString TemplatePath;
    Params->TryGetStringField(TEXT("template"), TemplatePath);

    // Create a new map
    UWorld* NewWorld = nullptr;
    if (TemplatePath.IsEmpty())
    {
        NewWorld = GEditor->NewMap();
    }
    else
    {
        FString TemplateFileName;
        if (FPackageName::TryConvertLongPackageNameToFilename(TemplatePath, TemplateFileName, FPackageName::GetMapPackageExtension()))
        {
            FEditorFileUtils::LoadMap(TemplateFileName, false, true);
            NewWorld = GEditor->GetEditorWorldContext().World();
        }
    }

    if (!NewWorld)
    {
        NewWorld = GEditor->GetEditorWorldContext().World();
    }

    if (!NewWorld)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create new level"));
    }

    // Save the new level to the specified path
    FString MapFileName;
    if (FPackageName::TryConvertLongPackageNameToFilename(LevelPath, MapFileName, FPackageName::GetMapPackageExtension()))
    {
        FEditorFileUtils::SaveLevel(NewWorld->PersistentLevel, MapFileName);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Created level '%s'"), *LevelPath));
    return ResultObj;
}

// =====================================================================
// Phase 1: Editor/runtime control
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleStartPIE(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("GEditor is not available"));
    }

    if (GEditor->PlayWorld)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("PIE session is already running"));
    }

    FRequestPlaySessionParams RequestParams;
    GEditor->RequestPlaySession(RequestParams);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Started Play-In-Editor session"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleStopPIE(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("GEditor is not available"));
    }

    if (!GEditor->PlayWorld)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No PIE session is running"));
    }

    GEditor->RequestEndPlayMap();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Stopped Play-In-Editor session"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleExecuteConsoleCommand(const TSharedPtr<FJsonObject>& Params)
{
    FString Command;
    if (!Params->TryGetStringField(TEXT("command"), Command))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'command' parameter"));
    }

    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    GEditor->Exec(World, *Command, *GLog);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Executed console command: %s"), *Command));
    return ResultObj;
}

// =====================================================================
// Phase 1: Actor labels, folders, tags
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetActorLabel(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName, Label;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("label"), Label))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'label' parameter"));
    }

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

#if WITH_EDITOR
    Actor->SetActorLabel(Label);
#endif

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Set label to '%s' on actor '%s'"), *Label, *ActorName));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetActorFolder(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName, FolderPath;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("folder_path"), FolderPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'folder_path' parameter"));
    }

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

    Actor->SetFolderPath(FName(*FolderPath));

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Set folder to '%s' on actor '%s'"), *FolderPath, *ActorName));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetActorTags(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    const TArray<TSharedPtr<FJsonValue>>* TagsArray = nullptr;
    if (!Params->TryGetArrayField(TEXT("tags"), TagsArray))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'tags' parameter"));
    }

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

    Actor->Tags.Empty();
    for (const TSharedPtr<FJsonValue>& TagValue : *TagsArray)
    {
        FString Tag;
        if (TagValue->TryGetString(Tag))
        {
            Actor->Tags.Add(FName(*Tag));
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Set %d tags on actor '%s'"), Actor->Tags.Num(), *ActorName));
    return ResultObj;
}

// =====================================================================
// Phase 1: Actor queries
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFindActorsByClass(const TSharedPtr<FJsonObject>& Params)
{
    FString ClassName;
    if (!Params->TryGetStringField(TEXT("class_name"), ClassName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'class_name' parameter"));
    }

    if (!GWorld)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No world available"));
    }

    TArray<TSharedPtr<FJsonValue>> ActorArray;
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GWorld, AActor::StaticClass(), AllActors);

    for (AActor* Actor : AllActors)
    {
        if (!Actor) continue;
        if (Actor->GetClass()->GetName().Contains(ClassName))
        {
            ActorArray.Add(FUnrealMCPCommonUtils::ActorToJson(Actor));
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("actors"), ActorArray);
    ResultObj->SetNumberField(TEXT("count"), ActorArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFindActorsByTag(const TSharedPtr<FJsonObject>& Params)
{
    FString Tag;
    if (!Params->TryGetStringField(TEXT("tag"), Tag))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'tag' parameter"));
    }

    if (!GWorld)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No world available"));
    }

    TArray<TSharedPtr<FJsonValue>> ActorArray;
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsWithTag(GWorld, FName(*Tag), AllActors);

    for (AActor* Actor : AllActors)
    {
        if (Actor)
        {
            ActorArray.Add(FUnrealMCPCommonUtils::ActorToJson(Actor));
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("actors"), ActorArray);
    ResultObj->SetNumberField(TEXT("count"), ActorArray.Num());
    return ResultObj;
}

// =====================================================================
// Phase 2: Content Browser operations
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleMoveAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath, DestinationPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("destination_path"), DestinationPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'destination_path' parameter"));
    }

    FString AssetName = FPackageName::GetLongPackageAssetName(AssetPath);
    FString NewFullPath = DestinationPath / AssetName;

    if (!UEditorAssetLibrary::RenameAsset(AssetPath, NewFullPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to move asset '%s' to '%s'"), *AssetPath, *DestinationPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Moved asset to '%s'"), *NewFullPath));
    ResultObj->SetStringField(TEXT("new_path"), NewFullPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateFolder(const TSharedPtr<FJsonObject>& Params)
{
    FString FolderPath;
    if (!Params->TryGetStringField(TEXT("folder_path"), FolderPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'folder_path' parameter"));
    }

    if (!UEditorAssetLibrary::MakeDirectory(FolderPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to create folder '%s'"), *FolderPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Created folder '%s'"), *FolderPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleDeleteFolder(const TSharedPtr<FJsonObject>& Params)
{
    FString FolderPath;
    if (!Params->TryGetStringField(TEXT("folder_path"), FolderPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'folder_path' parameter"));
    }

    if (!UEditorAssetLibrary::DoesDirectoryExist(FolderPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Folder does not exist: '%s'"), *FolderPath));
    }

    if (!UEditorAssetLibrary::DeleteDirectory(FolderPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to delete folder '%s'"), *FolderPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Deleted folder '%s'"), *FolderPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleReimportAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    UObject* Asset = UEditorAssetLibrary::LoadAsset(AssetPath);
    if (!Asset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset not found: '%s'"), *AssetPath));
    }

    FReimportManager::Instance()->Reimport(Asset, /*bAskForNewFileIfMissing=*/false, /*bShowNotification=*/true);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Reimported asset '%s'"), *AssetPath));
    return ResultObj;
}

// =====================================================================
// Phase 2: Actor attachment
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleAttachActor(const TSharedPtr<FJsonObject>& Params)
{
    FString ChildName, ParentName;
    if (!Params->TryGetStringField(TEXT("child_name"), ChildName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'child_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("parent_name"), ParentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'parent_name' parameter"));
    }

    AActor* ChildActor = FindActorByNameExact(ChildName);
    if (!ChildActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Child actor not found: '%s'"), *ChildName));
    }

    AActor* ParentActor = FindActorByNameExact(ParentName);
    if (!ParentActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Parent actor not found: '%s'"), *ParentName));
    }

    FString SocketName;
    Params->TryGetStringField(TEXT("socket_name"), SocketName);

    FAttachmentTransformRules Rules(EAttachmentRule::KeepWorld, true);

    FString RuleName;
    if (Params->TryGetStringField(TEXT("attachment_rule"), RuleName))
    {
        if (RuleName.Equals(TEXT("KeepRelative"), ESearchCase::IgnoreCase))
        {
            Rules = FAttachmentTransformRules(EAttachmentRule::KeepRelative, true);
        }
        else if (RuleName.Equals(TEXT("SnapToTarget"), ESearchCase::IgnoreCase))
        {
            Rules = FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true);
        }
    }

    if (SocketName.IsEmpty())
    {
        ChildActor->AttachToActor(ParentActor, Rules);
    }
    else
    {
        ChildActor->AttachToActor(ParentActor, Rules, FName(*SocketName));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Attached '%s' to '%s'"), *ChildName, *ParentName));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleDetachActor(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Actor not found: '%s'"), *ActorName));
    }

    FDetachmentTransformRules Rules(EDetachmentRule::KeepWorld, true);
    Actor->DetachFromActor(Rules);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Detached actor '%s'"), *ActorName));
    return ResultObj;
}

// =====================================================================
// Phase 2: Actor selection
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSelectActors(const TSharedPtr<FJsonObject>& Params)
{
    const TArray<TSharedPtr<FJsonValue>>* NamesArray = nullptr;
    if (!Params->TryGetArrayField(TEXT("names"), NamesArray))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'names' parameter (array of actor names)"));
    }

    GEditor->SelectNone(true, true, false);

    int32 SelectedCount = 0;
    for (const TSharedPtr<FJsonValue>& NameValue : *NamesArray)
    {
        FString Name;
        if (NameValue->TryGetString(Name))
        {
            AActor* Actor = FindActorByNameExact(Name);
            if (Actor)
            {
                GEditor->SelectActor(Actor, true, true, false);
                SelectedCount++;
            }
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetNumberField(TEXT("selected_count"), SelectedCount);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Selected %d actors"), SelectedCount));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleGetSelectedActors(const TSharedPtr<FJsonObject>& Params)
{
    TArray<TSharedPtr<FJsonValue>> ActorArray;

    USelection* Selection = GEditor->GetSelectedActors();
    if (Selection)
    {
        for (int32 i = 0; i < Selection->Num(); i++)
        {
            AActor* Actor = Cast<AActor>(Selection->GetSelectedObject(i));
            if (Actor)
            {
                ActorArray.Add(FUnrealMCPCommonUtils::ActorToJson(Actor));
            }
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("actors"), ActorArray);
    ResultObj->SetNumberField(TEXT("count"), ActorArray.Num());
    return ResultObj;
}

// =====================================================================
// Phase 2: Level operations
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSaveAllLevels(const TSharedPtr<FJsonObject>& Params)
{
    bool bPromptUserToSave = false;
    bool bSaveMapPackages = true;
    bool bSaveContentPackages = true;
    FEditorFileUtils::SaveDirtyPackages(bPromptUserToSave, bSaveMapPackages, bSaveContentPackages);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Saved all levels and dirty packages"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleAddSublevel(const TSharedPtr<FJsonObject>& Params)
{
    FString LevelPath;
    if (!Params->TryGetStringField(TEXT("level_path"), LevelPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'level_path' parameter"));
    }

    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    ULevelStreaming* StreamingLevel = EditorLevelUtils::AddLevelToWorld(
        World, *LevelPath, ULevelStreamingDynamic::StaticClass());

    if (!StreamingLevel)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to add sublevel '%s'"), *LevelPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Added sublevel '%s'"), *LevelPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleRemoveSublevel(const TSharedPtr<FJsonObject>& Params)
{
    FString LevelPath;
    if (!Params->TryGetStringField(TEXT("level_path"), LevelPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'level_path' parameter"));
    }

    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    for (ULevelStreaming* StreamingLevel : World->GetStreamingLevels())
    {
        if (StreamingLevel && StreamingLevel->GetWorldAssetPackageName().Contains(LevelPath))
        {
            EditorLevelUtils::RemoveLevelFromWorld(StreamingLevel->GetLoadedLevel());

            TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
            ResultObj->SetBoolField(TEXT("success"), true);
            ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Removed sublevel '%s'"), *LevelPath));
            return ResultObj;
        }
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(
        FString::Printf(TEXT("Sublevel '%s' not found"), *LevelPath));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleToggleLevelVisibility(const TSharedPtr<FJsonObject>& Params)
{
    FString LevelPath;
    if (!Params->TryGetStringField(TEXT("level_path"), LevelPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'level_path' parameter"));
    }

    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    for (ULevelStreaming* StreamingLevel : World->GetStreamingLevels())
    {
        if (StreamingLevel && StreamingLevel->GetWorldAssetPackageName().Contains(LevelPath))
        {
            bool bNewVisibility = !StreamingLevel->GetShouldBeVisibleInEditor();
            EditorLevelUtils::SetLevelVisibility(StreamingLevel->GetLoadedLevel(), bNewVisibility, false);

            TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
            ResultObj->SetBoolField(TEXT("success"), true);
            ResultObj->SetBoolField(TEXT("visible"), bNewVisibility);
            ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Toggled level '%s' visibility to %s"), *LevelPath, bNewVisibility ? TEXT("visible") : TEXT("hidden")));
            return ResultObj;
        }
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(
        FString::Printf(TEXT("Sublevel '%s' not found"), *LevelPath));
}

// =====================================================================
// Phase 2: Material tools
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateMaterial(const TSharedPtr<FJsonObject>& Params)
{
    FString MaterialName, DestinationPath;
    if (!Params->TryGetStringField(TEXT("material_name"), MaterialName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("destination_path"), DestinationPath))
    {
        DestinationPath = TEXT("/Game/Materials");
    }

    UEditorAssetLibrary::MakeDirectory(DestinationPath);

    UMaterialFactoryNew* Factory = NewObject<UMaterialFactoryNew>();
    FAssetToolsModule& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools"));
    UObject* CreatedAsset = AssetToolsModule.Get().CreateAsset(
        MaterialName, DestinationPath, UMaterial::StaticClass(), Factory);

    UMaterial* NewMaterial = Cast<UMaterial>(CreatedAsset);
    if (!NewMaterial)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create material"));
    }

    const FString AssetPath = DestinationPath / MaterialName;
    UEditorAssetLibrary::SaveAsset(AssetPath, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("material_path"), NewMaterial->GetPathName());
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Created material '%s'"), *AssetPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleQueryMaterialParameters(const TSharedPtr<FJsonObject>& Params)
{
    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_path' parameter"));
    }

    UObject* Asset = UEditorAssetLibrary::LoadAsset(MaterialPath);
    UMaterialInterface* Material = Cast<UMaterialInterface>(Asset);
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Not a material: '%s'"), *MaterialPath));
    }

    TArray<TSharedPtr<FJsonValue>> ScalarParams, VectorParams, TextureParams;

    TArray<FMaterialParameterInfo> ScalarInfos;
    TArray<FGuid> ScalarGuids;
    Material->GetAllScalarParameterInfo(ScalarInfos, ScalarGuids);
    for (const FMaterialParameterInfo& Info : ScalarInfos)
    {
        float Value = 0.f;
        Material->GetScalarParameterValue(Info, Value);
        TSharedPtr<FJsonObject> Param = MakeShared<FJsonObject>();
        Param->SetStringField(TEXT("name"), Info.Name.ToString());
        Param->SetNumberField(TEXT("value"), Value);
        ScalarParams.Add(MakeShared<FJsonValueObject>(Param));
    }

    TArray<FMaterialParameterInfo> VectorInfos;
    TArray<FGuid> VectorGuids;
    Material->GetAllVectorParameterInfo(VectorInfos, VectorGuids);
    for (const FMaterialParameterInfo& Info : VectorInfos)
    {
        FLinearColor Value;
        Material->GetVectorParameterValue(Info, Value);
        TSharedPtr<FJsonObject> Param = MakeShared<FJsonObject>();
        Param->SetStringField(TEXT("name"), Info.Name.ToString());
        TArray<TSharedPtr<FJsonValue>> ColorArray;
        ColorArray.Add(MakeShared<FJsonValueNumber>(Value.R));
        ColorArray.Add(MakeShared<FJsonValueNumber>(Value.G));
        ColorArray.Add(MakeShared<FJsonValueNumber>(Value.B));
        ColorArray.Add(MakeShared<FJsonValueNumber>(Value.A));
        Param->SetArrayField(TEXT("value"), ColorArray);
        VectorParams.Add(MakeShared<FJsonValueObject>(Param));
    }

    TArray<FMaterialParameterInfo> TextureInfos;
    TArray<FGuid> TextureGuids;
    Material->GetAllTextureParameterInfo(TextureInfos, TextureGuids);
    for (const FMaterialParameterInfo& Info : TextureInfos)
    {
        UTexture* Value = nullptr;
        Material->GetTextureParameterValue(Info, Value);
        TSharedPtr<FJsonObject> Param = MakeShared<FJsonObject>();
        Param->SetStringField(TEXT("name"), Info.Name.ToString());
        Param->SetStringField(TEXT("texture"), Value ? Value->GetPathName() : TEXT("None"));
        TextureParams.Add(MakeShared<FJsonValueObject>(Param));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("scalar_parameters"), ScalarParams);
    ResultObj->SetArrayField(TEXT("vector_parameters"), VectorParams);
    ResultObj->SetArrayField(TEXT("texture_parameters"), TextureParams);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleBatchApplyMaterial(const TSharedPtr<FJsonObject>& Params)
{
    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_path' parameter"));
    }

    const TArray<TSharedPtr<FJsonValue>>* ActorNamesArray = nullptr;
    if (!Params->TryGetArrayField(TEXT("actor_names"), ActorNamesArray))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_names' parameter"));
    }

    int32 MaterialSlot = 0;
    Params->TryGetNumberField(TEXT("material_slot"), MaterialSlot);

    UObject* MaterialAsset = UEditorAssetLibrary::LoadAsset(MaterialPath);
    UMaterialInterface* Material = Cast<UMaterialInterface>(MaterialAsset);
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Not a material: '%s'"), *MaterialPath));
    }

    int32 AppliedCount = 0;

    for (const TSharedPtr<FJsonValue>& NameValue : *ActorNamesArray)
    {
        FString ActorName;
        if (!NameValue->TryGetString(ActorName)) continue;

        AActor* Actor = FindActorByNameExact(ActorName);
        if (!Actor) continue;

        UMeshComponent* MeshComp = FindFirstMeshComponent(Actor);
        if (!MeshComp) continue;

        MeshComp->SetMaterial(MaterialSlot, Material);
        AppliedCount++;
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetNumberField(TEXT("applied_count"), AppliedCount);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Applied material to %d actors"), AppliedCount));
    return ResultObj;
}

// =====================================================================
// Phase 2: Project/runtime control
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleBuildLighting(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("GEditor is not available"));
    }

    GEditor->Exec(GEditor->GetEditorWorldContext().World(), TEXT("BUILD LIGHTING"));

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Started building lighting"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleBuildNavigation(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("GEditor is not available"));
    }

    GEditor->Exec(GEditor->GetEditorWorldContext().World(), TEXT("BUILD PATHS"));

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Started building navigation"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleOpenAssetEditor(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    UObject* Asset = UEditorAssetLibrary::LoadAsset(AssetPath);
    if (!Asset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset not found: '%s'"), *AssetPath));
    }

    GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(Asset);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Opened editor for '%s'"), *AssetPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleGetProjectSettings(const TSharedPtr<FJsonObject>& Params)
{
    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);

    ResultObj->SetStringField(TEXT("project_name"), FApp::GetProjectName());
    ResultObj->SetStringField(TEXT("engine_version"), FEngineVersion::Current().ToString());

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (World)
    {
        ResultObj->SetStringField(TEXT("current_level"), World->GetMapName());
    }

    const UGeneralProjectSettings* ProjectSettings = GetDefault<UGeneralProjectSettings>();
    if (ProjectSettings)
    {
        ResultObj->SetStringField(TEXT("description"), ProjectSettings->Description);
        ResultObj->SetStringField(TEXT("project_id"), ProjectSettings->ProjectID.ToString());
        ResultObj->SetStringField(TEXT("company_name"), ProjectSettings->CompanyName);
    }

    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleListMeshSockets(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    UObject* Asset = LoadObject<UObject>(nullptr, *AssetPath);
    if (!Asset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Asset not found: %s"), *AssetPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("asset_path"), AssetPath);

    TArray<TSharedPtr<FJsonValue>> SocketsArray;

    if (UStaticMesh* StaticMesh = Cast<UStaticMesh>(Asset))
    {
        ResultObj->SetStringField(TEXT("asset_type"), TEXT("StaticMesh"));
        for (UStaticMeshSocket* Socket : StaticMesh->Sockets)
        {
            if (!Socket) continue;
            TSharedPtr<FJsonObject> SocketObj = MakeShared<FJsonObject>();
            SocketObj->SetStringField(TEXT("name"), Socket->SocketName.ToString());
            SocketObj->SetStringField(TEXT("bone"), TEXT(""));
            TSharedPtr<FJsonObject> LocObj = MakeShared<FJsonObject>();
            LocObj->SetNumberField(TEXT("x"), Socket->RelativeLocation.X);
            LocObj->SetNumberField(TEXT("y"), Socket->RelativeLocation.Y);
            LocObj->SetNumberField(TEXT("z"), Socket->RelativeLocation.Z);
            SocketObj->SetObjectField(TEXT("relative_location"), LocObj);
            TSharedPtr<FJsonObject> RotObj = MakeShared<FJsonObject>();
            RotObj->SetNumberField(TEXT("pitch"), Socket->RelativeRotation.Pitch);
            RotObj->SetNumberField(TEXT("yaw"), Socket->RelativeRotation.Yaw);
            RotObj->SetNumberField(TEXT("roll"), Socket->RelativeRotation.Roll);
            SocketObj->SetObjectField(TEXT("relative_rotation"), RotObj);
            SocketsArray.Add(MakeShared<FJsonValueObject>(SocketObj));
        }
    }
    else if (USkeletalMesh* SkelMesh = Cast<USkeletalMesh>(Asset))
    {
        ResultObj->SetStringField(TEXT("asset_type"), TEXT("SkeletalMesh"));
        const TArray<USkeletalMeshSocket*>& Sockets = SkelMesh->GetMeshOnlySocketList();
        for (USkeletalMeshSocket* Socket : Sockets)
        {
            if (!Socket) continue;
            TSharedPtr<FJsonObject> SocketObj = MakeShared<FJsonObject>();
            SocketObj->SetStringField(TEXT("name"), Socket->SocketName.ToString());
            SocketObj->SetStringField(TEXT("bone"), Socket->BoneName.ToString());
            TSharedPtr<FJsonObject> LocObj = MakeShared<FJsonObject>();
            LocObj->SetNumberField(TEXT("x"), Socket->RelativeLocation.X);
            LocObj->SetNumberField(TEXT("y"), Socket->RelativeLocation.Y);
            LocObj->SetNumberField(TEXT("z"), Socket->RelativeLocation.Z);
            SocketObj->SetObjectField(TEXT("relative_location"), LocObj);
            TSharedPtr<FJsonObject> RotObj = MakeShared<FJsonObject>();
            RotObj->SetNumberField(TEXT("pitch"), Socket->RelativeRotation.Pitch);
            RotObj->SetNumberField(TEXT("yaw"), Socket->RelativeRotation.Yaw);
            RotObj->SetNumberField(TEXT("roll"), Socket->RelativeRotation.Roll);
            SocketObj->SetObjectField(TEXT("relative_rotation"), RotObj);
            SocketsArray.Add(MakeShared<FJsonValueObject>(SocketObj));
        }
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Asset is neither StaticMesh nor SkeletalMesh: %s"), *AssetPath));
    }

    ResultObj->SetArrayField(TEXT("sockets"), SocketsArray);
    ResultObj->SetNumberField(TEXT("count"), SocketsArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetName;
    if (!Params->TryGetStringField(TEXT("asset_name"), AssetName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_name' parameter"));
    }

    FString PackagePath;
    if (!Params->TryGetStringField(TEXT("package_path"), PackagePath))
    {
        PackagePath = TEXT("/Game/");
    }
    if (!PackagePath.EndsWith(TEXT("/")))
    {
        PackagePath += TEXT("/");
    }

    FString AssetClassName;
    if (!Params->TryGetStringField(TEXT("asset_class"), AssetClassName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_class' parameter (e.g. DataAsset, DataTable, CurveFloat, UserDefinedStruct)"));
    }

    FString FactoryClassName;
    Params->TryGetStringField(TEXT("factory_class"), FactoryClassName);

    // Resolve asset UClass
    UClass* AssetClass = nullptr;
    if (AssetClassName.Contains(TEXT(".")) || AssetClassName.Contains(TEXT("/")))
    {
        AssetClass = LoadClass<UObject>(nullptr, *AssetClassName);
    }
    if (!AssetClass)
    {
        AssetClass = FindFirstObject<UClass>(*AssetClassName, EFindFirstObjectOptions::ExactClass);
    }
    if (!AssetClass)
    {
        // Try with "U" prefix
        const FString PrefixedName = FString::Printf(TEXT("U%s"), *AssetClassName);
        AssetClass = FindFirstObject<UClass>(*PrefixedName, EFindFirstObjectOptions::ExactClass);
    }
    if (!AssetClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Could not resolve asset class: %s"), *AssetClassName));
    }

    // Resolve factory UClass (optional — some asset classes work with a blank factory)
    UClass* FactoryClass = nullptr;
    if (!FactoryClassName.IsEmpty())
    {
        if (FactoryClassName.Contains(TEXT(".")) || FactoryClassName.Contains(TEXT("/")))
        {
            FactoryClass = LoadClass<UFactory>(nullptr, *FactoryClassName);
        }
        if (!FactoryClass)
        {
            FactoryClass = FindFirstObject<UClass>(*FactoryClassName, EFindFirstObjectOptions::ExactClass);
        }
    }

    UFactory* Factory = nullptr;
    if (FactoryClass && FactoryClass->IsChildOf(UFactory::StaticClass()))
    {
        Factory = NewObject<UFactory>(GetTransientPackage(), FactoryClass);
    }

    // Structs / Enums / DataTable / Curves need specific factories — auto-guess if missing
    if (!Factory)
    {
        FString GuessedFactory;
        const FString Name = AssetClass->GetName();
        if (Name == TEXT("DataTable")) GuessedFactory = TEXT("DataTableFactory");
        else if (Name == TEXT("CurveTable")) GuessedFactory = TEXT("CurveTableFactory");
        else if (Name == TEXT("CurveFloat")) GuessedFactory = TEXT("CurveFloatFactory");
        else if (Name == TEXT("CurveVector")) GuessedFactory = TEXT("CurveVectorFactory");
        else if (Name == TEXT("CurveLinearColor")) GuessedFactory = TEXT("CurveLinearColorFactory");
        else if (Name == TEXT("UserDefinedStruct")) GuessedFactory = TEXT("StructureFactory");
        else if (Name == TEXT("UserDefinedEnum")) GuessedFactory = TEXT("EnumFactory");
        else if (Name == TEXT("DataAsset")) GuessedFactory = TEXT("DataAssetFactory");
        else if (Name == TEXT("Material")) GuessedFactory = TEXT("MaterialFactoryNew");
        else if (Name == TEXT("MaterialFunction")) GuessedFactory = TEXT("MaterialFunctionFactoryNew");
        else if (Name == TEXT("BlendSpace")) GuessedFactory = TEXT("BlendSpaceFactoryNew");

        if (!GuessedFactory.IsEmpty())
        {
            UClass* GuessedFactoryClass = FindFirstObject<UClass>(*GuessedFactory, EFindFirstObjectOptions::ExactClass);
            if (GuessedFactoryClass)
            {
                Factory = NewObject<UFactory>(GetTransientPackage(), GuessedFactoryClass);
            }
        }
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    UObject* CreatedAsset = AssetTools.CreateAsset(AssetName, PackagePath.LeftChop(1), AssetClass, Factory);
    if (!CreatedAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to create asset '%s' of class '%s'"), *AssetName, *AssetClassName));
    }

    CreatedAsset->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("asset_name"), AssetName);
    ResultObj->SetStringField(TEXT("asset_path"), CreatedAsset->GetPathName());
    ResultObj->SetStringField(TEXT("asset_class"), AssetClass->GetName());
    if (Factory)
    {
        ResultObj->SetStringField(TEXT("factory_used"), Factory->GetClass()->GetName());
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetAssetProperty(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    FString PropertyName;
    if (!Params->TryGetStringField(TEXT("property_name"), PropertyName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_name' parameter"));
    }

    if (!Params->HasField(TEXT("property_value")))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_value' parameter"));
    }

    UObject* Asset = UEditorAssetLibrary::LoadAsset(AssetPath);
    if (!Asset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Asset not found: %s"), *AssetPath));
    }

    TSharedPtr<FJsonValue> PropertyValue = Params->Values.FindRef(TEXT("property_value"));

    FString ErrorMessage;
    if (!FUnrealMCPCommonUtils::SetObjectProperty(Asset, PropertyName, PropertyValue, ErrorMessage))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(ErrorMessage);
    }

    Asset->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("asset_path"), AssetPath);
    ResultObj->SetStringField(TEXT("property"), PropertyName);
    return ResultObj;
}
