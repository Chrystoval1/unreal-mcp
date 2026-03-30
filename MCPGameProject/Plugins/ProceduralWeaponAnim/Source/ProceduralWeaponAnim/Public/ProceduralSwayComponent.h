#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProceduralSwayConfig.h"
#include "SpringDamperState.h"
#include "ProceduralSwayComponent.generated.h"

class USceneComponent;
class UCameraComponent;
class UInputAction;
class ACharacter;
class AActor;
class AController;
class UDamageType;
class UPrimitiveComponent;
struct FHitResult;
class UProceduralSwayComponent;
class UProceduralSwayProfile;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(
	FOnSwayHealthChanged,
	UProceduralSwayComponent*, Component,
	float, NewHealth,
	float, MaxHealth,
	float, Delta);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(
	FOnSwayDamaged,
	UProceduralSwayComponent*, Component,
	float, Damage,
	FVector, WorldDirection,
	AActor*, DamageCauser);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnSwayDeath,
	UProceduralSwayComponent*, Component);

/**
 * Self-contained procedural weapon sway component.
 *
 * Drop this on ANY Character (Blueprint or C++), set TargetComponent
 * to the weapon/item mesh, and it works out of the box.
 * All parameters are editable in the Details panel (live during PIE).
 *
 * If TargetComponent is not set, auto-resolves to the first
 * StaticMeshComponent or SkeletalMeshComponent child found.
 */
