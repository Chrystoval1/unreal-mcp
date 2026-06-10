#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for Project-wide MCP commands
 */
class UNREALMCP_API FUnrealMCPProjectCommands
{
public:
    FUnrealMCPProjectCommands();

    // Handle project commands
    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    // Specific project command handlers
    TSharedPtr<FJsonObject> HandleCreateInputMapping(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetupEnhancedInput(const TSharedPtr<FJsonObject>& Params);

    // Runtime / editor control command handlers
    TSharedPtr<FJsonObject> HandleSimulateInEditor(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleBuildAll(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleToggleGameView(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleEnablePlugin(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleDisablePlugin(const TSharedPtr<FJsonObject>& Params);

    // Config / developer-settings editing (L556)
    TSharedPtr<FJsonObject> HandleGetDeveloperSetting(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetDeveloperSetting(const TSharedPtr<FJsonObject>& Params);

    // Packaging / build helpers (L619)
    TSharedPtr<FJsonObject> HandlePackageProject(const TSharedPtr<FJsonObject>& Params);

    // "Create anything" code-generation / scripting commands
    TSharedPtr<FJsonObject> HandleCreatePlugin(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateCppClass(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRunEditorPython(const TSharedPtr<FJsonObject>& Params);

    // Shared helper for enable/disable plugin
    TSharedPtr<FJsonObject> SetPluginEnabledState(const TSharedPtr<FJsonObject>& Params, bool bEnable);

    // Shared helper: resolve a UClass* from a class name/path argument.
    UClass* ResolveSettingsClass(const FString& ClassName) const;
};