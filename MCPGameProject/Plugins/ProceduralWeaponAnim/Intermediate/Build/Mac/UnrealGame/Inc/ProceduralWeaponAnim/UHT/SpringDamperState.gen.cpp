// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "ProceduralWeaponAnim/Public/SpringDamperState.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeSpringDamperState() {}

// Begin Cross Module References
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FSpringDamperState();
UPackage* Z_Construct_UPackage__Script_ProceduralWeaponAnim();
// End Cross Module References

// Begin ScriptStruct FSpringDamperState
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_SpringDamperState;
class UScriptStruct* FSpringDamperState::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_SpringDamperState.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_SpringDamperState.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSpringDamperState, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("SpringDamperState"));
	}
	return Z_Registration_Info_UScriptStruct_SpringDamperState.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UScriptStruct* StaticStruct<FSpringDamperState>()
{
	return FSpringDamperState::StaticStruct();
}
struct Z_Construct_UScriptStruct_FSpringDamperState_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Describes a critically-damped or under-damped spring on a single FVector channel.\n * Used internally by UProceduralSwayComponent to simulate oscillation.\n *\n * Physics model per axis:\n *   Force     = -Stiffness * Displacement - Damping * Velocity + ExternalForce\n *   Accel     = Force / Mass\n *   Velocity += Accel * DeltaTime\n *   Displacement += Velocity * DeltaTime\n */" },
#endif
		{ "ModuleRelativePath", "Public/SpringDamperState.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Describes a critically-damped or under-damped spring on a single FVector channel.\nUsed internally by UProceduralSwayComponent to simulate oscillation.\n\nPhysics model per axis:\n  Force     = -Stiffness * Displacement - Damping * Velocity + ExternalForce\n  Accel     = Force / Mass\n  Velocity += Accel * DeltaTime\n  Displacement += Velocity * DeltaTime" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Displacement_MetaData[] = {
		{ "Category", "SpringDamperState" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Current displacement from rest position (cm). */" },
#endif
		{ "ModuleRelativePath", "Public/SpringDamperState.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Current displacement from rest position (cm)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Velocity_MetaData[] = {
		{ "Category", "SpringDamperState" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Current velocity of the spring (cm/s). */" },
#endif
		{ "ModuleRelativePath", "Public/SpringDamperState.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Current velocity of the spring (cm/s)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Stiffness_MetaData[] = {
		{ "Category", "SpringDamperState" },
		{ "ClampMin", "0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Spring constant (higher = stiffer, snappier return). */" },
#endif
		{ "ModuleRelativePath", "Public/SpringDamperState.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Spring constant (higher = stiffer, snappier return)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Damping_MetaData[] = {
		{ "Category", "SpringDamperState" },
		{ "ClampMin", "0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Damping coefficient (higher = less oscillation). */" },
#endif
		{ "ModuleRelativePath", "Public/SpringDamperState.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Damping coefficient (higher = less oscillation)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Mass_MetaData[] = {
		{ "Category", "SpringDamperState" },
		{ "ClampMin", "0.01" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Virtual mass of the weapon tip (higher = more inertia). */" },
#endif
		{ "ModuleRelativePath", "Public/SpringDamperState.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Virtual mass of the weapon tip (higher = more inertia)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxDisplacement_MetaData[] = {
		{ "Category", "SpringDamperState" },
		{ "ClampMin", "0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Hard clamp on displacement magnitude (cm). Prevents blow-up. */" },
#endif
		{ "ModuleRelativePath", "Public/SpringDamperState.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Hard clamp on displacement magnitude (cm). Prevents blow-up." },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Displacement;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Velocity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Stiffness;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Damping;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Mass;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxDisplacement;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSpringDamperState>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Displacement = { "Displacement", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSpringDamperState, Displacement), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Displacement_MetaData), NewProp_Displacement_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Velocity = { "Velocity", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSpringDamperState, Velocity), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Velocity_MetaData), NewProp_Velocity_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Stiffness = { "Stiffness", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSpringDamperState, Stiffness), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Stiffness_MetaData), NewProp_Stiffness_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Damping = { "Damping", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSpringDamperState, Damping), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Damping_MetaData), NewProp_Damping_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Mass = { "Mass", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSpringDamperState, Mass), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Mass_MetaData), NewProp_Mass_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_MaxDisplacement = { "MaxDisplacement", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSpringDamperState, MaxDisplacement), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxDisplacement_MetaData), NewProp_MaxDisplacement_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FSpringDamperState_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Displacement,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Velocity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Stiffness,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Damping,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_Mass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewProp_MaxDisplacement,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSpringDamperState_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FSpringDamperState_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	&NewStructOps,
	"SpringDamperState",
	Z_Construct_UScriptStruct_FSpringDamperState_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSpringDamperState_Statics::PropPointers),
	sizeof(FSpringDamperState),
	alignof(FSpringDamperState),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000201),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSpringDamperState_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FSpringDamperState_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FSpringDamperState()
{
	if (!Z_Registration_Info_UScriptStruct_SpringDamperState.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_SpringDamperState.InnerSingleton, Z_Construct_UScriptStruct_FSpringDamperState_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_SpringDamperState.InnerSingleton;
}
// End ScriptStruct FSpringDamperState

// Begin Registration
struct Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_SpringDamperState_h_Statics
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ FSpringDamperState::StaticStruct, Z_Construct_UScriptStruct_FSpringDamperState_Statics::NewStructOps, TEXT("SpringDamperState"), &Z_Registration_Info_UScriptStruct_SpringDamperState, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSpringDamperState), 966928724U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_SpringDamperState_h_1501538485(TEXT("/Script/ProceduralWeaponAnim"),
	nullptr, 0,
	Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_SpringDamperState_h_Statics::ScriptStructInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_SpringDamperState_h_Statics::ScriptStructInfo),
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
