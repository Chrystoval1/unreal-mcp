// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "ProceduralSwayComponent.h"
#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class AActor;
class AController;
class UDamageType;
class UPrimitiveComponent;
class UProceduralSwayComponent;
class UProceduralSwayProfile;
struct FHitResult;
struct FProceduralSwayConfig;
#ifdef PROCEDURALWEAPONANIM_ProceduralSwayComponent_generated_h
#error "ProceduralSwayComponent.generated.h already included, missing '#pragma once' in ProceduralSwayComponent.h"
#endif
#define PROCEDURALWEAPONANIM_ProceduralSwayComponent_generated_h

#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_24_DELEGATE \
PROCEDURALWEAPONANIM_API void FOnSwayHealthChanged_DelegateWrapper(const FMulticastScriptDelegate& OnSwayHealthChanged, UProceduralSwayComponent* Component, float NewHealth, float MaxHealth, float Delta);


#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_31_DELEGATE \
PROCEDURALWEAPONANIM_API void FOnSwayDamaged_DelegateWrapper(const FMulticastScriptDelegate& OnSwayDamaged, UProceduralSwayComponent* Component, float Damage, FVector WorldDirection, AActor* DamageCauser);


#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_35_DELEGATE \
PROCEDURALWEAPONANIM_API void FOnSwayDeath_DelegateWrapper(const FMulticastScriptDelegate& OnSwayDeath, UProceduralSwayComponent* Component);


#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_50_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execHandleRadialDamage); \
	DECLARE_FUNCTION(execHandlePointDamage); \
	DECLARE_FUNCTION(execHandleAnyDamage); \
	DECLARE_FUNCTION(execRevive); \
	DECLARE_FUNCTION(execRestoreFullHealth); \
	DECLARE_FUNCTION(execHeal); \
	DECLARE_FUNCTION(execApplyDirectDamage); \
	DECLARE_FUNCTION(execIsDead); \
	DECLARE_FUNCTION(execGetHealthRatio); \
	DECLARE_FUNCTION(execMakeSettingsSnapshot); \
	DECLARE_FUNCTION(execApplySettingsData); \
	DECLARE_FUNCTION(execApplySettingsProfile); \
	DECLARE_FUNCTION(execApplyConfiguredSettings); \
	DECLARE_FUNCTION(execResetSprings); \
	DECLARE_FUNCTION(execAddRotationImpulse); \
	DECLARE_FUNCTION(execAddTranslationImpulse); \
	DECLARE_FUNCTION(execSetSwayEnabled);


#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_50_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUProceduralSwayComponent(); \
	friend struct Z_Construct_UClass_UProceduralSwayComponent_Statics; \
public: \
	DECLARE_CLASS(UProceduralSwayComponent, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/ProceduralWeaponAnim"), NO_API) \
	DECLARE_SERIALIZER(UProceduralSwayComponent)


#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_50_ENHANCED_CONSTRUCTORS \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	UProceduralSwayComponent(UProceduralSwayComponent&&); \
	UProceduralSwayComponent(const UProceduralSwayComponent&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UProceduralSwayComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UProceduralSwayComponent); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(UProceduralSwayComponent) \
	NO_API virtual ~UProceduralSwayComponent();


#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_47_PROLOG
#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_50_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_50_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_50_INCLASS_NO_PURE_DECLS \
	FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_50_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> PROCEDURALWEAPONANIM_API UClass* StaticClass<class UProceduralSwayComponent>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h


PRAGMA_ENABLE_DEPRECATION_WARNINGS
