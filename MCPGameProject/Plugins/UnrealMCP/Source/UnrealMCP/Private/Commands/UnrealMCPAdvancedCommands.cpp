#include "Commands/UnrealMCPAdvancedCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "IAssetTools.h"
#include "Factories/Factory.h"
#include "UObject/Class.h"
#include "UObject/Package.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "UObject/SoftObjectPath.h"
#include "Misc/PackageName.h"
#include "Editor.h"
#include "Editor/EditorEngine.h"

// AIModule is already a build dependency, so EQS can use the real header.
#include "EnvironmentQuery/EnvQuery.h"

FUnrealMCPAdvancedCommands::FUnrealMCPAdvancedCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPAdvancedCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("create_control_rig"))
    {
        return HandleCreateControlRig(Params);
    }
    else if (CommandType == TEXT("create_pcg_graph"))
    {
        return HandleCreatePCGGraph(Params);
    }
    else if (CommandType == TEXT("create_metasound_source"))
    {
        return HandleCreateMetasoundSource(Params);
    }
    else if (CommandType == TEXT("render_sequence_mrq"))
    {
        return HandleRenderSequenceMRQ(Params);
    }
    else if (CommandType == TEXT("create_eqs_query"))
    {
        return HandleCreateEQSQuery(Params);
    }
    else if (CommandType == TEXT("create_ik_rig"))
    {
        return HandleCreateIKRig(Params);
    }
    else if (CommandType == TEXT("create_ik_retargeter"))
    {
        return HandleCreateIKRetargeter(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown Advanced command: %s"), *CommandType));
}

// ---------------------------------------------------------------------------
// Reflection helpers
// ---------------------------------------------------------------------------

UClass* FUnrealMCPAdvancedCommands::ResolveScriptClass(const FString& ScriptPath)
{
    if (ScriptPath.IsEmpty())
    {
        return nullptr;
    }

    // 1) Already-loaded class by /Script path.
    if (UClass* Found = FindObject<UClass>(nullptr, *ScriptPath))
    {
        return Found;
    }

    // 2) Try to load it (works for blueprint-generated or content classes).
    if (UClass* Loaded = LoadObject<UClass>(nullptr, *ScriptPath))
    {
        return Loaded;
    }

    if (UClass* LoadedClass = StaticLoadClass(UObject::StaticClass(), nullptr, *ScriptPath))
    {
        return LoadedClass;
    }

    return nullptr;
}

UObject* FUnrealMCPAdvancedCommands::CreateAssetReflective(
    const FString& AssetClassPath,
    const FString& FactoryClassPath,
    const FString& AssetName,
    const FString& PackagePath,
    const FString& PluginDisplayName,
    FString& OutError)
{
    UClass* AssetClass = ResolveScriptClass(AssetClassPath);
    if (!AssetClass)
    {
        OutError = FString::Printf(TEXT("%s plugin is not enabled in this project"), *PluginDisplayName);
        return nullptr;
    }

    // Factory is optional; if a factory path was provided but cannot be resolved
    // we still try a factory-less creation path.
    UFactory* Factory = nullptr;
    if (!FactoryClassPath.IsEmpty())
    {
        if (UClass* FactoryClass = ResolveScriptClass(FactoryClassPath))
        {
            if (FactoryClass->IsChildOf(UFactory::StaticClass()))
            {
                Factory = NewObject<UFactory>(GetTransientPackage(), FactoryClass);
            }
        }
    }

    FAssetToolsModule& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools");
    IAssetTools& AssetTools = AssetToolsModule.Get();

    if (Factory)
    {
        UObject* Created = AssetTools.CreateAsset(AssetName, PackagePath, AssetClass, Factory);
        if (!Created)
        {
            OutError = FString::Printf(TEXT("Failed to create %s asset '%s'"), *PluginDisplayName, *AssetName);
        }
        return Created;
    }

    // No usable factory: create the object directly into a package and register it.
    const FString FullPackageName = PackagePath / AssetName;
    UPackage* Package = CreatePackage(*FullPackageName);
    if (!Package)
    {
        OutError = FString::Printf(TEXT("Failed to create package '%s'"), *FullPackageName);
        return nullptr;
    }
    Package->FullyLoad();

    UObject* NewAsset = NewObject<UObject>(Package, AssetClass, FName(*AssetName), RF_Public | RF_Standalone | RF_Transactional);
    if (!NewAsset)
    {
        OutError = FString::Printf(TEXT("Failed to instantiate %s asset '%s'"), *PluginDisplayName, *AssetName);
        return nullptr;
    }

    FAssetRegistryModule::AssetCreated(NewAsset);
    NewAsset->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(NewAsset, false);

    return NewAsset;
}

namespace
{
    // Read the standard name/path params shared by the create_* commands.
    void ReadAssetNameAndPath(const TSharedPtr<FJsonObject>& Params, FString& OutName, FString& OutPath, const FString& DefaultName)
    {
        if (!Params->TryGetStringField(TEXT("name"), OutName) || OutName.IsEmpty())
        {
            OutName = DefaultName;
        }
        if (!Params->TryGetStringField(TEXT("path"), OutPath) || OutPath.IsEmpty())
        {
            OutPath = TEXT("/Game");
        }
    }

    TSharedPtr<FJsonObject> MakeCreatedResponse(UObject* Created, const FString& AssetClassPath)
    {
        TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
        ResultObj->SetBoolField(TEXT("success"), true);
        ResultObj->SetStringField(TEXT("name"), Created->GetName());
        ResultObj->SetStringField(TEXT("path"), Created->GetPathName());
        ResultObj->SetStringField(TEXT("class"), AssetClassPath);
        return ResultObj;
    }
}

// ---------------------------------------------------------------------------
// ControlRig (L518)
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPAdvancedCommands::HandleCreateControlRig(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, Path;
    ReadAssetNameAndPath(Params, Name, Path, TEXT("NewControlRig"));

    const FString AssetClassPath = TEXT("/Script/ControlRigDeveloper.ControlRigBlueprint");
    const FString FactoryClassPath = TEXT("/Script/ControlRigEditor.ControlRigBlueprintFactory");

    FString CreateError;
    UObject* Created = CreateAssetReflective(AssetClassPath, FactoryClassPath, Name, Path, TEXT("ControlRig"), CreateError);
    if (!Created)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(CreateError);
    }

    // Best-effort: assign a preview skeletal mesh / skeleton if requested. We do
    // this reflectively so we do not need the ControlRig headers.
    FString MeshPath;
    if (Params->TryGetStringField(TEXT("skeletal_mesh"), MeshPath) && !MeshPath.IsEmpty())
    {
        if (UObject* MeshObj = FUnrealMCPCommonUtils::ResolveObjectFromPath(MeshPath))
        {
            if (FObjectProperty* MeshProp = FindFProperty<FObjectProperty>(Created->GetClass(), TEXT("PreviewSkeletalMesh")))
            {
                MeshProp->SetObjectPropertyValue_InContainer(Created, MeshObj);
                UEditorAssetLibrary::SaveLoadedAsset(Created, false);
            }
        }
    }

    return MakeCreatedResponse(Created, AssetClassPath);
}

