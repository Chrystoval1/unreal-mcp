#include "Commands/UnrealMCPProjectCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "Misc/StringOutputDevice.h"        // FStringOutputDevice (no longer included transitively in UE5.7)
#include "GameFramework/InputSettings.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "InputTriggers.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#include "Editor.h"
#include "Editor/UnrealEdEngine.h"
#include "UnrealEdGlobals.h"
#include "PlayInEditorDataTypes.h"
#include "EditorBuildUtils.h"
#include "EditorViewportClient.h"
#include "LevelEditorViewport.h"
#include "Interfaces/IPluginManager.h"
#include "Interfaces/IProjectManager.h"
#include "Engine/DeveloperSettings.h"
#include "UObject/UnrealType.h"
#include "UObject/Class.h"
#include "UObject/PropertyPortFlags.h"
#include "Misc/Paths.h"
#include "Misc/App.h"
#include "IUATHelperModule.h"
#include "Styling/AppStyle.h"
#include "Internationalization/Text.h"
#include "Misc/FileHelper.h"
#include "ModuleDescriptor.h"
#include "GameProjectUtils.h"
#include "AddToProjectConfig.h"
#include "Engine/Engine.h"

FUnrealMCPProjectCommands::FUnrealMCPProjectCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("create_input_mapping"))
    {
        return HandleCreateInputMapping(Params);
    }
    else if (CommandType == TEXT("setup_enhanced_input"))
    {
        return HandleSetupEnhancedInput(Params);
    }
    else if (CommandType == TEXT("simulate_in_editor"))
    {
        return HandleSimulateInEditor(Params);
    }
    else if (CommandType == TEXT("build_all"))
    {
        return HandleBuildAll(Params);
    }
    else if (CommandType == TEXT("toggle_game_view"))
    {
        return HandleToggleGameView(Params);
    }
    else if (CommandType == TEXT("enable_plugin"))
    {
        return HandleEnablePlugin(Params);
    }
    else if (CommandType == TEXT("disable_plugin"))
    {
        return HandleDisablePlugin(Params);
    }
    else if (CommandType == TEXT("get_developer_setting"))
    {
        return HandleGetDeveloperSetting(Params);
    }
    else if (CommandType == TEXT("set_developer_setting"))
    {
        return HandleSetDeveloperSetting(Params);
    }
    else if (CommandType == TEXT("package_project"))
    {
        return HandlePackageProject(Params);
    }
    else if (CommandType == TEXT("create_plugin"))
    {
        return HandleCreatePlugin(Params);
    }
    else if (CommandType == TEXT("create_cpp_class"))
    {
        return HandleCreateCppClass(Params);
    }
    else if (CommandType == TEXT("run_editor_python"))
    {
        return HandleRunEditorPython(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown project command: %s"), *CommandType));
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleCreateInputMapping(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString ActionName;
    if (!Params->TryGetStringField(TEXT("action_name"), ActionName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'action_name' parameter"));
    }

    FString Key;
    if (!Params->TryGetStringField(TEXT("key"), Key))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'key' parameter"));
    }

    // Get the input settings
    UInputSettings* InputSettings = GetMutableDefault<UInputSettings>();
    if (!InputSettings)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get input settings"));
    }

    // Create the input action mapping
    FInputActionKeyMapping ActionMapping;
    ActionMapping.ActionName = FName(*ActionName);
    ActionMapping.Key = FKey(*Key);

    // Add modifiers if provided
    if (Params->HasField(TEXT("shift")))
    {
        ActionMapping.bShift = Params->GetBoolField(TEXT("shift"));
    }
    if (Params->HasField(TEXT("ctrl")))
    {
        ActionMapping.bCtrl = Params->GetBoolField(TEXT("ctrl"));
    }
    if (Params->HasField(TEXT("alt")))
    {
        ActionMapping.bAlt = Params->GetBoolField(TEXT("alt"));
    }
    if (Params->HasField(TEXT("cmd")))
    {
        ActionMapping.bCmd = Params->GetBoolField(TEXT("cmd"));
    }

    // Add the mapping
    InputSettings->AddActionMapping(ActionMapping);
    InputSettings->SaveConfig();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("action_name"), ActionName);
    ResultObj->SetStringField(TEXT("key"), Key);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleSetupEnhancedInput(const TSharedPtr<FJsonObject>& Params)
{
    FString BasePath = TEXT("/Game/Input/");

    // Helper lambda to create and save a package with an asset
    auto CreateAssetPackage = [](const FString& PackagePath, const FString& AssetName, UObject* Asset) -> bool
    {
        if (!Asset) return false;
        Asset->SetFlags(RF_Public | RF_Standalone);
        FAssetRegistryModule::AssetCreated(Asset);
        Asset->GetOutermost()->MarkPackageDirty();
        return true;
    };

    // --- Create Input Actions ---

    // IA_Move (Axis2D - WASD)
    FString MovePackagePath = BasePath + TEXT("IA_Move");
    UPackage* MovePackage = CreatePackage(*MovePackagePath);
    UInputAction* IA_Move = NewObject<UInputAction>(MovePackage, FName(TEXT("IA_Move")), RF_Public | RF_Standalone);
    IA_Move->ValueType = EInputActionValueType::Axis2D;
    CreateAssetPackage(MovePackagePath, TEXT("IA_Move"), IA_Move);

    // IA_Look (Axis2D - Mouse)
    FString LookPackagePath = BasePath + TEXT("IA_Look");
    UPackage* LookPackage = CreatePackage(*LookPackagePath);
    UInputAction* IA_Look = NewObject<UInputAction>(LookPackage, FName(TEXT("IA_Look")), RF_Public | RF_Standalone);
    IA_Look->ValueType = EInputActionValueType::Axis2D;
    CreateAssetPackage(LookPackagePath, TEXT("IA_Look"), IA_Look);

    // IA_Jump (Digital - Space)
    FString JumpPackagePath = BasePath + TEXT("IA_Jump");
    UPackage* JumpPackage = CreatePackage(*JumpPackagePath);
    UInputAction* IA_Jump = NewObject<UInputAction>(JumpPackage, FName(TEXT("IA_Jump")), RF_Public | RF_Standalone);
    IA_Jump->ValueType = EInputActionValueType::Boolean;
    CreateAssetPackage(JumpPackagePath, TEXT("IA_Jump"), IA_Jump);

    // --- Create Input Mapping Context ---
    FString IMCPackagePath = BasePath + TEXT("IMC_Default");
    UPackage* IMCPackage = CreatePackage(*IMCPackagePath);
    UInputMappingContext* IMC = NewObject<UInputMappingContext>(IMCPackage, FName(TEXT("IMC_Default")), RF_Public | RF_Standalone);

    // W - Forward (+Y)
    {
        FEnhancedActionKeyMapping& Mapping = IMC->MapKey(IA_Move, EKeys::W);
        UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(IMC);
        Swizzle->Order = EInputAxisSwizzle::YXZ;
        Mapping.Modifiers.Add(Swizzle);
    }
    // S - Backward (-Y)
    {
        FEnhancedActionKeyMapping& Mapping = IMC->MapKey(IA_Move, EKeys::S);
        UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(IMC);
        Swizzle->Order = EInputAxisSwizzle::YXZ;
        Mapping.Modifiers.Add(Swizzle);
        UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(IMC);
        Mapping.Modifiers.Add(Negate);
    }
    // D - Right (+X)
    {
        IMC->MapKey(IA_Move, EKeys::D);
    }
    // A - Left (-X)
    {
        FEnhancedActionKeyMapping& Mapping = IMC->MapKey(IA_Move, EKeys::A);
        UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(IMC);
        Mapping.Modifiers.Add(Negate);
    }
    // Mouse XY -> Look
    {
        IMC->MapKey(IA_Look, EKeys::Mouse2D);
    }
    // Space -> Jump
    {
        IMC->MapKey(IA_Jump, EKeys::SpaceBar);
    }

    CreateAssetPackage(IMCPackagePath, TEXT("IMC_Default"), IMC);

    // Save all packages
    TArray<UPackage*> PackagesToSave = { MovePackage, LookPackage, JumpPackage, IMCPackage };
    for (UPackage* Pkg : PackagesToSave)
    {
        FString PackageFilename = FPackageName::LongPackageNameToFilename(Pkg->GetName(), FPackageName::GetAssetPackageExtension());
        FSavePackageArgs SaveArgs;
        SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
        UPackage::SavePackage(Pkg, nullptr, *PackageFilename, SaveArgs);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("ia_move"), MovePackagePath);
    ResultObj->SetStringField(TEXT("ia_look"), LookPackagePath);
    ResultObj->SetStringField(TEXT("ia_jump"), JumpPackagePath);
    ResultObj->SetStringField(TEXT("imc_default"), IMCPackagePath);
    ResultObj->SetStringField(TEXT("message"), TEXT("Enhanced Input assets created. Add IMC_Default mapping context in your Character's BeginPlay."));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleSimulateInEditor(const TSharedPtr<FJsonObject>& Params)
{
    if (!GUnrealEd)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Editor engine (GUnrealEd) is not available"));
    }

    // Don't start a new session if one is already running or queued.
    if (GUnrealEd->IsPlaySessionInProgress() || GUnrealEd->IsSimulateInEditorInProgress())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("A play/simulate session is already in progress. Stop it before starting a new one."));
    }

    // Configure a Simulate-In-Editor session: in-process, SimulateInEditor world type.
    FRequestPlaySessionParams PlaySessionParams;
    PlaySessionParams.SessionDestination = EPlaySessionDestinationType::InProcess;
    PlaySessionParams.WorldType = EPlaySessionWorldType::SimulateInEditor;

    GUnrealEd->RequestPlaySession(PlaySessionParams);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), TEXT("Simulate-In-Editor session requested. It will begin on the next editor tick."));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleBuildAll(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Editor is not available"));
    }

    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available to build"));
    }

    // Run the full "Build All" pipeline (geometry, lighting, paths, etc.).
    // Pass bAllowLightingDialog=false so the call does not block on a modal dialog.
    const bool bBuildSucceeded = FEditorBuildUtils::EditorBuild(World, FBuildOptions::BuildAll, /*bAllowLightingDialog*/ false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), bBuildSucceeded);
    ResultObj->SetStringField(TEXT("build_type"), TEXT("BuildAll"));
    ResultObj->SetStringField(TEXT("message"), bBuildSucceeded
        ? TEXT("Build All completed.")
        : TEXT("Build All finished with errors or was cancelled."));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleToggleGameView(const TSharedPtr<FJsonObject>& Params)
{
    if (!GEditor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Editor is not available"));
    }

    // Prefer the currently active level editing viewport; fall back to the first level viewport.
    FLevelEditorViewportClient* ViewportClient = GCurrentLevelEditingViewportClient;
    if (!ViewportClient)
    {
        const TArray<FLevelEditorViewportClient*>& LevelClients = GEditor->GetLevelViewportClients();
        if (LevelClients.Num() > 0)
        {
            ViewportClient = LevelClients[0];
        }
    }

    if (!ViewportClient)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No active level editor viewport found"));
    }

    // Optional explicit override; otherwise toggle the current state.
    bool bNewGameView;
    if (!Params->TryGetBoolField(TEXT("enabled"), bNewGameView))
    {
        bNewGameView = !ViewportClient->IsInGameView();
    }

    ViewportClient->SetGameView(bNewGameView);
    ViewportClient->Invalidate();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetBoolField(TEXT("game_view"), bNewGameView);
    ResultObj->SetStringField(TEXT("message"), bNewGameView
        ? TEXT("Game view enabled on the active viewport.")
        : TEXT("Game view disabled on the active viewport."));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::SetPluginEnabledState(const TSharedPtr<FJsonObject>& Params, bool bEnable)
{
    FString PluginName;
    if (!Params->TryGetStringField(TEXT("plugin_name"), PluginName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'plugin_name' parameter"));
    }

    // Verify the plugin actually exists before trying to change its state.
    TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(PluginName);
    if (!Plugin.IsValid())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Plugin '%s' was not found"), *PluginName));
    }

    const bool bWasEnabled = Plugin->IsEnabled();

    // Persist the enabled/disabled state into the project's .uproject descriptor.
    FText FailReason;
    const bool bSet = IProjectManager::Get().SetPluginEnabled(PluginName, bEnable, FailReason);
    if (!bSet)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to %s plugin '%s': %s"),
                bEnable ? TEXT("enable") : TEXT("disable"),
                *PluginName,
                *FailReason.ToString()));
    }

    // Save the modified descriptor to disk so the change survives an editor restart.
    FText SaveFailReason;
    const bool bSaved = IProjectManager::Get().SaveCurrentProjectToDisk(SaveFailReason);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("plugin_name"), PluginName);
    ResultObj->SetBoolField(TEXT("enabled"), bEnable);
    ResultObj->SetBoolField(TEXT("was_enabled"), bWasEnabled);
    ResultObj->SetBoolField(TEXT("project_saved"), bSaved);
    ResultObj->SetBoolField(TEXT("requires_restart"), true);
    if (!bSaved)
    {
        ResultObj->SetStringField(TEXT("save_warning"), SaveFailReason.ToString());
    }
    ResultObj->SetStringField(TEXT("message"), FString::Printf(
        TEXT("Plugin '%s' %s. An editor restart is required for the change to take effect."),
        *PluginName,
        bEnable ? TEXT("enabled") : TEXT("disabled")));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleEnablePlugin(const TSharedPtr<FJsonObject>& Params)
{
    return SetPluginEnabledState(Params, true);
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleDisablePlugin(const TSharedPtr<FJsonObject>& Params)
{
    return SetPluginEnabledState(Params, false);
}

// ---------------------------------------------------------------------------
// L556: Gameplay / config asset editing via UDeveloperSettings reflection.
// ---------------------------------------------------------------------------

UClass* FUnrealMCPProjectCommands::ResolveSettingsClass(const FString& ClassName) const
{
    if (ClassName.IsEmpty())
    {
        return nullptr;
    }

    // 1) Reuse the shared resolver (handles /Script/... paths, short native
    //    names via FindFirstObject, and Blueprint generated-class fallbacks).
    UClass* Resolved = FUnrealMCPCommonUtils::ResolveClassFromPath(ClassName);
    if (Resolved)
    {
        return Resolved;
    }

    // 2) Tolerate a leading "U" being omitted/added for native class names
    //    (e.g. caller passes "RendererSettings" but the class is "URendererSettings").
    if (!ClassName.Contains(TEXT("/")) && !ClassName.Contains(TEXT(".")))
    {
        FString Alt = ClassName.StartsWith(TEXT("U")) ? ClassName.RightChop(1) : (TEXT("U") + ClassName);
        Resolved = FindFirstObject<UClass>(*Alt, EFindFirstObjectOptions::None);
        if (Resolved)
        {
            return Resolved;
        }
    }

    return nullptr;
}

// Export a single FProperty value (within Container) to a JSON value via the
// engine's text-export reflection. Strings are used as the universal carrier so
// any property type round-trips losslessly.
static TSharedPtr<FJsonValue> ExportPropertyToJson(FProperty* Property, const void* Container)
{
    if (!Property || !Container)
    {
        return MakeShared<FJsonValueNull>();
    }

    // Numeric and bool scalars: emit as proper JSON types when single-element.
    if (Property->ArrayDim == 1)
    {
        if (const FBoolProperty* BoolProp = CastField<FBoolProperty>(Property))
        {
            const void* ValuePtr = BoolProp->ContainerPtrToValuePtr<void>(Container);
            return MakeShared<FJsonValueBoolean>(BoolProp->GetPropertyValue(ValuePtr));
        }
        if (const FNumericProperty* NumProp = CastField<FNumericProperty>(Property))
        {
            // Enums backed by a numeric property are better exported as text below.
            if (!NumProp->IsEnum())
            {
                const void* ValuePtr = NumProp->ContainerPtrToValuePtr<void>(Container);
                if (NumProp->IsFloatingPoint())
                {
                    return MakeShared<FJsonValueNumber>(NumProp->GetFloatingPointPropertyValue(ValuePtr));
                }
                return MakeShared<FJsonValueNumber>(static_cast<double>(NumProp->GetSignedIntPropertyValue(ValuePtr)));
            }
        }
    }

    // Everything else (strings, names, structs, enums, arrays, maps, objects):
    // export the engine's text representation. ExportText_InContainer is a
    // header-inlined FProperty method (always linkable).
    FString ValueStr;
    Property->ExportText_InContainer(0, ValueStr, Container, Container, nullptr, PPF_None);
    return MakeShared<FJsonValueString>(ValueStr);
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleGetDeveloperSetting(const TSharedPtr<FJsonObject>& Params)
{
    FString ClassName;
    if (!Params->TryGetStringField(TEXT("class_name"), ClassName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'class_name' parameter"));
    }

    UClass* SettingsClass = ResolveSettingsClass(ClassName);
    if (!SettingsClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Could not resolve settings class '%s'. Use a /Script/Module.ClassName path or a native class name."), *ClassName));
    }

    // The class default object is the live, config-backed instance for settings.
    UObject* CDO = SettingsClass->GetDefaultObject(true);
    if (!CDO)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Class '%s' has no default object"), *SettingsClass->GetName()));
    }

    const bool bIsDeveloperSettings = SettingsClass->IsChildOf(UDeveloperSettings::StaticClass());

    FString PropertyName;
    const bool bSingleProperty = Params->TryGetStringField(TEXT("property_name"), PropertyName) && !PropertyName.IsEmpty();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("class_name"), SettingsClass->GetName());
    ResultObj->SetStringField(TEXT("class_path"), SettingsClass->GetPathName());
    ResultObj->SetBoolField(TEXT("is_developer_settings"), bIsDeveloperSettings);

    if (bSingleProperty)
    {
        FProperty* Property = SettingsClass->FindPropertyByName(*PropertyName);
        if (!Property)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Property '%s' not found on class '%s'"), *PropertyName, *SettingsClass->GetName()));
        }

        ResultObj->SetStringField(TEXT("property_name"), PropertyName);
        ResultObj->SetStringField(TEXT("property_type"), Property->GetCPPType());
        ResultObj->SetBoolField(TEXT("is_config"), Property->HasAnyPropertyFlags(CPF_Config));
        ResultObj->SetField(TEXT("value"), ExportPropertyToJson(Property, CDO));
        return ResultObj;
    }

    // No property name: dump every config-backed property on the class.
    TSharedPtr<FJsonObject> PropsObj = MakeShared<FJsonObject>();
    int32 Count = 0;
    for (TFieldIterator<FProperty> It(SettingsClass); It; ++It)
    {
        FProperty* Property = *It;
        if (!Property)
        {
            continue;
        }
        // Only include config-backed properties (the ones SaveConfig persists).
        if (!Property->HasAnyPropertyFlags(CPF_Config))
        {
            continue;
        }
        PropsObj->SetField(Property->GetName(), ExportPropertyToJson(Property, CDO));
        ++Count;
    }

    ResultObj->SetObjectField(TEXT("properties"), PropsObj);
    ResultObj->SetNumberField(TEXT("count"), Count);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleSetDeveloperSetting(const TSharedPtr<FJsonObject>& Params)
{
    FString ClassName;
    if (!Params->TryGetStringField(TEXT("class_name"), ClassName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'class_name' parameter"));
    }

    FString PropertyName;
    if (!Params->TryGetStringField(TEXT("property_name"), PropertyName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_name' parameter"));
    }

    TSharedPtr<FJsonValue> NewValue = Params->TryGetField(TEXT("value"));
    if (!NewValue.IsValid())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'value' parameter"));
    }

    UClass* SettingsClass = ResolveSettingsClass(ClassName);
    if (!SettingsClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Could not resolve settings class '%s'"), *ClassName));
    }

    // GetDefaultObject() returns the mutable CDO (equivalent to GetMutableDefault<T>()).
    UObject* CDO = SettingsClass->GetDefaultObject(true);
    if (!CDO)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Class '%s' has no default object"), *SettingsClass->GetName()));
    }

    FProperty* Property = SettingsClass->FindPropertyByName(*PropertyName);
    if (!Property)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Property '%s' not found on class '%s'"), *PropertyName, *SettingsClass->GetName()));
    }

    // Apply the value via the shared reflection setter (handles scalars, enums,
    // structs, arrays, maps, object refs, etc.).
    FString SetError;
    if (!FUnrealMCPCommonUtils::SetObjectProperty(CDO, PropertyName, NewValue, SetError))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to set property '%s': %s"), *PropertyName, *SetError));
    }

    // Notify the object of the change so any editor-side reactions run, then
    // persist the config-backed properties to the appropriate .ini file.
