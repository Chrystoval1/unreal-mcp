// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "ProceduralWeaponAnim/Public/ProceduralDirectionalSwayTypes.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeProceduralDirectionalSwayTypes() {}

// Begin Cross Module References
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode();
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection();
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource();
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection();
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection();
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode();
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection();
PROCEDURALWEAPONANIM_API UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType();
PROCEDURALWEAPONANIM_API UScriptStruct* Z_Construct_UScriptStruct_FProceduralDirectionalSway();
UPackage* Z_Construct_UPackage__Script_ProceduralWeaponAnim();
// End Cross Module References

// Begin Enum EProceduralSwayInputSource
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EProceduralSwayInputSource;
static UEnum* EProceduralSwayInputSource_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayInputSource.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EProceduralSwayInputSource.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("EProceduralSwayInputSource"));
	}
	return Z_Registration_Info_UEnum_EProceduralSwayInputSource.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayInputSource>()
{
	return EProceduralSwayInputSource_StaticEnum();
}
struct Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "Camera.Name", "EProceduralSwayInputSource::Camera" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "Movement.Name", "EProceduralSwayInputSource::Movement" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EProceduralSwayInputSource::Movement", (int64)EProceduralSwayInputSource::Movement },
		{ "EProceduralSwayInputSource::Camera", (int64)EProceduralSwayInputSource::Camera },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	"EProceduralSwayInputSource",
	"EProceduralSwayInputSource",
	Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource_Statics::Enum_MetaDataParams), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayInputSource.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EProceduralSwayInputSource.InnerSingleton, Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EProceduralSwayInputSource.InnerSingleton;
}
// End Enum EProceduralSwayInputSource

// Begin Enum EProceduralSwayMovementSourceMode
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EProceduralSwayMovementSourceMode;
static UEnum* EProceduralSwayMovementSourceMode_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayMovementSourceMode.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EProceduralSwayMovementSourceMode.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("EProceduralSwayMovementSourceMode"));
	}
	return Z_Registration_Info_UEnum_EProceduralSwayMovementSourceMode.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayMovementSourceMode>()
{
	return EProceduralSwayMovementSourceMode_StaticEnum();
}
struct Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "ActorVelocity.Name", "EProceduralSwayMovementSourceMode::ActorVelocity" },
		{ "BlueprintType", "true" },
		{ "CustomInput.Name", "EProceduralSwayMovementSourceMode::CustomInput" },
		{ "CustomVelocity.Name", "EProceduralSwayMovementSourceMode::CustomVelocity" },
		{ "EnhancedInputAction.Name", "EProceduralSwayMovementSourceMode::EnhancedInputAction" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EProceduralSwayMovementSourceMode::ActorVelocity", (int64)EProceduralSwayMovementSourceMode::ActorVelocity },
		{ "EProceduralSwayMovementSourceMode::CustomInput", (int64)EProceduralSwayMovementSourceMode::CustomInput },
		{ "EProceduralSwayMovementSourceMode::EnhancedInputAction", (int64)EProceduralSwayMovementSourceMode::EnhancedInputAction },
		{ "EProceduralSwayMovementSourceMode::CustomVelocity", (int64)EProceduralSwayMovementSourceMode::CustomVelocity },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	"EProceduralSwayMovementSourceMode",
	"EProceduralSwayMovementSourceMode",
	Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode_Statics::Enum_MetaDataParams), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayMovementSourceMode.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EProceduralSwayMovementSourceMode.InnerSingleton, Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementSourceMode_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EProceduralSwayMovementSourceMode.InnerSingleton;
}
// End Enum EProceduralSwayMovementSourceMode

