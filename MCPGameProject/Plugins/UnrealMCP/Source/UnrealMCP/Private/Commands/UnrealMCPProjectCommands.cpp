#include "Commands/UnrealMCPProjectCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "GameFramework/InputSettings.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "InputTriggers.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"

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