#if WITH_EDITOR
    FPropertyChangedEvent ChangeEvent(Property);
    CDO->PostEditChangeProperty(ChangeEvent);
#endif

    // SaveConfig persists CPF_Config properties to the class's config file
    // (e.g. DefaultEngine.ini, DefaultGame.ini). COREUOBJECT_API exported.
    CDO->SaveConfig();

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("class_name"), SettingsClass->GetName());
    ResultObj->SetStringField(TEXT("property_name"), PropertyName);
    ResultObj->SetBoolField(TEXT("is_config"), Property->HasAnyPropertyFlags(CPF_Config));
    ResultObj->SetField(TEXT("value"), ExportPropertyToJson(Property, CDO));
    ResultObj->SetStringField(TEXT("message"),
        TEXT("Setting updated and SaveConfig() called. Config-backed properties were persisted to their ini file."));
    return ResultObj;
}

// ---------------------------------------------------------------------------
// L619: Packaging via the editor's UAT helper (async BuildCookRun).
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandlePackageProject(const TSharedPtr<FJsonObject>& Params)
{
    FString Platform;
    if (!Params->TryGetStringField(TEXT("platform"), Platform) || Platform.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'platform' parameter (e.g. 'Mac', 'Win64', 'Linux', 'Android', 'IOS')"));
    }

    FString OutputDirectory;
    if (!Params->TryGetStringField(TEXT("output_directory"), OutputDirectory) || OutputDirectory.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'output_directory' parameter"));
    }

    FString Configuration;
    if (!Params->TryGetStringField(TEXT("configuration"), Configuration) || Configuration.IsEmpty())
    {
        Configuration = TEXT("Development");
    }

    // Verify the UATHelper module is resolvable before doing anything else.
    if (!IUATHelperModule::IsAvailable() && !FModuleManager::Get().ModuleExists(TEXT("UATHelper")))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("UATHelper module is not available; packaging cannot be launched from this build."));
    }

    // Resolve absolute paths so UAT receives unambiguous arguments (important on Mac).
    const FString ProjectPath = FPaths::IsProjectFilePathSet()
        ? FPaths::ConvertRelativePathToFull(FPaths::GetProjectFilePath())
        : FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / (FString(FApp::GetProjectName()) + TEXT(".uproject")));

    const FString ArchiveDir = FPaths::ConvertRelativePathToFull(OutputDirectory);

    // Build a standard BuildCookRun command line. -nocompileeditor avoids
    // requiring a recompile of editor binaries during the cook/stage.
    FString CommandLine = FString::Printf(
        TEXT("-ScriptsForProject=\"%s\" BuildCookRun -nocompileeditor -installed -nop4 -project=\"%s\" ")
        TEXT("-cook -stage -archive -archivedirectory=\"%s\" -package -build -pak -prereqs ")
        TEXT("-clientconfig=%s -platform=%s -utf8output"),
        *ProjectPath, *ProjectPath, *ArchiveDir, *Configuration, *Platform);

    // Optional pass-through of extra raw arguments.
    FString ExtraArgs;
    if (Params->TryGetStringField(TEXT("extra_args"), ExtraArgs) && !ExtraArgs.IsEmpty())
    {
        CommandLine += TEXT(" ") + ExtraArgs;
    }

    const FText PlatformDisplay = FText::FromString(Platform);
    const FText TaskName = NSLOCTEXT("UnrealMCP", "PackageProjectTaskName", "Packaging Project");
    const FText TaskShortName = NSLOCTEXT("UnrealMCP", "PackageProjectTaskShortName", "Package Project");

    // Launch asynchronously. CreateUatTask is a virtual call through the module
    // interface obtained via the inline IUATHelperModule::Get(); it returns
    // immediately and the task runs in the background.
    IUATHelperModule::Get().CreateUatTask(
        CommandLine,
        PlatformDisplay,
        TaskName,
        TaskShortName,
        FAppStyle::GetBrush(TEXT("MainFrame.CookContent")),
        /*OptionalAnalyticsParamArray*/ nullptr,
        IUATHelperModule::UatTaskResultCallack(),
        ArchiveDir);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetBoolField(TEXT("started"), true);
    ResultObj->SetStringField(TEXT("platform"), Platform);
    ResultObj->SetStringField(TEXT("configuration"), Configuration);
    ResultObj->SetStringField(TEXT("output_directory"), ArchiveDir);
    ResultObj->SetStringField(TEXT("project"), ProjectPath);
    ResultObj->SetStringField(TEXT("command_line"), CommandLine);
    ResultObj->SetStringField(TEXT("message"),
        TEXT("Packaging launched. The BuildCookRun task runs asynchronously; check the editor output log for progress and completion."));
    return ResultObj;
}
// ---------------------------------------------------------------------------
// "Create anything" commands: scaffold plugins, generate C++ classes, run
// editor Python. These are the universal extension/escape-hatch tools.
// ---------------------------------------------------------------------------