// Begin Enum EProceduralSwayMovementDirection
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EProceduralSwayMovementDirection;
static UEnum* EProceduralSwayMovementDirection_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayMovementDirection.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EProceduralSwayMovementDirection.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("EProceduralSwayMovementDirection"));
	}
	return Z_Registration_Info_UEnum_EProceduralSwayMovementDirection.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayMovementDirection>()
{
	return EProceduralSwayMovementDirection_StaticEnum();
}
struct Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ForwardBackward.Name", "EProceduralSwayMovementDirection::ForwardBackward" },
		{ "LeftRight.Name", "EProceduralSwayMovementDirection::LeftRight" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "UpDown.Name", "EProceduralSwayMovementDirection::UpDown" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EProceduralSwayMovementDirection::ForwardBackward", (int64)EProceduralSwayMovementDirection::ForwardBackward },
		{ "EProceduralSwayMovementDirection::LeftRight", (int64)EProceduralSwayMovementDirection::LeftRight },
		{ "EProceduralSwayMovementDirection::UpDown", (int64)EProceduralSwayMovementDirection::UpDown },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	"EProceduralSwayMovementDirection",
	"EProceduralSwayMovementDirection",
	Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection_Statics::Enum_MetaDataParams), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayMovementDirection.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EProceduralSwayMovementDirection.InnerSingleton, Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EProceduralSwayMovementDirection.InnerSingleton;
}
// End Enum EProceduralSwayMovementDirection

// Begin Enum EProceduralSwayCameraDirection
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EProceduralSwayCameraDirection;
static UEnum* EProceduralSwayCameraDirection_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayCameraDirection.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EProceduralSwayCameraDirection.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("EProceduralSwayCameraDirection"));
	}
	return Z_Registration_Info_UEnum_EProceduralSwayCameraDirection.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayCameraDirection>()
{
	return EProceduralSwayCameraDirection_StaticEnum();
}
struct Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "Pitch.Name", "EProceduralSwayCameraDirection::Pitch" },
		{ "Roll.Name", "EProceduralSwayCameraDirection::Roll" },
		{ "Yaw.Name", "EProceduralSwayCameraDirection::Yaw" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EProceduralSwayCameraDirection::Pitch", (int64)EProceduralSwayCameraDirection::Pitch },
		{ "EProceduralSwayCameraDirection::Yaw", (int64)EProceduralSwayCameraDirection::Yaw },
		{ "EProceduralSwayCameraDirection::Roll", (int64)EProceduralSwayCameraDirection::Roll },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	"EProceduralSwayCameraDirection",
	"EProceduralSwayCameraDirection",
	Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection_Statics::Enum_MetaDataParams), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayCameraDirection.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EProceduralSwayCameraDirection.InnerSingleton, Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EProceduralSwayCameraDirection.InnerSingleton;
}
// End Enum EProceduralSwayCameraDirection

// Begin Enum EProceduralSwayTransformType
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EProceduralSwayTransformType;
static UEnum* EProceduralSwayTransformType_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayTransformType.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EProceduralSwayTransformType.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("EProceduralSwayTransformType"));
	}
	return Z_Registration_Info_UEnum_EProceduralSwayTransformType.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayTransformType>()
{
	return EProceduralSwayTransformType_StaticEnum();
}
struct Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "Location.Name", "EProceduralSwayTransformType::Location" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "Rotation.Name", "EProceduralSwayTransformType::Rotation" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EProceduralSwayTransformType::Location", (int64)EProceduralSwayTransformType::Location },
		{ "EProceduralSwayTransformType::Rotation", (int64)EProceduralSwayTransformType::Rotation },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	"EProceduralSwayTransformType",
	"EProceduralSwayTransformType",
	Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType_Statics::Enum_MetaDataParams), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayTransformType.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EProceduralSwayTransformType.InnerSingleton, Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EProceduralSwayTransformType.InnerSingleton;
}
// End Enum EProceduralSwayTransformType

// Begin Enum EProceduralSwayLocationDirection
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EProceduralSwayLocationDirection;
static UEnum* EProceduralSwayLocationDirection_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayLocationDirection.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EProceduralSwayLocationDirection.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("EProceduralSwayLocationDirection"));
	}
	return Z_Registration_Info_UEnum_EProceduralSwayLocationDirection.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayLocationDirection>()
{
	return EProceduralSwayLocationDirection_StaticEnum();
}
struct Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "Forward.Name", "EProceduralSwayLocationDirection::Forward" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "Right.Name", "EProceduralSwayLocationDirection::Right" },
		{ "Up.Name", "EProceduralSwayLocationDirection::Up" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EProceduralSwayLocationDirection::Forward", (int64)EProceduralSwayLocationDirection::Forward },
		{ "EProceduralSwayLocationDirection::Right", (int64)EProceduralSwayLocationDirection::Right },
		{ "EProceduralSwayLocationDirection::Up", (int64)EProceduralSwayLocationDirection::Up },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	"EProceduralSwayLocationDirection",
	"EProceduralSwayLocationDirection",
	Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection_Statics::Enum_MetaDataParams), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayLocationDirection.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EProceduralSwayLocationDirection.InnerSingleton, Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EProceduralSwayLocationDirection.InnerSingleton;
}
// End Enum EProceduralSwayLocationDirection

