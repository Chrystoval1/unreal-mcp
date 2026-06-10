#include "Commands/UnrealMCPAnimationCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimBlueprint.h"
#include "Animation/AnimBlueprintGeneratedClass.h"
#include "Animation/Skeleton.h"
#include "Animation/BlendSpace.h"
#include "Animation/BlendSpace1D.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Blueprint.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Engine/SimpleConstructionScript.h"
#include "Engine/SCS_Node.h"
#include "Factories/AnimBlueprintFactory.h"
#include "Factories/AnimMontageFactory.h"
#include "Factories/BlendSpaceFactoryNew.h"
#include "Factories/BlendSpaceFactory1D.h"
#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"
#include "EdGraph/EdGraphPin.h"
#include "EdGraph/EdGraphSchema.h"
#include "UObject/UnrealType.h"
#include "Editor.h"

// State machine authoring (AnimGraph editor module).
#include "AnimGraphNode_StateMachine.h"
#include "AnimGraphNode_StateMachineBase.h"
#include "AnimationStateMachineGraph.h"
#include "AnimStateNode.h"
#include "AnimStateNodeBase.h"
#include "AnimStateTransitionNode.h"
#include "AnimationStateGraph.h"
#include "AnimGraphNode_StateResult.h"
#include "AnimGraphNode_SequencePlayer.h"
#include "AnimationGraphSchema.h"