namespace
{
    // Validate that an identifier is a safe, simple plugin/module/class name:
    // starts with a letter, then letters/digits/underscores only. Prevents path
    // traversal and produces valid C++ identifiers.
    bool IsSafeIdentifier(const FString& Name)
    {
        if (Name.IsEmpty())
        {
            return false;
        }
        const TCHAR First = Name[0];
        if (!FChar::IsAlpha(First))
        {
            return false;
        }
        for (const TCHAR Ch : Name)
        {
            if (!FChar::IsAlnum(Ch) && Ch != TEXT('_'))
            {
                return false;
            }
        }
        return true;
    }
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleCreatePlugin(const TSharedPtr<FJsonObject>& Params)
{
    FString PluginName;
    if (!Params->TryGetStringField(TEXT("plugin_name"), PluginName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'plugin_name' parameter"));
    }
    if (!IsSafeIdentifier(PluginName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("'plugin_name' must start with a letter and contain only letters, digits, or underscores"));
    }

    // Resolve the destination Plugins folder (defaults to the project's Plugins dir).
    FString PluginsRoot;
    if (!Params->TryGetStringField(TEXT("folder"), PluginsRoot) || PluginsRoot.IsEmpty())
    {
        PluginsRoot = FPaths::ProjectPluginsDir();
    }
    PluginsRoot = FPaths::ConvertRelativePathToFull(PluginsRoot);

    // Module type: Runtime (default) or Editor.
    FString ModuleType;
    if (!Params->TryGetStringField(TEXT("module_type"), ModuleType) || ModuleType.IsEmpty())
    {
        ModuleType = TEXT("Runtime");
    }
    if (!ModuleType.Equals(TEXT("Runtime"), ESearchCase::IgnoreCase) &&
        !ModuleType.Equals(TEXT("Editor"), ESearchCase::IgnoreCase))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("'module_type' must be 'Runtime' or 'Editor'"));
    }
    // Normalize capitalization for the descriptor.
    const FString DescriptorModuleType = ModuleType.Equals(TEXT("Editor"), ESearchCase::IgnoreCase)
        ? TEXT("Editor") : TEXT("Runtime");