// Begin Enum EProceduralSwayRotationDirection
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EProceduralSwayRotationDirection;
static UEnum* EProceduralSwayRotationDirection_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayRotationDirection.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EProceduralSwayRotationDirection.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("EProceduralSwayRotationDirection"));
	}
	return Z_Registration_Info_UEnum_EProceduralSwayRotationDirection.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayRotationDirection>()
{
	return EProceduralSwayRotationDirection_StaticEnum();
}
struct Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "Pitch.Name", "EProceduralSwayRotationDirection::Pitch" },
		{ "Roll.Name", "EProceduralSwayRotationDirection::Roll" },
		{ "Yaw.Name", "EProceduralSwayRotationDirection::Yaw" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EProceduralSwayRotationDirection::Pitch", (int64)EProceduralSwayRotationDirection::Pitch },
		{ "EProceduralSwayRotationDirection::Yaw", (int64)EProceduralSwayRotationDirection::Yaw },
		{ "EProceduralSwayRotationDirection::Roll", (int64)EProceduralSwayRotationDirection::Roll },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	"EProceduralSwayRotationDirection",
	"EProceduralSwayRotationDirection",
	Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection_Statics::Enum_MetaDataParams), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayRotationDirection.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EProceduralSwayRotationDirection.InnerSingleton, Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EProceduralSwayRotationDirection.InnerSingleton;
}
// End Enum EProceduralSwayRotationDirection

