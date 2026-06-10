#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for Gameplay Data-related MCP commands
 * DataTables, DataAssets, GameplayTags
 */
class UNREALMCP_API FUnrealMCPGameplayDataCommands
{
public:
    FUnrealMCPGameplayDataCommands();

    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    TSharedPtr<FJsonObject> HandleCreateDataTable(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddDataTableRow(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleUpdateDataTableRow(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRemoveDataTableRow(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetDataTableRows(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListDataTables(const TSharedPtr<FJsonObject>& Params);

    // Curve tables (L552)
    TSharedPtr<FJsonObject> HandleCreateCurveTable(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddCurveTableRow(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetCurveTableRows(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListCurveTables(const TSharedPtr<FJsonObject>& Params);

    // Struct / enum authoring (L553)
    TSharedPtr<FJsonObject> HandleCreateStruct(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddStructVariable(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRenameStructField(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetStructFields(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateEnum(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddEnumValue(const TSharedPtr<FJsonObject>& Params);

    // Primary data assets (L554)
    TSharedPtr<FJsonObject> HandleCreatePrimaryDataAsset(const TSharedPtr<FJsonObject>& Params);

    // Gameplay tags (L555)
    TSharedPtr<FJsonObject> HandleListGameplayTags(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleValidateGameplayTag(const TSharedPtr<FJsonObject>& Params);
};
