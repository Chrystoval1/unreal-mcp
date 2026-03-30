#pragma once

#include "CoreMinimal.h"
#include "ProceduralDirectionalSwayTypes.generated.h"

UENUM(BlueprintType)
enum class EProceduralSwayInputSource : uint8
{
	Movement,
	Camera
};

UENUM(BlueprintType)
enum class EProceduralSwayMovementSourceMode : uint8
{
	ActorVelocity,
	CustomInput,
	EnhancedInputAction,
	CustomVelocity
};

UENUM(BlueprintType)
enum class EProceduralSwayMovementDirection : uint8
{
	ForwardBackward,
	LeftRight,
	UpDown
};

UENUM(BlueprintType)
enum class EProceduralSwayCameraDirection : uint8
{
	Pitch,
	Yaw,
	Roll
};

UENUM(BlueprintType)
enum class EProceduralSwayTransformType : uint8
{
	Location,
	Rotation
};

UENUM(BlueprintType)
enum class EProceduralSwayLocationDirection : uint8
{
	Forward,
	Right,
	Up
};

UENUM(BlueprintType)
enum class EProceduralSwayRotationDirection : uint8
{
	Pitch,
	Yaw,
	Roll
};

UENUM(BlueprintType)
enum class EProceduralSwayBlendMode : uint8
{
	Linear,
	EaseIn,
	EaseOut,
	EaseInOut,
	Sinusoidal
};

USTRUCT(BlueprintType)
struct PROCEDURALWEAPONANIM_API FProceduralDirectionalSway
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway")
	bool bEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway")
	FName Name = TEXT("NewDirectionalSway");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway")
	EProceduralSwayInputSource Source = EProceduralSwayInputSource::Camera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway",
		meta = (EditCondition = "Source == EProceduralSwayInputSource::Movement", EditConditionHides))
	EProceduralSwayMovementDirection MovementSourceDirection = EProceduralSwayMovementDirection::LeftRight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway",
		meta = (EditCondition = "Source == EProceduralSwayInputSource::Camera", EditConditionHides))
	EProceduralSwayCameraDirection CameraSourceDirection = EProceduralSwayCameraDirection::Yaw;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway")
	EProceduralSwayTransformType TransformType = EProceduralSwayTransformType::Rotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway",
		meta = (EditCondition = "TransformType == EProceduralSwayTransformType::Location", EditConditionHides))
	EProceduralSwayLocationDirection LocationDirection = EProceduralSwayLocationDirection::Right;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway",
		meta = (EditCondition = "TransformType == EProceduralSwayTransformType::Rotation", EditConditionHides))
	EProceduralSwayRotationDirection RotationDirection = EProceduralSwayRotationDirection::Roll;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway")
	bool bInvert = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "25.0"))
	float Magnitude = 4.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "5.0"))
	float Weight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "10.0"))
	float InputScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway",
		meta = (ClampMin = "0.01", UIMin = "0.01", UIMax = "30.0"))
	float BlendSpeed = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Directional Sway")
	EProceduralSwayBlendMode BlendMode = EProceduralSwayBlendMode::EaseOut;
};
