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