UCLASS(ClassGroup = (Animation), meta = (BlueprintSpawnableComponent))
class PROCEDURALWEAPONANIM_API UProceduralSwayComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProceduralSwayComponent();

	// -----------------------------------------------------------
	//  Presets / Defaults
	// -----------------------------------------------------------

	/**
	 * If enabled, global fallback defaults from config are applied before any local profile asset.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Presets")
	bool bUseProjectDefaults = true;

	/**
	 * Preferred authoring workflow: create a Procedural Sway Profile asset per weapon or character.
	 * If assigned, it overrides the global fallback defaults.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Presets")
	TObjectPtr<UProceduralSwayProfile> SwayProfile;

	/** Apply configured defaults/profile automatically at BeginPlay. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Presets")
	bool bAutoApplySettingsOnBeginPlay = true;

	// -----------------------------------------------------------
	//  Target
	// -----------------------------------------------------------

	/**
	 * The scene component whose relative transform will be offset.
	 * If null at BeginPlay, auto-resolves to the first mesh child found.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Target")
	TObjectPtr<USceneComponent> TargetComponent;

	/**
	 * Update the sway target at runtime and recache the component's base relative transform.
	 * Useful when the held weapon/component is spawned or attached after BeginPlay.
	 */
	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Target")
	void SetTargetComponentReference(USceneComponent* NewTargetComponent, bool bResetRuntimeState = true);

	/**
	 * Optional camera component to add subtle head bob to.
	 * If null at BeginPlay, auto-resolves to the first camera component on the owner.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Camera")
	TObjectPtr<UCameraComponent> CameraBobComponent;

	// -----------------------------------------------------------
	//  Movement Source
	// -----------------------------------------------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement Source")
	EProceduralSwayMovementSourceMode MovementSourceMode = EProceduralSwayMovementSourceMode::ActorVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement Source")
	TObjectPtr<UInputAction> EnhancedMovementInputAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement Source",
		meta = (ClampMin = "1.0", UIMin = "1.0", UIMax = "2400.0"))
	float MovementVelocityNormalization = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Movement Source",
		meta = (ClampMin = "1.0", UIMin = "1.0", UIMax = "720.0"))
	float CameraRotationNormalization = 90.0f;

	// -----------------------------------------------------------
	//  Translational Sway
	// -----------------------------------------------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Translation")
	bool bEnableTranslationalSway = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Translation")
	FSpringDamperState TranslationSpring;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Translation",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "1"))
	float TranslationForceScale = 0.06f;

	// -----------------------------------------------------------
	//  Rotational Tilt
	// -----------------------------------------------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Rotation")
	bool bEnableRotationalTilt = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Rotation")
	FSpringDamperState RotationSpring;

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

	// -----------------------------------------------------------
	//  Vertical Bob
	// -----------------------------------------------------------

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

	// -----------------------------------------------------------
	//  Surface Avoidance
	// -----------------------------------------------------------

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

	// -----------------------------------------------------------
	//  Landing Impact
	// -----------------------------------------------------------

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

	// -----------------------------------------------------------
	//  Vitality
	// -----------------------------------------------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Vitals",
		meta = (ClampMin = "1.0"))
	float MaxHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Vitals",
		meta = (ClampMin = "0.0"))
	float StartingHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Procedural Sway|Vitals")
	float CurrentHealth = 100.0f;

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

	UPROPERTY(BlueprintAssignable, Category = "Procedural Sway|Vitals")
	FOnSwayHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Procedural Sway|Vitals")
	FOnSwayDamaged OnDamaged;

	UPROPERTY(BlueprintAssignable, Category = "Procedural Sway|Vitals")
	FOnSwayDeath OnDeath;

	// -----------------------------------------------------------
	//  Hit / Stress Response
	// -----------------------------------------------------------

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

	// -----------------------------------------------------------
	//  Directional Sways
	// -----------------------------------------------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Directional",
		meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "5.0"))
	float DirectionalSwayWeight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Directional")
	TArray<FProceduralDirectionalSway> DirectionalSways;

	// -----------------------------------------------------------
	//  Direction Overrides
	// -----------------------------------------------------------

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

	// -----------------------------------------------------------
	//  Global
	// -----------------------------------------------------------

	/** 0 = off, 1 = normal, >1 = exaggerated. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway",
		meta = (ClampMin = "0", ClampMax = "10", UIMin = "0", UIMax = "10"))
	float MasterIntensity = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway",
		meta = (ClampMin = "0", UIMin = "0", UIMax = "20"))
	float BlendSpeed = 8.0f;

	// -----------------------------------------------------------
	//  Debug
	// -----------------------------------------------------------

	/** Show speed + sway values on screen during PIE. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Procedural Sway|Debug")
	bool bShowDebugHUD = false;

	// -----------------------------------------------------------
	//  Blueprint API
	// -----------------------------------------------------------

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway")
	void SetSwayEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway")
	void EnableSway(bool bEnabled = true, float BlendDuration = -1.0f);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway")
	void StopSway(float BlendOutDuration = 0.1f, float AutoResumeDelay = -1.0f, float BlendInDuration = -1.0f);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Camera")
	void SetCamera(UCameraComponent* InCameraComponent);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Target")
	void SetWeaponSwaySource(USceneComponent* InWeaponSwaySource, bool bResetRuntimeState = true);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Movement Source")
	void SetMovementSourceModeValue(EProceduralSwayMovementSourceMode InMovementSourceMode);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Movement Source")
	void SetEnhancedMovementInputActionValue(UInputAction* InInputAction);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Movement Source")
	void SetMovementInputValues(float ForwardBackwardValue, float LeftRightValue, float UpDownValue = 0.0f);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Movement Source")
	void SetMovementInputVector(const FVector& InMovementInputVector);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Movement Source")
	void SetCustomMovementVelocity(const FVector& InCustomVelocity);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Directions")
	void SetRelativeDirectionOverrides(FVector ForwardDirection, FVector RightDirection, FVector UpDirection);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Directions")
	void ClearRelativeDirectionOverrides();

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway")
	void AddTranslationImpulse(const FVector& Impulse);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway")
	void AddRotationImpulse(const FVector& ImpulseDegrees);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway")
	void ResetSprings();

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Presets")
	void ApplyConfiguredSettings(bool bResetRuntimeState = false);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Presets")
	void SetSwayProfile(UProceduralSwayProfile* InProfile, bool bApplyImmediately = true,
		bool bResetRuntimeState = false);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Presets")
	void ApplySettingsProfile(UProceduralSwayProfile* InProfile, bool bResetRuntimeState = false);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Presets")
	void ApplySettingsData(const FProceduralSwayConfig& InSettings, bool bResetRuntimeState = false);

	UFUNCTION(BlueprintPure, Category = "Procedural Sway|Presets")
	FProceduralSwayConfig MakeSettingsSnapshot() const;

	UFUNCTION(BlueprintPure, Category = "Procedural Sway|Vitals")
	float GetHealthRatio() const;

	UFUNCTION(BlueprintPure, Category = "Procedural Sway|Vitals")
	bool IsDead() const;

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Vitals")
	float ApplyDirectDamage(float DamageAmount, FVector WorldDirection = FVector::ZeroVector,
		AActor* DamageCauser = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Vitals")
	float Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Vitals")
	void RestoreFullHealth();

	UFUNCTION(BlueprintCallable, Category = "Procedural Sway|Vitals")
	void Revive(float RestoredHealth = -1.0f);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY()
	TObjectPtr<ACharacter> OwnerCharacter;

	FTransform BaseRelativeTransform;
	FVector CameraBaseRelativeLocation = FVector::ZeroVector;
	FRotator CameraBaseRelativeRotation = FRotator::ZeroRotator;
	float BobPhase = 0.0f;
	FVector PreviousVelocity = FVector::ZeroVector;
	FVector CustomMovementInputVector = FVector::ZeroVector;
	FVector CustomMovementVelocity = FVector::ZeroVector;
	FRotator PreviousControlRotation = FRotator::ZeroRotator;
	bool bWasInAir = false;
	bool bCameraBaseRelativeLocationCached = false;
	bool bCameraBaseRelativeRotationCached = false;
	bool bTargetComponentAutoResolved = false;
	bool bUseBlendDurationOverride = false;
	float CurrentBlendAlpha = 1.0f;
	float TargetBlendAlpha = 1.0f;
	float BlendDurationOverride = -1.0f;
	float AutoResumeDelayRemaining = -1.0f;
	float PendingResumeBlendDuration = -1.0f;
	bool bIsDeadState = false;
	bool bHasQueuedDamageDirection = false;
	bool bVitalsDefaultsCached = false;
	float LastDamageTime = -BIG_NUMBER;
	float RecentHitTimeRemaining = 0.0f;
	FVector QueuedDamageDirection = FVector::ZeroVector;
	float SurfaceAvoidanceAlpha = 0.0f;
	float CurrentCameraLookTiltRoll = 0.0f;
	float CurrentAirborneForwardTiltPitch = 0.0f;
	float LandingCameraShakeTimeRemaining = 0.0f;
	float LandingCameraShakeElapsed = 0.0f;
	float LandingCameraShakeStrength = 0.0f;
	TArray<float> DirectionalSwayRuntimeValues;
	FSpringDamperState LandingCameraTiltSpringState;
	float BaseMasterIntensity = 1.5f;
	float BaseBlendSpeed = 8.0f;
	float BaseTranslationForceScale = 0.06f;
	float BaseRotationForceScale = 0.8f;
	float BaseBobFrequency = 6.0f;
	float BaseBobAmplitude = 1.2f;
	float BaseBobHorizontalAmplitude = 0.6f;
	float BaseBobRollAmplitude = 1.2f;

	void ResolveTargetComponent();
	void ResolveCameraBobComponent();
	void EnsureDirectionalSwayRuntimeState();
	void ApplySettingsInternal(const FProceduralSwayConfig& InSettings, bool bResetRuntimeState);
	void CacheVitalsDefaults();
	FVector ComputeAcceleration(float DeltaTime, const FVector& CurrentVelocity);
	FVector ComputeRotationRate(float DeltaTime, const FRotator& CurrentRotation);
	FRotator ResolveCurrentCameraRotation() const;
	FVector ResolveMovementSourceVector() const;
	FVector ResolveMovementSourceValues() const;
	FVector ResolveDirectionalBasisForward() const;
	FVector ResolveDirectionalBasisRight() const;
	FVector ResolveDirectionalBasisUp() const;
	float ResolveDirectionalSwaySourceValue(const FProceduralDirectionalSway& DirectionalSway,
		const FVector& MovementSourceValues, const FVector& CameraSourceValues) const;
	float ApplyDirectionalBlend(float CurrentValue, float TargetValue, float DeltaTime,
		const FProceduralDirectionalSway& DirectionalSway) const;
	float ApplyBlendMode(float Alpha, EProceduralSwayBlendMode BlendMode) const;
	void AccumulateDirectionalSways(float DeltaTime, const FVector& MovementSourceValues,
		const FVector& CameraSourceValues, FVector& InOutLocationOffset, FRotator& InOutRotationOffset);
	void UpdateMasterBlend(float DeltaTime);
	void UpdateBobPhase(float DeltaTime, float SpeedRatio);
	FVector ComputeBobOffset(float SpeedRatio) const;
	FRotator ComputeBobRotation(float SpeedRatio) const;
	FVector ComputeCameraBobOffset(float SpeedRatio, bool bIsInAir) const;
	FRotator ComputeCameraLookTiltOffset() const;
	FRotator ComputeLandingCameraTiltOffset() const;
	FVector ComputeLandingCameraShakeLocationOffset() const;
	FRotator ComputeLandingCameraShakeRotationOffset() const;
	float EvaluateSurfaceAvoidanceTargetAlpha() const;
	void UpdateSurfaceAvoidance(float DeltaTime);
	void DetectLanding(bool bIsInAir, float FallSpeed);
	void DrawDebugHUD();
	void UpdateVitalsDrivenTuning(float DeltaTime, float SpeedRatio, bool bIsInAir);
	void HandleDeath(AActor* DamageCauser);
	void RestoreFromDeath();
	void QueueDamageDirection(const FVector& WorldDirection);
	FVector ConsumeQueuedDamageDirection(AActor* DamageCauser);
	FVector ResolveFallbackDamageDirection(AActor* DamageCauser) const;
	float ConsumeDamage(float DamageAmount, AActor* DamageCauser, const FVector& WorldDirectionOverride);

	UFUNCTION()
	void HandleAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
		AController* InstigatedBy, AActor* DamageCauser);

	UFUNCTION()
	void HandlePointDamage(AActor* DamagedActor, float Damage, AController* InstigatedBy,
		FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName,
		FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser);

	UFUNCTION()
	void HandleRadialDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
		FVector Origin, const FHitResult& HitInfo, AController* InstigatedBy,
		AActor* DamageCauser);
};