FUnrealMCPAnimationCommands::FUnrealMCPAnimationCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("set_skeletal_mesh"))
    {
        return HandleSetSkeletalMesh(Params);
    }
    else if (CommandType == TEXT("set_animation_asset"))
    {
        return HandleSetAnimationAsset(Params);
    }
    else if (CommandType == TEXT("create_anim_blueprint"))
    {
        return HandleCreateAnimBlueprint(Params);
    }
    else if (CommandType == TEXT("set_anim_blueprint_class"))
    {
        return HandleSetAnimBlueprintClass(Params);
    }
    else if (CommandType == TEXT("list_skeletal_meshes"))
    {
        return HandleListSkeletalMeshes(Params);
    }
    else if (CommandType == TEXT("list_animation_assets"))
    {
        return HandleListAnimationAssets(Params);
    }
    else if (CommandType == TEXT("create_montage"))
    {
        return HandleCreateMontage(Params);
    }
    else if (CommandType == TEXT("create_blend_space"))
    {
        return HandleCreateBlendSpace(Params);
    }
    else if (CommandType == TEXT("create_blend_space_1d"))
    {
        return HandleCreateBlendSpace1D(Params);
    }
    else if (CommandType == TEXT("add_skeleton_socket"))
    {
        return HandleAddSkeletonSocket(Params);
    }
    else if (CommandType == TEXT("list_skeleton_sockets"))
    {
        return HandleListSkeletonSockets(Params);
    }
    else if (CommandType == TEXT("remove_skeleton_socket"))
    {
        return HandleRemoveSkeletonSocket(Params);
    }
    else if (CommandType == TEXT("list_anim_graph_nodes"))
    {
        return HandleListAnimGraphNodes(Params);
    }
    else if (CommandType == TEXT("add_anim_state_machine"))
    {
        return HandleAddAnimStateMachine(Params);
    }
    else if (CommandType == TEXT("add_anim_state"))
    {
        return HandleAddAnimState(Params);
    }
    else if (CommandType == TEXT("add_anim_state_transition"))
    {
        return HandleAddAnimStateTransition(Params);
    }
    else if (CommandType == TEXT("set_anim_state_sequence"))
    {
        return HandleSetAnimStateSequence(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown animation command: %s"), *CommandType));
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleSetSkeletalMesh(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, ComponentName, MeshPath;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("component_name"), ComponentName);
    Params->TryGetStringField(TEXT("mesh_path"), MeshPath);

    if (BlueprintName.IsEmpty() || ComponentName.IsEmpty() || MeshPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, component_name, and mesh_path are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    // Load the skeletal mesh
    USkeletalMesh* SkeletalMesh = Cast<USkeletalMesh>(StaticLoadObject(USkeletalMesh::StaticClass(), nullptr, *MeshPath));
    if (!SkeletalMesh)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Skeletal mesh not found: %s"), *MeshPath));
    }

    // Find the component in the SCS
    USimpleConstructionScript* SCS = Blueprint->SimpleConstructionScript;
    if (!SCS)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint has no SimpleConstructionScript"));
    }

    USCS_Node* TargetNode = nullptr;
    for (USCS_Node* Node : SCS->GetAllNodes())
    {
        if (Node && Node->GetVariableName().ToString() == ComponentName)
        {
            TargetNode = Node;
            break;
        }
    }

    if (!TargetNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Component '%s' not found"), *ComponentName));
    }

    USkeletalMeshComponent* SkelMeshComp = Cast<USkeletalMeshComponent>(TargetNode->ComponentTemplate);
    if (!SkelMeshComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Component is not a SkeletalMeshComponent"));
    }

    SkelMeshComp->SetSkeletalMesh(SkeletalMesh);
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("component"), ComponentName);
    ResultObj->SetStringField(TEXT("mesh"), MeshPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleSetAnimationAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, ComponentName, AnimPath;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("component_name"), ComponentName);
    Params->TryGetStringField(TEXT("animation_path"), AnimPath);

    if (BlueprintName.IsEmpty() || ComponentName.IsEmpty() || AnimPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, component_name, and animation_path are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UAnimationAsset* AnimAsset = Cast<UAnimationAsset>(StaticLoadObject(UAnimationAsset::StaticClass(), nullptr, *AnimPath));
    if (!AnimAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Animation asset not found: %s"), *AnimPath));
    }

    USimpleConstructionScript* SCS = Blueprint->SimpleConstructionScript;
    if (!SCS)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint has no SimpleConstructionScript"));
    }

    USCS_Node* TargetNode = nullptr;
    for (USCS_Node* Node : SCS->GetAllNodes())
    {
        if (Node && Node->GetVariableName().ToString() == ComponentName)
        {
            TargetNode = Node;
            break;
        }
    }

    if (!TargetNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Component '%s' not found"), *ComponentName));
    }

    USkeletalMeshComponent* SkelMeshComp = Cast<USkeletalMeshComponent>(TargetNode->ComponentTemplate);
    if (!SkelMeshComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Component is not a SkeletalMeshComponent"));
    }

    SkelMeshComp->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    SkelMeshComp->AnimationData.AnimToPlay = AnimAsset;

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("component"), ComponentName);
    ResultObj->SetStringField(TEXT("animation"), AnimPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleCreateAnimBlueprint(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, SkeletonPath;
    Params->TryGetStringField(TEXT("name"), Name);
    Params->TryGetStringField(TEXT("skeleton_path"), SkeletonPath);

    if (Name.IsEmpty() || SkeletonPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name and skeleton_path are required"));
    }

    USkeleton* Skeleton = Cast<USkeleton>(StaticLoadObject(USkeleton::StaticClass(), nullptr, *SkeletonPath));
    if (!Skeleton)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Skeleton not found: %s"), *SkeletonPath));
    }

    FString PackagePath = TEXT("/Game/");
    FString Folder;
    if (Params->TryGetStringField(TEXT("folder"), Folder) && !Folder.IsEmpty())
    {
        PackagePath = Folder;
        if (!PackagePath.EndsWith(TEXT("/")))
            PackagePath += TEXT("/");
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();

    UAnimBlueprintFactory* Factory = NewObject<UAnimBlueprintFactory>();
    Factory->TargetSkeleton = Skeleton;

    UObject* CreatedAsset = AssetTools.CreateAsset(Name, PackagePath, UAnimBlueprint::StaticClass(), Factory);
    if (!CreatedAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create AnimBlueprint"));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), CreatedAsset->GetPathName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleSetAnimBlueprintClass(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, ComponentName, AnimBPPath;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("component_name"), ComponentName);
    Params->TryGetStringField(TEXT("anim_blueprint_path"), AnimBPPath);

    if (BlueprintName.IsEmpty() || ComponentName.IsEmpty() || AnimBPPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, component_name, and anim_blueprint_path are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UAnimBlueprint* AnimBP = Cast<UAnimBlueprint>(StaticLoadObject(UAnimBlueprint::StaticClass(), nullptr, *AnimBPPath));
    if (!AnimBP)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("AnimBlueprint not found: %s"), *AnimBPPath));
    }

    USimpleConstructionScript* SCS = Blueprint->SimpleConstructionScript;
    if (!SCS)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint has no SimpleConstructionScript"));
    }

    USCS_Node* TargetNode = nullptr;
    for (USCS_Node* Node : SCS->GetAllNodes())
    {
        if (Node && Node->GetVariableName().ToString() == ComponentName)
        {
            TargetNode = Node;
            break;
        }
    }

    if (!TargetNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Component '%s' not found"), *ComponentName));
    }

    USkeletalMeshComponent* SkelMeshComp = Cast<USkeletalMeshComponent>(TargetNode->ComponentTemplate);
    if (!SkelMeshComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Component is not a SkeletalMeshComponent"));
    }

    SkelMeshComp->SetAnimationMode(EAnimationMode::AnimationBlueprint);
    SkelMeshComp->SetAnimInstanceClass(AnimBP->GeneratedClass);

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("component"), ComponentName);
    ResultObj->SetStringField(TEXT("anim_blueprint"), AnimBPPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleListSkeletalMeshes(const TSharedPtr<FJsonObject>& Params)
{
    FString PathFilter;
    Params->TryGetStringField(TEXT("path"), PathFilter);

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(USkeletalMesh::StaticClass()->GetClassPathName(), AssetDataList);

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
    ResultObj->SetArrayField(TEXT("skeletal_meshes"), AssetsArray);
    ResultObj->SetNumberField(TEXT("count"), AssetsArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleListAnimationAssets(const TSharedPtr<FJsonObject>& Params)
{
    FString PathFilter, SkeletonFilter;
    Params->TryGetStringField(TEXT("path"), PathFilter);
    Params->TryGetStringField(TEXT("skeleton"), SkeletonFilter);

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UAnimSequence::StaticClass()->GetClassPathName(), AssetDataList);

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
    ResultObj->SetArrayField(TEXT("animations"), AssetsArray);
    ResultObj->SetNumberField(TEXT("count"), AssetsArray.Num());
    return ResultObj;
}

namespace
{
    // Resolve a destination content folder from optional "folder" param, defaulting to /Game/.
    static FString ResolveAnimPackagePath(const TSharedPtr<FJsonObject>& Params)
    {
        FString PackagePath = TEXT("/Game/");
        FString Folder;
        if (Params->TryGetStringField(TEXT("folder"), Folder) && !Folder.IsEmpty())
        {
            PackagePath = Folder;
            if (!PackagePath.EndsWith(TEXT("/")))
            {
                PackagePath += TEXT("/");
            }
        }
        return PackagePath;
    }

    // Load an AnimBlueprint from a content path.
    static UAnimBlueprint* LoadAnimBlueprint(const FString& AnimBPPath)
    {
        return Cast<UAnimBlueprint>(StaticLoadObject(UAnimBlueprint::StaticClass(), nullptr, *AnimBPPath));
    }

    // Find the top-level AnimGraph (the graph named "AnimGraph" whose schema derives
    // from UAnimationGraphSchema) among all the blueprint's graphs.
    static UEdGraph* FindAnimGraph(UAnimBlueprint* AnimBP)
    {
        if (!AnimBP)
        {
            return nullptr;
        }

        TArray<UEdGraph*> AllGraphs;
        AnimBP->GetAllGraphs(AllGraphs);

        // First preference: an animation-schema graph named "AnimGraph".
        for (UEdGraph* Graph : AllGraphs)
        {
            if (Graph && Graph->GetFName() == TEXT("AnimGraph") &&
                Graph->Schema && Graph->Schema->IsChildOf(UAnimationGraphSchema::StaticClass()))
            {
                return Graph;
            }
        }

        // Fallback: the first top-level (no outer graph) animation-schema graph.
        for (UEdGraph* Graph : AllGraphs)
        {
            if (Graph && Graph->Schema && Graph->Schema->IsChildOf(UAnimationGraphSchema::StaticClass()) &&
                Graph->GetOuter() && !Graph->GetOuter()->IsA<UEdGraph>())
            {
                return Graph;
            }
        }

        return nullptr;
    }

    // Find a state-machine node (and its bound editor graph) by the bound graph's name
    // within an AnimBlueprint. Returns the bound graph, or nullptr if not found.
    static UAnimationStateMachineGraph* FindStateMachineGraphByName(UAnimBlueprint* AnimBP, const FString& StateMachineName)
    {
        if (!AnimBP)
        {
            return nullptr;
        }

        TArray<UEdGraph*> AllGraphs;
        AnimBP->GetAllGraphs(AllGraphs);
        for (UEdGraph* Graph : AllGraphs)
        {
            UAnimationStateMachineGraph* SMGraph = Cast<UAnimationStateMachineGraph>(Graph);
            if (SMGraph && SMGraph->GetName() == StateMachineName)
            {
                return SMGraph;
            }
        }
        return nullptr;
    }

    // Find a named state node within a state-machine graph.
    static UAnimStateNode* FindStateNodeByName(UAnimationStateMachineGraph* SMGraph, const FString& StateName)
    {
        if (!SMGraph)
        {
            return nullptr;
        }
        for (UEdGraphNode* Node : SMGraph->Nodes)
        {
            UAnimStateNode* StateNode = Cast<UAnimStateNode>(Node);
            // Call GetStateName() through the base pointer: UAnimStateNodeBase
            // declares it ANIMGRAPH_API (the UAnimStateNode override does not),
            // virtual dispatch still resolves to the derived implementation.
            if (StateNode && static_cast<UAnimStateNodeBase*>(StateNode)->GetStateName() == StateName)
            {
                return StateNode;
            }
        }
        return nullptr;
    }

    // Spawn an editor graph node into ParentGraph mirroring the engine's
    // FEdGraphSchemaAction_NewStateNode::PerformAction path (rename -> AddNode ->
    // PostPlacedNewNode -> AllocateDefaultPins). Works for state-machine/state/
    // transition nodes that build their bound graphs in PostPlacedNewNode().
    template <typename TNode>
    static TNode* SpawnGraphNode(UEdGraph* ParentGraph, int32 PosX, int32 PosY)
    {
        if (!ParentGraph)
        {
            return nullptr;
        }

        TNode* NewNode = NewObject<TNode>();
        if (!NewNode)
        {
            return nullptr;
        }

        ParentGraph->Modify();
        // Set outer to the parent graph (mirrors the engine schema spawn path) so
        // PostPlacedNewNode's GetGraph() resolves correctly.
        NewNode->Rename(nullptr, ParentGraph, REN_DontCreateRedirectors);
        ParentGraph->AddNode(NewNode, true, false);

        NewNode->CreateNewGuid();
        NewNode->PostPlacedNewNode();
        NewNode->AllocateDefaultPins();

        NewNode->NodePosX = PosX;
        NewNode->NodePosY = PosY;
        NewNode->SetFlags(RF_Transactional);

        return NewNode;
    }
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleCreateMontage(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, SkeletonPath;
    Params->TryGetStringField(TEXT("name"), Name);
    Params->TryGetStringField(TEXT("skeleton_path"), SkeletonPath);

    if (Name.IsEmpty() || SkeletonPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name and skeleton_path are required"));
    }

    USkeleton* Skeleton = Cast<USkeleton>(StaticLoadObject(USkeleton::StaticClass(), nullptr, *SkeletonPath));
    if (!Skeleton)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Skeleton not found: %s"), *SkeletonPath));
    }

    // Optional source AnimSequence to build the montage from.
    FString SourceAnimPath;
    UAnimSequence* SourceAnim = nullptr;
    if (Params->TryGetStringField(TEXT("source_animation_path"), SourceAnimPath) && !SourceAnimPath.IsEmpty())
    {
        SourceAnim = Cast<UAnimSequence>(StaticLoadObject(UAnimSequence::StaticClass(), nullptr, *SourceAnimPath));
        if (!SourceAnim)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Source animation not found: %s"), *SourceAnimPath));
        }
        if (SourceAnim->GetSkeleton() != Skeleton)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("source_animation_path skeleton does not match skeleton_path"));
        }
    }

    const FString PackagePath = ResolveAnimPackagePath(Params);

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();

    UAnimMontageFactory* Factory = NewObject<UAnimMontageFactory>();
    Factory->TargetSkeleton = Skeleton;
    Factory->SourceAnimation = SourceAnim;

    UObject* CreatedAsset = AssetTools.CreateAsset(Name, PackagePath, UAnimMontage::StaticClass(), Factory);
    UAnimMontage* Montage = Cast<UAnimMontage>(CreatedAsset);
    if (!Montage)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create AnimMontage"));
    }

    UEditorAssetLibrary::SaveLoadedAsset(Montage, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), Montage->GetPathName());
    ResultObj->SetStringField(TEXT("skeleton"), SkeletonPath);
    ResultObj->SetBoolField(TEXT("built_from_animation"), SourceAnim != nullptr);
    if (SourceAnim)
    {
        ResultObj->SetStringField(TEXT("source_animation"), SourceAnimPath);
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleCreateBlendSpace(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, SkeletonPath;
    Params->TryGetStringField(TEXT("name"), Name);
    Params->TryGetStringField(TEXT("skeleton_path"), SkeletonPath);

    if (Name.IsEmpty() || SkeletonPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name and skeleton_path are required"));
    }

    USkeleton* Skeleton = Cast<USkeleton>(StaticLoadObject(USkeleton::StaticClass(), nullptr, *SkeletonPath));
    if (!Skeleton)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Skeleton not found: %s"), *SkeletonPath));
    }

    const FString PackagePath = ResolveAnimPackagePath(Params);

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();

    UBlendSpaceFactoryNew* Factory = NewObject<UBlendSpaceFactoryNew>();
    Factory->TargetSkeleton = Skeleton;

    UObject* CreatedAsset = AssetTools.CreateAsset(Name, PackagePath, UBlendSpace::StaticClass(), Factory);
    UBlendSpace* BlendSpace = Cast<UBlendSpace>(CreatedAsset);
    if (!BlendSpace)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create BlendSpace"));
    }

    // Configure axis ranges via reflection (BlendParameters is a private fixed-size array UPROPERTY).
    FStructProperty* BlendParamsProp = FindFProperty<FStructProperty>(UBlendSpace::StaticClass(), TEXT("BlendParameters"));
    if (BlendParamsProp && BlendParamsProp->Struct == FBlendParameter::StaticStruct())
    {
        // X axis (index 0)
        double XMin = 0.0, XMax = 100.0, XGrid = 4.0;
        FString XName = TEXT("X");
        Params->TryGetNumberField(TEXT("x_axis_min"), XMin);
        Params->TryGetNumberField(TEXT("x_axis_max"), XMax);
        Params->TryGetNumberField(TEXT("x_axis_grid"), XGrid);
        Params->TryGetStringField(TEXT("x_axis_name"), XName);

        FBlendParameter* XParam = BlendParamsProp->ContainerPtrToValuePtr<FBlendParameter>(BlendSpace, 0);
        if (XParam)
        {
            XParam->DisplayName = XName;
            XParam->Min = static_cast<float>(XMin);
            XParam->Max = static_cast<float>(XMax);
            XParam->GridNum = FMath::Max(1, static_cast<int32>(XGrid));
        }

        // Y axis (index 1)
        double YMin = 0.0, YMax = 100.0, YGrid = 4.0;
        FString YName = TEXT("Y");
        Params->TryGetNumberField(TEXT("y_axis_min"), YMin);
        Params->TryGetNumberField(TEXT("y_axis_max"), YMax);
        Params->TryGetNumberField(TEXT("y_axis_grid"), YGrid);
        Params->TryGetStringField(TEXT("y_axis_name"), YName);

        FBlendParameter* YParam = BlendParamsProp->ContainerPtrToValuePtr<FBlendParameter>(BlendSpace, 1);
        if (YParam)
        {
            YParam->DisplayName = YName;
            YParam->Min = static_cast<float>(YMin);
            YParam->Max = static_cast<float>(YMax);
            YParam->GridNum = FMath::Max(1, static_cast<int32>(YGrid));
        }
    }

    // Optionally add samples: array of { animation_path, x, y }.
    int32 SamplesAdded = 0;
    const TArray<TSharedPtr<FJsonValue>>* SamplesArray = nullptr;
    if (Params->TryGetArrayField(TEXT("samples"), SamplesArray) && SamplesArray)
    {
        for (const TSharedPtr<FJsonValue>& SampleVal : *SamplesArray)
        {
            const TSharedPtr<FJsonObject>* SampleObj = nullptr;
            if (!SampleVal.IsValid() || !SampleVal->TryGetObject(SampleObj) || !SampleObj)
            {
                continue;
            }

            FString AnimPath;
            if (!(*SampleObj)->TryGetStringField(TEXT("animation_path"), AnimPath) || AnimPath.IsEmpty())
            {
                continue;
            }

            UAnimSequence* SampleAnim = Cast<UAnimSequence>(StaticLoadObject(UAnimSequence::StaticClass(), nullptr, *AnimPath));
            if (!SampleAnim || SampleAnim->GetSkeleton() != Skeleton)
            {
                continue;
            }

            double SX = 0.0, SY = 0.0;
            (*SampleObj)->TryGetNumberField(TEXT("x"), SX);
            (*SampleObj)->TryGetNumberField(TEXT("y"), SY);

            const FVector SampleValue(static_cast<float>(SX), static_cast<float>(SY), 0.0f);
            const int32 NewIndex = BlendSpace->AddSample(SampleAnim, SampleValue);
            if (NewIndex != INDEX_NONE)
            {
                ++SamplesAdded;
            }
        }
        BlendSpace->ValidateSampleData();
    }

    BlendSpace->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(BlendSpace, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), BlendSpace->GetPathName());
    ResultObj->SetStringField(TEXT("skeleton"), SkeletonPath);
    ResultObj->SetNumberField(TEXT("samples_added"), SamplesAdded);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleCreateBlendSpace1D(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, SkeletonPath;
    Params->TryGetStringField(TEXT("name"), Name);
    Params->TryGetStringField(TEXT("skeleton_path"), SkeletonPath);

    if (Name.IsEmpty() || SkeletonPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name and skeleton_path are required"));
    }

    USkeleton* Skeleton = Cast<USkeleton>(StaticLoadObject(USkeleton::StaticClass(), nullptr, *SkeletonPath));
    if (!Skeleton)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Skeleton not found: %s"), *SkeletonPath));
    }

    const FString PackagePath = ResolveAnimPackagePath(Params);

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();

    UBlendSpaceFactory1D* Factory = NewObject<UBlendSpaceFactory1D>();
    Factory->TargetSkeleton = Skeleton;

    UObject* CreatedAsset = AssetTools.CreateAsset(Name, PackagePath, UBlendSpace1D::StaticClass(), Factory);
    UBlendSpace1D* BlendSpace = Cast<UBlendSpace1D>(CreatedAsset);
    if (!BlendSpace)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create BlendSpace1D"));
    }

    // Configure the single (X) axis via reflection. BlendParameters is declared on UBlendSpace.
    FStructProperty* BlendParamsProp = FindFProperty<FStructProperty>(UBlendSpace::StaticClass(), TEXT("BlendParameters"));
    if (BlendParamsProp && BlendParamsProp->Struct == FBlendParameter::StaticStruct())
    {
        double XMin = 0.0, XMax = 100.0, XGrid = 4.0;
        FString XName = TEXT("X");
        Params->TryGetNumberField(TEXT("x_axis_min"), XMin);
        Params->TryGetNumberField(TEXT("x_axis_max"), XMax);
        Params->TryGetNumberField(TEXT("x_axis_grid"), XGrid);
        Params->TryGetStringField(TEXT("x_axis_name"), XName);

        FBlendParameter* XParam = BlendParamsProp->ContainerPtrToValuePtr<FBlendParameter>(BlendSpace, 0);
        if (XParam)
        {
            XParam->DisplayName = XName;
            XParam->Min = static_cast<float>(XMin);
            XParam->Max = static_cast<float>(XMax);
            XParam->GridNum = FMath::Max(1, static_cast<int32>(XGrid));
        }
    }

    // Optionally add samples: array of { animation_path, x }.
    int32 SamplesAdded = 0;
    const TArray<TSharedPtr<FJsonValue>>* SamplesArray = nullptr;
    if (Params->TryGetArrayField(TEXT("samples"), SamplesArray) && SamplesArray)
    {
        for (const TSharedPtr<FJsonValue>& SampleVal : *SamplesArray)
        {
            const TSharedPtr<FJsonObject>* SampleObj = nullptr;
            if (!SampleVal.IsValid() || !SampleVal->TryGetObject(SampleObj) || !SampleObj)
            {
                continue;
            }

            FString AnimPath;
            if (!(*SampleObj)->TryGetStringField(TEXT("animation_path"), AnimPath) || AnimPath.IsEmpty())
            {
                continue;
            }

            UAnimSequence* SampleAnim = Cast<UAnimSequence>(StaticLoadObject(UAnimSequence::StaticClass(), nullptr, *AnimPath));
            if (!SampleAnim || SampleAnim->GetSkeleton() != Skeleton)
            {
                continue;
            }

            double SX = 0.0;
            (*SampleObj)->TryGetNumberField(TEXT("x"), SX);

            const FVector SampleValue(static_cast<float>(SX), 0.0f, 0.0f);
            const int32 NewIndex = BlendSpace->AddSample(SampleAnim, SampleValue);
            if (NewIndex != INDEX_NONE)
            {
                ++SamplesAdded;
            }
        }
        BlendSpace->ValidateSampleData();
    }

    BlendSpace->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(BlendSpace, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), BlendSpace->GetPathName());
    ResultObj->SetStringField(TEXT("skeleton"), SkeletonPath);
    ResultObj->SetNumberField(TEXT("samples_added"), SamplesAdded);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleAddSkeletonSocket(const TSharedPtr<FJsonObject>& Params)
{
    FString SkeletonPath, SocketName, BoneName;
    Params->TryGetStringField(TEXT("skeleton_path"), SkeletonPath);
    Params->TryGetStringField(TEXT("socket_name"), SocketName);
    Params->TryGetStringField(TEXT("bone_name"), BoneName);

    if (SkeletonPath.IsEmpty() || SocketName.IsEmpty() || BoneName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("skeleton_path, socket_name, and bone_name are required"));
    }

    USkeleton* Skeleton = Cast<USkeleton>(StaticLoadObject(USkeleton::StaticClass(), nullptr, *SkeletonPath));
    if (!Skeleton)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Skeleton not found: %s"), *SkeletonPath));
    }

    // Validate the bone exists on the skeleton.
    const FReferenceSkeleton& RefSkeleton = Skeleton->GetReferenceSkeleton();
    if (RefSkeleton.FindBoneIndex(FName(*BoneName)) == INDEX_NONE)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Bone '%s' not found on skeleton"), *BoneName));
    }

    // Reject duplicate socket names.
    if (Skeleton->FindSocket(FName(*SocketName)) != nullptr)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Socket '%s' already exists"), *SocketName));
    }

    USkeletalMeshSocket* NewSocket = NewObject<USkeletalMeshSocket>(Skeleton);
    if (!NewSocket)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to allocate socket"));
    }

    NewSocket->SocketName = FName(*SocketName);
    NewSocket->BoneName = FName(*BoneName);

    // Optional relative transform.
    double LX = 0.0, LY = 0.0, LZ = 0.0;
    double RPitch = 0.0, RYaw = 0.0, RRoll = 0.0;
    double SX = 1.0, SY = 1.0, SZ = 1.0;
    const TArray<TSharedPtr<FJsonValue>>* LocArr = nullptr;
    if (Params->TryGetArrayField(TEXT("location"), LocArr) && LocArr && LocArr->Num() >= 3)
    {
        LX = (*LocArr)[0]->AsNumber();
        LY = (*LocArr)[1]->AsNumber();
        LZ = (*LocArr)[2]->AsNumber();
    }
    const TArray<TSharedPtr<FJsonValue>>* RotArr = nullptr;
    if (Params->TryGetArrayField(TEXT("rotation"), RotArr) && RotArr && RotArr->Num() >= 3)
    {
        // [pitch, yaw, roll]
        RPitch = (*RotArr)[0]->AsNumber();
        RYaw = (*RotArr)[1]->AsNumber();
        RRoll = (*RotArr)[2]->AsNumber();
    }
    const TArray<TSharedPtr<FJsonValue>>* ScaleArr = nullptr;
    if (Params->TryGetArrayField(TEXT("scale"), ScaleArr) && ScaleArr && ScaleArr->Num() >= 3)
    {
        SX = (*ScaleArr)[0]->AsNumber();
        SY = (*ScaleArr)[1]->AsNumber();
        SZ = (*ScaleArr)[2]->AsNumber();
    }

    NewSocket->RelativeLocation = FVector(LX, LY, LZ);
    NewSocket->RelativeRotation = FRotator(RPitch, RYaw, RRoll);
    NewSocket->RelativeScale = FVector(SX, SY, SZ);

    Skeleton->Sockets.Add(NewSocket);
    Skeleton->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Skeleton, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("socket_name"), SocketName);
    ResultObj->SetStringField(TEXT("bone_name"), BoneName);
    ResultObj->SetStringField(TEXT("skeleton"), SkeletonPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleListSkeletonSockets(const TSharedPtr<FJsonObject>& Params)
{
    FString SkeletonPath;
    Params->TryGetStringField(TEXT("skeleton_path"), SkeletonPath);

    if (SkeletonPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("skeleton_path is required"));
    }

    USkeleton* Skeleton = Cast<USkeleton>(StaticLoadObject(USkeleton::StaticClass(), nullptr, *SkeletonPath));
    if (!Skeleton)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Skeleton not found: %s"), *SkeletonPath));
    }

    TArray<TSharedPtr<FJsonValue>> SocketsArray;
    for (const TObjectPtr<USkeletalMeshSocket>& SocketPtr : Skeleton->Sockets)
    {
        const USkeletalMeshSocket* Socket = SocketPtr.Get();
        if (!Socket)
        {
            continue;
        }

        TSharedPtr<FJsonObject> SocketObj = MakeShareable(new FJsonObject);
        SocketObj->SetStringField(TEXT("socket_name"), Socket->SocketName.ToString());
        SocketObj->SetStringField(TEXT("bone_name"), Socket->BoneName.ToString());

        TArray<TSharedPtr<FJsonValue>> LocArr;
        LocArr.Add(MakeShareable(new FJsonValueNumber(Socket->RelativeLocation.X)));
        LocArr.Add(MakeShareable(new FJsonValueNumber(Socket->RelativeLocation.Y)));
        LocArr.Add(MakeShareable(new FJsonValueNumber(Socket->RelativeLocation.Z)));
        SocketObj->SetArrayField(TEXT("location"), LocArr);

        TArray<TSharedPtr<FJsonValue>> RotArr;
        RotArr.Add(MakeShareable(new FJsonValueNumber(Socket->RelativeRotation.Pitch)));
        RotArr.Add(MakeShareable(new FJsonValueNumber(Socket->RelativeRotation.Yaw)));
        RotArr.Add(MakeShareable(new FJsonValueNumber(Socket->RelativeRotation.Roll)));
        SocketObj->SetArrayField(TEXT("rotation"), RotArr);

        SocketsArray.Add(MakeShareable(new FJsonValueObject(SocketObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("sockets"), SocketsArray);
    ResultObj->SetNumberField(TEXT("count"), SocketsArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleRemoveSkeletonSocket(const TSharedPtr<FJsonObject>& Params)
{
    FString SkeletonPath, SocketName;
    Params->TryGetStringField(TEXT("skeleton_path"), SkeletonPath);
    Params->TryGetStringField(TEXT("socket_name"), SocketName);

    if (SkeletonPath.IsEmpty() || SocketName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("skeleton_path and socket_name are required"));
    }

    USkeleton* Skeleton = Cast<USkeleton>(StaticLoadObject(USkeleton::StaticClass(), nullptr, *SkeletonPath));
    if (!Skeleton)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Skeleton not found: %s"), *SkeletonPath));
    }

    const FName TargetName(*SocketName);
    int32 RemovedCount = 0;
    for (int32 Index = Skeleton->Sockets.Num() - 1; Index >= 0; --Index)
    {
        const USkeletalMeshSocket* Socket = Skeleton->Sockets[Index].Get();
        if (Socket && Socket->SocketName == TargetName)
        {
            Skeleton->Sockets.RemoveAt(Index);
            ++RemovedCount;
        }
    }

    if (RemovedCount == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Socket '%s' not found"), *SocketName));
    }

    Skeleton->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Skeleton, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("socket_name"), SocketName);
    ResultObj->SetStringField(TEXT("skeleton"), SkeletonPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleListAnimGraphNodes(const TSharedPtr<FJsonObject>& Params)
{
    FString AnimBPPath;
    Params->TryGetStringField(TEXT("anim_blueprint_path"), AnimBPPath);

    if (AnimBPPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("anim_blueprint_path is required"));
    }

    UAnimBlueprint* AnimBP = Cast<UAnimBlueprint>(StaticLoadObject(UAnimBlueprint::StaticClass(), nullptr, *AnimBPPath));
    if (!AnimBP)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("AnimBlueprint not found: %s"), *AnimBPPath));
    }

    TArray<UEdGraph*> Graphs;
    AnimBP->GetAllGraphs(Graphs);

    TArray<TSharedPtr<FJsonValue>> NodesArray;
    for (const UEdGraph* Graph : Graphs)
    {
        if (!Graph)
        {
            continue;
        }

        const FString GraphName = Graph->GetName();
        for (const UEdGraphNode* Node : Graph->Nodes)
        {
            if (!Node)
            {
                continue;
            }

            TSharedPtr<FJsonObject> NodeObj = MakeShareable(new FJsonObject);
            NodeObj->SetStringField(TEXT("graph"), GraphName);
            NodeObj->SetStringField(TEXT("title"), Node->GetNodeTitle(ENodeTitleType::ListView).ToString());
            NodeObj->SetStringField(TEXT("class"), Node->GetClass()->GetName());
            NodesArray.Add(MakeShareable(new FJsonValueObject(NodeObj)));
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("anim_blueprint"), AnimBPPath);
    ResultObj->SetArrayField(TEXT("nodes"), NodesArray);
    ResultObj->SetNumberField(TEXT("count"), NodesArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleAddAnimStateMachine(const TSharedPtr<FJsonObject>& Params)
{
    FString AnimBPPath;
    Params->TryGetStringField(TEXT("anim_blueprint_path"), AnimBPPath);
    if (AnimBPPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("anim_blueprint_path is required"));
    }

    UAnimBlueprint* AnimBP = LoadAnimBlueprint(AnimBPPath);
    if (!AnimBP)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("AnimBlueprint not found: %s"), *AnimBPPath));
    }

    UEdGraph* AnimGraph = FindAnimGraph(AnimBP);
    if (!AnimGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Could not find the AnimGraph in the AnimBlueprint"));
    }

    int32 PosX = 0, PosY = 0;
    double DPosX = 0.0, DPosY = 0.0;
    if (Params->TryGetNumberField(TEXT("position_x"), DPosX)) { PosX = static_cast<int32>(DPosX); }
    if (Params->TryGetNumberField(TEXT("position_y"), DPosY)) { PosY = static_cast<int32>(DPosY); }

    // Spawn the state machine node; PostPlacedNewNode() builds the bound
    // UAnimationStateMachineGraph (with its entry node) automatically.
    UAnimGraphNode_StateMachine* SMNode = SpawnGraphNode<UAnimGraphNode_StateMachine>(AnimGraph, PosX, PosY);
    if (!SMNode || !SMNode->EditorStateMachineGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create state machine node"));
    }

    UAnimationStateMachineGraph* SMGraph = SMNode->EditorStateMachineGraph;

    // Optional rename to a desired name.
    FString DesiredName;
    if (Params->TryGetStringField(TEXT("name"), DesiredName) && !DesiredName.IsEmpty())
    {
        FBlueprintEditorUtils::RenameGraph(SMGraph, DesiredName);
    }

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(AnimBP);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("anim_blueprint"), AnimBPPath);
    ResultObj->SetStringField(TEXT("node_id"), SMNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("node_class"), SMNode->GetClass()->GetName());
    ResultObj->SetStringField(TEXT("state_machine_graph"), SMGraph->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleAddAnimState(const TSharedPtr<FJsonObject>& Params)
{
    FString AnimBPPath, StateMachineName, StateName;
    Params->TryGetStringField(TEXT("anim_blueprint_path"), AnimBPPath);
    Params->TryGetStringField(TEXT("state_machine_name"), StateMachineName);
    Params->TryGetStringField(TEXT("state_name"), StateName);

    if (AnimBPPath.IsEmpty() || StateMachineName.IsEmpty() || StateName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("anim_blueprint_path, state_machine_name, and state_name are required"));
    }

    UAnimBlueprint* AnimBP = LoadAnimBlueprint(AnimBPPath);
    if (!AnimBP)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("AnimBlueprint not found: %s"), *AnimBPPath));
    }

    UAnimationStateMachineGraph* SMGraph = FindStateMachineGraphByName(AnimBP, StateMachineName);
    if (!SMGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("State machine '%s' not found"), *StateMachineName));
    }

    if (FindStateNodeByName(SMGraph, StateName) != nullptr)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("State '%s' already exists"), *StateName));
    }

    int32 PosX = 0, PosY = 0;
    double DPosX = 0.0, DPosY = 0.0;
    if (Params->TryGetNumberField(TEXT("position_x"), DPosX)) { PosX = static_cast<int32>(DPosX); }
    if (Params->TryGetNumberField(TEXT("position_y"), DPosY)) { PosY = static_cast<int32>(DPosY); }

    // Spawn the state node; PostPlacedNewNode() builds its bound UAnimationStateGraph
    // (with a UAnimGraphNode_StateResult result node) automatically.
    UAnimStateNode* StateNode = SpawnGraphNode<UAnimStateNode>(SMGraph, PosX, PosY);
    if (!StateNode || !StateNode->BoundGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create state node"));
    }

    // Rename the bound graph to the desired state name (the state name derives from
    // the bound graph's name).
    FBlueprintEditorUtils::RenameGraph(StateNode->BoundGraph, StateName);

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(AnimBP);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("anim_blueprint"), AnimBPPath);
    ResultObj->SetStringField(TEXT("state_machine_name"), StateMachineName);
    ResultObj->SetStringField(TEXT("state_name"), static_cast<UAnimStateNodeBase*>(StateNode)->GetStateName());
    ResultObj->SetStringField(TEXT("node_id"), StateNode->NodeGuid.ToString());
    ResultObj->SetStringField(TEXT("bound_graph"), StateNode->BoundGraph->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleAddAnimStateTransition(const TSharedPtr<FJsonObject>& Params)
{
    FString AnimBPPath, StateMachineName, FromState, ToState;
    Params->TryGetStringField(TEXT("anim_blueprint_path"), AnimBPPath);
    Params->TryGetStringField(TEXT("state_machine_name"), StateMachineName);
    Params->TryGetStringField(TEXT("from_state"), FromState);
    Params->TryGetStringField(TEXT("to_state"), ToState);

    if (AnimBPPath.IsEmpty() || StateMachineName.IsEmpty() || FromState.IsEmpty() || ToState.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("anim_blueprint_path, state_machine_name, from_state, and to_state are required"));
    }

    UAnimBlueprint* AnimBP = LoadAnimBlueprint(AnimBPPath);
    if (!AnimBP)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("AnimBlueprint not found: %s"), *AnimBPPath));
    }

    UAnimationStateMachineGraph* SMGraph = FindStateMachineGraphByName(AnimBP, StateMachineName);
    if (!SMGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("State machine '%s' not found"), *StateMachineName));
    }

    UAnimStateNode* FromNode = FindStateNodeByName(SMGraph, FromState);
    UAnimStateNode* ToNode = FindStateNodeByName(SMGraph, ToState);
    if (!FromNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("from_state '%s' not found"), *FromState));
    }
    if (!ToNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("to_state '%s' not found"), *ToState));
    }

    const int32 PosX = (FromNode->NodePosX + ToNode->NodePosX) / 2;
    const int32 PosY = (FromNode->NodePosY + ToNode->NodePosY) / 2;

    // Spawn the transition node; PostPlacedNewNode() builds its bound transition rule
    // graph automatically. CreateConnections wires it between the two states.
    UAnimStateTransitionNode* TransitionNode = SpawnGraphNode<UAnimStateTransitionNode>(SMGraph, PosX, PosY);
    if (!TransitionNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create transition node"));
    }

    // Wire the transition from -> to (ANIMGRAPH_API exported helper).
    TransitionNode->CreateConnections(FromNode, ToNode);

    // Optional crossfade duration.
    double CrossfadeDuration = 0.0;
    if (Params->TryGetNumberField(TEXT("crossfade_duration"), CrossfadeDuration))
    {
        TransitionNode->CrossfadeDuration = static_cast<float>(CrossfadeDuration);
    }

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(AnimBP);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("anim_blueprint"), AnimBPPath);
    ResultObj->SetStringField(TEXT("state_machine_name"), StateMachineName);
    ResultObj->SetStringField(TEXT("from_state"), FromState);
    ResultObj->SetStringField(TEXT("to_state"), ToState);
    ResultObj->SetStringField(TEXT("node_id"), TransitionNode->NodeGuid.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAnimationCommands::HandleSetAnimStateSequence(const TSharedPtr<FJsonObject>& Params)
{
    FString AnimBPPath, StateMachineName, StateName, SequencePath;
    Params->TryGetStringField(TEXT("anim_blueprint_path"), AnimBPPath);
    Params->TryGetStringField(TEXT("state_machine_name"), StateMachineName);
    Params->TryGetStringField(TEXT("state_name"), StateName);
    Params->TryGetStringField(TEXT("sequence_path"), SequencePath);

    if (AnimBPPath.IsEmpty() || StateMachineName.IsEmpty() || StateName.IsEmpty() || SequencePath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("anim_blueprint_path, state_machine_name, state_name, and sequence_path are required"));
    }

    UAnimBlueprint* AnimBP = LoadAnimBlueprint(AnimBPPath);
    if (!AnimBP)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("AnimBlueprint not found: %s"), *AnimBPPath));
    }

    UAnimSequence* Sequence = Cast<UAnimSequence>(StaticLoadObject(UAnimSequence::StaticClass(), nullptr, *SequencePath));
    if (!Sequence)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("AnimSequence not found: %s"), *SequencePath));
    }

    UAnimationStateMachineGraph* SMGraph = FindStateMachineGraphByName(AnimBP, StateMachineName);
    if (!SMGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("State machine '%s' not found"), *StateMachineName));
    }

    UAnimStateNode* StateNode = FindStateNodeByName(SMGraph, StateName);
    if (!StateNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("State '%s' not found"), *StateName));
    }

    UEdGraph* StateBoundGraph = StateNode->BoundGraph;
    if (!StateBoundGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("State has no bound graph"));
    }

    // Spawn a sequence player node inside the state's bound animation graph.
    UAnimGraphNode_SequencePlayer* SeqNode = SpawnGraphNode<UAnimGraphNode_SequencePlayer>(StateBoundGraph, -300, 0);
    if (!SeqNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create sequence player node"));
    }

    // Assign the sequence directly via the runtime node's ENGINE_API exported setter
    // (avoids the non-exported editor-node SetAnimationAsset override).
    SeqNode->Node.SetSequence(Sequence);
    SeqNode->ReconstructNode();

    // Wire the sequence player's output pose ("Pose") to the state result node input
    // pin ("Result"), if both pins are available.
    bool bWired = false;
    UEdGraphPin* ResultPin = StateNode->GetPoseSinkPinInsideState();
    UEdGraphPin* OutputPin = SeqNode->FindPin(TEXT("Pose"), EGPD_Output);
    if (!OutputPin)
    {
        // Fallback: first output pin.
        for (UEdGraphPin* Pin : SeqNode->Pins)
        {
            if (Pin && Pin->Direction == EGPD_Output)
            {
                OutputPin = Pin;
                break;
            }
        }
    }

    if (ResultPin && OutputPin && StateBoundGraph->GetSchema())
    {
        bWired = StateBoundGraph->GetSchema()->TryCreateConnection(OutputPin, ResultPin);
    }

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(AnimBP);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("anim_blueprint"), AnimBPPath);
    ResultObj->SetStringField(TEXT("state_machine_name"), StateMachineName);
    ResultObj->SetStringField(TEXT("state_name"), StateName);
    ResultObj->SetStringField(TEXT("sequence"), SequencePath);
    ResultObj->SetStringField(TEXT("node_id"), SeqNode->NodeGuid.ToString());
    ResultObj->SetBoolField(TEXT("wired_to_result"), bWired);
    return ResultObj;
}
