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
#include "Factories/FbxMeshImportData.h"
#include "Factories/FbxStaticMeshImportData.h"
#include "Factories/FbxSkeletalMeshImportData.h"
#include "Factories/FbxAnimSequenceImportData.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/Skeleton.h"
#include "Factories/FbxStaticMeshImportData.h"
#include "AssetExportTask.h"
#include "Exporters/Exporter.h"
#include "Factories/MaterialInstanceConstantFactoryNew.h"
#include "MaterialEditingLibrary.h"
#include "Materials/MaterialInstanceConstant.h"
#include "Materials/MaterialInterface.h"
#include "Misc/Paths.h"
#include "Misc/PackageName.h"
#include "Engine/Texture.h"
#include "UObject/SoftObjectPath.h"
#include "UObject/UObjectIterator.h"
#include "UObject/UObjectHash.h"
#include "Factories/Factory.h"
// Phase 2 includes
#include "Engine/LevelStreaming.h"
#include "EditorLevelUtils.h"
#include "Materials/Material.h"
#include "Factories/MaterialFactoryNew.h"
#include "Subsystems/AssetEditorSubsystem.h"
#include "Engine/NavigationObjectBase.h"
#include "FileHelpers.h"
#include "EditorReimportHandler.h"
#include "Engine/LevelStreamingDynamic.h"
#include "GeneralProjectSettings.h"
// Phase 3 includes
#include "Components/ActorComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/Texture2D.h"
#include "Engine/TextureDefines.h"
#include "MaterialDomain.h"
#include "SceneTypes.h"
#include "UObject/Class.h"
// Material graph authoring includes
#include "Materials/MaterialExpression.h"
#include "Materials/MaterialExpressionConstant.h"
#include "Materials/MaterialExpressionConstant3Vector.h"
#include "Materials/MaterialExpressionConstant4Vector.h"
#include "Materials/MaterialExpressionParameter.h"
#include "Materials/MaterialExpressionScalarParameter.h"
#include "Materials/MaterialExpressionVectorParameter.h"
#include "Materials/MaterialExpressionTextureBase.h"
#include "Materials/MaterialExpressionTextureSample.h"
#include "Materials/MaterialExpressionTextureSampleParameter.h"
#include "Materials/MaterialExpressionTextureCoordinate.h"
#include "Materials/MaterialFunction.h"
#include "Materials/MaterialExpressionFunctionInput.h"
#include "Materials/MaterialExpressionFunctionOutput.h"
#include "Factories/MaterialFunctionFactoryNew.h"
#include "UObject/UObjectGlobals.h"
// Phase: asset-qol includes
#include "ObjectTools.h"
#include "UObject/ObjectRedirector.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "AssetRegistry/ARFilter.h"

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
        // Audio actors (L164)
        {TEXT("AmbientSound"), TEXT("/Script/Engine.AmbientSound")},
        // Niagara actors (L165) - only resolves if the Niagara plugin module is loaded
        {TEXT("NiagaraActor"), TEXT("/Script/Niagara.NiagaraActor")},
        // Trigger volumes (L166)
        {TEXT("TriggerBox"), TEXT("/Script/Engine.TriggerBox")},
        {TEXT("TriggerSphere"), TEXT("/Script/Engine.TriggerSphere")},
        {TEXT("TriggerCapsule"), TEXT("/Script/Engine.TriggerCapsule")},
        // Native volume subclasses (L167)
        {TEXT("BlockingVolume"), TEXT("/Script/Engine.BlockingVolume")},
        {TEXT("KillZVolume"), TEXT("/Script/Engine.KillZVolume")},
        {TEXT("PhysicsVolume"), TEXT("/Script/Engine.PhysicsVolume")},
        {TEXT("PainCausingVolume"), TEXT("/Script/Engine.PainCausingVolume")},
        {TEXT("CullDistanceVolume"), TEXT("/Script/Engine.CullDistanceVolume")},
        {TEXT("AudioVolume"), TEXT("/Script/Engine.AudioVolume")},
        {TEXT("CameraBlockingVolume"), TEXT("/Script/Engine.CameraBlockingVolume")},
        {TEXT("NavMeshBoundsVolume"), TEXT("/Script/NavigationSystem.NavMeshBoundsVolume")},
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
    else if (CommandType == TEXT("create_asset_of_class"))
    {
        return HandleCreateAssetOfClass(Params);
    }
    // Phase 3: Actor components
    else if (CommandType == TEXT("add_component_to_actor"))
    {
        return HandleAddComponentToActor(Params);
    }
    else if (CommandType == TEXT("remove_component_from_actor"))
    {
        return HandleRemoveComponentFromActor(Params);
    }
    else if (CommandType == TEXT("find_actor_components"))
    {
        return HandleFindActorComponents(Params);
    }
    else if (CommandType == TEXT("set_actor_component_transform"))
    {
        return HandleSetActorComponentTransform(Params);
    }
    // Phase 3: Actor queries by folder/level
    else if (CommandType == TEXT("find_actors_by_folder"))
    {
        return HandleFindActorsByFolder(Params);
    }
    else if (CommandType == TEXT("find_actors_by_level"))
    {
        return HandleFindActorsByLevel(Params);
    }
    // Phase 3: Viewport / details
    else if (CommandType == TEXT("frame_selected_viewport"))
    {
        return HandleFrameSelectedViewport(Params);
    }
    else if (CommandType == TEXT("open_actor_details"))
    {
        return HandleOpenActorDetails(Params);
    }
    // Phase 3: Level operations
    else if (CommandType == TEXT("duplicate_level"))
    {
        return HandleDuplicateLevel(Params);
    }
    // Phase 3: Material tools
    else if (CommandType == TEXT("create_decal_material"))
    {
        return HandleCreateDecalMaterial(Params);
    }
    else if (CommandType == TEXT("create_postprocess_material"))
    {
        return HandleCreatePostProcessMaterial(Params);
    }
    else if (CommandType == TEXT("copy_material_instance_parameters"))
    {
        return HandleCopyMaterialInstanceParameters(Params);
    }
    // Phase 3: Texture properties
    else if (CommandType == TEXT("set_texture_properties"))
    {
        return HandleSetTextureProperties(Params);
    }
    // Material graph authoring
    else if (CommandType == TEXT("add_material_expression"))
    {
        return HandleAddMaterialExpression(Params);
    }
    else if (CommandType == TEXT("connect_material_expressions"))
    {
        return HandleConnectMaterialExpressions(Params);
    }
    else if (CommandType == TEXT("set_material_expression_parameter"))
    {
        return HandleSetMaterialExpressionParameter(Params);
    }
    else if (CommandType == TEXT("recompile_material"))
    {
        return HandleRecompileMaterial(Params);
    }
    else if (CommandType == TEXT("create_material_function"))
    {
        return HandleCreateMaterialFunction(Params);
    }
    else if (CommandType == TEXT("add_material_function_input"))
    {
        return HandleAddMaterialFunctionInput(Params);
    }
    else if (CommandType == TEXT("add_material_function_output"))
    {
        return HandleAddMaterialFunctionOutput(Params);
    }
    // Phase: import-export — asset import pipeline extensions
    else if (CommandType == TEXT("import_gltf"))
    {
        return HandleImportGltf(Params);
    }
    else if (CommandType == TEXT("import_usd"))
    {
        return HandleImportUsd(Params);
    }
    // Phase: import-export — asset / level export
    else if (CommandType == TEXT("export_static_mesh"))
    {
        return HandleExportStaticMesh(Params);
    }
    else if (CommandType == TEXT("export_skeletal_mesh"))
    {
        return HandleExportSkeletalMesh(Params);
    }
    else if (CommandType == TEXT("export_selected_assets"))
    {
        return HandleExportSelectedAssets(Params);
    }
    else if (CommandType == TEXT("export_level_manifest"))
    {
        return HandleExportLevelManifest(Params);
    }
    // Phase: asset-qol — asset/content quality-of-life
    else if (CommandType == TEXT("migrate_asset"))
    {
        return HandleMigrateAsset(Params);
    }
    else if (CommandType == TEXT("fixup_redirectors"))
    {
        return HandleFixupRedirectors(Params);
    }
    else if (CommandType == TEXT("generate_thumbnail"))
    {
        return HandleGenerateThumbnail(Params);
    }
    else if (CommandType == TEXT("create_material_instance_dynamic"))
    {
        return HandleCreateMaterialInstanceDynamic(Params);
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

        // Optional normal/tangent handling (L121), applied to whichever mesh import data is active.
        // Accepts: "compute_normals" / "import_normals" / "import_normals_and_tangents".
        FString NormalMethodStr;
        const bool bHasNormalMethod =
            Params->TryGetStringField(TEXT("normal_import_method"), NormalMethodStr);
        auto ApplyNormalMethod = [&NormalMethodStr](UFbxMeshImportData* MeshData)
        {
            if (!MeshData)
            {
                return;
            }
            const FString N = NormalMethodStr.ToLower();
            if (N == TEXT("compute_normals") || N == TEXT("compute"))
            {
                MeshData->NormalImportMethod = FBXNIM_ComputeNormals;
            }
            else if (N == TEXT("import_normals") || N == TEXT("normals"))
            {
                MeshData->NormalImportMethod = FBXNIM_ImportNormals;
            }
            else if (N == TEXT("import_normals_and_tangents") || N == TEXT("normals_and_tangents"))
            {
                MeshData->NormalImportMethod = FBXNIM_ImportNormalsAndTangents;
            }
        };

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

            // L123: animation flags can be combined with a skeletal mesh import
            bool bImportAnimations = false;
            if (Params->TryGetBoolField(TEXT("import_animations"), bImportAnimations))
            {
                FbxImportOptions->bImportAnimations = bImportAnimations;
            }

            if (FbxImportOptions->SkeletalMeshImportData)
            {
                // L120: import LODs from the FBX LOD groups
                bool bImportLODs = false;
                if (Params->TryGetBoolField(TEXT("import_lods"), bImportLODs))
                {
                    FbxImportOptions->SkeletalMeshImportData->bImportMeshLODs = bImportLODs;
                }
                // L121: normal/tangent handling
                if (bHasNormalMethod)
                {
                    ApplyNormalMethod(FbxImportOptions->SkeletalMeshImportData);
                }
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

            // L123: animation import flags
            if (FbxImportOptions->AnimSequenceImportData)
            {
                bool bImportCustomAttribute = false;
                if (Params->TryGetBoolField(TEXT("import_custom_attribute"), bImportCustomAttribute))
                {
                    FbxImportOptions->AnimSequenceImportData->bImportCustomAttribute = bImportCustomAttribute;
                }
                bool bImportBoneTracks = true;
                if (Params->TryGetBoolField(TEXT("import_bone_tracks"), bImportBoneTracks))
                {
                    FbxImportOptions->AnimSequenceImportData->bImportBoneTracks = bImportBoneTracks;
                }
                // animation_length: "exported_time" (default), "animated_time", or "set_range"
                FString AnimLengthStr;
                if (Params->TryGetStringField(TEXT("animation_length"), AnimLengthStr))
                {
                    const FString A = AnimLengthStr.ToLower();
                    if (A == TEXT("animated_time") || A == TEXT("animated_key"))
                    {
                        FbxImportOptions->AnimSequenceImportData->AnimationLength = FBXALIT_AnimatedKey;
                    }
                    else if (A == TEXT("set_range"))
                    {
                        FbxImportOptions->AnimSequenceImportData->AnimationLength = FBXALIT_SetRange;
                    }
                    else
                    {
                        FbxImportOptions->AnimSequenceImportData->AnimationLength = FBXALIT_ExportedTime;
                    }
                }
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

                // L120: import LODs from the FBX LOD groups
                bool bImportLODs = false;
                if (Params->TryGetBoolField(TEXT("import_lods"), bImportLODs))
                {
                    FbxImportOptions->StaticMeshImportData->bImportMeshLODs = bImportLODs;
                }
                // L121: normal/tangent handling
                if (bHasNormalMethod)
                {
                    ApplyNormalMethod(FbxImportOptions->StaticMeshImportData);
                }
            }

            // L120: number of LODs to import (0 = use number found in file)
            int32 LodNumber = 0;
            if (Params->TryGetNumberField(TEXT("lod_number"), LodNumber))
            {
                FbxImportOptions->LodNumber = LodNumber;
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

namespace
{
    /**
     * Extension-based import using UAssetImportTask + FAssetToolsModule::ImportAssetTasks.
     * The engine auto-selects the importer/factory by the source file extension. This works for
     * glTF (.gltf/.glb) and USD (.usd/.usda/.usdc) when the corresponding importer plugins
     * (glTF Importer / USD Importer) are enabled, and degrades cleanly otherwise.
     */
    TSharedPtr<FJsonObject> RunExtensionBasedImport(
        const TSharedPtr<FJsonObject>& Params,
        const TArray<FString>& AllowedExtensions,
        const FString& ImporterPluginHint)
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

        const FString FileExtension = FPaths::GetExtension(SourceFilename).ToLower();
        if (!AllowedExtensions.Contains(FileExtension))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Unsupported file extension '%s' (expected one of: %s)"),
                    *FileExtension, *FString::Join(AllowedExtensions, TEXT(", "))));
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

        FAssetToolsModule& AssetToolsModule =
            FModuleManager::LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools"));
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
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(
                    TEXT("Import finished but no assets were reported as imported. Ensure the %s plugin is enabled for '%s' files."),
                    *ImporterPluginHint, *FileExtension));
        }

        TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
        ResultObj->SetBoolField(TEXT("success"), true);
        ResultObj->SetStringField(TEXT("source_filename"), SourceFilename);
        ResultObj->SetStringField(TEXT("destination_path"), DestinationPath);
        ResultObj->SetArrayField(TEXT("imported_object_paths"), ImportedPaths);
        return ResultObj;
    }

    /** Export a single UObject to a file via UExporter::RunAssetExportTask (exporter auto-resolved by extension). */
    TSharedPtr<FJsonObject> RunSingleAssetExport(
        UObject* ObjectToExport,
        const FString& OutFilename,
        const FString& AssetPath)
    {
        if (!ObjectToExport)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Object to export is null"));
        }

        const FString OutDir = FPaths::GetPath(OutFilename);
        if (!OutDir.IsEmpty())
        {
            IFileManager::Get().MakeDirectory(*OutDir, true);
        }

        UAssetExportTask* ExportTask = NewObject<UAssetExportTask>();
        ExportTask->Object = ObjectToExport;
        ExportTask->Exporter = nullptr; // auto-resolved from the filename extension
        ExportTask->Filename = OutFilename;
        ExportTask->bSelected = false;
        ExportTask->bReplaceIdentical = true;
        ExportTask->bPrompt = false;
        ExportTask->bAutomated = true;
        ExportTask->bUseFileArchive = false;
        ExportTask->bWriteEmptyFiles = false;

        const bool bSuccess = UExporter::RunAssetExportTask(ExportTask);
        if (!bSuccess)
        {
            FString ErrorDetail = TEXT("Export failed");
            if (ExportTask->Errors.Num() > 0)
            {
                ErrorDetail = FString::Join(ExportTask->Errors, TEXT("; "));
            }
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Failed to export '%s' to '%s': %s"),
                    *AssetPath, *OutFilename, *ErrorDetail));
        }

        TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
        ResultObj->SetBoolField(TEXT("success"), true);
        ResultObj->SetStringField(TEXT("asset_path"), AssetPath);
        ResultObj->SetStringField(TEXT("output_filename"), OutFilename);
        return ResultObj;
    }
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleImportGltf(const TSharedPtr<FJsonObject>& Params)
{
    const TArray<FString> AllowedExtensions = { TEXT("gltf"), TEXT("glb") };
    return RunExtensionBasedImport(Params, AllowedExtensions, TEXT("glTF Importer (InterchangeGLTFPipeline)"));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleImportUsd(const TSharedPtr<FJsonObject>& Params)
{
    const TArray<FString> AllowedExtensions = { TEXT("usd"), TEXT("usda"), TEXT("usdc"), TEXT("usdz") };
    return RunExtensionBasedImport(Params, AllowedExtensions, TEXT("USD Importer"));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleExportStaticMesh(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    FString OutFilename;
    if (!Params->TryGetStringField(TEXT("output_filename"), OutFilename))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'output_filename' parameter"));
    }

    UObject* Loaded = UEditorAssetLibrary::LoadAsset(AssetPath);
    if (!Loaded)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to load asset: %s"), *AssetPath));
    }

    UStaticMesh* StaticMesh = Cast<UStaticMesh>(Loaded);
    if (!StaticMesh)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a StaticMesh: %s"), *AssetPath));
    }

    return RunSingleAssetExport(StaticMesh, OutFilename, AssetPath);
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleExportSkeletalMesh(const TSharedPtr<FJsonObject>& Params)
{
    FString AssetPath;
    if (!Params->TryGetStringField(TEXT("asset_path"), AssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_path' parameter"));
    }

    FString OutFilename;
    if (!Params->TryGetStringField(TEXT("output_filename"), OutFilename))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'output_filename' parameter"));
    }

    UObject* Loaded = UEditorAssetLibrary::LoadAsset(AssetPath);
    if (!Loaded)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to load asset: %s"), *AssetPath));
    }

    USkeletalMesh* SkeletalMesh = Cast<USkeletalMesh>(Loaded);
    if (!SkeletalMesh)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a SkeletalMesh: %s"), *AssetPath));
    }

    return RunSingleAssetExport(SkeletalMesh, OutFilename, AssetPath);
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleExportSelectedAssets(const TSharedPtr<FJsonObject>& Params)
{
    // Accept an explicit list of asset paths plus an output directory and a target file extension.
    const TArray<TSharedPtr<FJsonValue>>* AssetPathsJson = nullptr;
    if (!Params->TryGetArrayField(TEXT("asset_paths"), AssetPathsJson) || !AssetPathsJson)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_paths' array parameter"));
    }

    FString OutputDir;
    if (!Params->TryGetStringField(TEXT("output_directory"), OutputDir))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'output_directory' parameter"));
    }

    FString Extension = TEXT("fbx");
    Params->TryGetStringField(TEXT("extension"), Extension);
    Extension = Extension.ToLower();
    if (Extension.StartsWith(TEXT(".")))
    {
        Extension.RemoveAt(0);
    }

    IFileManager::Get().MakeDirectory(*OutputDir, true);

    TArray<TSharedPtr<FJsonValue>> ExportedArray;
    TArray<TSharedPtr<FJsonValue>> FailedArray;

    for (const TSharedPtr<FJsonValue>& Value : *AssetPathsJson)
    {
        const FString AssetPath = Value->AsString();
        if (AssetPath.IsEmpty())
        {
            continue;
        }

        UObject* Loaded = UEditorAssetLibrary::LoadAsset(AssetPath);
        if (!Loaded)
        {
            TSharedPtr<FJsonObject> FailObj = MakeShared<FJsonObject>();
            FailObj->SetStringField(TEXT("asset_path"), AssetPath);
            FailObj->SetStringField(TEXT("error"), TEXT("Failed to load asset"));
            FailedArray.Add(MakeShared<FJsonValueObject>(FailObj));
            continue;
        }

        const FString OutFilename = FPaths::Combine(OutputDir, Loaded->GetName() + TEXT(".") + Extension);

        UAssetExportTask* ExportTask = NewObject<UAssetExportTask>();
        ExportTask->Object = Loaded;
        ExportTask->Exporter = nullptr;
        ExportTask->Filename = OutFilename;
        ExportTask->bSelected = false;
        ExportTask->bReplaceIdentical = true;
        ExportTask->bPrompt = false;
        ExportTask->bAutomated = true;
        ExportTask->bUseFileArchive = false;
        ExportTask->bWriteEmptyFiles = false;

        const bool bSuccess = UExporter::RunAssetExportTask(ExportTask);
        if (bSuccess)
        {
            TSharedPtr<FJsonObject> OkObj = MakeShared<FJsonObject>();
            OkObj->SetStringField(TEXT("asset_path"), AssetPath);
            OkObj->SetStringField(TEXT("output_filename"), OutFilename);
            ExportedArray.Add(MakeShared<FJsonValueObject>(OkObj));
        }
        else
        {
            FString ErrorDetail = TEXT("Export failed");
            if (ExportTask->Errors.Num() > 0)
            {
                ErrorDetail = FString::Join(ExportTask->Errors, TEXT("; "));
            }
            TSharedPtr<FJsonObject> FailObj = MakeShared<FJsonObject>();
            FailObj->SetStringField(TEXT("asset_path"), AssetPath);
            FailObj->SetStringField(TEXT("error"), ErrorDetail);
            FailedArray.Add(MakeShared<FJsonValueObject>(FailObj));
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), FailedArray.Num() == 0);
    ResultObj->SetArrayField(TEXT("exported"), ExportedArray);
    ResultObj->SetArrayField(TEXT("failed"), FailedArray);
    ResultObj->SetNumberField(TEXT("exported_count"), ExportedArray.Num());
    ResultObj->SetNumberField(TEXT("failed_count"), FailedArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleExportLevelManifest(const TSharedPtr<FJsonObject>& Params)
{
    FString OutFilename;
    if (!Params->TryGetStringField(TEXT("output_filename"), OutFilename))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'output_filename' parameter"));
    }

    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("GEditor is not available"));
    }

    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world is available"));
    }

    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(World, AActor::StaticClass(), AllActors);

    TArray<TSharedPtr<FJsonValue>> ActorArray;
    for (AActor* Actor : AllActors)
    {
        if (!Actor)
        {
            continue;
        }

        const FTransform Transform = Actor->GetActorTransform();
        const FVector Loc = Transform.GetLocation();
        const FRotator Rot = Transform.Rotator();
        const FVector ScaleVec = Transform.GetScale3D();

        TSharedPtr<FJsonObject> ActorObj = MakeShared<FJsonObject>();
        ActorObj->SetStringField(TEXT("name"), Actor->GetName());
        ActorObj->SetStringField(TEXT("label"), Actor->GetActorLabel());
        ActorObj->SetStringField(TEXT("class"), Actor->GetClass()->GetName());
        ActorObj->SetStringField(TEXT("class_path"), Actor->GetClass()->GetPathName());

        TArray<TSharedPtr<FJsonValue>> LocArray;
        LocArray.Add(MakeShared<FJsonValueNumber>(Loc.X));
        LocArray.Add(MakeShared<FJsonValueNumber>(Loc.Y));
        LocArray.Add(MakeShared<FJsonValueNumber>(Loc.Z));
        ActorObj->SetArrayField(TEXT("location"), LocArray);

        TArray<TSharedPtr<FJsonValue>> RotArray;
        RotArray.Add(MakeShared<FJsonValueNumber>(Rot.Pitch));
        RotArray.Add(MakeShared<FJsonValueNumber>(Rot.Yaw));
        RotArray.Add(MakeShared<FJsonValueNumber>(Rot.Roll));
        ActorObj->SetArrayField(TEXT("rotation"), RotArray);

        TArray<TSharedPtr<FJsonValue>> ScaleArray;
        ScaleArray.Add(MakeShared<FJsonValueNumber>(ScaleVec.X));
        ScaleArray.Add(MakeShared<FJsonValueNumber>(ScaleVec.Y));
        ScaleArray.Add(MakeShared<FJsonValueNumber>(ScaleVec.Z));
        ActorObj->SetArrayField(TEXT("scale"), ScaleArray);

        ActorArray.Add(MakeShared<FJsonValueObject>(ActorObj));
    }

    TSharedPtr<FJsonObject> Manifest = MakeShared<FJsonObject>();
    Manifest->SetStringField(TEXT("level"), World->GetMapName());
    Manifest->SetNumberField(TEXT("actor_count"), ActorArray.Num());
    Manifest->SetArrayField(TEXT("actors"), ActorArray);

    FString OutputString;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
    if (!FJsonSerializer::Serialize(Manifest.ToSharedRef(), Writer))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to serialize level manifest to JSON"));
    }

    const FString OutDir = FPaths::GetPath(OutFilename);
    if (!OutDir.IsEmpty())
    {
        IFileManager::Get().MakeDirectory(*OutDir, true);
    }

    if (!FFileHelper::SaveStringToFile(OutputString, *OutFilename))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to write manifest file: %s"), *OutFilename));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("output_filename"), OutFilename);
    ResultObj->SetNumberField(TEXT("actor_count"), ActorArray.Num());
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

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateAssetOfClass(const TSharedPtr<FJsonObject>& Params)
{
    // ---- Validate & read inputs ------------------------------------------------
    FString AssetClassName;
    if (!Params->TryGetStringField(TEXT("asset_class"), AssetClassName) || AssetClassName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("Missing 'asset_class' parameter (e.g. \"/Script/Engine.DataAsset\" or \"CurveFloat\")"));
    }

    FString AssetName;
    if (!Params->TryGetStringField(TEXT("name"), AssetName) || AssetName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    FString PackagePath;
    if (!Params->TryGetStringField(TEXT("package_path"), PackagePath) || PackagePath.IsEmpty())
    {
        PackagePath = TEXT("/Game");
    }
    // Normalise: strip trailing slash for IAssetTools::CreateAsset / package building.
    while (PackagePath.Len() > 1 && PackagePath.EndsWith(TEXT("/")))
    {
        PackagePath = PackagePath.LeftChop(1);
    }

    FString FactoryClassName;
    Params->TryGetStringField(TEXT("factory_class"), FactoryClassName);

    // ---- Resolve the asset UClass (path, exact name, "U"-prefixed name) --------
    UClass* AssetClass = nullptr;
    if (AssetClassName.Contains(TEXT(".")) || AssetClassName.Contains(TEXT("/")))
    {
        AssetClass = LoadClass<UObject>(nullptr, *AssetClassName);
        if (!AssetClass)
        {
            // TryFindType handles "/Script/Module.ClassName" style paths without loading.
            AssetClass = UClass::TryFindTypeSlow<UClass>(AssetClassName);
        }
    }
    if (!AssetClass)
    {
        AssetClass = FindFirstObject<UClass>(*AssetClassName, EFindFirstObjectOptions::ExactClass);
    }
    if (!AssetClass)
    {
        const FString PrefixedName = FString::Printf(TEXT("U%s"), *AssetClassName);
        AssetClass = FindFirstObject<UClass>(*PrefixedName, EFindFirstObjectOptions::ExactClass);
    }
    if (!AssetClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Could not resolve asset class: %s"), *AssetClassName));
    }
    if (AssetClass->HasAnyClassFlags(CLASS_Abstract))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset class '%s' is abstract and cannot be instantiated"), *AssetClass->GetName()));
    }

    // ---- Resolve a factory -----------------------------------------------------
    UClass* FactoryClass = nullptr;
    if (!FactoryClassName.IsEmpty())
    {
        if (FactoryClassName.Contains(TEXT(".")) || FactoryClassName.Contains(TEXT("/")))
        {
            FactoryClass = LoadClass<UFactory>(nullptr, *FactoryClassName);
            if (!FactoryClass)
            {
                FactoryClass = UClass::TryFindTypeSlow<UClass>(FactoryClassName);
            }
        }
        if (!FactoryClass)
        {
            FactoryClass = FindFirstObject<UClass>(*FactoryClassName, EFindFirstObjectOptions::ExactClass);
        }
        if (!FactoryClass || !FactoryClass->IsChildOf(UFactory::StaticClass()))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Could not resolve factory class '%s' as a UFactory subclass"), *FactoryClassName));
        }
    }

    UFactory* Factory = nullptr;
    if (FactoryClass)
    {
        Factory = NewObject<UFactory>(GetTransientPackage(), FactoryClass);
    }
    else
    {
        // Auto-discover a factory whose SupportedClass matches the asset class.
        // Iterate every concrete UFactory subclass and inspect its CDO.
        TArray<UClass*> FactoryClasses;
        GetDerivedClasses(UFactory::StaticClass(), FactoryClasses, /*bRecursive=*/true);
        for (UClass* Candidate : FactoryClasses)
        {
            if (!Candidate || Candidate->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists))
            {
                continue;
            }

            UFactory* CandidateCDO = Candidate->GetDefaultObject<UFactory>();
            if (!CandidateCDO)
            {
                continue;
            }

            // GetSupportedClass() may resolve a single supported class; DoesSupportClass()
            // covers factories that support multiple classes (nullptr SupportedClass member).
            const UClass* Supported = CandidateCDO->GetSupportedClass();
            const bool bMatches = (Supported == AssetClass) || CandidateCDO->DoesSupportClass(AssetClass);
            if (bMatches)
            {
                Factory = NewObject<UFactory>(GetTransientPackage(), Candidate);
                break;
            }
        }
    }

    // ---- Create the asset ------------------------------------------------------
    UObject* CreatedAsset = nullptr;
    FString CreationMethod;

    if (Factory)
    {
        // Deliberately do NOT call Factory->ConfigureProperties() — it can present a
        // modal dialog and is unsafe in an automated context.
        IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
        CreatedAsset = AssetTools.CreateAsset(AssetName, PackagePath, AssetClass, Factory);
        CreationMethod = TEXT("factory");
    }

    if (!CreatedAsset)
    {
        // No factory, or the factory's CreateAsset failed: construct the object directly
        // into a new package and register it (works for any concrete, non-abstract class,
        // e.g. DataAsset subclasses, UCurveFloat, etc.).
        const FString FullPackageName = PackagePath / AssetName;

        FText InvalidReason;
        if (!FPackageName::IsValidLongPackageName(FullPackageName, /*bIncludeReadOnlyRoots=*/false, &InvalidReason))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Invalid package name '%s': %s"), *FullPackageName, *InvalidReason.ToString()));
        }

        UPackage* Package = CreatePackage(*FullPackageName);
        if (!Package)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Failed to create package '%s'"), *FullPackageName));
        }
        Package->FullyLoad();

        CreatedAsset = NewObject<UObject>(
            Package, AssetClass, *AssetName, RF_Public | RF_Standalone | RF_Transactional);
        if (CreatedAsset)
        {
            FAssetRegistryModule::AssetCreated(CreatedAsset);
            Package->MarkPackageDirty();
        }
        CreationMethod = TEXT("newobject");
    }

    if (!CreatedAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to create asset '%s' of class '%s'"), *AssetName, *AssetClass->GetName()));
    }

    CreatedAsset->MarkPackageDirty();

    // ---- Save the freshly created asset ---------------------------------------
    const bool bSaved = UEditorAssetLibrary::SaveLoadedAsset(CreatedAsset, /*bOnlyIfIsDirty=*/false);

    // ---- Build response --------------------------------------------------------
    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), AssetName);
    ResultObj->SetStringField(TEXT("asset_path"), CreatedAsset->GetPathName());
    ResultObj->SetStringField(TEXT("asset_class"), AssetClass->GetName());
    ResultObj->SetStringField(TEXT("creation_method"), CreationMethod);
    ResultObj->SetBoolField(TEXT("saved"), bSaved);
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

