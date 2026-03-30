// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "ProceduralWeaponAnim/Public/ProceduralSwayComponent.h"
#include "ProceduralWeaponAnim/Public/ProceduralSwayConfig.h"
#include "ProceduralWeaponAnim/Public/SpringDamperState.h"
#include "Runtime/Engine/Classes/Engine/HitResult.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeProceduralSwayComponent() {}

// Begin Cross Module References
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
ENGINE_API UClass* Z_Construct_UClass_AActor_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_ACharacter_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_AController_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UActorComponent();
ENGINE_API UClass* Z_Construct_UClass_UDamageType_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UPrimitiveComponent_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_USceneComponent_NoRegister();
ENGINE_API UScriptStruct* Z_Construct_UScriptStruct_FHitResult();
PROCEDURALWEAPONANIM_API UClass* Z_Construct_UClass_UProceduralSwayComponent();
PROCEDURALWEAPONANIM_API UClass* Z_Construct_UClass_UProceduralSwayComponent_NoRegister();
PROCEDURALWEAPONANIM_API UClass* Z_Construct_UClass_UProceduralSwayProfile_NoRegister();
PROCEDURALWEAPONANIM_API UFunction* Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature();
PROCEDURALWEAPONANIM_API UFunction* Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature();
PROCEDURALWEAPONANIM_API UFunction* Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FProceduralSwayConfig();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FSpringDamperState();
UPackage* Z_Construct_UPackage__Script_ProceduralWeaponAnim();
// End Cross Module References

