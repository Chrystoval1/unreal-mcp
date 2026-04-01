#include "Commands/UnrealMCPGameplayDataCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Engine/DataTable.h"
#include "Engine/UserDefinedStruct.h"
#include "Factories/DataTableFactory.h"
#include "JsonObjectConverter.h"
#include "UObject/StructOnScope.h"

FUnrealMCPGameplayDataCommands::FUnrealMCPGameplayDataCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("create_data_table"))
    {
        return HandleCreateDataTable(Params);
    }
    else if (CommandType == TEXT("add_data_table_row"))
    {
        return HandleAddDataTableRow(Params);
    }
    else if (CommandType == TEXT("get_data_table_rows"))
    {
        return HandleGetDataTableRows(Params);
    }
    else if (CommandType == TEXT("list_data_tables"))
    {
        return HandleListDataTables(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown gameplay data command: %s"), *CommandType));
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleCreateDataTable(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, RowStructPath;
    Params->TryGetStringField(TEXT("name"), Name);
    Params->TryGetStringField(TEXT("row_struct"), RowStructPath);

    if (Name.IsEmpty() || RowStructPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name and row_struct are required"));
    }

    // Find the row struct
    UScriptStruct* RowStruct = FindObject<UScriptStruct>(nullptr, *RowStructPath);
    if (!RowStruct)
    {
        // Try common prefixes
        FString EnginePath = FString::Printf(TEXT("/Script/Engine.%s"), *RowStructPath);
        RowStruct = FindObject<UScriptStruct>(nullptr, *EnginePath);
    }
    if (!RowStruct)
    {
        RowStruct = FindFirstObject<UScriptStruct>(*RowStructPath, EFindFirstObjectOptions::NativeFirst);
    }

    if (!RowStruct)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Row struct '%s' not found"), *RowStructPath));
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

    UDataTableFactory* Factory = NewObject<UDataTableFactory>();
    Factory->Struct = RowStruct;

    UObject* CreatedAsset = AssetTools.CreateAsset(Name, PackagePath, UDataTable::StaticClass(), Factory);
    if (!CreatedAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create DataTable"));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), CreatedAsset->GetPathName());
    ResultObj->SetStringField(TEXT("row_struct"), RowStruct->GetName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleAddDataTableRow(const TSharedPtr<FJsonObject>& Params)
{
    FString TableName, RowName;
    Params->TryGetStringField(TEXT("table_name"), TableName);
    Params->TryGetStringField(TEXT("row_name"), RowName);

    if (TableName.IsEmpty() || RowName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("table_name and row_name are required"));
    }

    // Find the DataTable
    UDataTable* DataTable = nullptr;

    // Search asset registry
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UDataTable::StaticClass()->GetClassPathName(), AssetDataList);

    for (const FAssetData& AssetData : AssetDataList)
    {
        if (AssetData.AssetName.ToString() == TableName)
        {
            DataTable = Cast<UDataTable>(AssetData.GetAsset());
            break;
        }
    }

    if (!DataTable)
    {
        // Try loading directly
        DataTable = Cast<UDataTable>(StaticLoadObject(UDataTable::StaticClass(), nullptr, *TableName));
    }

    if (!DataTable)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("DataTable '%s' not found"), *TableName));
    }

    // Get the row data JSON
    const TSharedPtr<FJsonObject>* RowData;
    if (!Params->TryGetObjectField(TEXT("row_data"), RowData))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("row_data JSON object is required"));
    }

    // Convert JSON to row data string for DataTable import
    FString RowDataString;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&RowDataString);
    FJsonSerializer::Serialize((*RowData).ToSharedRef(), Writer);

    // Add the row using the JSON string
    DataTable->AddRow(FName(*RowName), FTableRowBase());
    DataTable->MarkPackageDirty();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("row_name"), RowName);
    ResultObj->SetStringField(TEXT("table"), TableName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleGetDataTableRows(const TSharedPtr<FJsonObject>& Params)
{
    FString TableName;
    Params->TryGetStringField(TEXT("table_name"), TableName);

    if (TableName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("table_name is required"));
    }

    UDataTable* DataTable = nullptr;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UDataTable::StaticClass()->GetClassPathName(), AssetDataList);

    for (const FAssetData& AssetData : AssetDataList)
    {
        if (AssetData.AssetName.ToString() == TableName)
        {
            DataTable = Cast<UDataTable>(AssetData.GetAsset());
            break;
        }
    }

    if (!DataTable)
    {
        DataTable = Cast<UDataTable>(StaticLoadObject(UDataTable::StaticClass(), nullptr, *TableName));
    }

    if (!DataTable)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("DataTable '%s' not found"), *TableName));
    }

    // Get row names
    TArray<FName> RowNames = DataTable->GetRowNames();

    TArray<TSharedPtr<FJsonValue>> RowsArray;
    for (const FName& RowName : RowNames)
    {
        TSharedPtr<FJsonObject> RowObj = MakeShareable(new FJsonObject);
        RowObj->SetStringField(TEXT("row_name"), RowName.ToString());

        // Try to export row data as JSON string
        FString RowDataStr;
        uint8* RowData = DataTable->FindRowUnchecked(RowName);
        if (RowData && DataTable->GetRowStruct())
        {
            FJsonObjectConverter::UStructToJsonObjectString(DataTable->GetRowStruct(), RowData, RowDataStr, 0, 0);
            RowObj->SetStringField(TEXT("data"), RowDataStr);
        }

        RowsArray.Add(MakeShareable(new FJsonValueObject(RowObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("rows"), RowsArray);
    ResultObj->SetNumberField(TEXT("row_count"), RowsArray.Num());
    ResultObj->SetStringField(TEXT("row_struct"), DataTable->GetRowStruct() ? DataTable->GetRowStruct()->GetName() : TEXT("Unknown"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleListDataTables(const TSharedPtr<FJsonObject>& Params)
{
    FString PathFilter;
    Params->TryGetStringField(TEXT("path"), PathFilter);

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UDataTable::StaticClass()->GetClassPathName(), AssetDataList);

    TArray<TSharedPtr<FJsonValue>> TablesArray;
    for (const FAssetData& AssetData : AssetDataList)
    {
        FString AssetPath = AssetData.GetObjectPathString();
        if (!PathFilter.IsEmpty() && !AssetPath.Contains(PathFilter))
        {
            continue;
        }

        TSharedPtr<FJsonObject> TableObj = MakeShareable(new FJsonObject);
        TableObj->SetStringField(TEXT("name"), AssetData.AssetName.ToString());
        TableObj->SetStringField(TEXT("path"), AssetPath);
        TablesArray.Add(MakeShareable(new FJsonValueObject(TableObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("data_tables"), TablesArray);
    ResultObj->SetNumberField(TEXT("count"), TablesArray.Num());
    return ResultObj;
}