// =====================================================================
// Phase 3: Actor components
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleAddComponentToActor(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_name' parameter"));
    }

    FString ComponentClassName;
    if (!Params->TryGetStringField(TEXT("component_class"), ComponentClassName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_class' parameter"));
    }

    FString ComponentName;
    Params->TryGetStringField(TEXT("component_name"), ComponentName);

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    // Resolve the component UClass (path, exact name, or "U"-prefixed name).
    UClass* ComponentClass = nullptr;
    if (ComponentClassName.Contains(TEXT(".")) || ComponentClassName.Contains(TEXT("/")))
    {
        ComponentClass = LoadClass<UActorComponent>(nullptr, *ComponentClassName);
    }
    if (!ComponentClass)
    {
        ComponentClass = FindFirstObject<UClass>(*ComponentClassName, EFindFirstObjectOptions::ExactClass);
    }
    if (!ComponentClass)
    {
        const FString PrefixedName = FString::Printf(TEXT("U%s"), *ComponentClassName);
        ComponentClass = FindFirstObject<UClass>(*PrefixedName, EFindFirstObjectOptions::ExactClass);
    }
    if (!ComponentClass || !ComponentClass->IsChildOf(UActorComponent::StaticClass()))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Could not resolve actor component class: %s"), *ComponentClassName));
    }

    const FName NewComponentName = ComponentName.IsEmpty() ? NAME_None : FName(*ComponentName);

    Actor->Modify();
    UActorComponent* NewComponent = NewObject<UActorComponent>(Actor, ComponentClass, NewComponentName);
    if (!NewComponent)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create component"));
    }

    // If it is a scene component, attach it to the actor root (creating one if needed).
    if (USceneComponent* NewSceneComponent = Cast<USceneComponent>(NewComponent))
    {
        USceneComponent* RootComp = Actor->GetRootComponent();
        if (RootComp && RootComp != NewSceneComponent)
        {
            NewSceneComponent->AttachToComponent(RootComp, FAttachmentTransformRules::KeepRelativeTransform);
        }
        else if (!RootComp)
        {
            Actor->SetRootComponent(NewSceneComponent);
        }
    }

    Actor->AddInstanceComponent(NewComponent);
    NewComponent->RegisterComponent();
    Actor->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor_name"), ActorName);
    ResultObj->SetStringField(TEXT("component_name"), NewComponent->GetName());
    ResultObj->SetStringField(TEXT("component_class"), ComponentClass->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleRemoveComponentFromActor(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_name' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
    }

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    UActorComponent* TargetComponent = nullptr;
    TArray<UActorComponent*> Components;
    Actor->GetComponents(Components);
    for (UActorComponent* Component : Components)
    {
        if (Component && Component->GetName() == ComponentName)
        {
            TargetComponent = Component;
            break;
        }
    }

    if (!TargetComponent)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Component '%s' not found on actor '%s'"), *ComponentName, *ActorName));
    }

    Actor->Modify();
    Actor->RemoveInstanceComponent(TargetComponent);
    TargetComponent->UnregisterComponent();
    TargetComponent->DestroyComponent();
    Actor->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor_name"), ActorName);
    ResultObj->SetStringField(TEXT("component_name"), ComponentName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFindActorComponents(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_name' parameter"));
    }

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    TArray<TSharedPtr<FJsonValue>> ComponentArray;
    TArray<UActorComponent*> Components;
    Actor->GetComponents(Components);
    for (UActorComponent* Component : Components)
    {
        if (!Component)
        {
            continue;
        }

        TSharedPtr<FJsonObject> ComponentObj = MakeShared<FJsonObject>();
        ComponentObj->SetStringField(TEXT("name"), Component->GetName());
        ComponentObj->SetStringField(TEXT("class"), Component->GetClass()->GetName());
        ComponentObj->SetBoolField(TEXT("is_scene_component"), Component->IsA(USceneComponent::StaticClass()));
        ComponentArray.Add(MakeShared<FJsonValueObject>(ComponentObj));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor_name"), ActorName);
    ResultObj->SetArrayField(TEXT("components"), ComponentArray);
    ResultObj->SetNumberField(TEXT("count"), ComponentArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetActorComponentTransform(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_name' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
    }

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    USceneComponent* TargetComponent = nullptr;
    TArray<USceneComponent*> SceneComponents;
    Actor->GetComponents(SceneComponents);
    for (USceneComponent* Component : SceneComponents)
    {
        if (Component && Component->GetName() == ComponentName)
        {
            TargetComponent = Component;
            break;
        }
    }

    if (!TargetComponent)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Scene component '%s' not found on actor '%s'"), *ComponentName, *ActorName));
    }

    TargetComponent->Modify();

    if (Params->HasField(TEXT("location")))
    {
        TargetComponent->SetRelativeLocation(FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("location")));
    }
    if (Params->HasField(TEXT("rotation")))
    {
        TargetComponent->SetRelativeRotation(FUnrealMCPCommonUtils::GetRotatorFromJson(Params, TEXT("rotation")));
    }
    if (Params->HasField(TEXT("scale")))
    {
        TargetComponent->SetRelativeScale3D(FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("scale")));
    }

    Actor->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor_name"), ActorName);
    ResultObj->SetStringField(TEXT("component_name"), ComponentName);
    return ResultObj;
}