// Begin Enum EProceduralSwayBlendMode
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EProceduralSwayBlendMode;
static UEnum* EProceduralSwayBlendMode_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayBlendMode.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EProceduralSwayBlendMode.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("EProceduralSwayBlendMode"));
	}
	return Z_Registration_Info_UEnum_EProceduralSwayBlendMode.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayBlendMode>()
{
	return EProceduralSwayBlendMode_StaticEnum();
}
struct Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "EaseIn.Name", "EProceduralSwayBlendMode::EaseIn" },
		{ "EaseInOut.Name", "EProceduralSwayBlendMode::EaseInOut" },
		{ "EaseOut.Name", "EProceduralSwayBlendMode::EaseOut" },
		{ "Linear.Name", "EProceduralSwayBlendMode::Linear" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "Sinusoidal.Name", "EProceduralSwayBlendMode::Sinusoidal" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EProceduralSwayBlendMode::Linear", (int64)EProceduralSwayBlendMode::Linear },
		{ "EProceduralSwayBlendMode::EaseIn", (int64)EProceduralSwayBlendMode::EaseIn },
		{ "EProceduralSwayBlendMode::EaseOut", (int64)EProceduralSwayBlendMode::EaseOut },
		{ "EProceduralSwayBlendMode::EaseInOut", (int64)EProceduralSwayBlendMode::EaseInOut },
		{ "EProceduralSwayBlendMode::Sinusoidal", (int64)EProceduralSwayBlendMode::Sinusoidal },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	"EProceduralSwayBlendMode",
	"EProceduralSwayBlendMode",
	Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode_Statics::Enum_MetaDataParams), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode()
{
	if (!Z_Registration_Info_UEnum_EProceduralSwayBlendMode.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EProceduralSwayBlendMode.InnerSingleton, Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EProceduralSwayBlendMode.InnerSingleton;
}
// End Enum EProceduralSwayBlendMode

// Begin ScriptStruct FProceduralDirectionalSway
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_ProceduralDirectionalSway;
class UScriptStruct* FProceduralDirectionalSway::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_ProceduralDirectionalSway.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_ProceduralDirectionalSway.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FProceduralDirectionalSway, (UObject*)Z_Construct_UPackage__Script_ProceduralWeaponAnim(), TEXT("ProceduralDirectionalSway"));
	}
	return Z_Registration_Info_UScriptStruct_ProceduralDirectionalSway.OuterSingleton;
}
template<> PROCEDURALWEAPONANIM_API UScriptStruct* StaticStruct<FProceduralDirectionalSway>()
{
	return FProceduralDirectionalSway::StaticStruct();
}
struct Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnabled_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Name_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Source_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MovementSourceDirection_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "EditCondition", "Source == EProceduralSwayInputSource::Movement" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CameraSourceDirection_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "EditCondition", "Source == EProceduralSwayInputSource::Camera" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TransformType_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LocationDirection_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "EditCondition", "TransformType == EProceduralSwayTransformType::Location" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RotationDirection_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "EditCondition", "TransformType == EProceduralSwayTransformType::Rotation" },
		{ "EditConditionHides", "" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bInvert_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Magnitude_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "UIMax", "25.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Weight_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "UIMax", "5.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InputScale_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ClampMin", "0.0" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "UIMax", "10.0" },
		{ "UIMin", "0.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BlendSpeed_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ClampMin", "0.01" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
		{ "UIMax", "30.0" },
		{ "UIMin", "0.01" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BlendMode_MetaData[] = {
		{ "Category", "Directional Sway" },
		{ "ModuleRelativePath", "Public/ProceduralDirectionalSwayTypes.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bEnabled_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnabled;
	static const UECodeGen_Private::FNamePropertyParams NewProp_Name;
	static const UECodeGen_Private::FBytePropertyParams NewProp_Source_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_Source;
	static const UECodeGen_Private::FBytePropertyParams NewProp_MovementSourceDirection_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_MovementSourceDirection;
	static const UECodeGen_Private::FBytePropertyParams NewProp_CameraSourceDirection_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_CameraSourceDirection;
	static const UECodeGen_Private::FBytePropertyParams NewProp_TransformType_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_TransformType;
	static const UECodeGen_Private::FBytePropertyParams NewProp_LocationDirection_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_LocationDirection;
	static const UECodeGen_Private::FBytePropertyParams NewProp_RotationDirection_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_RotationDirection;
	static void NewProp_bInvert_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bInvert;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Magnitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Weight;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_InputScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BlendSpeed;
	static const UECodeGen_Private::FBytePropertyParams NewProp_BlendMode_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_BlendMode;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FProceduralDirectionalSway>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
void Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_bEnabled_SetBit(void* Obj)
{
	((FProceduralDirectionalSway*)Obj)->bEnabled = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_bEnabled = { "bEnabled", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralDirectionalSway), &Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_bEnabled_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnabled_MetaData), NewProp_bEnabled_MetaData) };
const UECodeGen_Private::FNamePropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Name = { "Name", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Name, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, Name), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Name_MetaData), NewProp_Name_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Source_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Source = { "Source", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, Source), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayInputSource, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Source_MetaData), NewProp_Source_MetaData) }; // 539260553
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_MovementSourceDirection_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_MovementSourceDirection = { "MovementSourceDirection", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, MovementSourceDirection), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayMovementDirection, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MovementSourceDirection_MetaData), NewProp_MovementSourceDirection_MetaData) }; // 766390297
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_CameraSourceDirection_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_CameraSourceDirection = { "CameraSourceDirection", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, CameraSourceDirection), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayCameraDirection, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CameraSourceDirection_MetaData), NewProp_CameraSourceDirection_MetaData) }; // 3072462279
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_TransformType_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_TransformType = { "TransformType", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, TransformType), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayTransformType, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TransformType_MetaData), NewProp_TransformType_MetaData) }; // 1669995117
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_LocationDirection_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_LocationDirection = { "LocationDirection", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, LocationDirection), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayLocationDirection, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LocationDirection_MetaData), NewProp_LocationDirection_MetaData) }; // 3212302692
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_RotationDirection_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_RotationDirection = { "RotationDirection", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, RotationDirection), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayRotationDirection, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RotationDirection_MetaData), NewProp_RotationDirection_MetaData) }; // 1626766130
void Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_bInvert_SetBit(void* Obj)
{
	((FProceduralDirectionalSway*)Obj)->bInvert = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_bInvert = { "bInvert", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FProceduralDirectionalSway), &Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_bInvert_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bInvert_MetaData), NewProp_bInvert_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Magnitude = { "Magnitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, Magnitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Magnitude_MetaData), NewProp_Magnitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Weight = { "Weight", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, Weight), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Weight_MetaData), NewProp_Weight_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_InputScale = { "InputScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, InputScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InputScale_MetaData), NewProp_InputScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_BlendSpeed = { "BlendSpeed", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, BlendSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BlendSpeed_MetaData), NewProp_BlendSpeed_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_BlendMode_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_BlendMode = { "BlendMode", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FProceduralDirectionalSway, BlendMode), Z_Construct_UEnum_ProceduralWeaponAnim_EProceduralSwayBlendMode, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BlendMode_MetaData), NewProp_BlendMode_MetaData) }; // 451134045
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_bEnabled,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Name,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Source_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Source,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_MovementSourceDirection_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_MovementSourceDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_CameraSourceDirection_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_CameraSourceDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_TransformType_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_TransformType,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_LocationDirection_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_LocationDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_RotationDirection_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_RotationDirection,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_bInvert,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Magnitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_Weight,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_InputScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_BlendSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_BlendMode_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewProp_BlendMode,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_ProceduralWeaponAnim,
	nullptr,
	&NewStructOps,
	"ProceduralDirectionalSway",
	Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::PropPointers),
	sizeof(FProceduralDirectionalSway),
	alignof(FProceduralDirectionalSway),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000201),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FProceduralDirectionalSway()
{
	if (!Z_Registration_Info_UScriptStruct_ProceduralDirectionalSway.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_ProceduralDirectionalSway.InnerSingleton, Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_ProceduralDirectionalSway.InnerSingleton;
}
// End ScriptStruct FProceduralDirectionalSway

// Begin Registration
struct Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralDirectionalSwayTypes_h_Statics
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ EProceduralSwayInputSource_StaticEnum, TEXT("EProceduralSwayInputSource"), &Z_Registration_Info_UEnum_EProceduralSwayInputSource, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 539260553U) },
		{ EProceduralSwayMovementSourceMode_StaticEnum, TEXT("EProceduralSwayMovementSourceMode"), &Z_Registration_Info_UEnum_EProceduralSwayMovementSourceMode, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 705515868U) },
		{ EProceduralSwayMovementDirection_StaticEnum, TEXT("EProceduralSwayMovementDirection"), &Z_Registration_Info_UEnum_EProceduralSwayMovementDirection, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 766390297U) },
		{ EProceduralSwayCameraDirection_StaticEnum, TEXT("EProceduralSwayCameraDirection"), &Z_Registration_Info_UEnum_EProceduralSwayCameraDirection, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 3072462279U) },
		{ EProceduralSwayTransformType_StaticEnum, TEXT("EProceduralSwayTransformType"), &Z_Registration_Info_UEnum_EProceduralSwayTransformType, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 1669995117U) },
		{ EProceduralSwayLocationDirection_StaticEnum, TEXT("EProceduralSwayLocationDirection"), &Z_Registration_Info_UEnum_EProceduralSwayLocationDirection, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 3212302692U) },
		{ EProceduralSwayRotationDirection_StaticEnum, TEXT("EProceduralSwayRotationDirection"), &Z_Registration_Info_UEnum_EProceduralSwayRotationDirection, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 1626766130U) },
		{ EProceduralSwayBlendMode_StaticEnum, TEXT("EProceduralSwayBlendMode"), &Z_Registration_Info_UEnum_EProceduralSwayBlendMode, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 451134045U) },
	};
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ FProceduralDirectionalSway::StaticStruct, Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics::NewStructOps, TEXT("ProceduralDirectionalSway"), &Z_Registration_Info_UScriptStruct_ProceduralDirectionalSway, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FProceduralDirectionalSway), 4055397023U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralDirectionalSwayTypes_h_4262415904(TEXT("/Script/ProceduralWeaponAnim"),
	nullptr, 0,
	Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralDirectionalSwayTypes_h_Statics::ScriptStructInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralDirectionalSwayTypes_h_Statics::ScriptStructInfo),
	Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralDirectionalSwayTypes_h_Statics::EnumInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralDirectionalSwayTypes_h_Statics::EnumInfo));
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
