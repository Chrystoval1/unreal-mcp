// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "ProceduralWeaponAnim/Public/ProceduralSwayConfig.h"
#include "ProceduralWeaponAnim/Public/ProceduralDirectionalSwayTypes.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeProceduralSwayConfig() {}

// Begin Cross Module References
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FRotator();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FProceduralDirectionalSway();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FProceduralSwayConfig();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FProceduralSwaySpringSettings();
UPackage* Z_Construct_UPackage__Script_ProceduralWeaponAnim();
// End Cross Module References

// Begin ScriptStruct FProceduralSwaySpringSettings
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_ProceduralSwaySpringSettings;
class UScriptStruct* FProceduralSwaySpringSettings::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_ProceduralSwaySpringSettings.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_ProceduralSwaySpringSettings.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FProceduralSwaySpringSettings, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("ProceduralSwaySpringSettings"));
	}
	return Z_Registration_Info_UScriptStruct_ProceduralSwaySpringSettings.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UScriptStruct* StaticStruct<FProceduralSwaySpringSettings>()
{
	return FProceduralSwaySpringSettings::StaticStruct();
}
struct Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Stiffness_MetaData[] = {
		{ "Category", "Spring" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Damping_MetaData[] = {
		{ "Category", "Spring" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Mass_MetaData[] = {
		{ "Category", "Spring" },
		{ "ClampMin", "0.01" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxDisplacement_MetaData[] = {
		{ "Category", "Spring" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Stiffness;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Damping;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Mass;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxDisplacement;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FProceduralSwaySpringSettings>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewProp_Stiffness = { "Stiffness", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwaySpringSettings, Stiffness), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Stiffness_MetaData), NewProp_Stiffness_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewProp_Damping = { "Damping", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwaySpringSettings, Damping), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Damping_MetaData), NewProp_Damping_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewProp_Mass = { "Mass", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwaySpringSettings, Mass), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Mass_MetaData), NewProp_Mass_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewProp_MaxDisplacement = { "MaxDisplacement", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwaySpringSettings, MaxDisplacement), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxDisplacement_MetaData), NewProp_MaxDisplacement_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewProp_Stiffness,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewProp_Damping,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewProp_Mass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewProp_MaxDisplacement,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	&NewStructOps,
	"ProceduralSwaySpringSettings",
	Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::PropPointers),
	sizeof(FProceduralSwaySpringSettings),
	alignof(FProceduralSwaySpringSettings),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000201),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FProceduralSwaySpringSettings()
{
	if (!Z_Registration_Info_UScriptStruct_ProceduralSwaySpringSettings.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_ProceduralSwaySpringSettings.InnerSingleton, Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_ProceduralSwaySpringSettings.InnerSingleton;
}
// End ScriptStruct FProceduralSwaySpringSettings

// Begin ScriptStruct FProceduralSwayConfig
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_ProceduralSwayConfig;
class UScriptStruct* FProceduralSwayConfig::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_ProceduralSwayConfig.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_ProceduralSwayConfig.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FProceduralSwayConfig, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("ProceduralSwayConfig"));
	}
	return Z_Registration_Info_UScriptStruct_ProceduralSwayConfig.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UScriptStruct* StaticStruct<FProceduralSwayConfig>()
{
	return FProceduralSwayConfig::StaticStruct();
}
struct Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableTranslationalSway_MetaData[] = {
		{ "Category", "Procedural Sway|Translation" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TranslationSpring_MetaData[] = {
		{ "Category", "Procedural Sway|Translation" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TranslationForceScale_MetaData[] = {
		{ "Category", "Procedural Sway|Translation" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "1" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableRotationalTilt_MetaData[] = {
		{ "Category", "Procedural Sway|Rotation" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RotationSpring_MetaData[] = {
		{ "Category", "Procedural Sway|Rotation" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RotationForceScale_MetaData[] = {
		{ "Category", "Procedural Sway|Rotation" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "5" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableVerticalBob_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobFrequency_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "15" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "5" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobHorizontalAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "3" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobRollAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "8" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobMaxSpeed_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "1" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "1200" },
		{ "UIMin", "1" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableCameraHeadBob_MetaData[] = {
		{ "Category", "Procedural Sway|Camera" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CameraBobVerticalAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Camera" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "5" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CameraBobHorizontalAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Camera" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "5" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CameraBobForwardAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Camera" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "3" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableSurfaceAvoidance_MetaData[] = {
		{ "Category", "Procedural Sway|Collision" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceAvoidanceDistance_MetaData[] = {
		{ "Category", "Procedural Sway|Collision" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "200.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceAvoidanceRadius_MetaData[] = {
		{ "Category", "Procedural Sway|Collision" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "50.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceAvoidanceLocationOffset_MetaData[] = {
		{ "Category", "Procedural Sway|Collision" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceAvoidanceRotationOffset_MetaData[] = {
		{ "Category", "Procedural Sway|Collision" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceAvoidanceBlendSpeed_MetaData[] = {
		{ "Category", "Procedural Sway|Collision" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "30.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementSourceMode_MetaData[] = {
		{ "Category", "Procedural Sway|Movement Source" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementVelocityNormalization_MetaData[] = {
		{ "Category", "Procedural Sway|Movement Source" },
		{ "ClampMin", "1.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2400.0" },
		{ "UIMin", "1.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CameraRotationNormalization_MetaData[] = {
		{ "Category", "Procedural Sway|Movement Source" },
		{ "ClampMin", "1.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "720.0" },
		{ "UIMin", "1.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DirectionalSwayWeight_MetaData[] = {
		{ "Category", "Procedural Sway|Directional" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "5.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DirectionalSways_MetaData[] = {
		{ "Category", "Procedural Sway|Directional" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bOverrideRelativeDirections_MetaData[] = {
		{ "Category", "Procedural Sway|Directions" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OverrideForwardDirection_MetaData[] = {
		{ "Category", "Procedural Sway|Directions" },
		{ "EditCondition", "bOverrideRelativeDirections" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OverrideRightDirection_MetaData[] = {
		{ "Category", "Procedural Sway|Directions" },
		{ "EditCondition", "bOverrideRelativeDirections" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OverrideUpDirection_MetaData[] = {
		{ "Category", "Procedural Sway|Directions" },
		{ "EditCondition", "bOverrideRelativeDirections" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableLandingImpact_MetaData[] = {
		{ "Category", "Procedural Sway|Landing" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LandingImpactScale_MetaData[] = {
		{ "Category", "Procedural Sway|Landing" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "1" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableLandingCameraTilt_MetaData[] = {
		{ "Category", "Procedural Sway|Landing" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LandingCameraTiltSpring_MetaData[] = {
		{ "Category", "Procedural Sway|Landing" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LandingCameraPitchScale_MetaData[] = {
		{ "Category", "Procedural Sway|Landing" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "0.1" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LandingCameraRollScale_MetaData[] = {
		{ "Category", "Procedural Sway|Landing" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "0.05" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxHealth_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ClampMin", "1.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StartingHealth_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageInvulnerabilityWindow_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bCanDie_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bAutoEnableOwnerDamage_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bDisableMovementOnDeath_MetaData[] = {
		{ "Category", "Procedural Sway|Death" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bDisableControllerInputOnDeath_MetaData[] = {
		{ "Category", "Procedural Sway|Death" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecentHitBlendDuration_MetaData[] = {
		{ "Category", "Procedural Sway|Hits" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageTranslationImpulseScale_MetaData[] = {
		{ "Category", "Procedural Sway|Hits" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "10.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageVerticalImpulseScale_MetaData[] = {
		{ "Category", "Procedural Sway|Hits" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "10.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageRotationImpulseScale_MetaData[] = {
		{ "Category", "Procedural Sway|Hits" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "10.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementIntensityBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Movement" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementBobAmplitudeBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Movement" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementBobFrequencyBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Movement" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_AirborneIntensityBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Movement" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LowHealthIntensityBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Stress" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LowHealthBobAmplitudeBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Stress" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecentHitIntensityBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Stress" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecentHitBobFrequencyBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Stress" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MasterIntensity_MetaData[] = {
		{ "Category", "Procedural Sway" },
		{ "ClampMax", "10" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "10" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BlendSpeed_MetaData[] = {
		{ "Category", "Procedural Sway" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
		{ "UIMax", "20" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bShowDebugHUD_MetaData[] = {
		{ "Category", "Procedural Sway|Debug" },
		{ "ModuleRelativePath", "Public/ProceduralSwayConfig.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bEnableTranslationalSway_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableTranslationalSway;
	static const UECodeGen_Private::FStructPropertyParams NewProp_TranslationSpring;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_TranslationForceScale;
	static void NewProp_bEnableRotationalTilt_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableRotationalTilt;
	static const UECodeGen_Private::FStructPropertyParams NewProp_RotationSpring;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RotationForceScale;
	static void NewProp_bEnableVerticalBob_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableVerticalBob;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BobFrequency;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BobAmplitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BobHorizontalAmplitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BobRollAmplitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BobMaxSpeed;
	static void NewProp_bEnableCameraHeadBob_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableCameraHeadBob;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CameraBobVerticalAmplitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CameraBobHorizontalAmplitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CameraBobForwardAmplitude;
	static void NewProp_bEnableSurfaceAvoidance_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableSurfaceAvoidance;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SurfaceAvoidanceDistance;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SurfaceAvoidanceRadius;
	static const UECodeGen_Private::FStructPropertyParams NewProp_SurfaceAvoidanceLocationOffset;
	static const UECodeGen_Private::FStructPropertyParams NewProp_SurfaceAvoidanceRotationOffset;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SurfaceAvoidanceBlendSpeed;
	static const UECodeGen_Private::FBytePropertyParams NewProp_MovementSourceMode_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_MovementSourceMode;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MovementVelocityNormalization;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CameraRotationNormalization;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DirectionalSwayWeight;
	static const UECodeGen_Private::FStructPropertyParams NewProp_DirectionalSways_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_DirectionalSways;
	static void NewProp_bOverrideRelativeDirections_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bOverrideRelativeDirections;
	static const UECodeGen_Private::FStructPropertyParams NewProp_OverrideForwardDirection;
	static const UECodeGen_Private::FStructPropertyParams NewProp_OverrideRightDirection;
	static const UECodeGen_Private::FStructPropertyParams NewProp_OverrideUpDirection;
	static void NewProp_bEnableLandingImpact_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableLandingImpact;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LandingImpactScale;
	static void NewProp_bEnableLandingCameraTilt_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableLandingCameraTilt;
	static const UECodeGen_Private::FStructPropertyParams NewProp_LandingCameraTiltSpring;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LandingCameraPitchScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LandingCameraRollScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_StartingHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DamageInvulnerabilityWindow;
	static void NewProp_bCanDie_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bCanDie;
	static void NewProp_bAutoEnableOwnerDamage_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bAutoEnableOwnerDamage;
	static void NewProp_bDisableMovementOnDeath_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bDisableMovementOnDeath;
	static void NewProp_bDisableControllerInputOnDeath_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bDisableControllerInputOnDeath;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RecentHitBlendDuration;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DamageTranslationImpulseScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DamageVerticalImpulseScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DamageRotationImpulseScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MovementIntensityBonus;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MovementBobAmplitudeBonus;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MovementBobFrequencyBonus;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_AirborneIntensityBonus;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LowHealthIntensityBonus;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LowHealthBobAmplitudeBonus;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RecentHitIntensityBonus;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RecentHitBobFrequencyBonus;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MasterIntensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BlendSpeed;
	static void NewProp_bShowDebugHUD_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bShowDebugHUD;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FProceduralSwayConfig>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableTranslationalSway_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bEnableTranslationalSway = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableTranslationalSway = { "bEnableTranslationalSway", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableTranslationalSway_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableTranslationalSway_MetaData), NewProp_bEnableTranslationalSway_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_TranslationSpring = { "TranslationSpring", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, TranslationSpring), Z_Construct_UScriptStruct_FProceduralSwaySpringSettings, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TranslationSpring_MetaData), NewProp_TranslationSpring_MetaData) }; // 4051322538
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_TranslationForceScale = { "TranslationForceScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, TranslationForceScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TranslationForceScale_MetaData), NewProp_TranslationForceScale_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableRotationalTilt_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bEnableRotationalTilt = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableRotationalTilt = { "bEnableRotationalTilt", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableRotationalTilt_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableRotationalTilt_MetaData), NewProp_bEnableRotationalTilt_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RotationSpring = { "RotationSpring", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, RotationSpring), Z_Construct_UScriptStruct_FProceduralSwaySpringSettings, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RotationSpring_MetaData), NewProp_RotationSpring_MetaData) }; // 4051322538
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RotationForceScale = { "RotationForceScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, RotationForceScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RotationForceScale_MetaData), NewProp_RotationForceScale_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableVerticalBob_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bEnableVerticalBob = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableVerticalBob = { "bEnableVerticalBob", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableVerticalBob_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableVerticalBob_MetaData), NewProp_bEnableVerticalBob_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobFrequency = { "BobFrequency", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, BobFrequency), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobFrequency_MetaData), NewProp_BobFrequency_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobAmplitude = { "BobAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, BobAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobAmplitude_MetaData), NewProp_BobAmplitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobHorizontalAmplitude = { "BobHorizontalAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, BobHorizontalAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobHorizontalAmplitude_MetaData), NewProp_BobHorizontalAmplitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobRollAmplitude = { "BobRollAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, BobRollAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobRollAmplitude_MetaData), NewProp_BobRollAmplitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobMaxSpeed = { "BobMaxSpeed", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, BobMaxSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobMaxSpeed_MetaData), NewProp_BobMaxSpeed_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableCameraHeadBob_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bEnableCameraHeadBob = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableCameraHeadBob = { "bEnableCameraHeadBob", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableCameraHeadBob_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableCameraHeadBob_MetaData), NewProp_bEnableCameraHeadBob_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_CameraBobVerticalAmplitude = { "CameraBobVerticalAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, CameraBobVerticalAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CameraBobVerticalAmplitude_MetaData), NewProp_CameraBobVerticalAmplitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_CameraBobHorizontalAmplitude = { "CameraBobHorizontalAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, CameraBobHorizontalAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CameraBobHorizontalAmplitude_MetaData), NewProp_CameraBobHorizontalAmplitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_CameraBobForwardAmplitude = { "CameraBobForwardAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, CameraBobForwardAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CameraBobForwardAmplitude_MetaData), NewProp_CameraBobForwardAmplitude_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableSurfaceAvoidance_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bEnableSurfaceAvoidance = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableSurfaceAvoidance = { "bEnableSurfaceAvoidance", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableSurfaceAvoidance_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableSurfaceAvoidance_MetaData), NewProp_bEnableSurfaceAvoidance_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceDistance = { "SurfaceAvoidanceDistance", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, SurfaceAvoidanceDistance), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceAvoidanceDistance_MetaData), NewProp_SurfaceAvoidanceDistance_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceRadius = { "SurfaceAvoidanceRadius", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, SurfaceAvoidanceRadius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceAvoidanceRadius_MetaData), NewProp_SurfaceAvoidanceRadius_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceLocationOffset = { "SurfaceAvoidanceLocationOffset", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, SurfaceAvoidanceLocationOffset), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceAvoidanceLocationOffset_MetaData), NewProp_SurfaceAvoidanceLocationOffset_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceRotationOffset = { "SurfaceAvoidanceRotationOffset", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, SurfaceAvoidanceRotationOffset), Z_Construct_UScriptStruct_FRotator, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceAvoidanceRotationOffset_MetaData), NewProp_SurfaceAvoidanceRotationOffset_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceBlendSpeed = { "SurfaceAvoidanceBlendSpeed", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, SurfaceAvoidanceBlendSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceAvoidanceBlendSpeed_MetaData), NewProp_SurfaceAvoidanceBlendSpeed_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementSourceMode_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementSourceMode = { "MovementSourceMode", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, MovementSourceMode), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementSourceMode_MetaData), NewProp_MovementSourceMode_MetaData) }; // 705515868
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementVelocityNormalization = { "MovementVelocityNormalization", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, MovementVelocityNormalization), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementVelocityNormalization_MetaData), NewProp_MovementVelocityNormalization_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_CameraRotationNormalization = { "CameraRotationNormalization", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, CameraRotationNormalization), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CameraRotationNormalization_MetaData), NewProp_CameraRotationNormalization_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DirectionalSwayWeight = { "DirectionalSwayWeight", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, DirectionalSwayWeight), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DirectionalSwayWeight_MetaData), NewProp_DirectionalSwayWeight_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DirectionalSways_Inner = { "DirectionalSways", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FProceduralDirectionalSway, METADATA_PARAMS(0, nullptr) }; // 4055397023
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DirectionalSways = { "DirectionalSways", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, DirectionalSways), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DirectionalSways_MetaData), NewProp_DirectionalSways_MetaData) }; // 4055397023
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bOverrideRelativeDirections_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bOverrideRelativeDirections = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bOverrideRelativeDirections = { "bOverrideRelativeDirections", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bOverrideRelativeDirections_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bOverrideRelativeDirections_MetaData), NewProp_bOverrideRelativeDirections_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_OverrideForwardDirection = { "OverrideForwardDirection", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, OverrideForwardDirection), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OverrideForwardDirection_MetaData), NewProp_OverrideForwardDirection_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_OverrideRightDirection = { "OverrideRightDirection", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, OverrideRightDirection), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OverrideRightDirection_MetaData), NewProp_OverrideRightDirection_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_OverrideUpDirection = { "OverrideUpDirection", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, OverrideUpDirection), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OverrideUpDirection_MetaData), NewProp_OverrideUpDirection_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableLandingImpact_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bEnableLandingImpact = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableLandingImpact = { "bEnableLandingImpact", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableLandingImpact_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableLandingImpact_MetaData), NewProp_bEnableLandingImpact_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LandingImpactScale = { "LandingImpactScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, LandingImpactScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LandingImpactScale_MetaData), NewProp_LandingImpactScale_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableLandingCameraTilt_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bEnableLandingCameraTilt = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableLandingCameraTilt = { "bEnableLandingCameraTilt", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableLandingCameraTilt_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableLandingCameraTilt_MetaData), NewProp_bEnableLandingCameraTilt_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LandingCameraTiltSpring = { "LandingCameraTiltSpring", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, LandingCameraTiltSpring), Z_Construct_UScriptStruct_FProceduralSwaySpringSettings, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LandingCameraTiltSpring_MetaData), NewProp_LandingCameraTiltSpring_MetaData) }; // 4051322538
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LandingCameraPitchScale = { "LandingCameraPitchScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, LandingCameraPitchScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LandingCameraPitchScale_MetaData), NewProp_LandingCameraPitchScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LandingCameraRollScale = { "LandingCameraRollScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, LandingCameraRollScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LandingCameraRollScale_MetaData), NewProp_LandingCameraRollScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MaxHealth = { "MaxHealth", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, MaxHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxHealth_MetaData), NewProp_MaxHealth_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_StartingHealth = { "StartingHealth", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, StartingHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StartingHealth_MetaData), NewProp_StartingHealth_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DamageInvulnerabilityWindow = { "DamageInvulnerabilityWindow", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, DamageInvulnerabilityWindow), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageInvulnerabilityWindow_MetaData), NewProp_DamageInvulnerabilityWindow_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bCanDie_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bCanDie = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bCanDie = { "bCanDie", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bCanDie_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bCanDie_MetaData), NewProp_bCanDie_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bAutoEnableOwnerDamage_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bAutoEnableOwnerDamage = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bAutoEnableOwnerDamage = { "bAutoEnableOwnerDamage", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bAutoEnableOwnerDamage_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bAutoEnableOwnerDamage_MetaData), NewProp_bAutoEnableOwnerDamage_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bDisableMovementOnDeath_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bDisableMovementOnDeath = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bDisableMovementOnDeath = { "bDisableMovementOnDeath", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bDisableMovementOnDeath_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bDisableMovementOnDeath_MetaData), NewProp_bDisableMovementOnDeath_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bDisableControllerInputOnDeath_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bDisableControllerInputOnDeath = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bDisableControllerInputOnDeath = { "bDisableControllerInputOnDeath", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bDisableControllerInputOnDeath_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bDisableControllerInputOnDeath_MetaData), NewProp_bDisableControllerInputOnDeath_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RecentHitBlendDuration = { "RecentHitBlendDuration", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, RecentHitBlendDuration), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecentHitBlendDuration_MetaData), NewProp_RecentHitBlendDuration_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DamageTranslationImpulseScale = { "DamageTranslationImpulseScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, DamageTranslationImpulseScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageTranslationImpulseScale_MetaData), NewProp_DamageTranslationImpulseScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DamageVerticalImpulseScale = { "DamageVerticalImpulseScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, DamageVerticalImpulseScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageVerticalImpulseScale_MetaData), NewProp_DamageVerticalImpulseScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DamageRotationImpulseScale = { "DamageRotationImpulseScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, DamageRotationImpulseScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageRotationImpulseScale_MetaData), NewProp_DamageRotationImpulseScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementIntensityBonus = { "MovementIntensityBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, MovementIntensityBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementIntensityBonus_MetaData), NewProp_MovementIntensityBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementBobAmplitudeBonus = { "MovementBobAmplitudeBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, MovementBobAmplitudeBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementBobAmplitudeBonus_MetaData), NewProp_MovementBobAmplitudeBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementBobFrequencyBonus = { "MovementBobFrequencyBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, MovementBobFrequencyBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementBobFrequencyBonus_MetaData), NewProp_MovementBobFrequencyBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_AirborneIntensityBonus = { "AirborneIntensityBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, AirborneIntensityBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_AirborneIntensityBonus_MetaData), NewProp_AirborneIntensityBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LowHealthIntensityBonus = { "LowHealthIntensityBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, LowHealthIntensityBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LowHealthIntensityBonus_MetaData), NewProp_LowHealthIntensityBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LowHealthBobAmplitudeBonus = { "LowHealthBobAmplitudeBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, LowHealthBobAmplitudeBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LowHealthBobAmplitudeBonus_MetaData), NewProp_LowHealthBobAmplitudeBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RecentHitIntensityBonus = { "RecentHitIntensityBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, RecentHitIntensityBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecentHitIntensityBonus_MetaData), NewProp_RecentHitIntensityBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RecentHitBobFrequencyBonus = { "RecentHitBobFrequencyBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, RecentHitBobFrequencyBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecentHitBobFrequencyBonus_MetaData), NewProp_RecentHitBobFrequencyBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MasterIntensity = { "MasterIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, MasterIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MasterIntensity_MetaData), NewProp_MasterIntensity_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BlendSpeed = { "BlendSpeed", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralSwayConfig, BlendSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BlendSpeed_MetaData), NewProp_BlendSpeed_MetaData) };
void Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bShowDebugHUD_SetBit(void* Obj)
{
	((FProceduralSwayConfig*)Obj)->bShowDebugHUD = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bShowDebugHUD = { "bShowDebugHUD", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralSwayConfig), &Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bShowDebugHUD_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bShowDebugHUD_MetaData), NewProp_bShowDebugHUD_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableTranslationalSway,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_TranslationSpring,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_TranslationForceScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableRotationalTilt,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RotationSpring,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RotationForceScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableVerticalBob,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobFrequency,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobHorizontalAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobRollAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BobMaxSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableCameraHeadBob,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_CameraBobVerticalAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_CameraBobHorizontalAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_CameraBobForwardAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableSurfaceAvoidance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceDistance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceLocationOffset,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceRotationOffset,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_SurfaceAvoidanceBlendSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementSourceMode_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementSourceMode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementVelocityNormalization,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_CameraRotationNormalization,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DirectionalSwayWeight,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DirectionalSways_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DirectionalSways,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bOverrideRelativeDirections,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_OverrideForwardDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_OverrideRightDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_OverrideUpDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableLandingImpact,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LandingImpactScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bEnableLandingCameraTilt,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LandingCameraTiltSpring,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LandingCameraPitchScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LandingCameraRollScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MaxHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_StartingHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DamageInvulnerabilityWindow,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bCanDie,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bAutoEnableOwnerDamage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bDisableMovementOnDeath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bDisableControllerInputOnDeath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RecentHitBlendDuration,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DamageTranslationImpulseScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DamageVerticalImpulseScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_DamageRotationImpulseScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementIntensityBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementBobAmplitudeBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MovementBobFrequencyBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_AirborneIntensityBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LowHealthIntensityBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_LowHealthBobAmplitudeBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RecentHitIntensityBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_RecentHitBobFrequencyBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_MasterIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_BlendSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewProp_bShowDebugHUD,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	&NewStructOps,
	"ProceduralSwayConfig",
	Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::PropPointers),
	sizeof(FProceduralSwayConfig),
	alignof(FProceduralSwayConfig),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000201),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FProceduralSwayConfig()
{
	if (!Z_Registration_Info_UScriptStruct_ProceduralSwayConfig.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_ProceduralSwayConfig.InnerSingleton, Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_ProceduralSwayConfig.InnerSingleton;
}
// End ScriptStruct FProceduralSwayConfig

// Begin Registration
struct Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayConfig_h_Statics
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ FProceduralSwaySpringSettings::StaticStruct, Z_Construct_UScriptStruct_FProceduralSwaySpringSettings_Statics::NewStructOps, TEXT("ProceduralSwaySpringSettings"), &Z_Registration_Info_UScriptStruct_ProceduralSwaySpringSettings, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FProceduralSwaySpringSettings), 4051322538U) },
		{ FProceduralSwayConfig::StaticStruct, Z_Construct_UScriptStruct_FProceduralSwayConfig_Statics::NewStructOps, TEXT("ProceduralSwayConfig"), &Z_Registration_Info_UScriptStruct_ProceduralSwayConfig, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FProceduralSwayConfig), 3973724049U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayConfig_h_84276169(TEXT("/Script/ProceduralWeaponAnim"),
	nullptr, 0,
	Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayConfig_h_Statics::ScriptStructInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayConfig_h_Statics::ScriptStructInfo),
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
