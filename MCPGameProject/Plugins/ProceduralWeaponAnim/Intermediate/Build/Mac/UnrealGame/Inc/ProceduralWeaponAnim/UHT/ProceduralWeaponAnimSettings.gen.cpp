// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "ProceduralWeaponAnim/Public/ProceduralWeaponAnimSettings.h"
#include "ProceduralWeaponAnim/Public/ProceduralSwayConfig.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeProceduralWeaponAnimSettings() {}

// Begin Cross Module References
DEVELOPERSETTINGS_API UClass* Z_Construct_UClass_UDeveloperSettings();
PROCEDURALWEAPONANIM_API UClass* Z_Construct_UClass_UProceduralWeaponAnimSettings();
PROCEDURALWEAPONANIM_API UClass* Z_Construct_UClass_UProceduralWeaponAnimSettings_NoRegister();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FProceduralSwayConfig();
UPackage* Z_Construct_UPackage__Script_ProceduralWeaponAnim();
// End Cross Module References

// Begin Class UProceduralWeaponAnimSettings
void UProceduralWeaponAnimSettings::StaticRegisterNativesUProceduralWeaponAnimSettings()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UProceduralWeaponAnimSettings);
UClass* Z_Construct_UClass_UProceduralWeaponAnimSettings_NoRegister()
{
	return UProceduralWeaponAnimSettings::StaticClass();
}
struct Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "DisplayName", "Procedural Weapon Anim" },
		{ "IncludePath", "ProceduralWeaponAnimSettings.h" },
		{ "ModuleRelativePath", "Public/ProceduralWeaponAnimSettings.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DefaultSwaySettings_MetaData[] = {
		{ "Category", "Defaults" },
		{ "ModuleRelativePath", "Public/ProceduralWeaponAnimSettings.h" },
		{ "ShowOnlyInnerProperties", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_DefaultSwaySettings;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UProceduralWeaponAnimSettings>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::NewProp_DefaultSwaySettings = { "DefaultSwaySettings", nullptr, (EPropertyFlags)0x0010000000004015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralWeaponAnimSettings, DefaultSwaySettings), Z_Construct_UScriptStruct_FProceduralSwayConfig, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DefaultSwaySettings_MetaData), NewProp_DefaultSwaySettings_MetaData) }; // 2841352846
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::NewProp_DefaultSwaySettings,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UDeveloperSettings,
	(UObject* (*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::ClassParams = {
	&UProceduralWeaponAnimSettings::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::PropPointers),
	0,
	0x001000A6u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::Class_MetaDataParams), Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UProceduralWeaponAnimSettings()
{
	if (!Z_Registration_Info_UClass_UProceduralWeaponAnimSettings.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UProceduralWeaponAnimSettings.OuterSingleton, Z_Construct_UClass_UProceduralWeaponAnimSettings_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UProceduralWeaponAnimSettings.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UClass* StaticClass<UProceduralWeaponAnimSettings>()
{
	return UProceduralWeaponAnimSettings::StaticClass();
}
UProceduralWeaponAnimSettings::UProceduralWeaponAnimSettings(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(UProceduralWeaponAnimSettings);
UProceduralWeaponAnimSettings::~UProceduralWeaponAnimSettings() {}
// End Class UProceduralWeaponAnimSettings

// Begin Registration
struct Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralWeaponAnimSettings_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UProceduralWeaponAnimSettings, UProceduralWeaponAnimSettings::StaticClass, TEXT("UProceduralWeaponAnimSettings"), &Z_Registration_Info_UClass_UProceduralWeaponAnimSettings, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UProceduralWeaponAnimSettings), 2490743046U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralWeaponAnimSettings_h_3829513949(TEXT("/Script/ProceduralWeaponAnim"),
	Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralWeaponAnimSettings_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralWeaponAnimSettings_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
