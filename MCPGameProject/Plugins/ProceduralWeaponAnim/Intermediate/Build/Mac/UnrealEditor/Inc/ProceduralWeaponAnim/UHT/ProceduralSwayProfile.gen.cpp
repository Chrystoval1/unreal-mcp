// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "ProceduralWeaponAnim/Public/ProceduralSwayProfile.h"
#include "ProceduralWeaponAnim/Public/ProceduralSwayConfig.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeProceduralSwayProfile() {}

// Begin Cross Module References
ENGINE_API UClass* Z_Construct_UClass_UPrimaryDataAsset();
PROCEDURALWEAPONANIM_API UClass* Z_Construct_UClass_UProceduralSwayProfile();
PROCEDURALWEAPONANIM_API UClass* Z_Construct_UClass_UProceduralSwayProfile_NoRegister();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FProceduralSwayConfig();
UPackage* Z_Construct_UPackage__Script_ProceduralWeaponAnim();
// End Cross Module References

// Begin Class UProceduralSwayProfile
void UProceduralSwayProfile::StaticRegisterNativesUProceduralSwayProfile()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UProceduralSwayProfile);
UClass* Z_Construct_UClass_UProceduralSwayProfile_NoRegister()
{
	return UProceduralSwayProfile::StaticClass();
}
struct Z_Construct_UClass_UProceduralSwayProfile_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "DisplayName", "Procedural Sway Profile" },
		{ "IncludePath", "ProceduralSwayProfile.h" },
		{ "ModuleRelativePath", "Public/ProceduralSwayProfile.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProfileDescription_MetaData[] = {
		{ "Category", "Procedural Sway" },
		{ "ModuleRelativePath", "Public/ProceduralSwayProfile.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Settings_MetaData[] = {
		{ "Category", "Procedural Sway" },
		{ "ModuleRelativePath", "Public/ProceduralSwayProfile.h" },
		{ "ShowOnlyInnerProperties", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FTextPropertyParams NewProp_ProfileDescription;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Settings;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UProceduralSwayProfile>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FTextPropertyParams Z_Construct_UClass_UProceduralSwayProfile_Statics::NewProp_ProfileDescription = { "ProfileDescription", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Text, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayProfile, ProfileDescription), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProfileDescription_MetaData), NewProp_ProfileDescription_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UProceduralSwayProfile_Statics::NewProp_Settings = { "Settings", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayProfile, Settings), Z_Construct_UScriptStruct_FProceduralSwayConfig, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Settings_MetaData), NewProp_Settings_MetaData) }; // 3973724049
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UProceduralSwayProfile_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayProfile_Statics::NewProp_ProfileDescription,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayProfile_Statics::NewProp_Settings,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralSwayProfile_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_UProceduralSwayProfile_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UPrimaryDataAsset,
	(UObject* (*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralSwayProfile_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UProceduralSwayProfile_Statics::ClassParams = {
	&UProceduralSwayProfile::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	Z_Construct_UClass_UProceduralSwayProfile_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralSwayProfile_Statics::PropPointers),
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralSwayProfile_Statics::Class_MetaDataParams), Z_Construct_UClass_UProceduralSwayProfile_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UProceduralSwayProfile()
{
	if (!Z_Registration_Info_UClass_UProceduralSwayProfile.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UProceduralSwayProfile.OuterSingleton, Z_Construct_UClass_UProceduralSwayProfile_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UProceduralSwayProfile.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UClass* StaticClass<UProceduralSwayProfile>()
{
	return UProceduralSwayProfile::StaticClass();
}
UProceduralSwayProfile::UProceduralSwayProfile(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(UProceduralSwayProfile);
UProceduralSwayProfile::~UProceduralSwayProfile() {}
// End Class UProceduralSwayProfile

// Begin Registration
struct Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayProfile_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UProceduralSwayProfile, UProceduralSwayProfile::StaticClass, TEXT("UProceduralSwayProfile"), &Z_Registration_Info_UClass_UProceduralSwayProfile, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UProceduralSwayProfile), 1340365482U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayProfile_h_1484509134(TEXT("/Script/ProceduralWeaponAnim"),
	Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayProfile_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayProfile_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
