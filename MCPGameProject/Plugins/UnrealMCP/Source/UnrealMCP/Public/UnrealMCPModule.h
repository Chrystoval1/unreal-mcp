#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FPythonHostManager;
class FSpawnTabArgs;
class SDockTab;

class FUnrealMCPModule : public IModuleInterface
{
public:
	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	static inline FUnrealMCPModule& Get()
	{
		return FModuleManager::LoadModuleChecked<FUnrealMCPModule>("UnrealMCP");
	}

	static inline bool IsAvailable()
	{
		return FModuleManager::Get().IsModuleLoaded("UnrealMCP");
	}

private:
	void RegisterMenus();
	TSharedRef<SDockTab> OnSpawnChatTab(const FSpawnTabArgs& Args);

	/** Lifecycle owner of the bundled Python chat host process. */
	TSharedPtr<FPythonHostManager> HostManager;
};