// =====================================================================
// Phase 3: Actor queries by folder / level
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFindActorsByFolder(const TSharedPtr<FJsonObject>& Params)
{
    FString FolderPath;
    if (!Params->TryGetStringField(TEXT("folder_path"), FolderPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'folder_path' parameter"));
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
        if (!Actor)
        {
            continue;
        }

        const FString ActorFolder = Actor->GetFolderPath().ToString();
        if (ActorFolder.Equals(FolderPath, ESearchCase::IgnoreCase)
            || ActorFolder.StartsWith(FolderPath + TEXT("/"), ESearchCase::IgnoreCase))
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

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFindActorsByLevel(const TSharedPtr<FJsonObject>& Params)
{
    FString LevelName;
    if (!Params->TryGetStringField(TEXT("level_name"), LevelName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'level_name' parameter"));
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
        if (!Actor)
        {
            continue;
        }

        ULevel* Level = Actor->GetLevel();
        if (!Level)
        {
            continue;
        }

        // Match against the owning package name (e.g. /Game/Maps/SubLevel) which
        // contains the sublevel/persistent-level name.
        const FString PackageName = Level->GetOutermost()->GetName();
        const FString ShortName = FPackageName::GetShortName(PackageName);
        if (PackageName.Contains(LevelName) || ShortName.Equals(LevelName, ESearchCase::IgnoreCase))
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
// Phase 3: Viewport / details
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFrameSelectedViewport(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("GEditor is not available"));
    }

    TArray<AActor*> SelectedActors;
    USelection* Selection = GEditor->GetSelectedActors();
    if (Selection)
    {
        for (int32 i = 0; i < Selection->Num(); ++i)
        {
            AActor* Actor = Cast<AActor>(Selection->GetSelectedObject(i));
            if (Actor)
            {
                SelectedActors.Add(Actor);
            }
        }
    }

    if (SelectedActors.Num() == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No actors selected to frame"));
    }

    GEditor->MoveViewportCamerasToActor(SelectedActors, /*bActiveViewportOnly=*/false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetNumberField(TEXT("framed_count"), SelectedActors.Num());
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Framed %d selected actor(s)"), SelectedActors.Num()));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleOpenActorDetails(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("GEditor is not available"));
    }

    AActor* Actor = FindActorByNameExact(ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Actor not found: %s"), *ActorName));
    }

    GEditor->SelectNone(true, true, false);
    GEditor->SelectActor(Actor, true, true, false);
    GEditor->NoteSelectionChange();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), ActorName);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Selected actor '%s' and updated details panel"), *ActorName));
    return ResultObj;
}

// =====================================================================
// Phase 3: Level operations
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleDuplicateLevel(const TSharedPtr<FJsonObject>& Params)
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
            FString::Printf(TEXT("Source level not found: %s"), *SourcePath));
    }

    UEditorAssetLibrary::MakeDirectory(DestinationPath);
    const FString DestinationAssetPath = DestinationPath + TEXT("/") + DestinationName;

    if (!UEditorAssetLibrary::DuplicateAsset(SourcePath, DestinationAssetPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to duplicate level to: %s"), *DestinationAssetPath));
    }

    UEditorAssetLibrary::SaveAsset(DestinationAssetPath, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("source_path"), SourcePath);
    ResultObj->SetStringField(TEXT("level_path"), DestinationAssetPath);
    return ResultObj;
}