// Begin Delegate FOnSwayHealthChanged
struct Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics
{
	struct _Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms
	{
		UProceduralSwayComponent* Component;
		float NewHealth;
		float MaxHealth;
		float Delta;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Component_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Component;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_NewHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Delta;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::NewProp_Component = { "Component", nullptr, (EPropertyFlags)0x0010000000080080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms, Component), Z_Construct_UClass_UProceduralSwayComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Component_MetaData), NewProp_Component_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::NewProp_NewHealth = { "NewHealth", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms, NewHealth), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::NewProp_MaxHealth = { "MaxHealth", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms, MaxHealth), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::NewProp_Delta = { "Delta", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms, Delta), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::NewProp_Component,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::NewProp_NewHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::NewProp_MaxHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::NewProp_Delta,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::FuncParams = { (UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim, nullptr, "OnSwayHealthChanged__DelegateSignature", nullptr, nullptr, Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::PropPointers), sizeof(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::_Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::_Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnSwayHealthChanged_DelegateWrapper(const FMulticastScriptDelegate& OnSwayHealthChanged, UProceduralSwayComponent* Component, float NewHealth, float MaxHealth, float Delta)
{
	struct _Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms
	{
		UProceduralSwayComponent* Component;
		float NewHealth;
		float MaxHealth;
		float Delta;
	};
	_Script_ProceduralWeaponAnim_eventOnSwayHealthChanged_Parms Parms;
	Parms.Component=Component;
	Parms.NewHealth=NewHealth;
	Parms.MaxHealth=MaxHealth;
	Parms.Delta=Delta;
	OnSwayHealthChanged.ProcessMulticastDelegate<UObject>(&Parms);
}
// End Delegate FOnSwayHealthChanged

// Begin Delegate FOnSwayDamaged
struct Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics
{
	struct _Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms
	{
		UProceduralSwayComponent* Component;
		float Damage;
		FVector WorldDirection;
		AActor* DamageCauser;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Component_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Component;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Damage;
	static const UECodeGen_Private::FStructPropertyParams NewProp_WorldDirection;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageCauser;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::NewProp_Component = { "Component", nullptr, (EPropertyFlags)0x0010000000080080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms, Component), Z_Construct_UClass_UProceduralSwayComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Component_MetaData), NewProp_Component_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::NewProp_Damage = { "Damage", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms, Damage), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::NewProp_WorldDirection = { "WorldDirection", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms, WorldDirection), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::NewProp_DamageCauser = { "DamageCauser", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms, DamageCauser), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::NewProp_Component,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::NewProp_Damage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::NewProp_WorldDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::NewProp_DamageCauser,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::FuncParams = { (UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim, nullptr, "OnSwayDamaged__DelegateSignature", nullptr, nullptr, Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::PropPointers), sizeof(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::_Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::_Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnSwayDamaged_DelegateWrapper(const FMulticastScriptDelegate& OnSwayDamaged, UProceduralSwayComponent* Component, float Damage, FVector WorldDirection, AActor* DamageCauser)
{
	struct _Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms
	{
		UProceduralSwayComponent* Component;
		float Damage;
		FVector WorldDirection;
		AActor* DamageCauser;
	};
	_Script_ProceduralWeaponAnim_eventOnSwayDamaged_Parms Parms;
	Parms.Component=Component;
	Parms.Damage=Damage;
	Parms.WorldDirection=WorldDirection;
	Parms.DamageCauser=DamageCauser;
	OnSwayDamaged.ProcessMulticastDelegate<UObject>(&Parms);
}
// End Delegate FOnSwayDamaged

// Begin Delegate FOnSwayDeath
struct Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics
{
	struct _Script_ProceduralWeaponAnim_eventOnSwayDeath_Parms
	{
		UProceduralSwayComponent* Component;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Component_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Component;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::NewProp_Component = { "Component", nullptr, (EPropertyFlags)0x0010000000080080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_ProceduralWeaponAnim_eventOnSwayDeath_Parms, Component), Z_Construct_UClass_UProceduralSwayComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Component_MetaData), NewProp_Component_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::NewProp_Component,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::FuncParams = { (UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim, nullptr, "OnSwayDeath__DelegateSignature", nullptr, nullptr, Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::PropPointers), sizeof(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::_Script_ProceduralWeaponAnim_eventOnSwayDeath_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::_Script_ProceduralWeaponAnim_eventOnSwayDeath_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnSwayDeath_DelegateWrapper(const FMulticastScriptDelegate& OnSwayDeath, UProceduralSwayComponent* Component)
{
	struct _Script_ProceduralWeaponAnim_eventOnSwayDeath_Parms
	{
		UProceduralSwayComponent* Component;
	};
	_Script_ProceduralWeaponAnim_eventOnSwayDeath_Parms Parms;
	Parms.Component=Component;
	OnSwayDeath.ProcessMulticastDelegate<UObject>(&Parms);
}
// End Delegate FOnSwayDeath

// Begin Class UProceduralSwayComponent Function AddRotationImpulse
struct Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics
{
	struct ProceduralSwayComponent_eventAddRotationImpulse_Parms
	{
		FVector ImpulseDegrees;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ImpulseDegrees_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_ImpulseDegrees;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::NewProp_ImpulseDegrees = { "ImpulseDegrees", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventAddRotationImpulse_Parms, ImpulseDegrees), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ImpulseDegrees_MetaData), NewProp_ImpulseDegrees_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::NewProp_ImpulseDegrees,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "AddRotationImpulse", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::ProceduralSwayComponent_eventAddRotationImpulse_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04C20401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::ProceduralSwayComponent_eventAddRotationImpulse_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execAddRotationImpulse)
{
	P_GET_STRUCT_REF(FVector,Z_Param_Out_ImpulseDegrees);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->AddRotationImpulse(Z_Param_Out_ImpulseDegrees);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function AddRotationImpulse

// Begin Class UProceduralSwayComponent Function AddTranslationImpulse
struct Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics
{
	struct ProceduralSwayComponent_eventAddTranslationImpulse_Parms
	{
		FVector Impulse;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Impulse_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Impulse;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::NewProp_Impulse = { "Impulse", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventAddTranslationImpulse_Parms, Impulse), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Impulse_MetaData), NewProp_Impulse_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::NewProp_Impulse,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "AddTranslationImpulse", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::ProceduralSwayComponent_eventAddTranslationImpulse_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04C20401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::ProceduralSwayComponent_eventAddTranslationImpulse_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execAddTranslationImpulse)
{
	P_GET_STRUCT_REF(FVector,Z_Param_Out_Impulse);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->AddTranslationImpulse(Z_Param_Out_Impulse);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function AddTranslationImpulse

// Begin Class UProceduralSwayComponent Function ApplyConfiguredSettings
struct Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics
{
	struct ProceduralSwayComponent_eventApplyConfiguredSettings_Parms
	{
		bool bResetRuntimeState;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Presets" },
		{ "CPP_Default_bResetRuntimeState", "false" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bResetRuntimeState_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bResetRuntimeState;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::NewProp_bResetRuntimeState_SetBit(void* Obj)
{
	((ProceduralSwayComponent_eventApplyConfiguredSettings_Parms*)Obj)->bResetRuntimeState = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::NewProp_bResetRuntimeState = { "bResetRuntimeState", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ProceduralSwayComponent_eventApplyConfiguredSettings_Parms), &Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::NewProp_bResetRuntimeState_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::NewProp_bResetRuntimeState,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "ApplyConfiguredSettings", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::ProceduralSwayComponent_eventApplyConfiguredSettings_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::ProceduralSwayComponent_eventApplyConfiguredSettings_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execApplyConfiguredSettings)
{
	P_GET_UBOOL(Z_Param_bResetRuntimeState);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ApplyConfiguredSettings(Z_Param_bResetRuntimeState);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function ApplyConfiguredSettings

// Begin Class UProceduralSwayComponent Function ApplyDirectDamage
struct Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics
{
	struct ProceduralSwayComponent_eventApplyDirectDamage_Parms
	{
		float DamageAmount;
		FVector WorldDirection;
		AActor* DamageCauser;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "CPP_Default_DamageCauser", "None" },
		{ "CPP_Default_WorldDirection", "" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DamageAmount;
	static const UECodeGen_Private::FStructPropertyParams NewProp_WorldDirection;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageCauser;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::NewProp_DamageAmount = { "DamageAmount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventApplyDirectDamage_Parms, DamageAmount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::NewProp_WorldDirection = { "WorldDirection", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventApplyDirectDamage_Parms, WorldDirection), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::NewProp_DamageCauser = { "DamageCauser", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventApplyDirectDamage_Parms, DamageCauser), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventApplyDirectDamage_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::NewProp_DamageAmount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::NewProp_WorldDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::NewProp_DamageCauser,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "ApplyDirectDamage", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::ProceduralSwayComponent_eventApplyDirectDamage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04820401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::ProceduralSwayComponent_eventApplyDirectDamage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execApplyDirectDamage)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_DamageAmount);
	P_GET_STRUCT(FVector,Z_Param_WorldDirection);
	P_GET_OBJECT(AActor,Z_Param_DamageCauser);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->ApplyDirectDamage(Z_Param_DamageAmount,Z_Param_WorldDirection,Z_Param_DamageCauser);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function ApplyDirectDamage

// Begin Class UProceduralSwayComponent Function ApplySettingsData
struct Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics
{
	struct ProceduralSwayComponent_eventApplySettingsData_Parms
	{
		FProceduralSwayConfig InSettings;
		bool bResetRuntimeState;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Presets" },
		{ "CPP_Default_bResetRuntimeState", "false" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InSettings_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_InSettings;
	static void NewProp_bResetRuntimeState_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bResetRuntimeState;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::NewProp_InSettings = { "InSettings", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventApplySettingsData_Parms, InSettings), Z_Construct_UScriptStruct_FProceduralSwayConfig, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InSettings_MetaData), NewProp_InSettings_MetaData) }; // 2841352846
void Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::NewProp_bResetRuntimeState_SetBit(void* Obj)
{
	((ProceduralSwayComponent_eventApplySettingsData_Parms*)Obj)->bResetRuntimeState = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::NewProp_bResetRuntimeState = { "bResetRuntimeState", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ProceduralSwayComponent_eventApplySettingsData_Parms), &Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::NewProp_bResetRuntimeState_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::NewProp_InSettings,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::NewProp_bResetRuntimeState,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "ApplySettingsData", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::ProceduralSwayComponent_eventApplySettingsData_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::ProceduralSwayComponent_eventApplySettingsData_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execApplySettingsData)
{
	P_GET_STRUCT_REF(FProceduralSwayConfig,Z_Param_Out_InSettings);
	P_GET_UBOOL(Z_Param_bResetRuntimeState);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ApplySettingsData(Z_Param_Out_InSettings,Z_Param_bResetRuntimeState);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function ApplySettingsData

// Begin Class UProceduralSwayComponent Function ApplySettingsProfile
struct Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics
{
	struct ProceduralSwayComponent_eventApplySettingsProfile_Parms
	{
		UProceduralSwayProfile* InProfile;
		bool bResetRuntimeState;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Presets" },
		{ "CPP_Default_bResetRuntimeState", "false" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_InProfile;
	static void NewProp_bResetRuntimeState_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bResetRuntimeState;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::NewProp_InProfile = { "InProfile", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventApplySettingsProfile_Parms, InProfile), Z_Construct_UClass_UProceduralSwayProfile_NoRegister, METADATA_PARAMS(0, nullptr) };
void Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::NewProp_bResetRuntimeState_SetBit(void* Obj)
{
	((ProceduralSwayComponent_eventApplySettingsProfile_Parms*)Obj)->bResetRuntimeState = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::NewProp_bResetRuntimeState = { "bResetRuntimeState", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ProceduralSwayComponent_eventApplySettingsProfile_Parms), &Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::NewProp_bResetRuntimeState_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::NewProp_InProfile,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::NewProp_bResetRuntimeState,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "ApplySettingsProfile", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::ProceduralSwayComponent_eventApplySettingsProfile_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::ProceduralSwayComponent_eventApplySettingsProfile_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execApplySettingsProfile)
{
	P_GET_OBJECT(UProceduralSwayProfile,Z_Param_InProfile);
	P_GET_UBOOL(Z_Param_bResetRuntimeState);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ApplySettingsProfile(Z_Param_InProfile,Z_Param_bResetRuntimeState);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function ApplySettingsProfile

// Begin Class UProceduralSwayComponent Function GetHealthRatio
struct Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics
{
	struct ProceduralSwayComponent_eventGetHealthRatio_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventGetHealthRatio_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "GetHealthRatio", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::ProceduralSwayComponent_eventGetHealthRatio_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::ProceduralSwayComponent_eventGetHealthRatio_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execGetHealthRatio)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetHealthRatio();
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function GetHealthRatio

// Begin Class UProceduralSwayComponent Function HandleAnyDamage
struct Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics
{
	struct ProceduralSwayComponent_eventHandleAnyDamage_Parms
	{
		AActor* DamagedActor;
		float Damage;
		const UDamageType* DamageType;
		AController* InstigatedBy;
		AActor* DamageCauser;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageType_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamagedActor;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Damage;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageType;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_InstigatedBy;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageCauser;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_DamagedActor = { "DamagedActor", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleAnyDamage_Parms, DamagedActor), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_Damage = { "Damage", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleAnyDamage_Parms, Damage), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_DamageType = { "DamageType", nullptr, (EPropertyFlags)0x0010000000000082, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleAnyDamage_Parms, DamageType), Z_Construct_UClass_UDamageType_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageType_MetaData), NewProp_DamageType_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_InstigatedBy = { "InstigatedBy", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleAnyDamage_Parms, InstigatedBy), Z_Construct_UClass_AController_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_DamageCauser = { "DamageCauser", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleAnyDamage_Parms, DamageCauser), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_DamagedActor,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_Damage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_DamageType,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_InstigatedBy,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::NewProp_DamageCauser,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "HandleAnyDamage", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::ProceduralSwayComponent_eventHandleAnyDamage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00040401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::ProceduralSwayComponent_eventHandleAnyDamage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execHandleAnyDamage)
{
	P_GET_OBJECT(AActor,Z_Param_DamagedActor);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Damage);
	P_GET_OBJECT(UDamageType,Z_Param_DamageType);
	P_GET_OBJECT(AController,Z_Param_InstigatedBy);
	P_GET_OBJECT(AActor,Z_Param_DamageCauser);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->HandleAnyDamage(Z_Param_DamagedActor,Z_Param_Damage,Z_Param_DamageType,Z_Param_InstigatedBy,Z_Param_DamageCauser);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function HandleAnyDamage

// Begin Class UProceduralSwayComponent Function HandlePointDamage
struct Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics
{
	struct ProceduralSwayComponent_eventHandlePointDamage_Parms
	{
		AActor* DamagedActor;
		float Damage;
		AController* InstigatedBy;
		FVector HitLocation;
		UPrimitiveComponent* FHitComponent;
		FName BoneName;
		FVector ShotFromDirection;
		const UDamageType* DamageType;
		AActor* DamageCauser;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FHitComponent_MetaData[] = {
		{ "EditInline", "true" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageType_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamagedActor;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Damage;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_InstigatedBy;
	static const UECodeGen_Private::FStructPropertyParams NewProp_HitLocation;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_FHitComponent;
	static const UECodeGen_Private::FNamePropertyParams NewProp_BoneName;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ShotFromDirection;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageType;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageCauser;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_DamagedActor = { "DamagedActor", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, DamagedActor), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_Damage = { "Damage", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, Damage), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_InstigatedBy = { "InstigatedBy", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, InstigatedBy), Z_Construct_UClass_AController_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_HitLocation = { "HitLocation", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, HitLocation), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_FHitComponent = { "FHitComponent", nullptr, (EPropertyFlags)0x0010000000080080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, FHitComponent), Z_Construct_UClass_UPrimitiveComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FHitComponent_MetaData), NewProp_FHitComponent_MetaData) };
const UECodeGen_Private::FNamePropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_BoneName = { "BoneName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Name, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, BoneName), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_ShotFromDirection = { "ShotFromDirection", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, ShotFromDirection), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_DamageType = { "DamageType", nullptr, (EPropertyFlags)0x0010000000000082, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, DamageType), Z_Construct_UClass_UDamageType_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageType_MetaData), NewProp_DamageType_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_DamageCauser = { "DamageCauser", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandlePointDamage_Parms, DamageCauser), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_DamagedActor,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_Damage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_InstigatedBy,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_HitLocation,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_FHitComponent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_BoneName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_ShotFromDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_DamageType,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::NewProp_DamageCauser,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "HandlePointDamage", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::ProceduralSwayComponent_eventHandlePointDamage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00840401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::ProceduralSwayComponent_eventHandlePointDamage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execHandlePointDamage)
{
	P_GET_OBJECT(AActor,Z_Param_DamagedActor);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Damage);
	P_GET_OBJECT(AController,Z_Param_InstigatedBy);
	P_GET_STRUCT(FVector,Z_Param_HitLocation);
	P_GET_OBJECT(UPrimitiveComponent,Z_Param_FHitComponent);
	P_GET_PROPERTY(FNameProperty,Z_Param_BoneName);
	P_GET_STRUCT(FVector,Z_Param_ShotFromDirection);
	P_GET_OBJECT(UDamageType,Z_Param_DamageType);
	P_GET_OBJECT(AActor,Z_Param_DamageCauser);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->HandlePointDamage(Z_Param_DamagedActor,Z_Param_Damage,Z_Param_InstigatedBy,Z_Param_HitLocation,Z_Param_FHitComponent,Z_Param_BoneName,Z_Param_ShotFromDirection,Z_Param_DamageType,Z_Param_DamageCauser);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function HandlePointDamage

// Begin Class UProceduralSwayComponent Function HandleRadialDamage
struct Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics
{
	struct ProceduralSwayComponent_eventHandleRadialDamage_Parms
	{
		AActor* DamagedActor;
		float Damage;
		const UDamageType* DamageType;
		FVector Origin;
		FHitResult HitInfo;
		AController* InstigatedBy;
		AActor* DamageCauser;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageType_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_HitInfo_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamagedActor;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Damage;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageType;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Origin;
	static const UECodeGen_Private::FStructPropertyParams NewProp_HitInfo;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_InstigatedBy;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageCauser;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_DamagedActor = { "DamagedActor", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleRadialDamage_Parms, DamagedActor), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_Damage = { "Damage", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleRadialDamage_Parms, Damage), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_DamageType = { "DamageType", nullptr, (EPropertyFlags)0x0010000000000082, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleRadialDamage_Parms, DamageType), Z_Construct_UClass_UDamageType_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageType_MetaData), NewProp_DamageType_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_Origin = { "Origin", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleRadialDamage_Parms, Origin), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_HitInfo = { "HitInfo", nullptr, (EPropertyFlags)0x0010008008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleRadialDamage_Parms, HitInfo), Z_Construct_UScriptStruct_FHitResult, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_HitInfo_MetaData), NewProp_HitInfo_MetaData) }; // 4100991306
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_InstigatedBy = { "InstigatedBy", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleRadialDamage_Parms, InstigatedBy), Z_Construct_UClass_AController_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_DamageCauser = { "DamageCauser", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHandleRadialDamage_Parms, DamageCauser), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_DamagedActor,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_Damage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_DamageType,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_Origin,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_HitInfo,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_InstigatedBy,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::NewProp_DamageCauser,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "HandleRadialDamage", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::ProceduralSwayComponent_eventHandleRadialDamage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00C40401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::ProceduralSwayComponent_eventHandleRadialDamage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execHandleRadialDamage)
{
	P_GET_OBJECT(AActor,Z_Param_DamagedActor);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Damage);
	P_GET_OBJECT(UDamageType,Z_Param_DamageType);
	P_GET_STRUCT(FVector,Z_Param_Origin);
	P_GET_STRUCT_REF(FHitResult,Z_Param_Out_HitInfo);
	P_GET_OBJECT(AController,Z_Param_InstigatedBy);
	P_GET_OBJECT(AActor,Z_Param_DamageCauser);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->HandleRadialDamage(Z_Param_DamagedActor,Z_Param_Damage,Z_Param_DamageType,Z_Param_Origin,Z_Param_Out_HitInfo,Z_Param_InstigatedBy,Z_Param_DamageCauser);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function HandleRadialDamage

// Begin Class UProceduralSwayComponent Function Heal
struct Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics
{
	struct ProceduralSwayComponent_eventHeal_Parms
	{
		float HealAmount;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_HealAmount;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::NewProp_HealAmount = { "HealAmount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHeal_Parms, HealAmount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventHeal_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::NewProp_HealAmount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "Heal", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::ProceduralSwayComponent_eventHeal_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::ProceduralSwayComponent_eventHeal_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_Heal()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_Heal_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execHeal)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_HealAmount);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->Heal(Z_Param_HealAmount);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function Heal

// Begin Class UProceduralSwayComponent Function IsDead
struct Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics
{
	struct ProceduralSwayComponent_eventIsDead_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((ProceduralSwayComponent_eventIsDead_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ProceduralSwayComponent_eventIsDead_Parms), &Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "IsDead", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::ProceduralSwayComponent_eventIsDead_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::ProceduralSwayComponent_eventIsDead_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_IsDead()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_IsDead_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execIsDead)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsDead();
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function IsDead

// Begin Class UProceduralSwayComponent Function MakeSettingsSnapshot
struct Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics
{
	struct ProceduralSwayComponent_eventMakeSettingsSnapshot_Parms
	{
		FProceduralSwayConfig ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Presets" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventMakeSettingsSnapshot_Parms, ReturnValue), Z_Construct_UScriptStruct_FProceduralSwayConfig, METADATA_PARAMS(0, nullptr) }; // 2841352846
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "MakeSettingsSnapshot", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::ProceduralSwayComponent_eventMakeSettingsSnapshot_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::ProceduralSwayComponent_eventMakeSettingsSnapshot_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execMakeSettingsSnapshot)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FProceduralSwayConfig*)Z_Param__Result=P_THIS->MakeSettingsSnapshot();
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function MakeSettingsSnapshot

// Begin Class UProceduralSwayComponent Function ResetSprings
struct Z_Construct_UFunction_UProceduralSwayComponent_ResetSprings_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_ResetSprings_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "ResetSprings", nullptr, nullptr, nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_ResetSprings_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_ResetSprings_Statics::Function_MetaDataParams) };
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_ResetSprings()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_ResetSprings_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execResetSprings)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ResetSprings();
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function ResetSprings

// Begin Class UProceduralSwayComponent Function RestoreFullHealth
struct Z_Construct_UFunction_UProceduralSwayComponent_RestoreFullHealth_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_RestoreFullHealth_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "RestoreFullHealth", nullptr, nullptr, nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_RestoreFullHealth_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_RestoreFullHealth_Statics::Function_MetaDataParams) };
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_RestoreFullHealth()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_RestoreFullHealth_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execRestoreFullHealth)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RestoreFullHealth();
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function RestoreFullHealth

// Begin Class UProceduralSwayComponent Function Revive
struct Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics
{
	struct ProceduralSwayComponent_eventRevive_Parms
	{
		float RestoredHealth;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "CPP_Default_RestoredHealth", "-1.000000" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RestoredHealth;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::NewProp_RestoredHealth = { "RestoredHealth", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ProceduralSwayComponent_eventRevive_Parms, RestoredHealth), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::NewProp_RestoredHealth,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "Revive", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::ProceduralSwayComponent_eventRevive_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::ProceduralSwayComponent_eventRevive_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_Revive()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_Revive_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execRevive)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_RestoredHealth);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Revive(Z_Param_RestoredHealth);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function Revive

// Begin Class UProceduralSwayComponent Function SetSwayEnabled
struct Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics
{
	struct ProceduralSwayComponent_eventSetSwayEnabled_Parms
	{
		bool bEnabled;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Procedural Sway" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// -----------------------------------------------------------\n//  Blueprint API\n// -----------------------------------------------------------\n" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Blueprint API" },
#endif
	};
#endif // WITH_METADATA
	static void NewProp_bEnabled_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnabled;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::NewProp_bEnabled_SetBit(void* Obj)
{
	((ProceduralSwayComponent_eventSetSwayEnabled_Parms*)Obj)->bEnabled = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::NewProp_bEnabled = { "bEnabled", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ProceduralSwayComponent_eventSetSwayEnabled_Parms), &Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::NewProp_bEnabled_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::NewProp_bEnabled,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_UProceduralSwayComponent, nullptr, "SetSwayEnabled", nullptr, nullptr, Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::PropPointers), sizeof(Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::ProceduralSwayComponent_eventSetSwayEnabled_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::Function_MetaDataParams), Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::Function_MetaDataParams) };
static_assert(sizeof(Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::ProceduralSwayComponent_eventSetSwayEnabled_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UProceduralSwayComponent::execSetSwayEnabled)
{
	P_GET_UBOOL(Z_Param_bEnabled);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetSwayEnabled(Z_Param_bEnabled);
	P_NATIVE_END;
}
// End Class UProceduralSwayComponent Function SetSwayEnabled

// Begin Class UProceduralSwayComponent
void UProceduralSwayComponent::StaticRegisterNativesUProceduralSwayComponent()
{
	UClass* Class = UProceduralSwayComponent::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "AddRotationImpulse", &UProceduralSwayComponent::execAddRotationImpulse },
		{ "AddTranslationImpulse", &UProceduralSwayComponent::execAddTranslationImpulse },
		{ "ApplyConfiguredSettings", &UProceduralSwayComponent::execApplyConfiguredSettings },
		{ "ApplyDirectDamage", &UProceduralSwayComponent::execApplyDirectDamage },
		{ "ApplySettingsData", &UProceduralSwayComponent::execApplySettingsData },
		{ "ApplySettingsProfile", &UProceduralSwayComponent::execApplySettingsProfile },
		{ "GetHealthRatio", &UProceduralSwayComponent::execGetHealthRatio },
		{ "HandleAnyDamage", &UProceduralSwayComponent::execHandleAnyDamage },
		{ "HandlePointDamage", &UProceduralSwayComponent::execHandlePointDamage },
		{ "HandleRadialDamage", &UProceduralSwayComponent::execHandleRadialDamage },
		{ "Heal", &UProceduralSwayComponent::execHeal },
		{ "IsDead", &UProceduralSwayComponent::execIsDead },
		{ "MakeSettingsSnapshot", &UProceduralSwayComponent::execMakeSettingsSnapshot },
		{ "ResetSprings", &UProceduralSwayComponent::execResetSprings },
		{ "RestoreFullHealth", &UProceduralSwayComponent::execRestoreFullHealth },
		{ "Revive", &UProceduralSwayComponent::execRevive },
		{ "SetSwayEnabled", &UProceduralSwayComponent::execSetSwayEnabled },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UProceduralSwayComponent);
UClass* Z_Construct_UClass_UProceduralSwayComponent_NoRegister()
{
	return UProceduralSwayComponent::StaticClass();
}
struct Z_Construct_UClass_UProceduralSwayComponent_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "Animation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Self-contained procedural weapon sway component.\n *\n * Drop this on ANY Character (Blueprint or C++), set TargetComponent\n * to the weapon/item mesh, and it works out of the box.\n * All parameters are editable in the Details panel (live during PIE).\n *\n * If TargetComponent is not set, auto-resolves to the first\n * StaticMeshComponent or SkeletalMeshComponent child found.\n */" },
#endif
		{ "IncludePath", "ProceduralSwayComponent.h" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Self-contained procedural weapon sway component.\n\nDrop this on ANY Character (Blueprint or C++), set TargetComponent\nto the weapon/item mesh, and it works out of the box.\nAll parameters are editable in the Details panel (live during PIE).\n\nIf TargetComponent is not set, auto-resolves to the first\nStaticMeshComponent or SkeletalMeshComponent child found." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bUseProjectDefaults_MetaData[] = {
		{ "Category", "Procedural Sway|Presets" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * If enabled, global defaults from Project Settings > Plugins > Procedural Weapon Anim\n\x09 * are applied before any local profile.\n\x09 */" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "If enabled, global defaults from Project Settings > Plugins > Procedural Weapon Anim\nare applied before any local profile." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SwayProfile_MetaData[] = {
		{ "Category", "Procedural Sway|Presets" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * Optional per-weapon or per-character preset asset.\n\x09 * If assigned, it overrides project defaults.\n\x09 */" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Optional per-weapon or per-character preset asset.\nIf assigned, it overrides project defaults." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bAutoApplySettingsOnBeginPlay_MetaData[] = {
		{ "Category", "Procedural Sway|Presets" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Apply configured defaults/profile automatically at BeginPlay. */" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Apply configured defaults/profile automatically at BeginPlay." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TargetComponent_MetaData[] = {
		{ "Category", "Procedural Sway|Target" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * The scene component whose relative transform will be offset.\n\x09 * If null at BeginPlay, auto-resolves to the first mesh child found.\n\x09 */" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "The scene component whose relative transform will be offset.\nIf null at BeginPlay, auto-resolves to the first mesh child found." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableTranslationalSway_MetaData[] = {
		{ "Category", "Procedural Sway|Translation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// -----------------------------------------------------------\n//  Translational Sway\n// -----------------------------------------------------------\n" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Translational Sway" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TranslationSpring_MetaData[] = {
		{ "Category", "Procedural Sway|Translation" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TranslationForceScale_MetaData[] = {
		{ "Category", "Procedural Sway|Translation" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "1" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableRotationalTilt_MetaData[] = {
		{ "Category", "Procedural Sway|Rotation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// -----------------------------------------------------------\n//  Rotational Tilt\n// -----------------------------------------------------------\n" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Rotational Tilt" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RotationSpring_MetaData[] = {
		{ "Category", "Procedural Sway|Rotation" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RotationForceScale_MetaData[] = {
		{ "Category", "Procedural Sway|Rotation" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableVerticalBob_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// -----------------------------------------------------------\n//  Vertical Bob\n// -----------------------------------------------------------\n" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Vertical Bob" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobFrequency_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "15" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "5" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobHorizontalAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "3" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobRollAmplitude_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "8" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BobMaxSpeed_MetaData[] = {
		{ "Category", "Procedural Sway|Bob" },
		{ "ClampMin", "1" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "1200" },
		{ "UIMin", "1" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableLandingImpact_MetaData[] = {
		{ "Category", "Procedural Sway|Landing" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// -----------------------------------------------------------\n//  Landing Impact\n// -----------------------------------------------------------\n" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Landing Impact" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LandingImpactScale_MetaData[] = {
		{ "Category", "Procedural Sway|Landing" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "1" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxHealth_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ClampMin", "1.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// -----------------------------------------------------------\n//  Vitality\n// -----------------------------------------------------------\n" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Vitality" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StartingHealth_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CurrentHealth_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageInvulnerabilityWindow_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bCanDie_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bAutoEnableOwnerDamage_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bDisableMovementOnDeath_MetaData[] = {
		{ "Category", "Procedural Sway|Death" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bDisableControllerInputOnDeath_MetaData[] = {
		{ "Category", "Procedural Sway|Death" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnHealthChanged_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnDamaged_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnDeath_MetaData[] = {
		{ "Category", "Procedural Sway|Vitals" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecentHitBlendDuration_MetaData[] = {
		{ "Category", "Procedural Sway|Hits" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// -----------------------------------------------------------\n//  Hit / Stress Response\n// -----------------------------------------------------------\n" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Hit / Stress Response" },
#endif
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageTranslationImpulseScale_MetaData[] = {
		{ "Category", "Procedural Sway|Hits" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "10.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageVerticalImpulseScale_MetaData[] = {
		{ "Category", "Procedural Sway|Hits" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "10.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageRotationImpulseScale_MetaData[] = {
		{ "Category", "Procedural Sway|Hits" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "10.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementIntensityBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Movement" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementBobAmplitudeBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Movement" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementBobFrequencyBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Movement" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_AirborneIntensityBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Movement" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LowHealthIntensityBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Stress" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LowHealthBobAmplitudeBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Stress" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecentHitIntensityBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Stress" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecentHitBobFrequencyBonus_MetaData[] = {
		{ "Category", "Procedural Sway|Stress" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "2.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MasterIntensity_MetaData[] = {
		{ "Category", "Procedural Sway" },
		{ "ClampMax", "5" },
		{ "ClampMin", "0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** 0 = off, 1 = normal, >1 = exaggerated. */" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "0 = off, 1 = normal, >1 = exaggerated." },
#endif
		{ "UIMax", "5" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BlendSpeed_MetaData[] = {
		{ "Category", "Procedural Sway" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
		{ "UIMax", "20" },
		{ "UIMin", "0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bShowDebugHUD_MetaData[] = {
		{ "Category", "Procedural Sway|Debug" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Show speed + sway values on screen during PIE. */" },
#endif
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Show speed + sway values on screen during PIE." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OwnerCharacter_MetaData[] = {
		{ "ModuleRelativePath", "Public/ProceduralSwayComponent.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bUseProjectDefaults_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bUseProjectDefaults;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SwayProfile;
	static void NewProp_bAutoApplySettingsOnBeginPlay_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bAutoApplySettingsOnBeginPlay;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_TargetComponent;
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
	static void NewProp_bEnableLandingImpact_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableLandingImpact;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LandingImpactScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_StartingHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CurrentHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DamageInvulnerabilityWindow;
	static void NewProp_bCanDie_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bCanDie;
	static void NewProp_bAutoEnableOwnerDamage_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bAutoEnableOwnerDamage;
	static void NewProp_bDisableMovementOnDeath_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bDisableMovementOnDeath;
	static void NewProp_bDisableControllerInputOnDeath_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bDisableControllerInputOnDeath;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnHealthChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnDamaged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnDeath;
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
	static const UECodeGen_Private::FObjectPropertyParams NewProp_OwnerCharacter;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UProceduralSwayComponent_AddRotationImpulse, "AddRotationImpulse" }, // 2793085520
		{ &Z_Construct_UFunction_UProceduralSwayComponent_AddTranslationImpulse, "AddTranslationImpulse" }, // 2871214081
		{ &Z_Construct_UFunction_UProceduralSwayComponent_ApplyConfiguredSettings, "ApplyConfiguredSettings" }, // 4261988782
		{ &Z_Construct_UFunction_UProceduralSwayComponent_ApplyDirectDamage, "ApplyDirectDamage" }, // 2123046567
		{ &Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsData, "ApplySettingsData" }, // 3795746505
		{ &Z_Construct_UFunction_UProceduralSwayComponent_ApplySettingsProfile, "ApplySettingsProfile" }, // 1767143817
		{ &Z_Construct_UFunction_UProceduralSwayComponent_GetHealthRatio, "GetHealthRatio" }, // 708279957
		{ &Z_Construct_UFunction_UProceduralSwayComponent_HandleAnyDamage, "HandleAnyDamage" }, // 2753779437
		{ &Z_Construct_UFunction_UProceduralSwayComponent_HandlePointDamage, "HandlePointDamage" }, // 3018992329
		{ &Z_Construct_UFunction_UProceduralSwayComponent_HandleRadialDamage, "HandleRadialDamage" }, // 3295796251
		{ &Z_Construct_UFunction_UProceduralSwayComponent_Heal, "Heal" }, // 1941228023
		{ &Z_Construct_UFunction_UProceduralSwayComponent_IsDead, "IsDead" }, // 1639420505
		{ &Z_Construct_UFunction_UProceduralSwayComponent_MakeSettingsSnapshot, "MakeSettingsSnapshot" }, // 2336121352
		{ &Z_Construct_UFunction_UProceduralSwayComponent_ResetSprings, "ResetSprings" }, // 543671659
		{ &Z_Construct_UFunction_UProceduralSwayComponent_RestoreFullHealth, "RestoreFullHealth" }, // 3900339560
		{ &Z_Construct_UFunction_UProceduralSwayComponent_Revive, "Revive" }, // 2623274162
		{ &Z_Construct_UFunction_UProceduralSwayComponent_SetSwayEnabled, "SetSwayEnabled" }, // 2098247250
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UProceduralSwayComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bUseProjectDefaults_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bUseProjectDefaults = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bUseProjectDefaults = { "bUseProjectDefaults", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bUseProjectDefaults_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bUseProjectDefaults_MetaData), NewProp_bUseProjectDefaults_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_SwayProfile = { "SwayProfile", nullptr, (EPropertyFlags)0x0114000000000005, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, SwayProfile), Z_Construct_UClass_UProceduralSwayProfile_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SwayProfile_MetaData), NewProp_SwayProfile_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bAutoApplySettingsOnBeginPlay_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bAutoApplySettingsOnBeginPlay = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bAutoApplySettingsOnBeginPlay = { "bAutoApplySettingsOnBeginPlay", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bAutoApplySettingsOnBeginPlay_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bAutoApplySettingsOnBeginPlay_MetaData), NewProp_bAutoApplySettingsOnBeginPlay_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_TargetComponent = { "TargetComponent", nullptr, (EPropertyFlags)0x011400000008000d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, TargetComponent), Z_Construct_UClass_USceneComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TargetComponent_MetaData), NewProp_TargetComponent_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableTranslationalSway_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bEnableTranslationalSway = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableTranslationalSway = { "bEnableTranslationalSway", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableTranslationalSway_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableTranslationalSway_MetaData), NewProp_bEnableTranslationalSway_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_TranslationSpring = { "TranslationSpring", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, TranslationSpring), Z_Construct_UScriptStruct_FSpringDamperState, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TranslationSpring_MetaData), NewProp_TranslationSpring_MetaData) }; // 966928724
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_TranslationForceScale = { "TranslationForceScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, TranslationForceScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TranslationForceScale_MetaData), NewProp_TranslationForceScale_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableRotationalTilt_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bEnableRotationalTilt = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableRotationalTilt = { "bEnableRotationalTilt", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableRotationalTilt_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableRotationalTilt_MetaData), NewProp_bEnableRotationalTilt_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RotationSpring = { "RotationSpring", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, RotationSpring), Z_Construct_UScriptStruct_FSpringDamperState, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RotationSpring_MetaData), NewProp_RotationSpring_MetaData) }; // 966928724
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RotationForceScale = { "RotationForceScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, RotationForceScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RotationForceScale_MetaData), NewProp_RotationForceScale_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableVerticalBob_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bEnableVerticalBob = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableVerticalBob = { "bEnableVerticalBob", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableVerticalBob_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableVerticalBob_MetaData), NewProp_bEnableVerticalBob_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobFrequency = { "BobFrequency", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, BobFrequency), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobFrequency_MetaData), NewProp_BobFrequency_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobAmplitude = { "BobAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, BobAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobAmplitude_MetaData), NewProp_BobAmplitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobHorizontalAmplitude = { "BobHorizontalAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, BobHorizontalAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobHorizontalAmplitude_MetaData), NewProp_BobHorizontalAmplitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobRollAmplitude = { "BobRollAmplitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, BobRollAmplitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobRollAmplitude_MetaData), NewProp_BobRollAmplitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobMaxSpeed = { "BobMaxSpeed", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, BobMaxSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BobMaxSpeed_MetaData), NewProp_BobMaxSpeed_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableLandingImpact_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bEnableLandingImpact = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableLandingImpact = { "bEnableLandingImpact", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableLandingImpact_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableLandingImpact_MetaData), NewProp_bEnableLandingImpact_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_LandingImpactScale = { "LandingImpactScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, LandingImpactScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LandingImpactScale_MetaData), NewProp_LandingImpactScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MaxHealth = { "MaxHealth", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, MaxHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxHealth_MetaData), NewProp_MaxHealth_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_StartingHealth = { "StartingHealth", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, StartingHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StartingHealth_MetaData), NewProp_StartingHealth_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_CurrentHealth = { "CurrentHealth", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, CurrentHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CurrentHealth_MetaData), NewProp_CurrentHealth_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_DamageInvulnerabilityWindow = { "DamageInvulnerabilityWindow", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, DamageInvulnerabilityWindow), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageInvulnerabilityWindow_MetaData), NewProp_DamageInvulnerabilityWindow_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bCanDie_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bCanDie = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bCanDie = { "bCanDie", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bCanDie_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bCanDie_MetaData), NewProp_bCanDie_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bAutoEnableOwnerDamage_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bAutoEnableOwnerDamage = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bAutoEnableOwnerDamage = { "bAutoEnableOwnerDamage", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bAutoEnableOwnerDamage_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bAutoEnableOwnerDamage_MetaData), NewProp_bAutoEnableOwnerDamage_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bDisableMovementOnDeath_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bDisableMovementOnDeath = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bDisableMovementOnDeath = { "bDisableMovementOnDeath", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bDisableMovementOnDeath_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bDisableMovementOnDeath_MetaData), NewProp_bDisableMovementOnDeath_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bDisableControllerInputOnDeath_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bDisableControllerInputOnDeath = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bDisableControllerInputOnDeath = { "bDisableControllerInputOnDeath", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bDisableControllerInputOnDeath_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bDisableControllerInputOnDeath_MetaData), NewProp_bDisableControllerInputOnDeath_MetaData) };
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_OnHealthChanged = { "OnHealthChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, OnHealthChanged), Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayHealthChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnHealthChanged_MetaData), NewProp_OnHealthChanged_MetaData) }; // 3272281794
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_OnDamaged = { "OnDamaged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, OnDamaged), Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDamaged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnDamaged_MetaData), NewProp_OnDamaged_MetaData) }; // 3490038737
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_OnDeath = { "OnDeath", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, OnDeath), Z_Construct_UDelegateFunction_ProceduralWeaponAnim_OnSwayDeath__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnDeath_MetaData), NewProp_OnDeath_MetaData) }; // 2933664395
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RecentHitBlendDuration = { "RecentHitBlendDuration", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, RecentHitBlendDuration), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecentHitBlendDuration_MetaData), NewProp_RecentHitBlendDuration_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_DamageTranslationImpulseScale = { "DamageTranslationImpulseScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, DamageTranslationImpulseScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageTranslationImpulseScale_MetaData), NewProp_DamageTranslationImpulseScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_DamageVerticalImpulseScale = { "DamageVerticalImpulseScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, DamageVerticalImpulseScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageVerticalImpulseScale_MetaData), NewProp_DamageVerticalImpulseScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_DamageRotationImpulseScale = { "DamageRotationImpulseScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, DamageRotationImpulseScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageRotationImpulseScale_MetaData), NewProp_DamageRotationImpulseScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MovementIntensityBonus = { "MovementIntensityBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, MovementIntensityBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementIntensityBonus_MetaData), NewProp_MovementIntensityBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MovementBobAmplitudeBonus = { "MovementBobAmplitudeBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, MovementBobAmplitudeBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementBobAmplitudeBonus_MetaData), NewProp_MovementBobAmplitudeBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MovementBobFrequencyBonus = { "MovementBobFrequencyBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, MovementBobFrequencyBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementBobFrequencyBonus_MetaData), NewProp_MovementBobFrequencyBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_AirborneIntensityBonus = { "AirborneIntensityBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, AirborneIntensityBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_AirborneIntensityBonus_MetaData), NewProp_AirborneIntensityBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_LowHealthIntensityBonus = { "LowHealthIntensityBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, LowHealthIntensityBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LowHealthIntensityBonus_MetaData), NewProp_LowHealthIntensityBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_LowHealthBobAmplitudeBonus = { "LowHealthBobAmplitudeBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, LowHealthBobAmplitudeBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LowHealthBobAmplitudeBonus_MetaData), NewProp_LowHealthBobAmplitudeBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RecentHitIntensityBonus = { "RecentHitIntensityBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, RecentHitIntensityBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecentHitIntensityBonus_MetaData), NewProp_RecentHitIntensityBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RecentHitBobFrequencyBonus = { "RecentHitBobFrequencyBonus", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, RecentHitBobFrequencyBonus), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecentHitBobFrequencyBonus_MetaData), NewProp_RecentHitBobFrequencyBonus_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MasterIntensity = { "MasterIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, MasterIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MasterIntensity_MetaData), NewProp_MasterIntensity_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BlendSpeed = { "BlendSpeed", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, BlendSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BlendSpeed_MetaData), NewProp_BlendSpeed_MetaData) };
void Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bShowDebugHUD_SetBit(void* Obj)
{
	((UProceduralSwayComponent*)Obj)->bShowDebugHUD = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bShowDebugHUD = { "bShowDebugHUD", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UProceduralSwayComponent), &Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bShowDebugHUD_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bShowDebugHUD_MetaData), NewProp_bShowDebugHUD_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_OwnerCharacter = { "OwnerCharacter", nullptr, (EPropertyFlags)0x0144000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UProceduralSwayComponent, OwnerCharacter), Z_Construct_UClass_ACharacter_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OwnerCharacter_MetaData), NewProp_OwnerCharacter_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UProceduralSwayComponent_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bUseProjectDefaults,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_SwayProfile,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bAutoApplySettingsOnBeginPlay,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_TargetComponent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableTranslationalSway,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_TranslationSpring,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_TranslationForceScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableRotationalTilt,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RotationSpring,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RotationForceScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableVerticalBob,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobFrequency,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobHorizontalAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobRollAmplitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BobMaxSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bEnableLandingImpact,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_LandingImpactScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MaxHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_StartingHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_CurrentHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_DamageInvulnerabilityWindow,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bCanDie,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bAutoEnableOwnerDamage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bDisableMovementOnDeath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bDisableControllerInputOnDeath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_OnHealthChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_OnDamaged,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_OnDeath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RecentHitBlendDuration,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_DamageTranslationImpulseScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_DamageVerticalImpulseScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_DamageRotationImpulseScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MovementIntensityBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MovementBobAmplitudeBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MovementBobFrequencyBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_AirborneIntensityBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_LowHealthIntensityBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_LowHealthBobAmplitudeBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RecentHitIntensityBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_RecentHitBobFrequencyBonus,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_MasterIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_BlendSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_bShowDebugHUD,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UProceduralSwayComponent_Statics::NewProp_OwnerCharacter,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralSwayComponent_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_UProceduralSwayComponent_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UActorComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralSwayComponent_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UProceduralSwayComponent_Statics::ClassParams = {
	&UProceduralSwayComponent::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UProceduralSwayComponent_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralSwayComponent_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UProceduralSwayComponent_Statics::Class_MetaDataParams), Z_Construct_UClass_UProceduralSwayComponent_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UProceduralSwayComponent()
{
	if (!Z_Registration_Info_UClass_UProceduralSwayComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UProceduralSwayComponent.OuterSingleton, Z_Construct_UClass_UProceduralSwayComponent_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UProceduralSwayComponent.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UClass* StaticClass<UProceduralSwayComponent>()
{
	return UProceduralSwayComponent::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(UProceduralSwayComponent);
UProceduralSwayComponent::~UProceduralSwayComponent() {}
// End Class UProceduralSwayComponent

// Begin Registration
struct Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UProceduralSwayComponent, UProceduralSwayComponent::StaticClass, TEXT("UProceduralSwayComponent"), &Z_Registration_Info_UClass_UProceduralSwayComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UProceduralSwayComponent), 2021464126U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_4285317199(TEXT("/Script/ProceduralWeaponAnim"),
	Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralSwayComponent_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