// ---------------------------------------------------------------------------
// PCG Graph (L592)
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPAdvancedCommands::HandleCreatePCGGraph(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, Path;
    ReadAssetNameAndPath(Params, Name, Path, TEXT("NewPCGGraph"));

    const FString AssetClassPath = TEXT("/Script/PCG.PCGGraph");
    // PCGGraphFactory lives in PCGEditor; if absent we fall back to direct creation.
    const FString FactoryClassPath = TEXT("/Script/PCGEditor.PCGGraphFactory");

    FString CreateError;
    UObject* Created = CreateAssetReflective(AssetClassPath, FactoryClassPath, Name, Path, TEXT("PCG"), CreateError);
    if (!Created)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(CreateError);
    }

    return MakeCreatedResponse(Created, AssetClassPath);
}

// ---------------------------------------------------------------------------
// Metasound Source (L540)
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPAdvancedCommands::HandleCreateMetasoundSource(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, Path;
    ReadAssetNameAndPath(Params, Name, Path, TEXT("NewMetaSoundSource"));

    const FString AssetClassPath = TEXT("/Script/MetasoundEngine.MetaSoundSource");
    const FString FactoryClassPath = TEXT("/Script/MetasoundEditor.MetaSoundSourceFactory");

    FString CreateError;
    UObject* Created = CreateAssetReflective(AssetClassPath, FactoryClassPath, Name, Path, TEXT("MetaSound"), CreateError);
    if (!Created)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(CreateError);
    }

    return MakeCreatedResponse(Created, AssetClassPath);
}