// =====================================================================
// Phase 3: Material tools
// =====================================================================

namespace
{
TSharedPtr<FJsonObject> CreateDomainMaterial(
    const TSharedPtr<FJsonObject>& Params,
    EMaterialDomain Domain,
    EBlendMode BlendMode,
    bool bSetBlendMode,
    const TCHAR* DefaultFolder)
{
    FString MaterialName;
    if (!Params->TryGetStringField(TEXT("material_name"), MaterialName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_name' parameter"));
    }

    FString DestinationPath;
    if (!Params->TryGetStringField(TEXT("destination_path"), DestinationPath))
    {
        DestinationPath = DefaultFolder;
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

    NewMaterial->MaterialDomain = Domain;
    if (bSetBlendMode)
    {
        NewMaterial->BlendMode = BlendMode;
    }
    NewMaterial->PreEditChange(nullptr);
    NewMaterial->PostEditChange();
    NewMaterial->MarkPackageDirty();

    const FString AssetPath = DestinationPath / MaterialName;
    UEditorAssetLibrary::SaveLoadedAsset(NewMaterial, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("material_path"), NewMaterial->GetPathName());
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Created material '%s'"), *AssetPath));
    return ResultObj;
}
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateDecalMaterial(const TSharedPtr<FJsonObject>& Params)
{
    return CreateDomainMaterial(Params, MD_DeferredDecal, BLEND_Translucent, true, TEXT("/Game/Materials"));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreatePostProcessMaterial(const TSharedPtr<FJsonObject>& Params)
{
    return CreateDomainMaterial(Params, MD_PostProcess, BLEND_Opaque, false, TEXT("/Game/Materials"));
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCopyMaterialInstanceParameters(const TSharedPtr<FJsonObject>& Params)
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

    UObject* SourceAsset = UEditorAssetLibrary::LoadAsset(SourcePath);
    UMaterialInstanceConstant* SourceInstance = Cast<UMaterialInstanceConstant>(SourceAsset);
    if (!SourceInstance)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Source is not a material instance constant: %s"), *SourcePath));
    }

    UObject* DestAsset = UEditorAssetLibrary::LoadAsset(DestinationPath);
    UMaterialInstanceConstant* DestInstance = Cast<UMaterialInstanceConstant>(DestAsset);
    if (!DestInstance)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Destination is not a material instance constant: %s"), *DestinationPath));
    }

    int32 ScalarCount = 0;
    int32 VectorCount = 0;
    int32 TextureCount = 0;

    TArray<FName> ScalarNames;
    UMaterialEditingLibrary::GetScalarParameterNames(SourceInstance, ScalarNames);
    for (const FName& ParamName : ScalarNames)
    {
        const float Value = UMaterialEditingLibrary::GetMaterialInstanceScalarParameterValue(SourceInstance, ParamName);
        if (UMaterialEditingLibrary::SetMaterialInstanceScalarParameterValue(DestInstance, ParamName, Value))
        {
            ++ScalarCount;
        }
    }

    TArray<FName> VectorNames;
    UMaterialEditingLibrary::GetVectorParameterNames(SourceInstance, VectorNames);
    for (const FName& ParamName : VectorNames)
    {
        const FLinearColor Value = UMaterialEditingLibrary::GetMaterialInstanceVectorParameterValue(SourceInstance, ParamName);
        if (UMaterialEditingLibrary::SetMaterialInstanceVectorParameterValue(DestInstance, ParamName, Value))
        {
            ++VectorCount;
        }
    }

    TArray<FName> TextureNames;
    UMaterialEditingLibrary::GetTextureParameterNames(SourceInstance, TextureNames);
    for (const FName& ParamName : TextureNames)
    {
        UTexture* Value = UMaterialEditingLibrary::GetMaterialInstanceTextureParameterValue(SourceInstance, ParamName);
        if (Value && UMaterialEditingLibrary::SetMaterialInstanceTextureParameterValue(DestInstance, ParamName, Value))
        {
            ++TextureCount;
        }
    }

    DestInstance->PostEditChange();
    DestInstance->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(DestInstance, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("source_path"), SourcePath);
    ResultObj->SetStringField(TEXT("destination_path"), DestinationPath);
    ResultObj->SetNumberField(TEXT("scalar_copied"), ScalarCount);
    ResultObj->SetNumberField(TEXT("vector_copied"), VectorCount);
    ResultObj->SetNumberField(TEXT("texture_copied"), TextureCount);
    return ResultObj;
}

// =====================================================================
// Phase 3: Texture properties
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetTextureProperties(const TSharedPtr<FJsonObject>& Params)
{
    FString TexturePath;
    if (!Params->TryGetStringField(TEXT("texture_path"), TexturePath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'texture_path' parameter"));
    }

    UObject* Asset = UEditorAssetLibrary::LoadAsset(TexturePath);
    UTexture2D* Texture = Cast<UTexture2D>(Asset);
    if (!Texture)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a Texture2D: %s"), *TexturePath));
    }

    Texture->Modify();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("texture_path"), TexturePath);

    // LODGroup (TextureGroup enum by name, e.g. "TEXTUREGROUP_World")
    FString LODGroupName;
    if (Params->TryGetStringField(TEXT("lod_group"), LODGroupName) && !LODGroupName.IsEmpty())
    {
        UEnum* GroupEnum = StaticEnum<TextureGroup>();
        int64 EnumValue = GroupEnum ? GroupEnum->GetValueByNameString(LODGroupName) : INDEX_NONE;
        if (EnumValue == INDEX_NONE && GroupEnum)
        {
            EnumValue = GroupEnum->GetValueByNameString(TEXT("TEXTUREGROUP_") + LODGroupName);
        }
        if (EnumValue == INDEX_NONE)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Invalid lod_group (TextureGroup): %s"), *LODGroupName));
        }
        Texture->LODGroup = static_cast<TextureGroup>(EnumValue);
        ResultObj->SetStringField(TEXT("lod_group"), LODGroupName);
    }

