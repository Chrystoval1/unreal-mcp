#include "Commands/UnrealMCPGameplayDataCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Engine/DataTable.h"
#include "Engine/CurveTable.h"
#include "Engine/UserDefinedStruct.h"
#include "Engine/UserDefinedEnum.h"
#include "Engine/DataAsset.h"
#include "Factories/DataTableFactory.h"
#include "Factories/CurveTableFactory.h"
#include "Factories/StructureFactory.h"
#include "Factories/EnumFactory.h"
#include "JsonObjectConverter.h"
#include "UObject/StructOnScope.h"
#include "Curves/RichCurve.h"
#include "Kismet2/StructureEditorUtils.h"
#include "Kismet2/EnumEditorUtils.h"
#include "EdGraphSchema_K2.h"
#include "GameplayTagsManager.h"
#include "GameplayTagContainer.h"
#include "UObject/SavePackage.h"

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
    else if (CommandType == TEXT("create_curve_table"))
    {
        return HandleCreateCurveTable(Params);
    }
    else if (CommandType == TEXT("add_curve_table_row"))
    {
        return HandleAddCurveTableRow(Params);
    }
    else if (CommandType == TEXT("get_curve_table_rows"))
    {
        return HandleGetCurveTableRows(Params);
    }
    else if (CommandType == TEXT("list_curve_tables"))
    {
        return HandleListCurveTables(Params);
    }
    else if (CommandType == TEXT("create_struct"))
    {
        return HandleCreateStruct(Params);
    }
    else if (CommandType == TEXT("add_struct_variable"))
    {
        return HandleAddStructVariable(Params);
    }
    else if (CommandType == TEXT("create_enum"))
    {
        return HandleCreateEnum(Params);
    }
    else if (CommandType == TEXT("add_enum_value"))
    {
        return HandleAddEnumValue(Params);
    }
    else if (CommandType == TEXT("create_primary_data_asset"))
    {
        return HandleCreatePrimaryDataAsset(Params);
    }
    else if (CommandType == TEXT("list_gameplay_tags"))
    {
        return HandleListGameplayTags(Params);
    }
    else if (CommandType == TEXT("validate_gameplay_tag"))
    {
        return HandleValidateGameplayTag(Params);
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
    const TSharedPtr<FJsonObject>* RowData = nullptr;
    if (!Params->TryGetObjectField(TEXT("row_data"), RowData) || !RowData || !RowData->IsValid())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("row_data JSON object is required"));
    }

    const UScriptStruct* RowStruct = DataTable->GetRowStruct();
    if (!RowStruct)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("DataTable '%s' has no row struct"), *TableName));
    }

    // Allocate a temporary struct instance, populate it from the JSON, then add it to the table.
    const int32 StructSize = RowStruct->GetStructureSize();
    uint8* RowMemory = (uint8*)FMemory::Malloc(FMath::Max(StructSize, 1));
    RowStruct->InitializeStruct(RowMemory);

    FText FailReason;
    const bool bConverted = FJsonObjectConverter::JsonObjectToUStruct(
        RowData->ToSharedRef(),
        RowStruct,
        RowMemory,
        0,
        0,
        false,
        &FailReason);

    if (!bConverted)
    {
        RowStruct->DestroyStruct(RowMemory);
        FMemory::Free(RowMemory);
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to parse row_data into '%s': %s"), *RowStruct->GetName(), *FailReason.ToString()));
    }

    // Add the populated row to the DataTable.
    DataTable->AddRow(FName(*RowName), RowMemory, RowStruct);
    DataTable->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(DataTable, false);

    RowStruct->DestroyStruct(RowMemory);
    FMemory::Free(RowMemory);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("row_name"), RowName);
    ResultObj->SetStringField(TEXT("table"), TableName);
    ResultObj->SetStringField(TEXT("row_struct"), RowStruct->GetName());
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

// ---------------------------------------------------------------------------
// Curve tables (L552)
// ---------------------------------------------------------------------------

