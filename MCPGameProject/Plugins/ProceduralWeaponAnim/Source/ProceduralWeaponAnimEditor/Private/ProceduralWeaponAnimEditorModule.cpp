#include "ProceduralWeaponAnimEditorModule.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Containers/Ticker.h"
#include "DetailLayoutBuilder.h"
#include "HAL/FileManager.h"
#include "IDetailCustomization.h"
#include "IDetailsView.h"
#include "Interfaces/IPluginManager.h"
#include "LevelEditor.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "ProceduralSwayComponent.h"
#include "ProceduralSwayProfile.h"
#include "ProceduralWeaponAnimSettings.h"
#include "PropertyEditorModule.h"
#include "ToolMenus.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"
#include "UObject/UObjectIterator.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSeparator.h"
#include "Widgets/Layout/SUniformGridPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "WorkspaceMenuStructure.h"
#include "WorkspaceMenuStructureModule.h"

#define LOCTEXT_NAMESPACE "FProceduralWeaponAnimEditorModule"

namespace
{
constexpr TCHAR PresetRootPath[] = TEXT("/ProceduralWeaponAnim/Profiles");

void HideCategories(IDetailLayoutBuilder& DetailBuilder, TConstArrayView<FName> Categories)
{
	for (const FName& CategoryName : Categories)
	{
		DetailBuilder.HideCategory(CategoryName);
	}
}

class FProceduralSwayComponentDetails : public IDetailCustomization
{
public:
	static TSharedRef<IDetailCustomization> MakeInstance()
	{
		return MakeShared<FProceduralSwayComponentDetails>();
	}

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override
	{
		static const FName HiddenCategories[] = {
			TEXT("Variable"),
			TEXT("Sockets"),
			TEXT("Component Tick"),
			TEXT("Tags"),
			TEXT("Component Replication"),
			TEXT("Activation"),
			TEXT("Cooking"),
			TEXT("Events"),
			TEXT("AssetUserData"),
			TEXT("Asset User Data"),
			TEXT("Replication"),
			TEXT("Navigation"),
			TEXT("Procedural Sway|Translation"),
			TEXT("Procedural Sway|Rotation"),
			TEXT("Procedural Sway|Bob"),
			TEXT("Procedural Sway|Landing"),
			TEXT("Procedural Sway|Collision"),
			TEXT("Procedural Sway|Target"),
			TEXT("Procedural Sway|Camera"),
			TEXT("Procedural Sway|Movement Source"),
			TEXT("Procedural Sway|Directional"),
			TEXT("Procedural Sway|Directions"),
			TEXT("Procedural Sway|Stress"),
			TEXT("Procedural Sway|Hits"),
			TEXT("Procedural Sway|Vitals"),
			TEXT("Procedural Sway|Death")
		};

		HideCategories(DetailBuilder, HiddenCategories);
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, bUseProjectDefaults));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, bAutoApplySettingsOnBeginPlay));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, MasterIntensity));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, BlendSpeed));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, TargetComponent));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, CameraBobComponent));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, EnhancedMovementInputAction));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, MovementSourceMode));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, MovementVelocityNormalization));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, CameraRotationNormalization));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, bShowDebugHUD));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, OnHealthChanged));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, OnDamaged));
		DetailBuilder.HideProperty(GET_MEMBER_NAME_CHECKED(UProceduralSwayComponent, OnDeath));
	}
};

class FProceduralSwayProfileDetails : public IDetailCustomization
{
public:
	static TSharedRef<IDetailCustomization> MakeInstance()
	{
		return MakeShared<FProceduralSwayProfileDetails>();
	}

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override
	{
		static const FName HiddenCategories[] = {
			TEXT("Procedural Sway|Movement"),
			TEXT("Procedural Sway|Stress"),
			TEXT("Procedural Sway|Hits"),
			TEXT("Procedural Sway|Vitals"),
			TEXT("Procedural Sway|Death"),
			TEXT("Procedural Sway|Debug")
		};

		HideCategories(DetailBuilder, HiddenCategories);
	}
};