    // CompressionSettings (TextureCompressionSettings enum by name, e.g. "TC_Normalmap")
    FString CompressionName;
    if (Params->TryGetStringField(TEXT("compression_settings"), CompressionName) && !CompressionName.IsEmpty())
    {
        UEnum* CompressionEnum = StaticEnum<TextureCompressionSettings>();
        int64 EnumValue = CompressionEnum ? CompressionEnum->GetValueByNameString(CompressionName) : INDEX_NONE;
        if (EnumValue == INDEX_NONE && CompressionEnum)
        {
            EnumValue = CompressionEnum->GetValueByNameString(TEXT("TC_") + CompressionName);
        }
        if (EnumValue == INDEX_NONE)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Invalid compression_settings (TextureCompressionSettings): %s"), *CompressionName));
        }
        Texture->CompressionSettings = static_cast<TextureCompressionSettings>(EnumValue);
        ResultObj->SetStringField(TEXT("compression_settings"), CompressionName);
    }

    // SRGB
    bool bSRGB = false;
    if (Params->TryGetBoolField(TEXT("srgb"), bSRGB))
    {
        Texture->SRGB = bSRGB;
        ResultObj->SetBoolField(TEXT("srgb"), bSRGB);
    }

    // VirtualTextureStreaming
    bool bVirtualTexture = false;
    if (Params->TryGetBoolField(TEXT("virtual_texture_streaming"), bVirtualTexture))
    {
        Texture->VirtualTextureStreaming = bVirtualTexture;
        ResultObj->SetBoolField(TEXT("virtual_texture_streaming"), bVirtualTexture);
    }

    Texture->PostEditChange();
    Texture->UpdateResource();
    Texture->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Texture, false);

    return ResultObj;
}

// ============================================================================
// Material graph authoring helpers
// ============================================================================

namespace
{
    /** Resolve a UMaterialExpression subclass by name. Accepts short name, "U"-prefixed,
     *  /Script/Engine.<Name> path, or any full class path. */
    UClass* ResolveMaterialExpressionClass(const FString& ClassName)
    {
        if (ClassName.IsEmpty())
        {
            return nullptr;
        }

        UClass* FoundClass = nullptr;

        // Full path (contains '.' or '/') -> LoadClass
        if (ClassName.Contains(TEXT(".")) || ClassName.Contains(TEXT("/")))
        {
            FoundClass = LoadClass<UMaterialExpression>(nullptr, *ClassName);
        }

        // Try /Script/Engine.<Name>
        if (!FoundClass)
        {
            const FString ScriptPath = FString::Printf(TEXT("/Script/Engine.%s"), *ClassName);
            FoundClass = LoadClass<UMaterialExpression>(nullptr, *ScriptPath);
        }

        // Exact name lookup
        if (!FoundClass)
        {
            FoundClass = FindFirstObject<UClass>(*ClassName, EFindFirstObjectOptions::ExactClass);
        }

        // "U"-prefixed name lookup
        if (!FoundClass)
        {
            const FString PrefixedName = FString::Printf(TEXT("U%s"), *ClassName);
            FoundClass = FindFirstObject<UClass>(*PrefixedName, EFindFirstObjectOptions::ExactClass);
        }

        if (FoundClass && FoundClass->IsChildOf(UMaterialExpression::StaticClass()))
        {
            return FoundClass;
        }

        return nullptr;
    }

