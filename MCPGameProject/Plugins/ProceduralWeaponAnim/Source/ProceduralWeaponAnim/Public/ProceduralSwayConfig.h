#pragma once

#include "CoreMinimal.h"
#include "ProceduralDirectionalSwayTypes.h"
#include "SpringDamperState.h"
#include "ProceduralSwayConfig.generated.h"

USTRUCT(BlueprintType)
struct PROCEDURALWEAPONANIM_API FProceduralSwaySpringSettings
{
	GENERATED_BODY()

	FProceduralSwaySpringSettings() = default;

	FProceduralSwaySpringSettings(
		float InStiffness,
		float InDamping,
		float InMass,
		float InMaxDisplacement)
		: Stiffness(InStiffness)
		, Damping(InDamping)
		, Mass(InMass)
		, MaxDisplacement(InMaxDisplacement)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spring", meta = (ClampMin = "0"))
	float Stiffness = 45.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spring", meta = (ClampMin = "0"))
	float Damping = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spring", meta = (ClampMin = "0.01"))
	float Mass = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spring", meta = (ClampMin = "0"))
	float MaxDisplacement = 10.0f;

	void ApplyTo(FSpringDamperState& SpringState, bool bResetState) const
	{
		SpringState.Stiffness = Stiffness;
		SpringState.Damping = Damping;
		SpringState.Mass = Mass;
		SpringState.MaxDisplacement = MaxDisplacement;

		if (bResetState)
		{
			SpringState.Reset();
		}
	}

	static FProceduralSwaySpringSettings FromState(const FSpringDamperState& SpringState)
	{
		FProceduralSwaySpringSettings Result;
		Result.Stiffness = SpringState.Stiffness;
		Result.Damping = SpringState.Damping;
		Result.Mass = SpringState.Mass;
		Result.MaxDisplacement = SpringState.MaxDisplacement;
		return Result;
	}
};

USTRUCT(BlueprintType)
struct PROCEDURALWEAPONANIM_API FProceduralSwayConfig
{
	GENERATED_BODY()