// ---------------------------------------------------------------------------
// EQS Query (L573) - AIModule is a dependency but we still use reflection-safe
// creation to remain consistent and robust.
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPAdvancedCommands::HandleCreateEQSQuery(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, Path;
    ReadAssetNameAndPath(Params, Name, Path, TEXT("NewEQSQuery"));

    const FString FullPackageName = Path / Name;
    UPackage* Package = CreatePackage(*FullPackageName);
    if (!Package)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to create package '%s'"), *FullPackageName));
    }
    Package->FullyLoad();

    UEnvQuery* NewQuery = NewObject<UEnvQuery>(Package, UEnvQuery::StaticClass(), FName(*Name), RF_Public | RF_Standalone | RF_Transactional);
    if (!NewQuery)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create UEnvQuery asset"));
    }

    FAssetRegistryModule::AssetCreated(NewQuery);
    NewQuery->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(NewQuery, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), NewQuery->GetName());
    ResultObj->SetStringField(TEXT("path"), NewQuery->GetPathName());
    ResultObj->SetStringField(TEXT("class"), TEXT("/Script/AIModule.EnvQuery"));
    return ResultObj;
}

// ---------------------------------------------------------------------------
// IK Rig (L517)
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPAdvancedCommands::HandleCreateIKRig(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, Path;
    ReadAssetNameAndPath(Params, Name, Path, TEXT("NewIKRig"));

    const FString AssetClassPath = TEXT("/Script/IKRig.IKRigDefinition");
    const FString FactoryClassPath = TEXT("/Script/IKRigEditor.IKRigDefinitionFactory");

    FString CreateError;
    UObject* Created = CreateAssetReflective(AssetClassPath, FactoryClassPath, Name, Path, TEXT("IKRig"), CreateError);
    if (!Created)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(CreateError);
    }

    return MakeCreatedResponse(Created, AssetClassPath);
}

// ---------------------------------------------------------------------------
// IK Retargeter (L517)
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPAdvancedCommands::HandleCreateIKRetargeter(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, Path;
    ReadAssetNameAndPath(Params, Name, Path, TEXT("NewIKRetargeter"));

    const FString AssetClassPath = TEXT("/Script/IKRig.IKRetargeter");
    const FString FactoryClassPath = TEXT("/Script/IKRigEditor.IKRetargetFactory");

    FString CreateError;
    UObject* Created = CreateAssetReflective(AssetClassPath, FactoryClassPath, Name, Path, TEXT("IKRig"), CreateError);
    if (!Created)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(CreateError);
    }

    return MakeCreatedResponse(Created, AssetClassPath);
}