class FProceduralWeaponAnimSettingsDetails : public IDetailCustomization
{
public:
	static TSharedRef<IDetailCustomization> MakeInstance()
	{
		return MakeShared<FProceduralWeaponAnimSettingsDetails>();
	}

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override
	{
		static const FName HiddenCategories[] = {
			TEXT("Procedural Sway|Movement"),
			TEXT("Procedural Sway|Stress"),
			TEXT("Procedural Sway|Hits"),
			TEXT("Procedural Sway|Vitals"),
			TEXT("Procedural Sway|Death"),
			TEXT("Procedural Sway|Debug")
		};

		HideCategories(DetailBuilder, HiddenCategories);
	}
};

FProceduralDirectionalSway* FindDirectionalSway(
	TArray<FProceduralDirectionalSway>& DirectionalSways,
	const TCHAR* Name)
{
	return DirectionalSways.FindByPredicate([Name](const FProceduralDirectionalSway& Sway)
	{
		return Sway.Name == Name;
	});
}

FProceduralSwayConfig MakeProfileBase()
{
	FProceduralSwayConfig Config;
	Config.MovementSourceMode = EProceduralSwayMovementSourceMode::ActorVelocity;
	Config.LandingImpactScale = 0.075f;
	Config.bEnableLandingCameraTilt = true;
	Config.LandingCameraPitchScale = 0.012f;
	Config.LandingCameraRollScale = 0.004f;
	Config.LandingCameraTiltSpring = FProceduralSwaySpringSettings(60.0f, 14.0f, 1.0f, 4.5f);
	Config.bShowDebugHUD = false;
	return Config;
}