namespace
{
    // Locate a CurveTable by name (asset registry first, then direct load).
    UCurveTable* FindCurveTableByName(const FString& TableName)
    {
        UCurveTable* CurveTable = nullptr;
        FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
        TArray<FAssetData> AssetDataList;
        AssetRegistryModule.Get().GetAssetsByClass(UCurveTable::StaticClass()->GetClassPathName(), AssetDataList);
        for (const FAssetData& AssetData : AssetDataList)
        {
            if (AssetData.AssetName.ToString() == TableName)
            {
                CurveTable = Cast<UCurveTable>(AssetData.GetAsset());
                break;
            }
        }
        if (!CurveTable)
        {
            CurveTable = Cast<UCurveTable>(StaticLoadObject(UCurveTable::StaticClass(), nullptr, *TableName));
        }
        return CurveTable;
    }
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleCreateCurveTable(const TSharedPtr<FJsonObject>& Params)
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
        {
            PackagePath += TEXT("/");
        }
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    UCurveTableFactory* Factory = NewObject<UCurveTableFactory>();

    UObject* CreatedAsset = AssetTools.CreateAsset(Name, PackagePath, UCurveTable::StaticClass(), Factory);
    UCurveTable* CurveTable = Cast<UCurveTable>(CreatedAsset);
    if (!CurveTable)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create CurveTable"));
    }

    // The factory adds a placeholder "Curve" row and locks the table into a
    // curve mode (simple by default). Empty it so the mode resets to Empty,
    // allowing rich curves to be added later via add_curve_table_row.
    CurveTable->EmptyTable();
    CurveTable->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(CurveTable, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), CurveTable->GetPathName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleAddCurveTableRow(const TSharedPtr<FJsonObject>& Params)
{
    FString TableName, RowName;
    Params->TryGetStringField(TEXT("table_name"), TableName);
    Params->TryGetStringField(TEXT("row_name"), RowName);
    if (TableName.IsEmpty() || RowName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("table_name and row_name are required"));
    }

    UCurveTable* CurveTable = FindCurveTableByName(TableName);
    if (!CurveTable)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("CurveTable '%s' not found"), *TableName));
    }

    // The factory creates rich curve tables. Add a rich curve row and populate keys.
    if (CurveTable->GetCurveTableMode() == ECurveTableMode::SimpleCurves)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("CurveTable stores simple curves; rich curve rows cannot be added"));
    }

    FRichCurve& RichCurve = CurveTable->AddRichCurve(FName(*RowName));

    // keys: array of {time, value} objects
    const TArray<TSharedPtr<FJsonValue>>* KeysArray = nullptr;
    int32 KeysAdded = 0;
    if (Params->TryGetArrayField(TEXT("keys"), KeysArray) && KeysArray)
    {
        for (const TSharedPtr<FJsonValue>& KeyValue : *KeysArray)
        {
            const TSharedPtr<FJsonObject>* KeyObj = nullptr;
            if (KeyValue->TryGetObject(KeyObj) && KeyObj && KeyObj->IsValid())
            {
                double Time = 0.0;
                double Value = 0.0;
                (*KeyObj)->TryGetNumberField(TEXT("time"), Time);
                (*KeyObj)->TryGetNumberField(TEXT("value"), Value);
                RichCurve.AddKey((float)Time, (float)Value);
                ++KeysAdded;
            }
        }
    }

    CurveTable->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(CurveTable, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("row_name"), RowName);
    ResultObj->SetStringField(TEXT("table"), TableName);
    ResultObj->SetNumberField(TEXT("keys_added"), KeysAdded);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleGetCurveTableRows(const TSharedPtr<FJsonObject>& Params)
{
    FString TableName;
    Params->TryGetStringField(TEXT("table_name"), TableName);
    if (TableName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("table_name is required"));
    }

    UCurveTable* CurveTable = FindCurveTableByName(TableName);
    if (!CurveTable)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("CurveTable '%s' not found"), *TableName));
    }

    TArray<TSharedPtr<FJsonValue>> RowsArray;
    const bool bSimple = (CurveTable->GetCurveTableMode() == ECurveTableMode::SimpleCurves);

    for (const TPair<FName, FRealCurve*>& Pair : CurveTable->GetRowMap())
    {
        TSharedPtr<FJsonObject> RowObj = MakeShareable(new FJsonObject);
        RowObj->SetStringField(TEXT("row_name"), Pair.Key.ToString());

        TArray<TSharedPtr<FJsonValue>> KeysArray;
        if (!bSimple)
        {
            const FRichCurve* RichCurve = static_cast<const FRichCurve*>(Pair.Value);
            if (RichCurve)
            {
                for (const FRichCurveKey& Key : RichCurve->GetConstRefOfKeys())
                {
                    TSharedPtr<FJsonObject> KeyObj = MakeShareable(new FJsonObject);
                    KeyObj->SetNumberField(TEXT("time"), Key.Time);
                    KeyObj->SetNumberField(TEXT("value"), Key.Value);
                    KeysArray.Add(MakeShareable(new FJsonValueObject(KeyObj)));
                }
            }
        }
        RowObj->SetArrayField(TEXT("keys"), KeysArray);
        RowsArray.Add(MakeShareable(new FJsonValueObject(RowObj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("rows"), RowsArray);
    ResultObj->SetNumberField(TEXT("row_count"), RowsArray.Num());
    ResultObj->SetStringField(TEXT("curve_mode"), bSimple ? TEXT("simple") : TEXT("rich"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleListCurveTables(const TSharedPtr<FJsonObject>& Params)
{
    FString PathFilter;
    Params->TryGetStringField(TEXT("path"), PathFilter);

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UCurveTable::StaticClass()->GetClassPathName(), AssetDataList);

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
    ResultObj->SetArrayField(TEXT("curve_tables"), TablesArray);
    ResultObj->SetNumberField(TEXT("count"), TablesArray.Num());
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Struct / enum authoring (L553)
// ---------------------------------------------------------------------------

namespace
{
    // Build an FEdGraphPinType from a simple type string for struct variables.
    bool BuildPinTypeFromString(const FString& TypeStr, FEdGraphPinType& OutType)
    {
        const FString Lower = TypeStr.ToLower();
        if (Lower == TEXT("bool") || Lower == TEXT("boolean"))
        {
            OutType = FEdGraphPinType(UEdGraphSchema_K2::PC_Boolean, NAME_None, nullptr, EPinContainerType::None, false, FEdGraphTerminalType());
            return true;
        }
        if (Lower == TEXT("int") || Lower == TEXT("int32") || Lower == TEXT("integer"))
        {
            OutType = FEdGraphPinType(UEdGraphSchema_K2::PC_Int, NAME_None, nullptr, EPinContainerType::None, false, FEdGraphTerminalType());
            return true;
        }
        if (Lower == TEXT("int64"))
        {
            OutType = FEdGraphPinType(UEdGraphSchema_K2::PC_Int64, NAME_None, nullptr, EPinContainerType::None, false, FEdGraphTerminalType());
            return true;
        }
        if (Lower == TEXT("float") || Lower == TEXT("real"))
        {
            OutType = FEdGraphPinType(UEdGraphSchema_K2::PC_Real, UEdGraphSchema_K2::PC_Float, nullptr, EPinContainerType::None, false, FEdGraphTerminalType());
            return true;
        }
        if (Lower == TEXT("double"))
        {
            OutType = FEdGraphPinType(UEdGraphSchema_K2::PC_Real, UEdGraphSchema_K2::PC_Double, nullptr, EPinContainerType::None, false, FEdGraphTerminalType());
            return true;
        }
        if (Lower == TEXT("string"))
        {
            OutType = FEdGraphPinType(UEdGraphSchema_K2::PC_String, NAME_None, nullptr, EPinContainerType::None, false, FEdGraphTerminalType());
            return true;
        }
        if (Lower == TEXT("name"))
        {
            OutType = FEdGraphPinType(UEdGraphSchema_K2::PC_Name, NAME_None, nullptr, EPinContainerType::None, false, FEdGraphTerminalType());
            return true;
        }
        if (Lower == TEXT("text"))
        {
            OutType = FEdGraphPinType(UEdGraphSchema_K2::PC_Text, NAME_None, nullptr, EPinContainerType::None, false, FEdGraphTerminalType());
            return true;
        }
        return false;
    }
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleCreateStruct(const TSharedPtr<FJsonObject>& Params)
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
        {
            PackagePath += TEXT("/");
        }
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    UStructureFactory* Factory = NewObject<UStructureFactory>();

    UObject* CreatedAsset = AssetTools.CreateAsset(Name, PackagePath, UUserDefinedStruct::StaticClass(), Factory);
    UUserDefinedStruct* NewStruct = Cast<UUserDefinedStruct>(CreatedAsset);
    if (!NewStruct)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create UserDefinedStruct"));
    }
    UEditorAssetLibrary::SaveLoadedAsset(NewStruct, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), NewStruct->GetPathName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleAddStructVariable(const TSharedPtr<FJsonObject>& Params)
{
    FString StructPath, VarType;
    Params->TryGetStringField(TEXT("struct_path"), StructPath);
    Params->TryGetStringField(TEXT("variable_type"), VarType);
    if (StructPath.IsEmpty() || VarType.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("struct_path and variable_type are required"));
    }

    UUserDefinedStruct* UserStruct = Cast<UUserDefinedStruct>(UEditorAssetLibrary::LoadAsset(StructPath));
    if (!UserStruct)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("UserDefinedStruct '%s' not found"), *StructPath));
    }

    FEdGraphPinType PinType;
    if (!BuildPinTypeFromString(VarType, PinType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unsupported variable_type '%s' (use bool/int/int64/float/double/string/name/text)"), *VarType));
    }

    const bool bAdded = FStructureEditorUtils::AddVariable(UserStruct, PinType);
    if (!bAdded)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add variable to struct"));
    }
    UEditorAssetLibrary::SaveLoadedAsset(UserStruct, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("struct_path"), StructPath);
    ResultObj->SetStringField(TEXT("variable_type"), VarType);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleCreateEnum(const TSharedPtr<FJsonObject>& Params)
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
        {
            PackagePath += TEXT("/");
        }
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    UEnumFactory* Factory = NewObject<UEnumFactory>();

    UObject* CreatedAsset = AssetTools.CreateAsset(Name, PackagePath, UUserDefinedEnum::StaticClass(), Factory);
    UUserDefinedEnum* NewEnum = Cast<UUserDefinedEnum>(CreatedAsset);
    if (!NewEnum)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create UserDefinedEnum"));
    }
    UEditorAssetLibrary::SaveLoadedAsset(NewEnum, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), NewEnum->GetPathName());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleAddEnumValue(const TSharedPtr<FJsonObject>& Params)
{
    FString EnumPath, DisplayName;
    Params->TryGetStringField(TEXT("enum_path"), EnumPath);
    Params->TryGetStringField(TEXT("display_name"), DisplayName);
    if (EnumPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("enum_path is required"));
    }

    UUserDefinedEnum* UserEnum = Cast<UUserDefinedEnum>(UEditorAssetLibrary::LoadAsset(EnumPath));
    if (!UserEnum)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("UserDefinedEnum '%s' not found"), *EnumPath));
    }

    // Append a new enumerator (auto-named). The new entry index is the count of
    // real entries before the implicit _MAX entry, i.e. NumEnums()-1 after the add.
    FEnumEditorUtils::AddNewEnumeratorForUserDefinedEnum(UserEnum);

    // The user-facing enumerators occupy indices [0, NumEnums()-1), with the last
    // index being the auto-generated _MAX. The new value is at NumEnums()-2.
    const int32 NewIndex = UserEnum->NumEnums() - 2;
    if (NewIndex >= 0 && !DisplayName.IsEmpty())
    {
        FEnumEditorUtils::SetEnumeratorDisplayName(UserEnum, NewIndex, FText::FromString(DisplayName));
    }
    UEditorAssetLibrary::SaveLoadedAsset(UserEnum, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("enum_path"), EnumPath);
    ResultObj->SetNumberField(TEXT("index"), NewIndex);
    if (NewIndex >= 0)
    {
        ResultObj->SetStringField(TEXT("internal_name"), UserEnum->GetNameStringByIndex(NewIndex));
    }
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Primary data assets (L554)
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleCreatePrimaryDataAsset(const TSharedPtr<FJsonObject>& Params)
{
    FString Name, ParentClassPath;
    Params->TryGetStringField(TEXT("name"), Name);
    Params->TryGetStringField(TEXT("parent_class"), ParentClassPath);
    if (Name.IsEmpty() || ParentClassPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name and parent_class are required"));
    }

    // Resolve the parent class (must derive from UPrimaryDataAsset / UDataAsset).
    UClass* ParentClass = FindObject<UClass>(nullptr, *ParentClassPath);
    if (!ParentClass)
    {
        ParentClass = LoadObject<UClass>(nullptr, *ParentClassPath);
    }
    if (!ParentClass)
    {
        ParentClass = FindFirstObject<UClass>(*ParentClassPath, EFindFirstObjectOptions::NativeFirst);
    }
    if (!ParentClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Parent class '%s' not found"), *ParentClassPath));
    }
    if (!ParentClass->IsChildOf(UDataAsset::StaticClass()))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Parent class '%s' does not derive from UDataAsset/UPrimaryDataAsset"), *ParentClassPath));
    }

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

    const FString PackageName = PackagePath + Name;
    UPackage* Package = CreatePackage(*PackageName);
    if (!Package)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create package for data asset"));
    }

    UObject* NewAsset = NewObject<UObject>(Package, ParentClass, FName(*Name), RF_Public | RF_Standalone);
    if (!NewAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create data asset instance"));
    }

    FAssetRegistryModule::AssetCreated(NewAsset);
    NewAsset->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(NewAsset, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("name"), Name);
    ResultObj->SetStringField(TEXT("path"), NewAsset->GetPathName());
    ResultObj->SetStringField(TEXT("parent_class"), ParentClass->GetName());
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Gameplay tags (L555)
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleListGameplayTags(const TSharedPtr<FJsonObject>& Params)
{
    FString PrefixFilter;
    Params->TryGetStringField(TEXT("filter"), PrefixFilter);

    UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
    FGameplayTagContainer AllTags;
    Manager.RequestAllGameplayTags(AllTags, /*OnlyIncludeDictionaryTags*/ false);

    TArray<TSharedPtr<FJsonValue>> TagsArray;
    for (const FGameplayTag& Tag : AllTags)
    {
        const FString TagStr = Tag.ToString();
        if (!PrefixFilter.IsEmpty() && !TagStr.Contains(PrefixFilter))
        {
            continue;
        }
        TagsArray.Add(MakeShareable(new FJsonValueString(TagStr)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("tags"), TagsArray);
    ResultObj->SetNumberField(TEXT("count"), TagsArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPGameplayDataCommands::HandleValidateGameplayTag(const TSharedPtr<FJsonObject>& Params)
{
    FString TagName;
    Params->TryGetStringField(TEXT("tag"), TagName);
    if (TagName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("tag is required"));
    }

    UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
    const FGameplayTag Tag = Manager.RequestGameplayTag(FName(*TagName), /*ErrorIfNotFound*/ false);
    const bool bValid = Tag.IsValid();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("tag"), TagName);
    ResultObj->SetBoolField(TEXT("is_valid"), bValid);
    if (bValid)
    {
        ResultObj->SetStringField(TEXT("resolved_tag"), Tag.ToString());
    }
    return ResultObj;
}
