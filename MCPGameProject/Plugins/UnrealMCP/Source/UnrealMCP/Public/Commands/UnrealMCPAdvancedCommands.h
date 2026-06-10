#pragma once

#include "CoreMinimal.h"
#include "Json.h"

class UClass;
class UFactory;
class UObject;

/**
 * Handler class for advanced, optional-plugin MCP commands.
 *
 * Every command in this handler targets a plugin that is NOT enabled in this
 * project (PCG, ControlRig, Metasound, MovieRenderPipeline, IKRig). To avoid
 * adding build dependencies on those plugins, all assets are created purely via
 * runtime reflection: the asset UClass and (optional) factory UClass are
 * resolved by their /Script/<Module>.<ClassName> path. If a plugin is not
 * enabled the class resolves to null and the command returns a clean JSON error
 * (success=false) instead of crashing.
 *
 * UEnvQuery (EQS) is the one exception: AIModule is already a dependency, so it
 * is still created through reflection here for consistency, but it will resolve
 * because AIModule is always available.
 */
class UNREALMCP_API FUnrealMCPAdvancedCommands
{
public:
    FUnrealMCPAdvancedCommands();

    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    TSharedPtr<FJsonObject> HandleCreateControlRig(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreatePCGGraph(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateMetasoundSource(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRenderSequenceMRQ(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateEQSQuery(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateIKRig(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateIKRetargeter(const TSharedPtr<FJsonObject>& Params);

    /**
     * Resolve a UClass by its /Script path with several fallbacks (FindObject,
     * then LoadObject/LoadClass). Returns nullptr if the class cannot be found,
     * which indicates the owning plugin/module is not enabled.
     */
    static UClass* ResolveScriptClass(const FString& ScriptPath);

    /**
     * Shared helper that creates an asset via IAssetTools using a reflection-
     * resolved asset class and an optional reflection-resolved factory class.
     * Returns the created UObject* or nullptr on failure (OutError is filled).
     */
    static UObject* CreateAssetReflective(
        const FString& AssetClassPath,
        const FString& FactoryClassPath,
        const FString& AssetName,
        const FString& PackagePath,
        const FString& PluginDisplayName,
        FString& OutError);
};