	FProceduralSwayConfig()
		: TranslationSpring(45.0f, 8.0f, 1.5f, 10.0f)
		, RotationSpring(35.0f, 6.0f, 1.2f, 12.0f)
		, LandingCameraTiltSpring(55.0f, 12.0f, 1.0f, 4.0f)
	{
		FProceduralDirectionalSway LookYawRoll;
		LookYawRoll.Name = TEXT("LookYawRoll");
		LookYawRoll.Source = EProceduralSwayInputSource::Camera;
		LookYawRoll.CameraSourceDirection = EProceduralSwayCameraDirection::Yaw;
		LookYawRoll.TransformType = EProceduralSwayTransformType::Rotation;
		LookYawRoll.RotationDirection = EProceduralSwayRotationDirection::Roll;
		LookYawRoll.bInvert = true;
		LookYawRoll.Magnitude = 2.75f;
		LookYawRoll.BlendSpeed = 10.0f;
		LookYawRoll.BlendMode = EProceduralSwayBlendMode::EaseOut;

		FProceduralDirectionalSway LookPitch;
		LookPitch.Name = TEXT("LookPitch");
		LookPitch.Source = EProceduralSwayInputSource::Camera;
		LookPitch.CameraSourceDirection = EProceduralSwayCameraDirection::Pitch;
		LookPitch.TransformType = EProceduralSwayTransformType::Rotation;
		LookPitch.RotationDirection = EProceduralSwayRotationDirection::Pitch;
		LookPitch.bInvert = true;
		LookPitch.Magnitude = 1.75f;
		LookPitch.BlendSpeed = 9.0f;
		LookPitch.BlendMode = EProceduralSwayBlendMode::EaseOut;

		FProceduralDirectionalSway MoveForwardLag;
		MoveForwardLag.Name = TEXT("MoveForwardLag");
		MoveForwardLag.Source = EProceduralSwayInputSource::Movement;
		MoveForwardLag.MovementSourceDirection = EProceduralSwayMovementDirection::ForwardBackward;
		MoveForwardLag.TransformType = EProceduralSwayTransformType::Location;
		MoveForwardLag.LocationDirection = EProceduralSwayLocationDirection::Forward;
		MoveForwardLag.bInvert = true;
		MoveForwardLag.Magnitude = 1.2f;
		MoveForwardLag.BlendSpeed = 7.0f;
		MoveForwardLag.BlendMode = EProceduralSwayBlendMode::EaseInOut;

		FProceduralDirectionalSway StrafeShift;
		StrafeShift.Name = TEXT("StrafeShift");
		StrafeShift.Source = EProceduralSwayInputSource::Movement;
		StrafeShift.MovementSourceDirection = EProceduralSwayMovementDirection::LeftRight;
		StrafeShift.TransformType = EProceduralSwayTransformType::Location;
		StrafeShift.LocationDirection = EProceduralSwayLocationDirection::Right;
		StrafeShift.bInvert = true;
		StrafeShift.Magnitude = 1.6f;
		StrafeShift.BlendSpeed = 7.5f;
		StrafeShift.BlendMode = EProceduralSwayBlendMode::EaseInOut;

		FProceduralDirectionalSway StrafeRoll;
		StrafeRoll.Name = TEXT("StrafeRoll");
		StrafeRoll.Source = EProceduralSwayInputSource::Movement;
		StrafeRoll.MovementSourceDirection = EProceduralSwayMovementDirection::LeftRight;
		StrafeRoll.TransformType = EProceduralSwayTransformType::Rotation;
		StrafeRoll.RotationDirection = EProceduralSwayRotationDirection::Roll;
		StrafeRoll.bInvert = true;
		StrafeRoll.Magnitude = 2.2f;
		StrafeRoll.BlendSpeed = 8.5f;
		StrafeRoll.BlendMode = EProceduralSwayBlendMode::EaseOut;

		DirectionalSways = {
			LookYawRoll,
			LookPitch,
			MoveForwardLag,
			StrafeShift,
			StrafeRoll
		};
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Translation")
	bool bEnableTranslationalSway = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Translation")
	FProceduralSwaySpringSettings TranslationSpring;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Translation",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "1"))
	float TranslationForceScale = 0.06f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Rotation")
	bool bEnableRotationalTilt = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Rotation")
	FProceduralSwaySpringSettings RotationSpring;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Rotation",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "5"))
	float RotationForceScale = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Rotation")
	bool bEnableAirborneForwardTilt = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Rotation",
		meta = (UIMin = "-10", UIMax = "10"))
	float AirborneForwardTiltAngle = 1.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Rotation",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "30.0"))
	float AirborneForwardTiltBlendSpeed = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Bob")
	bool bEnableVerticalBob = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Bob",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "15"))
	float BobFrequency = 6.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Bob",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "5"))
	float BobAmplitude = 1.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Bob",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "3"))
	float BobHorizontalAmplitude = 0.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Bob",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "8"))
	float BobRollAmplitude = 1.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Bob",
		meta = (ClampMin = "1", UIMin = "1", UIMax = "1200"))
	float BobMaxSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Camera")
	bool bEnableCameraHeadBob = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Camera",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "5"))
	float CameraBobVerticalAmplitude = 0.75f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Camera",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "5"))
	float CameraBobHorizontalAmplitude = 0.30f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Camera",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "3"))
	float CameraBobForwardAmplitude = 0.10f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Camera")
	bool bEnableCameraLookTilt = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Camera",
		meta = (UIMin = "-5.0", UIMax = "5.0"))
	float CameraLookTiltAngle = 0.65f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Camera",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "30.0"))
	float CameraLookTiltBlendSpeed = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Collision")
	bool bEnableSurfaceAvoidance = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Collision",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "200.0"))
	float SurfaceAvoidanceDistance = 85.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Collision",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "50.0"))
	float SurfaceAvoidanceRadius = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Collision")
	FVector SurfaceAvoidanceLocationOffset = FVector(-8.0f, 0.0f, 10.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Collision")
	FRotator SurfaceAvoidanceRotationOffset = FRotator(-14.0f, 0.0f, 2.5f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Collision",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "30.0"))
	float SurfaceAvoidanceBlendSpeed = 12.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement Source")
	EProceduralSwayMovementSourceMode MovementSourceMode = EProceduralSwayMovementSourceMode::ActorVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement Source",
		meta = (ClampMin = "1.0", UIMin = "1.0", UIMax = "2400.0"))
	float MovementVelocityNormalization = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement Source",
		meta = (ClampMin = "1.0", UIMin = "1.0", UIMax = "720.0"))
	float CameraRotationNormalization = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Directional",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "5.0"))
	float DirectionalSwayWeight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Directional")
	TArray<FProceduralDirectionalSway> DirectionalSways;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Directions")
	bool bOverrideRelativeDirections = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Directions",
		meta = (EditCondition = "bOverrideRelativeDirections", EditConditionHides))
	FVector OverrideForwardDirection = FVector::ForwardVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Directions",
		meta = (EditCondition = "bOverrideRelativeDirections", EditConditionHides))
	FVector OverrideRightDirection = FVector::RightVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Directions",
		meta = (EditCondition = "bOverrideRelativeDirections", EditConditionHides))
	FVector OverrideUpDirection = FVector::UpVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing")
	bool bEnableLandingImpact = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "1"))
	float LandingImpactScale = 0.12f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing")
	bool bEnableLandingCameraTilt = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing")
	FProceduralSwaySpringSettings LandingCameraTiltSpring;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "0.1"))
	float LandingCameraPitchScale = 0.010f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "0.05"))
	float LandingCameraRollScale = 0.004f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing")
	bool bEnableLandingCameraShake = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "1.0"))
	float LandingCameraShakeDuration = 0.16f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "60.0"))
	float LandingCameraShakeFrequency = 24.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "0.05"))
	float LandingCameraShakeImpactScale = 0.008f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing")
	FVector LandingCameraShakeLocationAmplitude = FVector(0.18f, 0.05f, 0.28f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Landing")
	FRotator LandingCameraShakeRotationAmplitude = FRotator(0.35f, 0.0f, 0.55f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Vitals",
		meta = (ClampMin = "1.0"))
	float MaxHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Vitals",
		meta = (ClampMin = "0.0"))
	float StartingHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Vitals",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float DamageInvulnerabilityWindow = 0.18f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Vitals")
	bool bCanDie = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Vitals")
	bool bAutoEnableOwnerDamage = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Death")
	bool bDisableMovementOnDeath = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Death")
	bool bDisableControllerInputOnDeath = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Hits",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float RecentHitBlendDuration = 0.45f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Hits",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "10.0"))
	float DamageTranslationImpulseScale = 2.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Hits",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "10.0"))
	float DamageVerticalImpulseScale = 1.25f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Hits",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "10.0"))
	float DamageRotationImpulseScale = 1.45f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float MovementIntensityBonus = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float MovementBobAmplitudeBonus = 0.55f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float MovementBobFrequencyBonus = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float AirborneIntensityBonus = 0.15f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Stress",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float LowHealthIntensityBonus = 0.45f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Stress",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float LowHealthBobAmplitudeBonus = 0.22f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Stress",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float RecentHitIntensityBonus = 0.65f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Stress",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "2.0"))
	float RecentHitBobFrequencyBonus = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway",
		meta = (ClampMin = "0", ClampMax = "10", UIMin = "0", UIMax = "10"))
	float MasterIntensity = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "20"))
	float BlendSpeed = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Debug")
	bool bShowDebugHUD = false;
};
