#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class IDetailsView;
class UProceduralWeaponAnimSettings;

struct FPropertyChangedEvent;
class FProceduralWeaponAnimEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	void RegisterDetailCustomizations();
	void UnregisterDetailCustomizations();
	void EnsureDefaultPresetAssets();
	bool HandleDeferredPresetAssetCreation(float DeltaTime);
	void RegisterMenus();
	void RegisterTabSpawner();
	void UnregisterTabSpawner();
	void OpenTunerTab();
	void ApplySettingsToLiveComponents(bool bResetRuntimeState) const;
	void HandleObjectPropertyChanged(UObject* Object, FPropertyChangedEvent& PropertyChangedEvent);
	TSharedRef<class SDockTab> SpawnTunerTab(const class FSpawnTabArgs& SpawnTabArgs);
	TSharedRef<class SWidget> BuildTunerPanel();

	static const FName TunerTabName;

	FDelegateHandle PropertyChangedHandle;
	TSharedPtr<IDetailsView> SettingsDetailsView;
	TWeakObjectPtr<UProceduralWeaponAnimSettings> CachedSettingsObject;
};