FProceduralSwayConfig MakePistolProfile()
{
	FProceduralSwayConfig Config = MakeProfileBase();
	Config.MasterIntensity = 0.72f;
	Config.BlendSpeed = 14.0f;
	Config.TranslationForceScale = 0.045f;
	Config.RotationForceScale = 0.125f;
	Config.BobFrequency = 1.75f;
	Config.BobAmplitude = 0.11f;
	Config.BobHorizontalAmplitude = 0.16f;
	Config.BobRollAmplitude = 1.0f;
	Config.CameraBobVerticalAmplitude = 0.65f;
	Config.CameraBobHorizontalAmplitude = 0.24f;
	Config.CameraBobForwardAmplitude = 0.08f;
	Config.DirectionalSwayWeight = 0.78f;
	Config.bEnableSurfaceAvoidance = true;
	Config.SurfaceAvoidanceDistance = 75.0f;
	Config.SurfaceAvoidanceRadius = 6.0f;
	Config.SurfaceAvoidanceLocationOffset = FVector(-7.5f, 0.0f, 11.0f);
	Config.SurfaceAvoidanceRotationOffset = FRotator(-12.0f, 0.0f, 4.0f);
	Config.SurfaceAvoidanceBlendSpeed = 15.0f;

	if (FProceduralDirectionalSway* LookYawRoll = FindDirectionalSway(Config.DirectionalSways, TEXT("LookYawRoll")))
	{
		LookYawRoll->Magnitude = 2.1f;
	}
	if (FProceduralDirectionalSway* LookPitch = FindDirectionalSway(Config.DirectionalSways, TEXT("LookPitch")))
	{
		LookPitch->Magnitude = 1.45f;
	}
	if (FProceduralDirectionalSway* StrafeShift = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeShift")))
	{
		StrafeShift->Magnitude = 1.2f;
	}
	if (FProceduralDirectionalSway* StrafeRoll = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeRoll")))
	{
		StrafeRoll->Magnitude = 1.75f;
	}

	return Config;
}

FProceduralSwayConfig MakeRifleProfile()
{
	FProceduralSwayConfig Config = MakeProfileBase();
	Config.MasterIntensity = 0.84f;
	Config.BlendSpeed = 12.0f;
	Config.TranslationForceScale = 0.055f;
	Config.RotationForceScale = 0.18f;
	Config.BobFrequency = 1.95f;
	Config.BobAmplitude = 0.14f;
	Config.BobHorizontalAmplitude = 0.20f;
	Config.BobRollAmplitude = 1.15f;
	Config.CameraBobVerticalAmplitude = 0.82f;
	Config.CameraBobHorizontalAmplitude = 0.28f;
	Config.CameraBobForwardAmplitude = 0.10f;
	Config.DirectionalSwayWeight = 0.92f;
	Config.bEnableSurfaceAvoidance = true;
	Config.SurfaceAvoidanceDistance = 95.0f;
	Config.SurfaceAvoidanceRadius = 8.0f;
	Config.SurfaceAvoidanceLocationOffset = FVector(-10.0f, 0.0f, 12.5f);
	Config.SurfaceAvoidanceRotationOffset = FRotator(-15.0f, 0.0f, 3.0f);
	Config.SurfaceAvoidanceBlendSpeed = 12.0f;

	if (FProceduralDirectionalSway* LookYawRoll = FindDirectionalSway(Config.DirectionalSways, TEXT("LookYawRoll")))
	{
		LookYawRoll->Magnitude = 2.6f;
	}
	if (FProceduralDirectionalSway* LookPitch = FindDirectionalSway(Config.DirectionalSways, TEXT("LookPitch")))
	{
		LookPitch->Magnitude = 1.7f;
	}
	if (FProceduralDirectionalSway* MoveForwardLag = FindDirectionalSway(Config.DirectionalSways, TEXT("MoveForwardLag")))
	{
		MoveForwardLag->Magnitude = 1.35f;
	}
	if (FProceduralDirectionalSway* StrafeRoll = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeRoll")))
	{
		StrafeRoll->Magnitude = 2.15f;
	}

	return Config;
}

FProceduralSwayConfig MakeLongRifleProfile()
{
	FProceduralSwayConfig Config = MakeProfileBase();
	Config.MasterIntensity = 0.92f;
	Config.BlendSpeed = 9.5f;
	Config.TranslationForceScale = 0.065f;
	Config.RotationForceScale = 0.23f;
	Config.BobFrequency = 1.55f;
	Config.BobAmplitude = 0.09f;
	Config.BobHorizontalAmplitude = 0.14f;
	Config.BobRollAmplitude = 0.85f;
	Config.CameraBobVerticalAmplitude = 0.58f;
	Config.CameraBobHorizontalAmplitude = 0.20f;
	Config.CameraBobForwardAmplitude = 0.07f;
	Config.DirectionalSwayWeight = 1.02f;
	Config.bEnableSurfaceAvoidance = true;
	Config.SurfaceAvoidanceDistance = 125.0f;
	Config.SurfaceAvoidanceRadius = 10.0f;
	Config.SurfaceAvoidanceLocationOffset = FVector(-14.0f, 0.0f, 16.0f);
	Config.SurfaceAvoidanceRotationOffset = FRotator(-20.0f, 0.0f, 2.0f);
	Config.SurfaceAvoidanceBlendSpeed = 10.0f;
	Config.LandingCameraPitchScale = 0.010f;
	Config.LandingCameraRollScale = 0.003f;

	if (FProceduralDirectionalSway* LookYawRoll = FindDirectionalSway(Config.DirectionalSways, TEXT("LookYawRoll")))
	{
		LookYawRoll->Magnitude = 3.0f;
	}
	if (FProceduralDirectionalSway* LookPitch = FindDirectionalSway(Config.DirectionalSways, TEXT("LookPitch")))
	{
		LookPitch->Magnitude = 1.9f;
	}
	if (FProceduralDirectionalSway* MoveForwardLag = FindDirectionalSway(Config.DirectionalSways, TEXT("MoveForwardLag")))
	{
		MoveForwardLag->Magnitude = 1.65f;
	}
	if (FProceduralDirectionalSway* StrafeShift = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeShift")))
	{
		StrafeShift->Magnitude = 1.35f;
	}

	return Config;
}

FProceduralSwayConfig MakeMeleeShortProfile()
{
	FProceduralSwayConfig Config = MakeProfileBase();
	Config.MasterIntensity = 1.02f;
	Config.BlendSpeed = 15.0f;
	Config.TranslationForceScale = 0.075f;
	Config.RotationForceScale = 0.24f;
	Config.BobFrequency = 2.1f;
	Config.BobAmplitude = 0.18f;
	Config.BobHorizontalAmplitude = 0.24f;
	Config.BobRollAmplitude = 1.45f;
	Config.CameraBobVerticalAmplitude = 0.95f;
	Config.CameraBobHorizontalAmplitude = 0.32f;
	Config.CameraBobForwardAmplitude = 0.11f;
	Config.DirectionalSwayWeight = 1.18f;
	Config.bEnableSurfaceAvoidance = false;
	Config.LandingCameraPitchScale = 0.013f;
	Config.LandingCameraRollScale = 0.005f;

	if (FProceduralDirectionalSway* MoveForwardLag = FindDirectionalSway(Config.DirectionalSways, TEXT("MoveForwardLag")))
	{
		MoveForwardLag->Magnitude = 2.2f;
	}
	if (FProceduralDirectionalSway* StrafeShift = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeShift")))
	{
		StrafeShift->Magnitude = 2.5f;
	}
	if (FProceduralDirectionalSway* StrafeRoll = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeRoll")))
	{
		StrafeRoll->Magnitude = 3.0f;
	}

	return Config;
}

FProceduralSwayConfig MakeMeleeMediumProfile()
{
	FProceduralSwayConfig Config = MakeProfileBase();
	Config.MasterIntensity = 1.08f;
	Config.BlendSpeed = 12.5f;
	Config.TranslationForceScale = 0.082f;
	Config.RotationForceScale = 0.28f;
	Config.BobFrequency = 1.95f;
	Config.BobAmplitude = 0.16f;
	Config.BobHorizontalAmplitude = 0.22f;
	Config.BobRollAmplitude = 1.35f;
	Config.CameraBobVerticalAmplitude = 0.88f;
	Config.CameraBobHorizontalAmplitude = 0.30f;
	Config.CameraBobForwardAmplitude = 0.10f;
	Config.DirectionalSwayWeight = 1.22f;
	Config.bEnableSurfaceAvoidance = false;

	if (FProceduralDirectionalSway* MoveForwardLag = FindDirectionalSway(Config.DirectionalSways, TEXT("MoveForwardLag")))
	{
		MoveForwardLag->Magnitude = 2.0f;
	}
	if (FProceduralDirectionalSway* StrafeShift = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeShift")))
	{
		StrafeShift->Magnitude = 2.35f;
	}
	if (FProceduralDirectionalSway* StrafeRoll = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeRoll")))
	{
		StrafeRoll->Magnitude = 2.7f;
	}

	return Config;
}

FProceduralSwayConfig MakeMeleeLongProfile()
{
	FProceduralSwayConfig Config = MakeProfileBase();
	Config.MasterIntensity = 1.15f;
	Config.BlendSpeed = 9.5f;
	Config.TranslationForceScale = 0.090f;
	Config.RotationForceScale = 0.32f;
	Config.BobFrequency = 1.75f;
	Config.BobAmplitude = 0.14f;
	Config.BobHorizontalAmplitude = 0.20f;
	Config.BobRollAmplitude = 1.2f;
	Config.CameraBobVerticalAmplitude = 0.78f;
	Config.CameraBobHorizontalAmplitude = 0.26f;
	Config.CameraBobForwardAmplitude = 0.09f;
	Config.DirectionalSwayWeight = 1.28f;
	Config.bEnableSurfaceAvoidance = false;

	if (FProceduralDirectionalSway* MoveForwardLag = FindDirectionalSway(Config.DirectionalSways, TEXT("MoveForwardLag")))
	{
		MoveForwardLag->Magnitude = 2.3f;
	}
	if (FProceduralDirectionalSway* StrafeShift = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeShift")))
	{
		StrafeShift->Magnitude = 2.1f;
	}
	if (FProceduralDirectionalSway* StrafeRoll = FindDirectionalSway(Config.DirectionalSways, TEXT("StrafeRoll")))
	{
		StrafeRoll->Magnitude = 2.45f;
	}

	return Config;
}

void CreatePresetProfileIfMissing(
	const FString& AssetName,
	const FText& Description,
	const FProceduralSwayConfig& Config)
{
	const FString PackagePath = FString::Printf(TEXT("%s/%s"), PresetRootPath, *AssetName);
	const FString ObjectPath = FString::Printf(TEXT("%s.%s"), *PackagePath, *AssetName);

	if (LoadObject<UProceduralSwayProfile>(nullptr, *ObjectPath) != nullptr)
	{
		return;
	}

	UPackage* Package = CreatePackage(*PackagePath);
	if (!Package)
	{
		return;
	}

	UProceduralSwayProfile* Profile = NewObject<UProceduralSwayProfile>(
		Package,
		*AssetName,
		RF_Public | RF_Standalone);
	if (!Profile)
	{
		return;
	}

	Profile->ProfileDescription = Description;
	Profile->Settings = Config;

	FAssetRegistryModule::AssetCreated(Profile);
	Package->MarkPackageDirty();

	const FString Filename = FPackageName::LongPackageNameToFilename(
		PackagePath,
		FPackageName::GetAssetPackageExtension());
	IFileManager::Get().MakeDirectory(*FPaths::GetPath(Filename), true);

	FSavePackageArgs SaveArgs;
	SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
	SaveArgs.SaveFlags = SAVE_NoError;
	UPackage::SavePackage(Package, Profile, *Filename, SaveArgs);
}
}

const FName FProceduralWeaponAnimEditorModule::TunerTabName(TEXT("ProceduralWeaponAnim.SwayTuner"));

void FProceduralWeaponAnimEditorModule::StartupModule()
{
	RegisterDetailCustomizations();
	RegisterTabSpawner();
	FTSTicker::GetCoreTicker().AddTicker(
		FTickerDelegate::CreateRaw(this, &FProceduralWeaponAnimEditorModule::HandleDeferredPresetAssetCreation),
		0.0f);

	UToolMenus::RegisterStartupCallback(
		FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FProceduralWeaponAnimEditorModule::RegisterMenus));

	PropertyChangedHandle = FCoreUObjectDelegates::OnObjectPropertyChanged.AddRaw(
		this,
		&FProceduralWeaponAnimEditorModule::HandleObjectPropertyChanged);
}

void FProceduralWeaponAnimEditorModule::ShutdownModule()
{
	if (PropertyChangedHandle.IsValid())
	{
		FCoreUObjectDelegates::OnObjectPropertyChanged.Remove(PropertyChangedHandle);
		PropertyChangedHandle.Reset();
	}

	if (UToolMenus::Get())
	{
		UToolMenus::UnregisterOwner(this);
	}

	SettingsDetailsView.Reset();
	CachedSettingsObject.Reset();
	UnregisterDetailCustomizations();
	UnregisterTabSpawner();
}

void FProceduralWeaponAnimEditorModule::RegisterDetailCustomizations()
{
	FPropertyEditorModule& PropertyEditorModule =
		FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	PropertyEditorModule.RegisterCustomClassLayout(
		TEXT("ProceduralSwayComponent"),
		FOnGetDetailCustomizationInstance::CreateStatic(&FProceduralSwayComponentDetails::MakeInstance));
	PropertyEditorModule.RegisterCustomClassLayout(
		TEXT("ProceduralSwayProfile"),
		FOnGetDetailCustomizationInstance::CreateStatic(&FProceduralSwayProfileDetails::MakeInstance));
	PropertyEditorModule.RegisterCustomClassLayout(
		TEXT("ProceduralWeaponAnimSettings"),
		FOnGetDetailCustomizationInstance::CreateStatic(&FProceduralWeaponAnimSettingsDetails::MakeInstance));
	PropertyEditorModule.NotifyCustomizationModuleChanged();
}

void FProceduralWeaponAnimEditorModule::UnregisterDetailCustomizations()
{
	if (!FModuleManager::Get().IsModuleLoaded(TEXT("PropertyEditor")))
	{
		return;
	}

	FPropertyEditorModule& PropertyEditorModule =
		FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");

	PropertyEditorModule.UnregisterCustomClassLayout(TEXT("ProceduralSwayComponent"));
	PropertyEditorModule.UnregisterCustomClassLayout(TEXT("ProceduralSwayProfile"));
	PropertyEditorModule.UnregisterCustomClassLayout(TEXT("ProceduralWeaponAnimSettings"));
	PropertyEditorModule.NotifyCustomizationModuleChanged();
}

void FProceduralWeaponAnimEditorModule::EnsureDefaultPresetAssets()
{
	const TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("ProceduralWeaponAnim"));
	if (!Plugin.IsValid())
	{
		return;
	}

	const FString ProfilesDirectory = FPaths::Combine(Plugin->GetContentDir(), TEXT("Profiles"));
	IFileManager::Get().MakeDirectory(*ProfilesDirectory, true);

	CreatePresetProfileIfMissing(
		TEXT("DA_Sway_Pistol"),
		FText::FromString(TEXT("Light sidearm preset with responsive close-quarters wall raise.")),
		MakePistolProfile());
	CreatePresetProfileIfMissing(
		TEXT("DA_Sway_Rifle"),
		FText::FromString(TEXT("Balanced rifle preset for common assault rifle handling.")),
		MakeRifleProfile());
	CreatePresetProfileIfMissing(
		TEXT("DA_Sway_LongRifle"),
		FText::FromString(TEXT("Long rifle preset with heavier inertia and stronger near-wall lift.")),
		MakeLongRifleProfile());
	CreatePresetProfileIfMissing(
		TEXT("DA_Sway_Melee_Short"),
		FText::FromString(TEXT("Fast short melee preset for knives and compact blunt weapons.")),
		MakeMeleeShortProfile());
	CreatePresetProfileIfMissing(
		TEXT("DA_Sway_Melee_Medium"),
		FText::FromString(TEXT("Medium melee preset for machetes, hatchets, and one-handed swords.")),
		MakeMeleeMediumProfile());
	CreatePresetProfileIfMissing(
		TEXT("DA_Sway_Melee_Long"),
		FText::FromString(TEXT("Long melee preset for spears, greatswords, and pole weapons.")),
		MakeMeleeLongProfile());
}

bool FProceduralWeaponAnimEditorModule::HandleDeferredPresetAssetCreation(float DeltaTime)
{
	EnsureDefaultPresetAssets();
	return false;
}

void FProceduralWeaponAnimEditorModule::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);

	if (UToolMenu* WindowMenu = UToolMenus::Get()->ExtendMenu(TEXT("LevelEditor.MainMenu.Window")))
	{
		FToolMenuSection& Section = WindowMenu->FindOrAddSection(TEXT("WindowLayout"));
		Section.AddMenuEntry(
			TEXT("OpenProceduralSwayTuner"),
			LOCTEXT("OpenProceduralSwayTuner_Label", "Sway Tuner"),
			LOCTEXT("OpenProceduralSwayTuner_Tooltip", "Open the procedural weapon sway tuning panel."),
			FSlateIcon(),
			FUIAction(FExecuteAction::CreateRaw(this, &FProceduralWeaponAnimEditorModule::OpenTunerTab)));
	}
}

void FProceduralWeaponAnimEditorModule::RegisterTabSpawner()
{
	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(
		TunerTabName,
		FOnSpawnTab::CreateRaw(this, &FProceduralWeaponAnimEditorModule::SpawnTunerTab))
		.SetDisplayName(LOCTEXT("SwayTunerTabTitle", "Sway Tuner"))
		.SetTooltipText(LOCTEXT("SwayTunerTooltip", "Tune procedural weapon sway beside the viewport."))
		.SetGroup(WorkspaceMenu::GetMenuStructure().GetDeveloperToolsMiscCategory());
}

void FProceduralWeaponAnimEditorModule::UnregisterTabSpawner()
{
	if (FModuleManager::Get().IsModuleLoaded("WorkspaceMenuStructure"))
	{
		FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(TunerTabName);
	}
}

void FProceduralWeaponAnimEditorModule::OpenTunerTab()
{
	FGlobalTabmanager::Get()->TryInvokeTab(TunerTabName);
}

void FProceduralWeaponAnimEditorModule::ApplySettingsToLiveComponents(bool bResetRuntimeState) const
{
	for (TObjectIterator<UProceduralSwayComponent> It; It; ++It)
	{
		UProceduralSwayComponent* Component = *It;
		if (!IsValid(Component) || Component->HasAnyFlags(RF_ClassDefaultObject))
		{
			continue;
		}

		if (Component->GetWorld() == nullptr)
		{
			continue;
		}

		Component->ApplyConfiguredSettings(bResetRuntimeState);
	}
}

void FProceduralWeaponAnimEditorModule::HandleObjectPropertyChanged(
	UObject* Object,
	FPropertyChangedEvent& PropertyChangedEvent)
{
	UProceduralWeaponAnimSettings* Settings = GetMutableDefault<UProceduralWeaponAnimSettings>();
	if (Object != Settings)
	{
		return;
	}

	Settings->SaveConfig();
	ApplySettingsToLiveComponents(false);
}

TSharedRef<SDockTab> FProceduralWeaponAnimEditorModule::SpawnTunerTab(const FSpawnTabArgs& SpawnTabArgs)
{
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		.Label(LOCTEXT("SwayTunerTabLabel", "Sway Tuner"))
		[
			BuildTunerPanel()
		];
}

TSharedRef<SWidget> FProceduralWeaponAnimEditorModule::BuildTunerPanel()
{
	if (!SettingsDetailsView.IsValid())
	{
		FPropertyEditorModule& PropertyEditorModule =
			FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

		FDetailsViewArgs DetailsViewArgs;
		DetailsViewArgs.bAllowSearch = true;
		DetailsViewArgs.bHideSelectionTip = true;
		DetailsViewArgs.bLockable = false;
		DetailsViewArgs.bSearchInitialKeyFocus = false;
		DetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;

		SettingsDetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
		CachedSettingsObject = GetMutableDefault<UProceduralWeaponAnimSettings>();
		SettingsDetailsView->SetObject(CachedSettingsObject.Get());
	}

	return SNew(SBorder)
		.Padding(8.0f)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0f, 0.0f, 0.0f, 6.0f)
			[
				SNew(STextBlock)
				.Text(LOCTEXT("SwayTunerInfo", "Live tuning panel for project sway defaults. Dock this tab beside the viewport and tweak during PIE."))
				.AutoWrapText(true)
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0f, 0.0f, 0.0f, 8.0f)
			[
				SNew(SUniformGridPanel)
				.SlotPadding(FMargin(0.0f, 0.0f, 6.0f, 0.0f))
				+ SUniformGridPanel::Slot(0, 0)
				[
					SNew(SButton)
					.Text(LOCTEXT("ApplyLiveButton", "Apply Live"))
					.ToolTipText(LOCTEXT("ApplyLiveTooltip", "Apply the current sway settings to all live procedural sway components."))
					.OnClicked_Lambda([this]()
					{
						if (UProceduralWeaponAnimSettings* Settings = GetMutableDefault<UProceduralWeaponAnimSettings>())
						{
							Settings->SaveConfig();
						}
						ApplySettingsToLiveComponents(false);
						return FReply::Handled();
					})
				]
				+ SUniformGridPanel::Slot(1, 0)
				[
					SNew(SButton)
					.Text(LOCTEXT("ApplyResetButton", "Apply + Reset"))
					.ToolTipText(LOCTEXT("ApplyResetTooltip", "Apply the current sway settings and reset runtime spring state on all live components."))
					.OnClicked_Lambda([this]()
					{
						if (UProceduralWeaponAnimSettings* Settings = GetMutableDefault<UProceduralWeaponAnimSettings>())
						{
							Settings->SaveConfig();
						}
						ApplySettingsToLiveComponents(true);
						return FReply::Handled();
					})
				]
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0f, 0.0f, 0.0f, 8.0f)
			[
				SNew(SSeparator)
			]
			+ SVerticalBox::Slot()
			.FillHeight(1.0f)
			[
				SettingsDetailsView.ToSharedRef()
			]
		];
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FProceduralWeaponAnimEditorModule, ProceduralWeaponAnimEditor)
