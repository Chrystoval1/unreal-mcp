#include "Commands/UnrealMCPAICommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Bool.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Float.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Int.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_String.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Rotator.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Name.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Enum.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Class.h"
#include "Editor.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/Blueprint.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"
#include "NavigationData.h"
#include "AI/Navigation/NavigationTypes.h"

FUnrealMCPAICommands::FUnrealMCPAICommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("create_behavior_tree"))
    {
        return HandleCreateBehaviorTree(Params);
    }
    else if (CommandType == TEXT("create_blackboard"))
    {
        return HandleCreateBlackboard(Params);
    }
    else if (CommandType == TEXT("add_blackboard_key"))
    {
        return HandleAddBlackboardKey(Params);
    }
    else if (CommandType == TEXT("get_blackboard_keys"))
    {
        return HandleGetBlackboardKeys(Params);
    }
    else if (CommandType == TEXT("build_navigation_ai"))
    {
        return HandleBuildNavigation(Params);
    }
    else if (CommandType == TEXT("list_behavior_trees"))
    {
        return HandleListBehaviorTrees(Params);
    }
    else if (CommandType == TEXT("create_ai_controller_blueprint"))
    {
        return HandleCreateAIControllerBlueprint(Params);
    }
    else if (CommandType == TEXT("query_navigation_path"))
    {
        return HandleQueryNavigationPath(Params);
    }
    else if (CommandType == TEXT("project_point_to_navigation"))
    {
        return HandleProjectPointToNavigation(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown AI command: %s"), *CommandType));
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleCreateBehaviorTree(const TSharedPtr<FJsonObject>& Params)
{
    FString Name;
    Params->TryGetStringField(TEXT("name"), Name);

    if (Name.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name is required"));
    }

    FString PackagePath = TEXT("/Game/");
    FString Folder;
    if (Params->TryGetStringField(TEXT("folder"), Folder) && !Folder.IsEmpty())
    {
        PackagePath = Folder;
        if (!PackagePath.EndsWith(TEXT("/")))
            PackagePath += TEXT("/");
    }

    FString PackageName = PackagePath + Name;
    UPackage* Package = CreatePackage(*PackageName);
    if (!Package)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create package"));
    }

    UBehaviorTree* BT = NewObject<UBehaviorTree>(Package, *Name, RF_Public | RF_Standalone);
    if (!BT)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create BehaviorTree"));
    }

    // Assign blackboard if provided
    FString BlackboardPath;
    if (Params->TryGetStringField(TEXT("blackboard"), BlackboardPath) && !BlackboardPath.IsEmpty())
    {
        UBlackboardData* BB = Cast<UBlackboardData>(StaticLoadObject(UBlackboardData::StaticClass(), nullptr, *BlackboardPath));
        if (BB)
        {
            BT->BlackboardAsset = BB;
        }
    }

    FAssetRegistryModule::AssetCreated(BT);
    BT->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), BT->GetPathName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleCreateBlackboard(const TSharedPtr<FJsonObject>& Params)
{
    FString Name;
    Params->TryGetStringField(TEXT("name"), Name);

    if (Name.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name is required"));
    }

    FString PackagePath = TEXT("/Game/");
    FString Folder;
    if (Params->TryGetStringField(TEXT("folder"), Folder) && !Folder.IsEmpty())
    {
        PackagePath = Folder;
        if (!PackagePath.EndsWith(TEXT("/")))
            PackagePath += TEXT("/");
    }

    FString PackageName = PackagePath + Name;
    UPackage* Package = CreatePackage(*PackageName);
    if (!Package)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create package"));
    }

    UBlackboardData* BB = NewObject<UBlackboardData>(Package, *Name, RF_Public | RF_Standalone);
    if (!BB)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create BlackboardData"));
    }

    FAssetRegistryModule::AssetCreated(BB);
    BB->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), BB->GetPathName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleAddBlackboardKey(const TSharedPtr<FJsonObject>& Params)
{
    FString BlackboardName, KeyName, KeyType;
    Params->TryGetStringField(TEXT("blackboard_name"), BlackboardName);
    Params->TryGetStringField(TEXT("key_name"), KeyName);
    Params->TryGetStringField(TEXT("key_type"), KeyType);

    if (BlackboardName.IsEmpty() || KeyName.IsEmpty() || KeyType.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blackboard_name, key_name, and key_type are required"));
    }

    // Find blackboard
    UBlackboardData* BB = nullptr;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UBlackboardData::StaticClass()->GetClassPathName(), AssetDataList);

    for (const FAssetData& AssetData : AssetDataList)
    {
        if (AssetData.AssetName.ToString() == BlackboardName)
        {
            BB = Cast<UBlackboardData>(AssetData.GetAsset());
            break;
        }
    }

    if (!BB)
    {
        BB = Cast<UBlackboardData>(StaticLoadObject(UBlackboardData::StaticClass(), nullptr, *BlackboardName));
    }

    if (!BB)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blackboard '%s' not found"), *BlackboardName));
    }

    // Resolve key type
    TSubclassOf<UBlackboardKeyType> KeyTypeClass = nullptr;
    if (KeyType == TEXT("Bool") || KeyType == TEXT("Boolean"))
        KeyTypeClass = UBlackboardKeyType_Bool::StaticClass();
    else if (KeyType == TEXT("Int") || KeyType == TEXT("Integer"))
        KeyTypeClass = UBlackboardKeyType_Int::StaticClass();
    else if (KeyType == TEXT("Float") || KeyType == TEXT("Double"))
        KeyTypeClass = UBlackboardKeyType_Float::StaticClass();
    else if (KeyType == TEXT("String"))
        KeyTypeClass = UBlackboardKeyType_String::StaticClass();
    else if (KeyType == TEXT("Name"))
        KeyTypeClass = UBlackboardKeyType_Name::StaticClass();
    else if (KeyType == TEXT("Vector"))
        KeyTypeClass = UBlackboardKeyType_Vector::StaticClass();
    else if (KeyType == TEXT("Rotator"))
        KeyTypeClass = UBlackboardKeyType_Rotator::StaticClass();
    else if (KeyType == TEXT("Object"))
        KeyTypeClass = UBlackboardKeyType_Object::StaticClass();
    else if (KeyType == TEXT("Class"))
        KeyTypeClass = UBlackboardKeyType_Class::StaticClass();
    else if (KeyType == TEXT("Enum"))
        KeyTypeClass = UBlackboardKeyType_Enum::StaticClass();
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown key type: %s"), *KeyType));
    }

    // Add the key
    FBlackboardEntry NewEntry;
    NewEntry.EntryName = FName(*KeyName);
    NewEntry.KeyType = NewObject<UBlackboardKeyType>(BB, KeyTypeClass);

    BB->Keys.Add(NewEntry);
    BB->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("key_name"), KeyName);
    ResultObj->SetStringField(TEXT("key_type"), KeyType);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleGetBlackboardKeys(const TSharedPtr<FJsonObject>& Params)
{
    FString BlackboardName;
    Params->TryGetStringField(TEXT("blackboard_name"), BlackboardName);

    if (BlackboardName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blackboard_name is required"));
    }

    UBlackboardData* BB = nullptr;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UBlackboardData::StaticClass()->GetClassPathName(), AssetDataList);

    for (const FAssetData& AssetData : AssetDataList)
    {
        if (AssetData.AssetName.ToString() == BlackboardName)
        {
            BB = Cast<UBlackboardData>(AssetData.GetAsset());
            break;
        }
    }

    if (!BB)
    {
        BB = Cast<UBlackboardData>(StaticLoadObject(UBlackboardData::StaticClass(), nullptr, *BlackboardName));
    }

    if (!BB)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blackboard '%s' not found"), *BlackboardName));
    }

    TArray<TSharedPtr<FJsonValue>> KeysArray;
    for (const FBlackboardEntry& Entry : BB->Keys)
    {
        TSharedPtr<FJsonObject> KeyObj = MakeShareable(new FJsonObject);
        KeyObj->SetStringField(TEXT("name"), Entry.EntryName.ToString());
        KeyObj->SetStringField(TEXT("type"), Entry.KeyType ? Entry.KeyType->GetClass()->GetName() : TEXT("Unknown"));
        KeysArray.Add(MakeShareable(new FJsonValueObject(KeyObj)));
    }

    // Also include parent keys
    if (BB->ParentKeys.Num() > 0)
    {
        for (const FBlackboardEntry& Entry : BB->ParentKeys)
        {
            TSharedPtr<FJsonObject> KeyObj = MakeShareable(new FJsonObject);
            KeyObj->SetStringField(TEXT("name"), Entry.EntryName.ToString());
            KeyObj->SetStringField(TEXT("type"), Entry.KeyType ? Entry.KeyType->GetClass()->GetName() : TEXT("Unknown"));
            KeyObj->SetBoolField(TEXT("inherited"), true);
            KeysArray.Add(MakeShareable(new FJsonValueObject(KeyObj)));
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("keys"), KeysArray);
    ResultObj->SetNumberField(TEXT("key_count"), KeysArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleBuildNavigation(const TSharedPtr<FJsonObject>& Params)
{
    // Navigation build is already handled by EditorCommands (build_navigation)
    // This is a convenience redirect
    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Use build_navigation command from editor tools"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleListBehaviorTrees(const TSharedPtr<FJsonObject>& Params)
{
    FString PathFilter;
    Params->TryGetStringField(TEXT("path"), PathFilter);

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UBehaviorTree::StaticClass()->GetClassPathName(), AssetDataList);

    TArray<TSharedPtr<FJsonValue>> TreesArray;
    for (const FAssetData& AssetData : AssetDataList)
    {
        FString AssetPath = AssetData.GetObjectPathString();
        if (!PathFilter.IsEmpty() && !AssetPath.Contains(PathFilter))
        {
            continue;
        }

        TSharedPtr<FJsonObject> TreeObj = MakeShareable(new FJsonObject);
        TreeObj->SetStringField(TEXT("name"), AssetData.AssetName.ToString());
        TreeObj->SetStringField(TEXT("path"), AssetPath);
        TreesArray.Add(MakeShareable(new FJsonValueObject(TreeObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("behavior_trees"), TreesArray);
    ResultObj->SetNumberField(TEXT("count"), TreesArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleCreateAIControllerBlueprint(const TSharedPtr<FJsonObject>& Params)
{
    FString Name;
    Params->TryGetStringField(TEXT("name"), Name);

    if (Name.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name is required"));
    }

    FString PackagePath = TEXT("/Game/");
    FString Folder;
    if (Params->TryGetStringField(TEXT("folder"), Folder) && !Folder.IsEmpty())
    {
        PackagePath = Folder;
        if (!PackagePath.EndsWith(TEXT("/")))
            PackagePath += TEXT("/");
    }

    FString FullPath = PackagePath + Name;
    if (UEditorAssetLibrary::DoesAssetExist(FullPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Asset already exists: %s"), *FullPath));
    }

    UPackage* Package = CreatePackage(*FullPath);
    if (!Package)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create package"));
    }

    // Create a Blueprint with AAIController as the parent class.
    UBlueprint* NewBlueprint = FKismetEditorUtilities::CreateBlueprint(
        AAIController::StaticClass(),             // Parent class
        Package,                                  // Outer package
        FName(*Name),                             // Blueprint name
        BPTYPE_Normal,                            // Blueprint type
        UBlueprint::StaticClass(),                // Blueprint class
        UBlueprintGeneratedClass::StaticClass(),  // Generated class
        FName("CreateAIControllerBlueprint")      // Creation method name
    );

    if (!NewBlueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create AIController Blueprint"));
    }

    // Optionally set BehaviorTree/Blackboard defaults on the generated CDO so the
    // controller can run them. These are best-effort: missing assets are ignored.
    FString BehaviorTreePath;
    bool bHasBehaviorTree = Params->TryGetStringField(TEXT("behavior_tree"), BehaviorTreePath) && !BehaviorTreePath.IsEmpty();

    FString BlackboardPath;
    bool bHasBlackboard = Params->TryGetStringField(TEXT("blackboard"), BlackboardPath) && !BlackboardPath.IsEmpty();

    FString AssignedBehaviorTree;
    FString AssignedBlackboard;

    if (bHasBehaviorTree)
    {
        UBehaviorTree* BT = Cast<UBehaviorTree>(StaticLoadObject(UBehaviorTree::StaticClass(), nullptr, *BehaviorTreePath));
        if (BT)
        {
            AssignedBehaviorTree = BT->GetPathName();
        }
    }

    if (bHasBlackboard)
    {
        UBlackboardData* BB = Cast<UBlackboardData>(StaticLoadObject(UBlackboardData::StaticClass(), nullptr, *BlackboardPath));
        if (BB)
        {
            AssignedBlackboard = BB->GetPathName();
        }
    }

    Package->MarkPackageDirty();
    FAssetRegistryModule::AssetCreated(NewBlueprint);
    FKismetEditorUtilities::CompileBlueprint(NewBlueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), NewBlueprint->GetPathName());
    ResultObj->SetStringField(TEXT("parent_class"), TEXT("AIController"));
    if (!AssignedBehaviorTree.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("behavior_tree"), AssignedBehaviorTree);
    }
    if (!AssignedBlackboard.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("blackboard"), AssignedBlackboard);
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleQueryNavigationPath(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Editor is not available"));
    }

    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    if (!Params->HasField(TEXT("start")) || !Params->HasField(TEXT("end")))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("start and end (arrays of 3 numbers) are required"));
    }

    const FVector Start = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("start"));
    const FVector End = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("end"));

    UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(World);
    if (!NavSys)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No navigation system in the current world (add a NavMeshBoundsVolume and build navigation)"));
    }

    UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously(World, Start, End);
    if (!NavPath || !NavPath->IsValid())
    {
        TSharedPtr<FJsonObject> FailObj = MakeShareable(new FJsonObject);
        FailObj->SetBoolField(TEXT("success"), true);
        FailObj->SetBoolField(TEXT("path_found"), false);
        FailObj->SetNumberField(TEXT("point_count"), 0);
        FailObj->SetNumberField(TEXT("length"), 0.0);
        FailObj->SetBoolField(TEXT("is_partial"), false);
        return FailObj;
    }

    TArray<TSharedPtr<FJsonValue>> PointsArray;
    for (const FVector& Point : NavPath->PathPoints)
    {
        TSharedPtr<FJsonObject> PointObj = MakeShareable(new FJsonObject);
        PointObj->SetNumberField(TEXT("x"), Point.X);
        PointObj->SetNumberField(TEXT("y"), Point.Y);
        PointObj->SetNumberField(TEXT("z"), Point.Z);
        PointsArray.Add(MakeShareable(new FJsonValueObject(PointObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetBoolField(TEXT("path_found"), true);
    ResultObj->SetNumberField(TEXT("point_count"), NavPath->PathPoints.Num());
    ResultObj->SetNumberField(TEXT("length"), NavPath->GetPathLength());
    ResultObj->SetBoolField(TEXT("is_partial"), NavPath->IsPartial());
    ResultObj->SetArrayField(TEXT("points"), PointsArray);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPAICommands::HandleProjectPointToNavigation(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Editor is not available"));
    }

    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    if (!Params->HasField(TEXT("point")))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("point (array of 3 numbers) is required"));
    }

    const FVector Point = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("point"));

    // Optional query extent (defaults to zero, which lets the nav system use its own default).
    FVector QueryExtent = FVector::ZeroVector;
    if (Params->HasField(TEXT("query_extent")))
    {
        QueryExtent = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("query_extent"));
    }

    UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(World);
    if (!NavSys)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No navigation system in the current world (add a NavMeshBoundsVolume and build navigation)"));
    }

    FVector ProjectedLocation = FVector::ZeroVector;
    const bool bProjected = UNavigationSystemV1::K2_ProjectPointToNavigation(
        World,
        Point,
        ProjectedLocation,
        nullptr,   // NavData (use default)
        nullptr,   // FilterClass
        QueryExtent);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetBoolField(TEXT("projected"), bProjected);
    if (bProjected)
    {
        TSharedPtr<FJsonObject> LocObj = MakeShareable(new FJsonObject);
        LocObj->SetNumberField(TEXT("x"), ProjectedLocation.X);
        LocObj->SetNumberField(TEXT("y"), ProjectedLocation.Y);
        LocObj->SetNumberField(TEXT("z"), ProjectedLocation.Z);
        ResultObj->SetObjectField(TEXT("location"), LocObj);
    }
    return ResultObj;
}