    // Refuse to clobber an existing plugin of the same name.
    if (IPluginManager::Get().FindPlugin(PluginName).IsValid())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("A plugin named '%s' already exists"), *PluginName));
    }

    const FString PluginDir = PluginsRoot / PluginName;
    if (FPaths::DirectoryExists(PluginDir))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Plugin directory already exists: %s"), *PluginDir));
    }

    const FString ModuleSourceDir = PluginDir / TEXT("Source") / PluginName;
    const FString PublicDir = ModuleSourceDir / TEXT("Public");
    const FString PrivateDir = ModuleSourceDir / TEXT("Private");

    IFileManager& FileManager = IFileManager::Get();
    if (!FileManager.MakeDirectory(*PublicDir, /*Tree*/ true) ||
        !FileManager.MakeDirectory(*PrivateDir, /*Tree*/ true))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to create plugin directories under: %s"), *PluginDir));
    }

    TArray<FString> FilesCreated;

    // 1) <Name>.uplugin descriptor.
    const FString UPluginPath = PluginDir / (PluginName + TEXT(".uplugin"));
    const FString UPluginContent = FString::Printf(TEXT(
        "{\n"
        "\t\"FileVersion\": 3,\n"
        "\t\"Version\": 1,\n"
        "\t\"VersionName\": \"1.0\",\n"
        "\t\"FriendlyName\": \"%s\",\n"
        "\t\"Description\": \"Generated by Unreal MCP create_plugin.\",\n"
        "\t\"Category\": \"Other\",\n"
        "\t\"CreatedBy\": \"\",\n"
        "\t\"CreatedByURL\": \"\",\n"
        "\t\"DocsURL\": \"\",\n"
        "\t\"MarketplaceURL\": \"\",\n"
        "\t\"SupportURL\": \"\",\n"
        "\t\"CanContainContent\": true,\n"
        "\t\"IsBetaVersion\": false,\n"
        "\t\"IsExperimentalVersion\": false,\n"
        "\t\"Installed\": false,\n"
        "\t\"Modules\": [\n"
        "\t\t{\n"
        "\t\t\t\"Name\": \"%s\",\n"
        "\t\t\t\"Type\": \"%s\",\n"
        "\t\t\t\"LoadingPhase\": \"Default\"\n"
        "\t\t}\n"
        "\t]\n"
        "}\n"),
        *PluginName, *PluginName, *DescriptorModuleType);

    // 2) Source/<Name>/<Name>.Build.cs
    const FString BuildCsPath = ModuleSourceDir / (PluginName + TEXT(".Build.cs"));
    const FString BuildCsContent = FString::Printf(TEXT(
        "// Copyright Epic Games, Inc. All Rights Reserved.\n\n"
        "using UnrealBuildTool;\n\n"
        "public class %s : ModuleRules\n"
        "{\n"
        "\tpublic %s(ReadOnlyTargetRules Target) : base(Target)\n"
        "\t{\n"
        "\t\tPCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;\n\n"
        "\t\tPublicDependencyModuleNames.AddRange(\n"
        "\t\t\tnew string[]\n"
        "\t\t\t{\n"
        "\t\t\t\t\"Core\",\n"
        "\t\t\t\t\"CoreUObject\",\n"
        "\t\t\t\t\"Engine\"\n"
        "\t\t\t}\n"
        "\t\t);\n\n"
        "\t\tPrivateDependencyModuleNames.AddRange(\n"
        "\t\t\tnew string[]\n"
        "\t\t\t{\n"
        "\t\t\t}\n"
        "\t\t);\n"
        "\t}\n"
        "}\n"),
        *PluginName, *PluginName);

    // 3) Public/<Name>Module.h
    const FString ModuleHeaderPath = PublicDir / (PluginName + TEXT("Module.h"));
    const FString ModuleHeaderContent = FString::Printf(TEXT(
        "// Copyright Epic Games, Inc. All Rights Reserved.\n\n"
        "#pragma once\n\n"
        "#include \"CoreMinimal.h\"\n"
        "#include \"Modules/ModuleManager.h\"\n\n"
        "class F%sModule : public IModuleInterface\n"
        "{\n"
        "public:\n"
        "\tvirtual void StartupModule() override;\n"
        "\tvirtual void ShutdownModule() override;\n"
        "};\n"),
        *PluginName);

    // 4) Private/<Name>Module.cpp
    const FString ModuleCppPath = PrivateDir / (PluginName + TEXT("Module.cpp"));
    const FString ModuleCppContent = FString::Printf(TEXT(
        "// Copyright Epic Games, Inc. All Rights Reserved.\n\n"
        "#include \"%sModule.h\"\n\n"
        "#define LOCTEXT_NAMESPACE \"F%sModule\"\n\n"
        "void F%sModule::StartupModule()\n"
        "{\n"
        "}\n\n"
        "void F%sModule::ShutdownModule()\n"
        "{\n"
        "}\n\n"
        "#undef LOCTEXT_NAMESPACE\n\n"
        "IMPLEMENT_MODULE(F%sModule, %s)\n"),
        *PluginName, *PluginName, *PluginName, *PluginName, *PluginName, *PluginName);

    struct FFileToWrite { const FString& Path; const FString& Content; };
    const FFileToWrite ToWrite[] = {
        { UPluginPath, UPluginContent },
        { BuildCsPath, BuildCsContent },
        { ModuleHeaderPath, ModuleHeaderContent },
        { ModuleCppPath, ModuleCppContent },
    };

    for (const FFileToWrite& Entry : ToWrite)
    {
        if (!FFileHelper::SaveStringToFile(Entry.Content, *Entry.Path))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Failed to write file: %s"), *Entry.Path));
        }
        FilesCreated.Add(Entry.Path);
    }

    // Attempt to mount the newly-created plugin so it shows up without a restart.
    // AddToPluginsList registers the .uplugin; MountNewlyCreatedPlugin loads it.
    bool bMounted = false;
    FString MountWarning;
    {
        FText AddFailReason;
        const bool bAdded = IPluginManager::Get().AddToPluginsList(UPluginPath, &AddFailReason);
        if (bAdded)
        {
            IPluginManager::Get().MountNewlyCreatedPlugin(PluginName);
            bMounted = IPluginManager::Get().FindPlugin(PluginName).IsValid();
            if (!bMounted)
            {
                MountWarning = TEXT("Plugin registered but mount could not be confirmed.");
            }
        }
        else
        {
            MountWarning = AddFailReason.ToString();
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("plugin_name"), PluginName);
    ResultObj->SetStringField(TEXT("plugin_path"), PluginDir);
    ResultObj->SetStringField(TEXT("uplugin_path"), UPluginPath);
    ResultObj->SetStringField(TEXT("module_type"), DescriptorModuleType);
    ResultObj->SetBoolField(TEXT("mounted"), bMounted);

    TArray<TSharedPtr<FJsonValue>> FilesJson;
    for (const FString& File : FilesCreated)
    {
        FilesJson.Add(MakeShared<FJsonValueString>(File));
    }
    ResultObj->SetArrayField(TEXT("files_created"), FilesJson);

    // The plugin contains a C++ module: it must be compiled before it is usable.
    ResultObj->SetBoolField(TEXT("requires_compile"), true);
    if (!MountWarning.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("mount_warning"), MountWarning);
    }
    ResultObj->SetStringField(TEXT("message"), FString::Printf(
        TEXT("Plugin '%s' scaffolded at %s. The new C++ module must be compiled (regenerate project files and build, or use Live Coding) before it can be used.%s"),
        *PluginName, *PluginDir,
        bMounted ? TEXT("") : TEXT(" The plugin could not be auto-mounted; an editor restart / project regeneration is needed.")));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleCreateCppClass(const TSharedPtr<FJsonObject>& Params)
{
    FString ClassName;
    if (!Params->TryGetStringField(TEXT("class_name"), ClassName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'class_name' parameter"));
    }
    if (!IsSafeIdentifier(ClassName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("'class_name' must start with a letter and contain only letters, digits, or underscores"));
    }

    FString ParentClassName;
    if (!Params->TryGetStringField(TEXT("parent_class"), ParentClassName) || ParentClassName.IsEmpty())
    {
        ParentClassName = TEXT("Actor");
    }

    // Optional target module: default to the project's primary game module.
    FString ModuleName;
    if (!Params->TryGetStringField(TEXT("module_name"), ModuleName) || ModuleName.IsEmpty())
    {
        ModuleName = FApp::GetProjectName();
    }

    // Resolve the parent UClass. ResolveSettingsClass handles short native names
    // (with/without "U"/"A" prefixes), /Script paths, and Blueprint classes.
    UClass* ParentClass = ResolveSettingsClass(ParentClassName);
    if (!ParentClass)
    {
        // Common gameplay parents use the "A" prefix; try that explicitly.
        if (!ParentClassName.Contains(TEXT("/")) && !ParentClassName.Contains(TEXT(".")))
        {
            ParentClass = FindFirstObject<UClass>(*(TEXT("A") + ParentClassName), EFindFirstObjectOptions::None);
        }
    }
    if (!ParentClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Could not resolve parent class '%s'"), *ParentClassName));
    }

    // Locate the target module in the project's module set.
    const TArray<FModuleContextInfo>& ProjectModules = GameProjectUtils::GetCurrentProjectModules();
    const FModuleContextInfo* TargetModule = nullptr;
    for (const FModuleContextInfo& ModuleInfo : ProjectModules)
    {
        if (ModuleInfo.ModuleName.Equals(ModuleName, ESearchCase::IgnoreCase))
        {
            TargetModule = &ModuleInfo;
            break;
        }
    }
    if (!TargetModule)
    {
        TArray<FString> Available;
        for (const FModuleContextInfo& ModuleInfo : ProjectModules)
        {
            Available.Add(ModuleInfo.ModuleName);
        }
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Module '%s' not found in project. Available modules: %s"),
                *ModuleName, *FString::Join(Available, TEXT(", "))));
    }

    // Validate the parent is usable as a base for this module.
    FText ValidationFailReason;
    if (!GameProjectUtils::IsValidBaseClassForCreation(ParentClass, *TargetModule))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Class '%s' is not a valid base class for module '%s'"),
                *ParentClass->GetName(), *TargetModule->ModuleName));
    }

    // The wizard defaults the new class path to the module's Source root; the
    // generator then places the .h/.cpp into Public/Private as appropriate.
    const FString NewClassPath = TargetModule->ModuleSourcePath;

    const FNewClassInfo ParentClassInfo(ParentClass);
    const TSet<FString> DisallowedHeaderNames;
    FString OutHeaderFile;
    FString OutCppFile;
    FText FailReason;

    const GameProjectUtils::EAddCodeToProjectResult AddResult = GameProjectUtils::AddCodeToProject(
        ClassName,
        NewClassPath,
        *TargetModule,
        ParentClassInfo,
        DisallowedHeaderNames,
        OutHeaderFile,
        OutCppFile,
        FailReason);

    if (AddResult != GameProjectUtils::EAddCodeToProjectResult::Succeeded &&
        AddResult != GameProjectUtils::EAddCodeToProjectResult::FailedToHotReload)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to add C++ class '%s': %s"),
                *ClassName, *FailReason.ToString()));
    }

    const bool bHotReloaded = (AddResult == GameProjectUtils::EAddCodeToProjectResult::Succeeded);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("class_name"), ClassName);
    ResultObj->SetStringField(TEXT("parent_class"), ParentClass->GetName());
    ResultObj->SetStringField(TEXT("module_name"), TargetModule->ModuleName);
    ResultObj->SetStringField(TEXT("header_file"), OutHeaderFile);
    ResultObj->SetStringField(TEXT("cpp_file"), OutCppFile);
    ResultObj->SetBoolField(TEXT("hot_reloaded"), bHotReloaded);
    ResultObj->SetBoolField(TEXT("requires_compile"), !bHotReloaded);
    ResultObj->SetStringField(TEXT("message"), bHotReloaded
        ? FString::Printf(TEXT("Created C++ class '%s' (parent %s) in module '%s' and reloaded."),
            *ClassName, *ParentClass->GetName(), *TargetModule->ModuleName)
        : FString::Printf(TEXT("Created C++ class '%s' (parent %s) in module '%s'. A Live Coding / editor compile is required before the class can be used."),
            *ClassName, *ParentClass->GetName(), *TargetModule->ModuleName));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPProjectCommands::HandleRunEditorPython(const TSharedPtr<FJsonObject>& Params)
{
    // Accept either an inline python 'command' or a 'file' path to a .py file.
    FString Command;
    const bool bHasCommand = Params->TryGetStringField(TEXT("command"), Command) && !Command.IsEmpty();

    FString FilePath;
    const bool bHasFile = Params->TryGetStringField(TEXT("file"), FilePath) && !FilePath.IsEmpty();

    if (!bHasCommand && !bHasFile)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("Provide a 'command' (python string) or 'file' (path to .py)"));
    }

    // Build the console command. The PythonScriptPlugin registers the "py"
    // console exec which evaluates either an inline string or a file path.
    FString ExecArg;
    FString Mode;
    if (bHasFile)
    {
        const FString FullPath = FPaths::ConvertRelativePathToFull(FilePath);
        if (!FPaths::FileExists(FullPath))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Python file not found: %s"), *FullPath));
        }
        ExecArg = FString::Printf(TEXT("py \"%s\""), *FullPath);
        Mode = TEXT("file");
    }
    else
    {
        ExecArg = FString::Printf(TEXT("py %s"), *Command);
        Mode = TEXT("command");
    }

    // GEngine drives the exec; guard against early/headless states.
    if (!GEngine)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Engine is not available"));
    }

    // Capture log output from the exec so we can return what Python printed/erred.
    FStringOutputDevice OutputCapture;
    OutputCapture.SetAutoEmitLineTerminator(true);

    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    const bool bHandled = GEngine->Exec(World, *ExecArg, OutputCapture);

    if (!bHandled)
    {
        // The "py" command is only registered when the PythonScriptPlugin is enabled.
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            TEXT("Python plugin not enabled (the 'py' console command is unavailable). Enable the 'Python Editor Script Plugin'."));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("mode"), Mode);
    if (bHasFile)
    {
        ResultObj->SetStringField(TEXT("file"), FPaths::ConvertRelativePathToFull(FilePath));
    }
    ResultObj->SetStringField(TEXT("output"), FString(OutputCapture));
    ResultObj->SetStringField(TEXT("message"), TEXT("Python executed via editor 'py' console command."));
    return ResultObj;
}