    /** Find a material expression on a material by its object name (GetName). */
    UMaterialExpression* FindMaterialExpressionByName(UMaterial* Material, const FString& ExpressionId)
    {
        if (!Material || ExpressionId.IsEmpty())
        {
            return nullptr;
        }

        for (UMaterialExpression* Expression : Material->GetExpressions())
        {
            if (Expression && Expression->GetName() == ExpressionId)
            {
                return Expression;
            }
        }
        return nullptr;
    }

    /** Resolve an EMaterialProperty value from a friendly name (e.g. "BaseColor", "MP_BaseColor"). */
    bool ResolveMaterialProperty(const FString& PropertyName, EMaterialProperty& OutProperty)
    {
        struct FPropertyAlias
        {
            const TCHAR* Name;
            EMaterialProperty Property;
        };

        static const FPropertyAlias Aliases[] = {
            {TEXT("BaseColor"), MP_BaseColor},
            {TEXT("Metallic"), MP_Metallic},
            {TEXT("Specular"), MP_Specular},
            {TEXT("Roughness"), MP_Roughness},
            {TEXT("Anisotropy"), MP_Anisotropy},
            {TEXT("EmissiveColor"), MP_EmissiveColor},
            {TEXT("Emissive"), MP_EmissiveColor},
            {TEXT("Opacity"), MP_Opacity},
            {TEXT("OpacityMask"), MP_OpacityMask},
            {TEXT("Normal"), MP_Normal},
            {TEXT("Tangent"), MP_Tangent},
            {TEXT("WorldPositionOffset"), MP_WorldPositionOffset},
            {TEXT("SubsurfaceColor"), MP_SubsurfaceColor},
            {TEXT("AmbientOcclusion"), MP_AmbientOcclusion},
            {TEXT("Refraction"), MP_Refraction},
            {TEXT("PixelDepthOffset"), MP_PixelDepthOffset},
            {TEXT("Displacement"), MP_Displacement},
        };

        for (const FPropertyAlias& Alias : Aliases)
        {
            if (PropertyName.Equals(Alias.Name, ESearchCase::IgnoreCase)
                || PropertyName.Equals(FString(TEXT("MP_")) + Alias.Name, ESearchCase::IgnoreCase))
            {
                OutProperty = Alias.Property;
                return true;
            }
        }
        return false;
    }

    /** Resolve an EFunctionInputType from a friendly name (e.g. "Scalar", "Vector3", "Texture2D"). */
    bool ResolveFunctionInputType(const FString& TypeName, EFunctionInputType& OutType)
    {
        struct FInputTypeAlias
        {
            const TCHAR* Name;
            EFunctionInputType Type;
        };

        static const FInputTypeAlias Aliases[] = {
            {TEXT("Scalar"), FunctionInput_Scalar},
            {TEXT("Vector2"), FunctionInput_Vector2},
            {TEXT("Vector3"), FunctionInput_Vector3},
            {TEXT("Vector4"), FunctionInput_Vector4},
            {TEXT("Texture2D"), FunctionInput_Texture2D},
            {TEXT("TextureCube"), FunctionInput_TextureCube},
            {TEXT("Texture2DArray"), FunctionInput_Texture2DArray},
            {TEXT("VolumeTexture"), FunctionInput_VolumeTexture},
            {TEXT("StaticBool"), FunctionInput_StaticBool},
            {TEXT("Bool"), FunctionInput_Bool},
            {TEXT("MaterialAttributes"), FunctionInput_MaterialAttributes},
        };

        for (const FInputTypeAlias& Alias : Aliases)
        {
            if (TypeName.Equals(Alias.Name, ESearchCase::IgnoreCase)
                || TypeName.Equals(FString(TEXT("FunctionInput_")) + Alias.Name, ESearchCase::IgnoreCase))
            {
                OutType = Alias.Type;
                return true;
            }
        }
        return false;
    }

    /** Apply optional common fields (parameter name, constant value, texture) onto a freshly
     *  created material expression. Mutates the expression in place. */
    void ApplyExpressionFields(UMaterialExpression* Expression, const TSharedPtr<FJsonObject>& Params)
    {
        if (!Expression)
        {
            return;
        }

        // Parameter name (for any UMaterialExpressionParameter subclass)
        FString ParameterName;
        if (Params->TryGetStringField(TEXT("parameter_name"), ParameterName) && !ParameterName.IsEmpty())
        {
            if (UMaterialExpressionParameter* ParamExpr = Cast<UMaterialExpressionParameter>(Expression))
            {
                ParamExpr->ParameterName = FName(*ParameterName);
            }
            else if (UMaterialExpressionTextureSampleParameter* TexParam = Cast<UMaterialExpressionTextureSampleParameter>(Expression))
            {
                TexParam->ParameterName = FName(*ParameterName);
            }
        }

        // Scalar constant / default value
        double ScalarValue = 0.0;
        if (Params->TryGetNumberField(TEXT("scalar_value"), ScalarValue))
        {
            if (UMaterialExpressionConstant* ConstExpr = Cast<UMaterialExpressionConstant>(Expression))
            {
                ConstExpr->R = (float)ScalarValue;
            }
            else if (UMaterialExpressionScalarParameter* ScalarParam = Cast<UMaterialExpressionScalarParameter>(Expression))
            {
                ScalarParam->DefaultValue = (float)ScalarValue;
            }
        }

        // Vector constant / default value (RGBA array)
        const TArray<TSharedPtr<FJsonValue>>* VectorArray = nullptr;
        if (Params->TryGetArrayField(TEXT("vector_value"), VectorArray) && VectorArray->Num() >= 3)
        {
            const float R = (float)(*VectorArray)[0]->AsNumber();
            const float G = (float)(*VectorArray)[1]->AsNumber();
            const float B = (float)(*VectorArray)[2]->AsNumber();
            const float A = VectorArray->Num() > 3 ? (float)(*VectorArray)[3]->AsNumber() : 1.0f;
            const FLinearColor Color(R, G, B, A);

            if (UMaterialExpressionConstant3Vector* C3 = Cast<UMaterialExpressionConstant3Vector>(Expression))
            {
                C3->Constant = Color;
            }
            else if (UMaterialExpressionConstant4Vector* C4 = Cast<UMaterialExpressionConstant4Vector>(Expression))
            {
                C4->Constant = Color;
            }
            else if (UMaterialExpressionVectorParameter* VectorParam = Cast<UMaterialExpressionVectorParameter>(Expression))
            {
                VectorParam->DefaultValue = Color;
            }
        }

        // Texture asset (for TextureSample / TextureBase subclasses)
        FString TexturePath;
        if (Params->TryGetStringField(TEXT("texture_path"), TexturePath) && !TexturePath.IsEmpty())
        {
            if (UMaterialExpressionTextureBase* TexExpr = Cast<UMaterialExpressionTextureBase>(Expression))
            {
                if (UTexture* Texture = Cast<UTexture>(UEditorAssetLibrary::LoadAsset(TexturePath)))
                {
                    TexExpr->Texture = Texture;
                }
            }
        }

        // Texture coordinate index / tiling
        if (UMaterialExpressionTextureCoordinate* TexCoord = Cast<UMaterialExpressionTextureCoordinate>(Expression))
        {
            int32 CoordinateIndex = 0;
            if (Params->TryGetNumberField(TEXT("coordinate_index"), CoordinateIndex))
            {
                TexCoord->CoordinateIndex = CoordinateIndex;
            }
            double UTiling = 0.0;
            if (Params->TryGetNumberField(TEXT("u_tiling"), UTiling))
            {
                TexCoord->UTiling = (float)UTiling;
            }
            double VTiling = 0.0;
            if (Params->TryGetNumberField(TEXT("v_tiling"), VTiling))
            {
                TexCoord->VTiling = (float)VTiling;
            }
        }
    }
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleAddMaterialExpression(const TSharedPtr<FJsonObject>& Params)
{
    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_path' parameter"));
    }

    FString ExpressionClassName;
    if (!Params->TryGetStringField(TEXT("expression_class"), ExpressionClassName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'expression_class' parameter"));
    }

    UMaterial* Material = Cast<UMaterial>(UEditorAssetLibrary::LoadAsset(MaterialPath));
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a UMaterial: %s"), *MaterialPath));
    }

    UClass* ExpressionClass = ResolveMaterialExpressionClass(ExpressionClassName);
    if (!ExpressionClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Could not resolve material expression class: %s"), *ExpressionClassName));
    }

    int32 NodePosX = 0;
    int32 NodePosY = 0;
    Params->TryGetNumberField(TEXT("node_pos_x"), NodePosX);
    Params->TryGetNumberField(TEXT("node_pos_y"), NodePosY);