// ---------------------------------------------------------------------------
// Movie Render Queue render (L496)
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPAdvancedCommands::HandleRenderSequenceMRQ(const TSharedPtr<FJsonObject>& Params)
{
    FString SequencePath;
    Params->TryGetStringField(TEXT("sequence_path"), SequencePath);
    if (SequencePath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("sequence_path is required"));
    }

    FString MapPath;
    Params->TryGetStringField(TEXT("map_path"), MapPath);

    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor available"));
    }

    // Resolve the MRQ subsystem class via reflection (no MRQ headers/deps).
    UClass* SubsystemClass = ResolveScriptClass(TEXT("/Script/MovieRenderPipelineEditor.MoviePipelineQueueSubsystem"));
    if (!SubsystemClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MovieRenderPipeline plugin is not enabled in this project"));
    }

    UEditorSubsystem* Subsystem = GEditor->GetEditorSubsystemBase(SubsystemClass);
    if (!Subsystem)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to acquire MoviePipelineQueueSubsystem"));
    }

    // Get the current transient queue: GetQueue() -> UMoviePipelineQueue*.
    UFunction* GetQueueFn = Subsystem->FindFunction(TEXT("GetQueue"));
    if (!GetQueueFn)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MoviePipelineQueueSubsystem.GetQueue not found"));
    }

    struct FGetQueueParms { UObject* ReturnValue = nullptr; } GetQueueParms;
    Subsystem->ProcessEvent(GetQueueFn, &GetQueueParms);
    UObject* Queue = GetQueueParms.ReturnValue;
    if (!Queue)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MoviePipelineQueueSubsystem returned a null queue"));
    }

    // Allocate a new job: AllocateNewJob(TSubclassOf<UMoviePipelineExecutorJob>) -> UMoviePipelineExecutorJob*.
    UFunction* AllocFn = Queue->FindFunction(TEXT("AllocateNewJob"));
    if (!AllocFn)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("MoviePipelineQueue.AllocateNewJob not found"));
    }

    UClass* JobClass = ResolveScriptClass(TEXT("/Script/MovieRenderPipelineCore.MoviePipelineExecutorJob"));
    struct FAllocParms { UClass* InJobType = nullptr; UObject* ReturnValue = nullptr; } AllocParms;
    AllocParms.InJobType = JobClass;
    Queue->ProcessEvent(AllocFn, &AllocParms);
    UObject* Job = AllocParms.ReturnValue;
    if (!Job)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to allocate a Movie Render Queue job"));
    }

    // Set the level sequence on the job via the SetSequence(FSoftObjectPath) UFUNCTION.
    if (UFunction* SetSeqFn = Job->FindFunction(TEXT("SetSequence")))
    {
        struct FSetSeqParms { FSoftObjectPath InSequence; } SetSeqParms;
        SetSeqParms.InSequence = FSoftObjectPath(SequencePath);
        Job->ProcessEvent(SetSeqFn, &SetSeqParms);
    }

    // Set the map either via the reflected FSoftObjectPath "Map" property.
    if (!MapPath.IsEmpty())
    {
        if (FSoftObjectProperty* MapProp = FindFProperty<FSoftObjectProperty>(Job->GetClass(), TEXT("Map")))
        {
            FSoftObjectPath* MapValue = MapProp->ContainerPtrToValuePtr<FSoftObjectPath>(Job);
            if (MapValue)
            {
                *MapValue = FSoftObjectPath(MapPath);
            }
        }
    }

    // Start rendering with the default local (in-editor PIE) executor if one can
    // be resolved. UMoviePipelinePIEExecutor lives in MovieRenderPipelineEditor.
    UClass* ExecutorClass = ResolveScriptClass(TEXT("/Script/MovieRenderPipelineEditor.MoviePipelinePIEExecutor"));

    bool bStarted = false;
    if (ExecutorClass)
    {
        if (UFunction* RenderFn = Subsystem->FindFunction(TEXT("RenderQueueWithExecutor")))
        {
            struct FRenderParms { UClass* InExecutorType = nullptr; UObject* ReturnValue = nullptr; } RenderParms;
            RenderParms.InExecutorType = ExecutorClass;
            Subsystem->ProcessEvent(RenderFn, &RenderParms);
            bStarted = (RenderParms.ReturnValue != nullptr);
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("sequence"), SequencePath);
    ResultObj->SetBoolField(TEXT("job_enqueued"), true);
    ResultObj->SetBoolField(TEXT("render_started"), bStarted);
    if (!bStarted)
    {
        ResultObj->SetStringField(TEXT("message"),
            TEXT("Job enqueued in the Movie Render Queue; the local executor could not be auto-started. Start the render manually from the Movie Render Queue window."));
    }
    return ResultObj;
}
