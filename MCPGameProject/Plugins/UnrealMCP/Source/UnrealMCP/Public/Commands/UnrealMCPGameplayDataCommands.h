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
    TSharedPtr<FJsonObject> HandleGetDataTableRows(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListDataTables(const TSharedPtr<FJsonObject>& Params);
};
