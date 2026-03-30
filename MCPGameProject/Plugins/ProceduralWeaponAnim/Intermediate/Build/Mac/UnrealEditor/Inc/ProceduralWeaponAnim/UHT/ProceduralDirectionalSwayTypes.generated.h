// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "ProceduralDirectionalSwayTypes.h"
#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
#ifdef PROCEDURALWEAPONANIM_ProceduralDirectionalSwayTypes_generated_h
#error "ProceduralDirectionalSwayTypes.generated.h already included, missing '#pragma once' in ProceduralDirectionalSwayTypes.h"
#endif
#define PROCEDURALWEAPONANIM_ProceduralDirectionalSwayTypes_generated_h

#define FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralDirectionalSwayTypes_h_74_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FProceduralDirectionalSway_Statics; \
	static class UScriptStruct* StaticStruct();


template<> PROCEDURALWEAPONANIM_API UScriptStruct* StaticStruct<struct FProceduralDirectionalSway>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_valentinozarrillo_free_projects_fab_assets_tools_unreal_mcp_MCPGameProject_Plugins_ProceduralWeaponAnim_Source_ProceduralWeaponAnim_Public_ProceduralDirectionalSwayTypes_h


#define FOREACH_ENUM_EPROCEDURALSWAYINPUTSOURCE(op) \
	op(EProceduralSwayInputSource::Movement) \
	op(EProceduralSwayInputSource::Camera) 

enum class EProceduralSwayInputSource : uint8;
template<> struct TIsUEnumClass<EProceduralSwayInputSource> { enum { Value = true }; };
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayInputSource>();

#define FOREACH_ENUM_EPROCEDURALSWAYMOVEMENTSOURCEMODE(op) \
	op(EProceduralSwayMovementSourceMode::ActorVelocity) \
	op(EProceduralSwayMovementSourceMode::CustomInput) \
	op(EProceduralSwayMovementSourceMode::EnhancedInputAction) \
	op(EProceduralSwayMovementSourceMode::CustomVelocity) 

enum class EProceduralSwayMovementSourceMode : uint8;
template<> struct TIsUEnumClass<EProceduralSwayMovementSourceMode> { enum { Value = true }; };
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayMovementSourceMode>();

#define FOREACH_ENUM_EPROCEDURALSWAYMOVEMENTDIRECTION(op) \
	op(EProceduralSwayMovementDirection::ForwardBackward) \
	op(EProceduralSwayMovementDirection::LeftRight) \
	op(EProceduralSwayMovementDirection::UpDown) 

enum class EProceduralSwayMovementDirection : uint8;
template<> struct TIsUEnumClass<EProceduralSwayMovementDirection> { enum { Value = true }; };
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayMovementDirection>();

#define FOREACH_ENUM_EPROCEDURALSWAYCAMERADIRECTION(op) \
	op(EProceduralSwayCameraDirection::Pitch) \
	op(EProceduralSwayCameraDirection::Yaw) \
	op(EProceduralSwayCameraDirection::Roll) 

enum class EProceduralSwayCameraDirection : uint8;
template<> struct TIsUEnumClass<EProceduralSwayCameraDirection> { enum { Value = true }; };
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayCameraDirection>();

#define FOREACH_ENUM_EPROCEDURALSWAYTRANSFORMTYPE(op) \
	op(EProceduralSwayTransformType::Location) \
	op(EProceduralSwayTransformType::Rotation) 

enum class EProceduralSwayTransformType : uint8;
template<> struct TIsUEnumClass<EProceduralSwayTransformType> { enum { Value = true }; };
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayTransformType>();

#define FOREACH_ENUM_EPROCEDURALSWAYLOCATIONDIRECTION(op) \
	op(EProceduralSwayLocationDirection::Forward) \
	op(EProceduralSwayLocationDirection::Right) \
	op(EProceduralSwayLocationDirection::Up) 

enum class EProceduralSwayLocationDirection : uint8;
template<> struct TIsUEnumClass<EProceduralSwayLocationDirection> { enum { Value = true }; };
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayLocationDirection>();

#define FOREACH_ENUM_EPROCEDURALSWAYROTATIONDIRECTION(op) \
	op(EProceduralSwayRotationDirection::Pitch) \
	op(EProceduralSwayRotationDirection::Yaw) \
	op(EProceduralSwayRotationDirection::Roll) 

enum class EProceduralSwayRotationDirection : uint8;
template<> struct TIsUEnumClass<EProceduralSwayRotationDirection> { enum { Value = true }; };
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayRotationDirection>();

#define FOREACH_ENUM_EPROCEDURALSWAYBLENDMODE(op) \
	op(EProceduralSwayBlendMode::Linear) \
	op(EProceduralSwayBlendMode::EaseIn) \
	op(EProceduralSwayBlendMode::EaseOut) \
	op(EProceduralSwayBlendMode::EaseInOut) \
	op(EProceduralSwayBlendMode::Sinusoidal) 

enum class EProceduralSwayBlendMode : uint8;
template<> struct TIsUEnumClass<EProceduralSwayBlendMode> { enum { Value = true }; };
template<> PROCEDURALWEAPONANIM_API UEnum* StaticEnum<EProceduralSwayBlendMode>();

PRAGMA_ENABLE_DEPRECATION_WARNINGS