    UMaterialExpression* NewExpression = UMaterialEditingLibrary::CreateMaterialExpression(
        Material, ExpressionClass, NodePosX, NodePosY);
    if (!NewExpression)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create material expression"));
    }

    ApplyExpressionFields(NewExpression, Params);

    Material->PostEditChange();
    Material->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Material, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("material_path"), MaterialPath);
    ResultObj->SetStringField(TEXT("expression_id"), NewExpression->GetName());
    ResultObj->SetStringField(TEXT("expression_class"), ExpressionClass->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleConnectMaterialExpressions(const TSharedPtr<FJsonObject>& Params)
{
    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_path' parameter"));
    }

    FString FromExpressionId;
    if (!Params->TryGetStringField(TEXT("from_expression"), FromExpressionId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'from_expression' parameter"));
    }

    UMaterial* Material = Cast<UMaterial>(UEditorAssetLibrary::LoadAsset(MaterialPath));
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a UMaterial: %s"), *MaterialPath));
    }

    UMaterialExpression* FromExpression = FindMaterialExpressionByName(Material, FromExpressionId);
    if (!FromExpression)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("From expression not found: %s"), *FromExpressionId));
    }

    // FromOutputName is optional (empty -> first output)
    FString FromOutputName;
    Params->TryGetStringField(TEXT("from_output"), FromOutputName);

    bool bConnected = false;

    // Two modes: connect to a material property, or connect to another expression's input.
    FString MaterialPropertyName;
    FString ToExpressionId;

    if (Params->TryGetStringField(TEXT("to_property"), MaterialPropertyName) && !MaterialPropertyName.IsEmpty())
    {
        EMaterialProperty MaterialProperty = MP_BaseColor;
        if (!ResolveMaterialProperty(MaterialPropertyName, MaterialProperty))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Unknown material property: %s"), *MaterialPropertyName));
        }

        bConnected = UMaterialEditingLibrary::ConnectMaterialProperty(FromExpression, FromOutputName, MaterialProperty);
    }
    else if (Params->TryGetStringField(TEXT("to_expression"), ToExpressionId) && !ToExpressionId.IsEmpty())
    {
        UMaterialExpression* ToExpression = FindMaterialExpressionByName(Material, ToExpressionId);
        if (!ToExpression)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("To expression not found: %s"), *ToExpressionId));
        }

        FString ToInputName;
        Params->TryGetStringField(TEXT("to_input"), ToInputName);

        bConnected = UMaterialEditingLibrary::ConnectMaterialExpressions(FromExpression, FromOutputName, ToExpression, ToInputName);
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("Must provide either 'to_property' or 'to_expression'"));
    }

    if (!bConnected)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create connection (check output/input names)"));
    }

    Material->PostEditChange();
    Material->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Material, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("material_path"), MaterialPath);
    ResultObj->SetStringField(TEXT("from_expression"), FromExpressionId);
    if (!MaterialPropertyName.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("to_property"), MaterialPropertyName);
    }
    if (!ToExpressionId.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("to_expression"), ToExpressionId);
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleSetMaterialExpressionParameter(const TSharedPtr<FJsonObject>& Params)
{
    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_path' parameter"));
    }

    FString ExpressionId;
    if (!Params->TryGetStringField(TEXT("expression_id"), ExpressionId))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'expression_id' parameter"));
    }

    UMaterial* Material = Cast<UMaterial>(UEditorAssetLibrary::LoadAsset(MaterialPath));
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a UMaterial: %s"), *MaterialPath));
    }

    UMaterialExpression* Expression = FindMaterialExpressionByName(Material, ExpressionId);
    if (!Expression)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Expression not found: %s"), *ExpressionId));
    }

    ApplyExpressionFields(Expression, Params);

    Expression->PostEditChange();
    Material->PostEditChange();
    Material->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Material, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("material_path"), MaterialPath);
    ResultObj->SetStringField(TEXT("expression_id"), ExpressionId);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleRecompileMaterial(const TSharedPtr<FJsonObject>& Params)
{
    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_path' parameter"));
    }

    UMaterial* Material = Cast<UMaterial>(UEditorAssetLibrary::LoadAsset(MaterialPath));
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a UMaterial: %s"), *MaterialPath));
    }

    UMaterialEditingLibrary::RecompileMaterial(Material);

    Material->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Material, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("material_path"), MaterialPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateMaterialFunction(const TSharedPtr<FJsonObject>& Params)
{
    FString FunctionName;
    if (!Params->TryGetStringField(TEXT("function_name"), FunctionName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'function_name' parameter"));
    }

    FString DestinationPath = TEXT("/Game/Materials");
    Params->TryGetStringField(TEXT("destination_path"), DestinationPath);

    UEditorAssetLibrary::MakeDirectory(DestinationPath);

    UMaterialFunctionFactoryNew* Factory = NewObject<UMaterialFunctionFactoryNew>();
    FAssetToolsModule& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools"));
    UObject* CreatedAsset = AssetToolsModule.Get().CreateAsset(
        FunctionName, DestinationPath, UMaterialFunction::StaticClass(), Factory);

    UMaterialFunction* NewFunction = Cast<UMaterialFunction>(CreatedAsset);
    if (!NewFunction)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create material function"));
    }

    const FString AssetPath = DestinationPath / FunctionName;
    UEditorAssetLibrary::SaveAsset(AssetPath, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("function_path"), NewFunction->GetPathName());
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Created material function '%s'"), *AssetPath));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleAddMaterialFunctionInput(const TSharedPtr<FJsonObject>& Params)
{
    FString FunctionPath;
    if (!Params->TryGetStringField(TEXT("function_path"), FunctionPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'function_path' parameter"));
    }

    FString InputName;
    if (!Params->TryGetStringField(TEXT("input_name"), InputName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'input_name' parameter"));
    }

    UMaterialFunction* Function = Cast<UMaterialFunction>(UEditorAssetLibrary::LoadAsset(FunctionPath));
    if (!Function)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a UMaterialFunction: %s"), *FunctionPath));
    }

    int32 NodePosX = 0;
    int32 NodePosY = 0;
    Params->TryGetNumberField(TEXT("node_pos_x"), NodePosX);
    Params->TryGetNumberField(TEXT("node_pos_y"), NodePosY);

    UMaterialExpression* NewExpr = UMaterialEditingLibrary::CreateMaterialExpressionInFunction(
        Function, UMaterialExpressionFunctionInput::StaticClass(), NodePosX, NodePosY);
    UMaterialExpressionFunctionInput* InputExpr = Cast<UMaterialExpressionFunctionInput>(NewExpr);
    if (!InputExpr)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create function input expression"));
    }

    InputExpr->InputName = FName(*InputName);

    // Optional input type
    FString InputTypeName;
    if (Params->TryGetStringField(TEXT("input_type"), InputTypeName) && !InputTypeName.IsEmpty())
    {
        EFunctionInputType InputType = FunctionInput_Scalar;
        if (ResolveFunctionInputType(InputTypeName, InputType))
        {
            InputExpr->InputType = InputType;
        }
    }

    InputExpr->PostEditChange();
    UMaterialEditingLibrary::UpdateMaterialFunction(Function, nullptr);
    Function->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Function, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("function_path"), FunctionPath);
    ResultObj->SetStringField(TEXT("input_name"), InputName);
    ResultObj->SetStringField(TEXT("expression_id"), InputExpr->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleAddMaterialFunctionOutput(const TSharedPtr<FJsonObject>& Params)
{
    FString FunctionPath;
    if (!Params->TryGetStringField(TEXT("function_path"), FunctionPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'function_path' parameter"));
    }

    FString OutputName;
    if (!Params->TryGetStringField(TEXT("output_name"), OutputName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'output_name' parameter"));
    }

    UMaterialFunction* Function = Cast<UMaterialFunction>(UEditorAssetLibrary::LoadAsset(FunctionPath));
    if (!Function)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a UMaterialFunction: %s"), *FunctionPath));
    }

    int32 NodePosX = 0;
    int32 NodePosY = 0;
    Params->TryGetNumberField(TEXT("node_pos_x"), NodePosX);
    Params->TryGetNumberField(TEXT("node_pos_y"), NodePosY);

    UMaterialExpression* NewExpr = UMaterialEditingLibrary::CreateMaterialExpressionInFunction(
        Function, UMaterialExpressionFunctionOutput::StaticClass(), NodePosX, NodePosY);
    UMaterialExpressionFunctionOutput* OutputExpr = Cast<UMaterialExpressionFunctionOutput>(NewExpr);
    if (!OutputExpr)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create function output expression"));
    }

    OutputExpr->OutputName = FName(*OutputName);

    OutputExpr->PostEditChange();
    UMaterialEditingLibrary::UpdateMaterialFunction(Function, nullptr);
    Function->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Function, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("function_path"), FunctionPath);
    ResultObj->SetStringField(TEXT("output_name"), OutputName);
    ResultObj->SetStringField(TEXT("expression_id"), OutputExpr->GetName());
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Phase: asset-qol — migrate_asset
// ---------------------------------------------------------------------------
TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleMigrateAsset(const TSharedPtr<FJsonObject>& Params)
{
    // Collect requested asset paths from either 'asset_paths' (array) or 'asset_path' (string).
    TArray<FString> AssetPaths;

    const TArray<TSharedPtr<FJsonValue>>* PathsArray = nullptr;
    if (Params->TryGetArrayField(TEXT("asset_paths"), PathsArray) && PathsArray)
    {
        for (const TSharedPtr<FJsonValue>& Value : *PathsArray)
        {
            if (Value.IsValid())
            {
                const FString Entry = Value->AsString();
                if (!Entry.IsEmpty())
                {
                    AssetPaths.Add(Entry);
                }
            }
        }
    }

    FString SingleAssetPath;
    if (Params->TryGetStringField(TEXT("asset_path"), SingleAssetPath) && !SingleAssetPath.IsEmpty())
    {
        AssetPaths.AddUnique(SingleAssetPath);
    }

    if (AssetPaths.Num() == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'asset_paths' (array) or 'asset_path' (string) parameter"));
    }

    // Resolve each asset path to its package name (FName). MigratePackages operates on packages.
    TArray<FName> PackageNamesToMigrate;
    TArray<TSharedPtr<FJsonValue>> MigratedJson;
    for (const FString& AssetPath : AssetPaths)
    {
        UObject* Asset = UEditorAssetLibrary::LoadAsset(AssetPath);
        if (!Asset)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Asset not found: %s"), *AssetPath));
        }

        UPackage* Package = Asset->GetOutermost();
        if (!Package)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Could not resolve package for asset: %s"), *AssetPath));
        }

        const FName PackageName = Package->GetFName();
        PackageNamesToMigrate.AddUnique(PackageName);
        MigratedJson.Add(MakeShared<FJsonValueString>(PackageName.ToString()));
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools")).Get();

    // Optional destination content root/folder. When provided, use the overload that accepts a
    // destination path plus headless-friendly options (bPrompt=false suppresses the migrate dialog).
    FString DestinationPath;
    const bool bHasDestination = Params->TryGetStringField(TEXT("destination_path"), DestinationPath) && !DestinationPath.IsEmpty();

    if (bHasDestination)
    {
        FMigrationOptions Options;
        Options.bPrompt = false;
        Options.bIgnoreDependencies = false;
        Options.AssetConflict = EAssetMigrationConflict::Overwrite;
        AssetTools.MigratePackages(PackageNamesToMigrate, DestinationPath, Options);
    }
    else
    {
        // Legacy overload: may present a destination picker dialog in an interactive editor session.
        AssetTools.MigratePackages(PackageNamesToMigrate);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("migrated_packages"), MigratedJson);
    ResultObj->SetNumberField(TEXT("count"), PackageNamesToMigrate.Num());
    if (bHasDestination)
    {
        ResultObj->SetStringField(TEXT("destination_path"), DestinationPath);
    }
    else
    {
        ResultObj->SetStringField(TEXT("note"),
            TEXT("No destination_path supplied; MigratePackages may prompt for a destination in an interactive editor session."));
    }
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Phase: asset-qol — fixup_redirectors
// ---------------------------------------------------------------------------
TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleFixupRedirectors(const TSharedPtr<FJsonObject>& Params)
{
    FString SearchPath = TEXT("/Game");
    Params->TryGetStringField(TEXT("path"), SearchPath);

    if (SearchPath.IsEmpty())
    {
        SearchPath = TEXT("/Game");
    }

    FAssetRegistryModule& AssetRegistryModule =
        FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));

    // Gather all UObjectRedirector assets under the requested content path.
    FARFilter Filter;
    Filter.bRecursivePaths = true;
    Filter.bRecursiveClasses = false;
    Filter.PackagePaths.Add(*SearchPath);
    Filter.ClassPaths.Add(UObjectRedirector::StaticClass()->GetClassPathName());

    TArray<FAssetData> RedirectorAssets;
    AssetRegistryModule.Get().GetAssets(Filter, RedirectorAssets);

    if (RedirectorAssets.Num() == 0)
    {
        TSharedPtr<FJsonObject> EmptyResult = MakeShared<FJsonObject>();
        EmptyResult->SetBoolField(TEXT("success"), true);
        EmptyResult->SetStringField(TEXT("path"), SearchPath);
        EmptyResult->SetNumberField(TEXT("count"), 0);
        EmptyResult->SetStringField(TEXT("message"), TEXT("No redirectors found under path"));
        return EmptyResult;
    }

    // Load each redirector object. Loading the asset forces the redirector to resolve.
    TArray<UObjectRedirector*> Redirectors;
    for (const FAssetData& AssetData : RedirectorAssets)
    {
        if (UObjectRedirector* Redirector = Cast<UObjectRedirector>(AssetData.GetAsset()))
        {
            Redirectors.Add(Redirector);
        }
    }

    if (Redirectors.Num() == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Found %d redirector entries but none could be loaded under: %s"),
                RedirectorAssets.Num(), *SearchPath));
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools")).Get();
    // bCheckoutDialogPrompt=false for headless operation; delete the fixed-up redirectors afterwards.
    AssetTools.FixupReferencers(Redirectors, /*bCheckoutDialogPrompt=*/false, ERedirectFixupMode::DeleteFixedUpRedirectors);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("path"), SearchPath);
    ResultObj->SetNumberField(TEXT("count"), Redirectors.Num());
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Phase: asset-qol — generate_thumbnail
// ---------------------------------------------------------------------------
TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleGenerateThumbnail(const TSharedPtr<FJsonObject>& Params)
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
            FString::Printf(TEXT("Asset not found: %s"), *AssetPath));
    }

    UPackage* Package = Asset->GetOutermost();
    if (!Package)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Could not resolve package for asset: %s"), *AssetPath));
    }

    // Render and cache the thumbnail into the package's thumbnail map.
    FObjectThumbnail* GeneratedThumbnail = ThumbnailTools::GenerateThumbnailForObjectToSaveToDisk(Asset);
    if (!GeneratedThumbnail)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to generate thumbnail for asset: %s"), *AssetPath));
    }

    // Persist so the regenerated thumbnail is written with the package.
    Package->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Asset, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("asset_path"), AssetPath);
    ResultObj->SetNumberField(TEXT("width"), GeneratedThumbnail->GetImageWidth());
    ResultObj->SetNumberField(TEXT("height"), GeneratedThumbnail->GetImageHeight());
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Phase: asset-qol — create_material_instance_dynamic
// ---------------------------------------------------------------------------
TSharedPtr<FJsonObject> FUnrealMCPEditorCommands::HandleCreateMaterialInstanceDynamic(const TSharedPtr<FJsonObject>& Params)
{
    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_name' parameter"));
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

    UMeshComponent* MeshComponent = ComponentName.IsEmpty()
        ? FindFirstMeshComponent(Actor)
        : FindMeshComponentByName(Actor, ComponentName);

    if (!MeshComponent)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No matching mesh component found on actor"));
    }

    // Optionally use an explicit parent material; otherwise derive from the component's current material.
    UMaterialInterface* ParentMaterial = nullptr;
    FString ParentMaterialPath;
    if (Params->TryGetStringField(TEXT("parent_material_path"), ParentMaterialPath) && !ParentMaterialPath.IsEmpty())
    {
        UObject* MaterialAsset = UEditorAssetLibrary::LoadAsset(ParentMaterialPath);
        ParentMaterial = Cast<UMaterialInterface>(MaterialAsset);
        if (!ParentMaterial)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Asset is not a material interface: %s"), *ParentMaterialPath));
        }
    }

    UMaterialInstanceDynamic* MID = nullptr;
    if (ParentMaterial)
    {
        // Create a MID from the explicit parent material and assign it to the slot.
        MID = MeshComponent->CreateAndSetMaterialInstanceDynamicFromMaterial(MaterialSlot, ParentMaterial);
    }
    else
    {
        // Create a MID from whatever material currently occupies the slot.
        MID = MeshComponent->CreateAndSetMaterialInstanceDynamic(MaterialSlot);
    }

    if (!MID)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("Failed to create dynamic material instance (no parent material on slot? supply 'parent_material_path')"));
    }

    // Apply optional scalar parameters: { "name": value, ... }
    int32 ScalarsApplied = 0;
    const TSharedPtr<FJsonObject>* ScalarParamsObj = nullptr;
    if (Params->TryGetObjectField(TEXT("scalar_params"), ScalarParamsObj) && ScalarParamsObj && ScalarParamsObj->IsValid())
    {
        for (const TPair<FString, TSharedPtr<FJsonValue>>& Pair : (*ScalarParamsObj)->Values)
        {
            double ScalarValue = 0.0;
            if (Pair.Value.IsValid() && Pair.Value->TryGetNumber(ScalarValue))
            {
                MID->SetScalarParameterValue(FName(*Pair.Key), static_cast<float>(ScalarValue));
                ++ScalarsApplied;
            }
        }
    }

    // Apply optional vector parameters: { "name": [r, g, b, a], ... }
    int32 VectorsApplied = 0;
    const TSharedPtr<FJsonObject>* VectorParamsObj = nullptr;
    if (Params->TryGetObjectField(TEXT("vector_params"), VectorParamsObj) && VectorParamsObj && VectorParamsObj->IsValid())
    {
        for (const TPair<FString, TSharedPtr<FJsonValue>>& Pair : (*VectorParamsObj)->Values)
        {
            const TArray<TSharedPtr<FJsonValue>>* ColorArray = nullptr;
            if (Pair.Value.IsValid() && Pair.Value->TryGetArray(ColorArray) && ColorArray && ColorArray->Num() >= 3)
            {
                const float R = static_cast<float>((*ColorArray)[0]->AsNumber());
                const float G = static_cast<float>((*ColorArray)[1]->AsNumber());
                const float B = static_cast<float>((*ColorArray)[2]->AsNumber());
                const float A = ColorArray->Num() > 3 ? static_cast<float>((*ColorArray)[3]->AsNumber()) : 1.0f;
                MID->SetVectorParameterValue(FName(*Pair.Key), FLinearColor(R, G, B, A));
                ++VectorsApplied;
            }
        }
    }

    MeshComponent->MarkRenderStateDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor_name"), ActorName);
    ResultObj->SetStringField(TEXT("component_name"), MeshComponent->GetName());
    ResultObj->SetNumberField(TEXT("material_slot"), MaterialSlot);
    ResultObj->SetStringField(TEXT("material_instance_name"), MID->GetName());
    ResultObj->SetNumberField(TEXT("scalar_params_applied"), ScalarsApplied);
    ResultObj->SetNumberField(TEXT("vector_params_applied"), VectorsApplied);
    ResultObj->SetStringField(TEXT("note"),
        TEXT("Dynamic material instances are runtime-only and are not saved as assets. Most useful in PIE / runtime."));
    return ResultObj;
}
