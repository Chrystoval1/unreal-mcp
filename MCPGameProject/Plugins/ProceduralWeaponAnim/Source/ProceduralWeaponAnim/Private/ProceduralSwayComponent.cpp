#include "ProceduralSwayComponent.h"
#include "ProceduralSwayProfile.h"
#include "ProceduralWeaponAnimSettings.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Actor.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedPlayerInput.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "InputAction.h"
#include "InputActionValue.h"

namespace
{
bool IsSwayMeshCandidate(const USceneComponent* Component)
{
	return Cast<const UStaticMeshComponent>(Component) || Cast<const USkeletalMeshComponent>(Component);
}

int32 GetSwayTargetPriority(const USceneComponent* Component)
{
	if (!IsSwayMeshCandidate(Component))
	{
		return 0;
	}

	int32 Priority = 1;
	for (const USceneComponent* Parent = Component->GetAttachParent(); Parent; Parent = Parent->GetAttachParent())
	{
		if (IsSwayMeshCandidate(Parent))
		{
			Priority = FMath::Max(Priority, 3);
		}
		if (Cast<const UCameraComponent>(Parent))
		{
			Priority = FMath::Max(Priority, 2);
		}
	}

	return Priority;
}

USceneComponent* FindBestSwayTarget(const AActor* Owner, int32& OutPriority)
{
	OutPriority = 0;

	if (!Owner)
	{
		return nullptr;
	}

	TArray<USceneComponent*> AllChildren;
	if (const USceneComponent* Root = Owner->GetRootComponent())
	{
		Root->GetChildrenComponents(true, AllChildren);
	}

	USceneComponent* BestCandidate = nullptr;
	for (USceneComponent* Child : AllChildren)
	{
		const int32 CandidatePriority = GetSwayTargetPriority(Child);
		if (CandidatePriority > OutPriority)
		{
			BestCandidate = Child;
			OutPriority = CandidatePriority;

			if (OutPriority >= 3)
			{
				break;
			}
		}
	}

	return BestCandidate;
}

FVector SafeNormalOrFallback(const FVector& Vector, const FVector& Fallback)
{
	return Vector.IsNearlyZero() ? Fallback : Vector.GetSafeNormal();
}

float ClampSignedUnit(float Value)
{
	return FMath::Clamp(Value, -1.0f, 1.0f);
}
}

UProceduralSwayComponent::UProceduralSwayComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PostPhysics;

	const FProceduralSwayConfig DefaultConfig;
	DefaultConfig.TranslationSpring.ApplyTo(TranslationSpring, true);
	DefaultConfig.RotationSpring.ApplyTo(RotationSpring, true);
	DefaultConfig.LandingCameraTiltSpring.ApplyTo(LandingCameraTiltSpringState, true);
}

void UProceduralSwayComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());
	bTargetComponentAutoResolved = false;
	if (bAutoApplySettingsOnBeginPlay)
	{
		ApplyConfiguredSettings(false);
	}
	ResolveTargetComponent();
	ResolveCameraBobComponent();
	EnsureDirectionalSwayRuntimeState();

	if (TargetComponent)
	{
		BaseRelativeTransform = TargetComponent->GetRelativeTransform();
	}
	if (CameraBobComponent)
	{
		CameraBaseRelativeLocation = CameraBobComponent->GetRelativeLocation();
		CameraBaseRelativeRotation = CameraBobComponent->GetRelativeRotation();
		bCameraBaseRelativeLocationCached = true;
		bCameraBaseRelativeRotationCached = true;
	}

	CurrentHealth = FMath::Clamp(StartingHealth > 0.0f ? StartingHealth : MaxHealth, 0.0f, MaxHealth);
	bIsDeadState = CurrentHealth <= 0.0f && bCanDie;
	CacheVitalsDefaults();

	if (OwnerCharacter)
	{
		PreviousVelocity = OwnerCharacter->GetVelocity();
		PreviousControlRotation = ResolveCurrentCameraRotation();
	}

	if (AActor* Owner = GetOwner())
	{
		if (bAutoEnableOwnerDamage)
		{
			Owner->SetCanBeDamaged(true);
		}

		Owner->OnTakeAnyDamage.AddDynamic(this, &UProceduralSwayComponent::HandleAnyDamage);
		Owner->OnTakePointDamage.AddDynamic(this, &UProceduralSwayComponent::HandlePointDamage);
		Owner->OnTakeRadialDamage.AddDynamic(this, &UProceduralSwayComponent::HandleRadialDamage);
	}

	if (bIsDeadState)
	{
		SetSwayEnabled(false);
	}
}

void UProceduralSwayComponent::TickComponent(
	float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	ResolveTargetComponent();
	ResolveCameraBobComponent();
	EnsureDirectionalSwayRuntimeState();

	if (!OwnerCharacter || DeltaTime <= 0.0f)
	{
		if (GEngine && bShowDebugHUD)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red,
				FString::Printf(TEXT("ProceduralSway BLOCKED: Target=%s Camera=%s Owner=%s"),
					TargetComponent ? *TargetComponent->GetName() : TEXT("NULL"),
					CameraBobComponent ? *CameraBobComponent->GetName() : TEXT("NULL"),
					OwnerCharacter ? *OwnerCharacter->GetName() : TEXT("NULL")));
		}
		return;
	}

	const float ClampedDT = FMath::Min(DeltaTime, 0.05f);
	const FVector CurrentVelocity = OwnerCharacter->GetVelocity();
	const FVector MovementSourceValues = ResolveMovementSourceValues();
	const float HorizontalSpeed = FVector(MovementSourceValues.X, MovementSourceValues.Y, 0.0f).Size();
	const float SpeedRatio = FMath::Clamp(HorizontalSpeed, 0.0f, 1.0f);

	const UCharacterMovementComponent* MovementComp = OwnerCharacter->GetCharacterMovement();
	const bool bIsInAir = MovementComp && MovementComp->IsFalling();

	const FRotator CurrentControlRotation = ResolveCurrentCameraRotation();
	const FVector CameraRate = ComputeRotationRate(ClampedDT, CurrentControlRotation);
	const FVector CameraSourceValues = FVector(
		ClampSignedUnit(CameraRate.X / CameraRotationNormalization),
		ClampSignedUnit(CameraRate.Y / CameraRotationNormalization),
		ClampSignedUnit(CameraRate.Z / CameraRotationNormalization));
	const float TargetCameraLookTiltRoll = bEnableCameraLookTilt
		? CameraSourceValues.Y * CameraLookTiltAngle
		: 0.0f;
	CurrentCameraLookTiltRoll = FMath::FInterpTo(
		CurrentCameraLookTiltRoll,
		TargetCameraLookTiltRoll,
		ClampedDT,
		FMath::Max(CameraLookTiltBlendSpeed, 0.0f));
	const float AirborneTiltMultiplier = bIsInAir
		? FMath::GetMappedRangeValueClamped(FVector2D(-700.0f, 250.0f), FVector2D(0.65f, 1.0f), CurrentVelocity.Z)
		: 0.0f;
	const float TargetAirborneForwardTiltPitch = (bEnableAirborneForwardTilt && bIsInAir)
		? AirborneForwardTiltAngle * AirborneTiltMultiplier
		: 0.0f;
	CurrentAirborneForwardTiltPitch = FMath::FInterpTo(
		CurrentAirborneForwardTiltPitch,
		TargetAirborneForwardTiltPitch,
		ClampedDT,
		FMath::Max(AirborneForwardTiltBlendSpeed, 0.0f));

	UpdateVitalsDrivenTuning(ClampedDT, SpeedRatio, bIsInAir);
	UpdateMasterBlend(ClampedDT);
	UpdateBobPhase(ClampedDT, SpeedRatio);

	// Translational sway
	if (bEnableTranslationalSway)
	{
		const FVector WorldAccel = ComputeAcceleration(ClampedDT, ResolveMovementSourceVector());
		const FVector LocalAccel(
			FVector::DotProduct(WorldAccel, ResolveDirectionalBasisForward()),
			FVector::DotProduct(WorldAccel, ResolveDirectionalBasisRight()),
			FVector::DotProduct(WorldAccel, ResolveDirectionalBasisUp()));
		TranslationSpring.Tick(ClampedDT, -LocalAccel * TranslationForceScale);
	}

	// Rotational tilt
	if (bEnableRotationalTilt)
	{
		const FVector RotForce = FVector(CameraRate.X, -CameraRate.Y, 0.0f) * RotationForceScale;
		RotationSpring.Tick(ClampedDT, RotForce);
	}

	// Bob
	const FVector BobOffset = bEnableVerticalBob
		? ComputeBobOffset(SpeedRatio)
		: FVector::ZeroVector;
	const FRotator BobRotationOffset = bEnableVerticalBob
		? ComputeBobRotation(SpeedRatio)
		: FRotator::ZeroRotator;
	const FVector CameraBobOffset = ComputeCameraBobOffset(SpeedRatio, bIsInAir);
	LandingCameraTiltSpringState.Tick(ClampedDT, FVector::ZeroVector);
	if (LandingCameraShakeTimeRemaining > 0.0f)
	{
		LandingCameraShakeTimeRemaining = FMath::Max(LandingCameraShakeTimeRemaining - ClampedDT, 0.0f);
		LandingCameraShakeElapsed += ClampedDT;
		if (LandingCameraShakeTimeRemaining <= KINDA_SMALL_NUMBER)
		{
			LandingCameraShakeTimeRemaining = 0.0f;
			LandingCameraShakeElapsed = 0.0f;
			LandingCameraShakeStrength = 0.0f;
		}
	}

	// Landing
	if (bEnableLandingImpact)
	{
		DetectLanding(bIsInAir, CurrentVelocity.Z);
	}
	UpdateSurfaceAvoidance(ClampedDT);

	const float Alpha = CurrentBlendAlpha * MasterIntensity;

	// Apply
	FVector LocationOffset = BobOffset;
	FRotator RotationOffset = FRotator::ZeroRotator;

	if (bEnableTranslationalSway)
	{
		LocationOffset += TranslationSpring.Displacement;
	}
	if (bEnableRotationalTilt)
	{
		RotationOffset.Pitch = RotationSpring.Displacement.X;
		RotationOffset.Yaw = RotationSpring.Displacement.Y;
		RotationOffset.Roll = RotationSpring.Displacement.Z;
	}
	RotationOffset.Pitch += CurrentAirborneForwardTiltPitch;

	RotationOffset += BobRotationOffset;
	AccumulateDirectionalSways(ClampedDT, MovementSourceValues, CameraSourceValues, LocationOffset, RotationOffset);
	LocationOffset += SurfaceAvoidanceLocationOffset * SurfaceAvoidanceAlpha;
	RotationOffset += SurfaceAvoidanceRotationOffset * SurfaceAvoidanceAlpha;

	if (TargetComponent)
	{
		TargetComponent->SetRelativeLocation(
			BaseRelativeTransform.GetLocation() + LocationOffset * Alpha);
		TargetComponent->SetRelativeRotation(
			BaseRelativeTransform.GetRotation().Rotator() + RotationOffset * Alpha);
	}

	if (CameraBobComponent && bCameraBaseRelativeLocationCached)
	{
		CameraBobComponent->SetRelativeLocation(
			CameraBaseRelativeLocation
			+ (CameraBobOffset + ComputeLandingCameraShakeLocationOffset()) * CurrentBlendAlpha);
		if (bCameraBaseRelativeRotationCached)
		{
			CameraBobComponent->SetRelativeRotation(
				CameraBaseRelativeRotation
				+ (ComputeCameraLookTiltOffset()
					+ ComputeLandingCameraTiltOffset()
					+ ComputeLandingCameraShakeRotationOffset()) * CurrentBlendAlpha);
		}
	}

	PreviousVelocity = ResolveMovementSourceVector();
	PreviousControlRotation = CurrentControlRotation;
	bWasInAir = bIsInAir;

	if (bShowDebugHUD)
	{
		DrawDebugHUD();
	}
}

// Blueprint API

void UProceduralSwayComponent::SetSwayEnabled(bool bEnabled)
{
	TargetBlendAlpha = bEnabled ? 1.0f : 0.0f;
	bUseBlendDurationOverride = false;
	BlendDurationOverride = -1.0f;
	AutoResumeDelayRemaining = -1.0f;
	PendingResumeBlendDuration = -1.0f;
}

void UProceduralSwayComponent::EnableSway(bool bEnabled, float BlendDuration)
{
	TargetBlendAlpha = bEnabled ? 1.0f : 0.0f;
	AutoResumeDelayRemaining = -1.0f;
	PendingResumeBlendDuration = -1.0f;

	if (BlendDuration > KINDA_SMALL_NUMBER)
	{
		bUseBlendDurationOverride = true;
		BlendDurationOverride = BlendDuration;
	}
	else
	{
		bUseBlendDurationOverride = false;
		BlendDurationOverride = -1.0f;
	}
}

void UProceduralSwayComponent::StopSway(float BlendOutDuration, float AutoResumeDelay, float BlendInDuration)
{
	EnableSway(false, BlendOutDuration);

	if (AutoResumeDelay >= 0.0f)
	{
		AutoResumeDelayRemaining = AutoResumeDelay;
		PendingResumeBlendDuration = BlendInDuration;
	}
}

void UProceduralSwayComponent::SetCamera(UCameraComponent* InCameraComponent)
{
	CameraBobComponent = InCameraComponent;
	bCameraBaseRelativeLocationCached = false;
	bCameraBaseRelativeRotationCached = false;
	ResolveCameraBobComponent();
}

void UProceduralSwayComponent::SetWeaponSwaySource(
	USceneComponent* InWeaponSwaySource, bool bResetRuntimeState)
{
	SetTargetComponentReference(InWeaponSwaySource, bResetRuntimeState);
}

void UProceduralSwayComponent::SetMovementSourceModeValue(EProceduralSwayMovementSourceMode InMovementSourceMode)
{
	MovementSourceMode = InMovementSourceMode;
}

void UProceduralSwayComponent::SetEnhancedMovementInputActionValue(UInputAction* InInputAction)
{
	EnhancedMovementInputAction = InInputAction;
}

void UProceduralSwayComponent::SetMovementInputValues(
	float ForwardBackwardValue, float LeftRightValue, float UpDownValue)
{
	CustomMovementInputVector = FVector(ForwardBackwardValue, LeftRightValue, UpDownValue);
}

void UProceduralSwayComponent::SetMovementInputVector(const FVector& InMovementInputVector)
{
	CustomMovementInputVector = InMovementInputVector;
}

void UProceduralSwayComponent::SetCustomMovementVelocity(const FVector& InCustomVelocity)
{
	CustomMovementVelocity = InCustomVelocity;
}

void UProceduralSwayComponent::SetRelativeDirectionOverrides(
	FVector ForwardDirection, FVector RightDirection, FVector UpDirection)
{
	bOverrideRelativeDirections = true;
	OverrideForwardDirection = ForwardDirection;
	OverrideRightDirection = RightDirection;
	OverrideUpDirection = UpDirection;
}

void UProceduralSwayComponent::ClearRelativeDirectionOverrides()
{
	bOverrideRelativeDirections = false;
	OverrideForwardDirection = FVector::ForwardVector;
	OverrideRightDirection = FVector::RightVector;
	OverrideUpDirection = FVector::UpVector;
}

void UProceduralSwayComponent::SetTargetComponentReference(
	USceneComponent* NewTargetComponent, bool bResetRuntimeState)
{
	TargetComponent = NewTargetComponent;
	bTargetComponentAutoResolved = false;

	if (!TargetComponent)
	{
		return;
	}

	BaseRelativeTransform = TargetComponent->GetRelativeTransform();

	if (!OwnerCharacter)
	{
		OwnerCharacter = Cast<ACharacter>(GetOwner());
	}

	if (OwnerCharacter)
	{
		PreviousVelocity = OwnerCharacter->GetVelocity();
		if (const APlayerController* PC = Cast<APlayerController>(OwnerCharacter->GetController()))
		{
			PreviousControlRotation = PC->GetControlRotation();
		}
	}

	if (bResetRuntimeState)
	{
		ResetSprings();
	}
}

void UProceduralSwayComponent::AddTranslationImpulse(const FVector& Impulse)
{
	TranslationSpring.Velocity += Impulse;
}

void UProceduralSwayComponent::AddRotationImpulse(const FVector& ImpulseDegrees)
{
	RotationSpring.Velocity += ImpulseDegrees;
}

void UProceduralSwayComponent::ResetSprings()
{
	TranslationSpring.Reset();
	RotationSpring.Reset();
	LandingCameraTiltSpringState.Reset();
	BobPhase = 0.0f;
	RecentHitTimeRemaining = 0.0f;
	SurfaceAvoidanceAlpha = 0.0f;
	CurrentCameraLookTiltRoll = 0.0f;
	CurrentAirborneForwardTiltPitch = 0.0f;
	LandingCameraShakeTimeRemaining = 0.0f;
	LandingCameraShakeElapsed = 0.0f;
	LandingCameraShakeStrength = 0.0f;
	for (float& RuntimeValue : DirectionalSwayRuntimeValues)
	{
		RuntimeValue = 0.0f;
	}
	if (TargetComponent)
	{
		TargetComponent->SetRelativeTransform(BaseRelativeTransform);
	}
	if (CameraBobComponent && bCameraBaseRelativeLocationCached)
	{
		CameraBobComponent->SetRelativeLocation(CameraBaseRelativeLocation);
		if (bCameraBaseRelativeRotationCached)
		{
			CameraBobComponent->SetRelativeRotation(CameraBaseRelativeRotation);
		}
	}
}

void UProceduralSwayComponent::ApplyConfiguredSettings(bool bResetRuntimeState)
{
	if (bUseProjectDefaults)
	{
		ApplySettingsInternal(GetDefault<UProceduralWeaponAnimSettings>()->DefaultSwaySettings, bResetRuntimeState);
	}

	if (SwayProfile)
	{
		ApplySettingsInternal(SwayProfile->Settings, bResetRuntimeState);
	}
}

void UProceduralSwayComponent::SetSwayProfile(
	UProceduralSwayProfile* InProfile, bool bApplyImmediately, bool bResetRuntimeState)
{
	SwayProfile = InProfile;

	if (!bApplyImmediately)
	{
		return;
	}

	if (SwayProfile)
	{
		ApplySettingsInternal(SwayProfile->Settings, bResetRuntimeState);
		return;
	}

	if (bUseProjectDefaults)
	{
		ApplySettingsInternal(GetDefault<UProceduralWeaponAnimSettings>()->DefaultSwaySettings, bResetRuntimeState);
	}
}

void UProceduralSwayComponent::ApplySettingsProfile(UProceduralSwayProfile* InProfile, bool bResetRuntimeState)
{
	SetSwayProfile(InProfile, true, bResetRuntimeState);
}

void UProceduralSwayComponent::ApplySettingsData(const FProceduralSwayConfig& InSettings, bool bResetRuntimeState)
{
	ApplySettingsInternal(InSettings, bResetRuntimeState);
}

FProceduralSwayConfig UProceduralSwayComponent::MakeSettingsSnapshot() const
{
	FProceduralSwayConfig Snapshot;
	Snapshot.bEnableTranslationalSway = bEnableTranslationalSway;
	Snapshot.TranslationSpring = FProceduralSwaySpringSettings::FromState(TranslationSpring);
	Snapshot.TranslationForceScale = TranslationForceScale;
	Snapshot.bEnableRotationalTilt = bEnableRotationalTilt;
	Snapshot.RotationSpring = FProceduralSwaySpringSettings::FromState(RotationSpring);
	Snapshot.RotationForceScale = RotationForceScale;
	Snapshot.bEnableAirborneForwardTilt = bEnableAirborneForwardTilt;
	Snapshot.AirborneForwardTiltAngle = AirborneForwardTiltAngle;
	Snapshot.AirborneForwardTiltBlendSpeed = AirborneForwardTiltBlendSpeed;
	Snapshot.bEnableVerticalBob = bEnableVerticalBob;
	Snapshot.BobFrequency = BobFrequency;
	Snapshot.BobAmplitude = BobAmplitude;
	Snapshot.BobHorizontalAmplitude = BobHorizontalAmplitude;
	Snapshot.BobRollAmplitude = BobRollAmplitude;
	Snapshot.BobMaxSpeed = BobMaxSpeed;
	Snapshot.bEnableCameraHeadBob = bEnableCameraHeadBob;
	Snapshot.CameraBobVerticalAmplitude = CameraBobVerticalAmplitude;
	Snapshot.CameraBobHorizontalAmplitude = CameraBobHorizontalAmplitude;
	Snapshot.CameraBobForwardAmplitude = CameraBobForwardAmplitude;
	Snapshot.bEnableCameraLookTilt = bEnableCameraLookTilt;
	Snapshot.CameraLookTiltAngle = CameraLookTiltAngle;
	Snapshot.CameraLookTiltBlendSpeed = CameraLookTiltBlendSpeed;
	Snapshot.bEnableSurfaceAvoidance = bEnableSurfaceAvoidance;
	Snapshot.SurfaceAvoidanceDistance = SurfaceAvoidanceDistance;
	Snapshot.SurfaceAvoidanceRadius = SurfaceAvoidanceRadius;
	Snapshot.SurfaceAvoidanceLocationOffset = SurfaceAvoidanceLocationOffset;
	Snapshot.SurfaceAvoidanceRotationOffset = SurfaceAvoidanceRotationOffset;
	Snapshot.SurfaceAvoidanceBlendSpeed = SurfaceAvoidanceBlendSpeed;
	Snapshot.MovementSourceMode = MovementSourceMode;
	Snapshot.MovementVelocityNormalization = MovementVelocityNormalization;
	Snapshot.CameraRotationNormalization = CameraRotationNormalization;
	Snapshot.DirectionalSwayWeight = DirectionalSwayWeight;
	Snapshot.DirectionalSways = DirectionalSways;
	Snapshot.bOverrideRelativeDirections = bOverrideRelativeDirections;
	Snapshot.OverrideForwardDirection = OverrideForwardDirection;
	Snapshot.OverrideRightDirection = OverrideRightDirection;
	Snapshot.OverrideUpDirection = OverrideUpDirection;
	Snapshot.bEnableLandingImpact = bEnableLandingImpact;
	Snapshot.LandingImpactScale = LandingImpactScale;
	Snapshot.bEnableLandingCameraTilt = bEnableLandingCameraTilt;
	Snapshot.LandingCameraTiltSpring = LandingCameraTiltSpring;
	Snapshot.LandingCameraPitchScale = LandingCameraPitchScale;
	Snapshot.LandingCameraRollScale = LandingCameraRollScale;
	Snapshot.bEnableLandingCameraShake = bEnableLandingCameraShake;
	Snapshot.LandingCameraShakeDuration = LandingCameraShakeDuration;
	Snapshot.LandingCameraShakeFrequency = LandingCameraShakeFrequency;
	Snapshot.LandingCameraShakeImpactScale = LandingCameraShakeImpactScale;
	Snapshot.LandingCameraShakeLocationAmplitude = LandingCameraShakeLocationAmplitude;
	Snapshot.LandingCameraShakeRotationAmplitude = LandingCameraShakeRotationAmplitude;
	Snapshot.MaxHealth = MaxHealth;
	Snapshot.StartingHealth = StartingHealth;
	Snapshot.DamageInvulnerabilityWindow = DamageInvulnerabilityWindow;
	Snapshot.bCanDie = bCanDie;
	Snapshot.bAutoEnableOwnerDamage = bAutoEnableOwnerDamage;
	Snapshot.bDisableMovementOnDeath = bDisableMovementOnDeath;
	Snapshot.bDisableControllerInputOnDeath = bDisableControllerInputOnDeath;
	Snapshot.RecentHitBlendDuration = RecentHitBlendDuration;
	Snapshot.DamageTranslationImpulseScale = DamageTranslationImpulseScale;
	Snapshot.DamageVerticalImpulseScale = DamageVerticalImpulseScale;
	Snapshot.DamageRotationImpulseScale = DamageRotationImpulseScale;
	Snapshot.MovementIntensityBonus = MovementIntensityBonus;
	Snapshot.MovementBobAmplitudeBonus = MovementBobAmplitudeBonus;
	Snapshot.MovementBobFrequencyBonus = MovementBobFrequencyBonus;
	Snapshot.AirborneIntensityBonus = AirborneIntensityBonus;
	Snapshot.LowHealthIntensityBonus = LowHealthIntensityBonus;
	Snapshot.LowHealthBobAmplitudeBonus = LowHealthBobAmplitudeBonus;
	Snapshot.RecentHitIntensityBonus = RecentHitIntensityBonus;
	Snapshot.RecentHitBobFrequencyBonus = RecentHitBobFrequencyBonus;
	Snapshot.MasterIntensity = MasterIntensity;
	Snapshot.BlendSpeed = BlendSpeed;
	Snapshot.bShowDebugHUD = bShowDebugHUD;
	return Snapshot;
}

float UProceduralSwayComponent::GetHealthRatio() const
{
	return MaxHealth > KINDA_SMALL_NUMBER ? FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f) : 0.0f;
}

bool UProceduralSwayComponent::IsDead() const
{
	return bIsDeadState;
}

float UProceduralSwayComponent::ApplyDirectDamage(
	float DamageAmount, FVector WorldDirection, AActor* DamageCauser)
{
	return ConsumeDamage(DamageAmount, DamageCauser, WorldDirection);
}

float UProceduralSwayComponent::Heal(float HealAmount)
{
	if (HealAmount <= 0.0f || bIsDeadState)
	{
		return 0.0f;
	}

	const float PreviousHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaxHealth);
	const float AppliedHeal = CurrentHealth - PreviousHealth;

	if (AppliedHeal > 0.0f)
	{
		OnHealthChanged.Broadcast(this, CurrentHealth, MaxHealth, AppliedHeal);
	}

	return AppliedHeal;
}

void UProceduralSwayComponent::RestoreFullHealth()
{
	if (bIsDeadState)
	{
		Revive(MaxHealth);
		return;
	}

	const float MissingHealth = MaxHealth - CurrentHealth;
	if (MissingHealth > 0.0f)
	{
		Heal(MissingHealth);
	}
}

void UProceduralSwayComponent::Revive(float RestoredHealth)
{
	const float PreviousHealth = CurrentHealth;
	bIsDeadState = false;
	CurrentHealth = FMath::Clamp(RestoredHealth > 0.0f ? RestoredHealth : MaxHealth, 1.0f, MaxHealth);
	LastDamageTime = -BIG_NUMBER;
	RecentHitTimeRemaining = 0.0f;
	bHasQueuedDamageDirection = false;

	RestoreFromDeath();
	ResetSprings();
	SetSwayEnabled(true);

	OnHealthChanged.Broadcast(this, CurrentHealth, MaxHealth, CurrentHealth - PreviousHealth);
}

// Auto-resolve

void UProceduralSwayComponent::ResolveTargetComponent()
{
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	if (TargetComponent && !bTargetComponentAutoResolved)
	{
		return;
	}

	const int32 CurrentPriority = GetSwayTargetPriority(TargetComponent);
	int32 BestPriority = 0;
	USceneComponent* BestCandidate = FindBestSwayTarget(Owner, BestPriority);

	if (!BestCandidate)
	{
		return;
	}

	if (TargetComponent == BestCandidate || CurrentPriority >= BestPriority)
	{
		return;
	}

	bTargetComponentAutoResolved = true;
	TargetComponent = BestCandidate;
	BaseRelativeTransform = TargetComponent->GetRelativeTransform();
	ResetSprings();
	UE_LOG(LogTemp, Log, TEXT("ProceduralSway: Resolved target to '%s' (priority %d)"),
		*TargetComponent->GetName(), BestPriority);
}

void UProceduralSwayComponent::ResolveCameraBobComponent()
{
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	if (!CameraBobComponent)
	{
		CameraBobComponent = Owner->FindComponentByClass<UCameraComponent>();
	}

	if (CameraBobComponent && !bCameraBaseRelativeLocationCached)
	{
		CameraBaseRelativeLocation = CameraBobComponent->GetRelativeLocation();
		bCameraBaseRelativeLocationCached = true;
	}
	if (CameraBobComponent && !bCameraBaseRelativeRotationCached)
	{
		CameraBaseRelativeRotation = CameraBobComponent->GetRelativeRotation();
		bCameraBaseRelativeRotationCached = true;
	}
}

void UProceduralSwayComponent::EnsureDirectionalSwayRuntimeState()
{
	if (DirectionalSwayRuntimeValues.Num() != DirectionalSways.Num())
	{
		DirectionalSwayRuntimeValues.SetNumZeroed(DirectionalSways.Num());
	}
}

void UProceduralSwayComponent::ApplySettingsInternal(const FProceduralSwayConfig& InSettings, bool bResetRuntimeState)
{
	bEnableTranslationalSway = InSettings.bEnableTranslationalSway;
	InSettings.TranslationSpring.ApplyTo(TranslationSpring, bResetRuntimeState);
	TranslationForceScale = InSettings.TranslationForceScale;

	bEnableRotationalTilt = InSettings.bEnableRotationalTilt;
	InSettings.RotationSpring.ApplyTo(RotationSpring, bResetRuntimeState);
	RotationForceScale = InSettings.RotationForceScale;
	bEnableAirborneForwardTilt = InSettings.bEnableAirborneForwardTilt;
	AirborneForwardTiltAngle = InSettings.AirborneForwardTiltAngle;
	AirborneForwardTiltBlendSpeed = InSettings.AirborneForwardTiltBlendSpeed;

	bEnableVerticalBob = InSettings.bEnableVerticalBob;
	BobFrequency = InSettings.BobFrequency;
	BobAmplitude = InSettings.BobAmplitude;
	BobHorizontalAmplitude = InSettings.BobHorizontalAmplitude;
	BobRollAmplitude = InSettings.BobRollAmplitude;
	BobMaxSpeed = InSettings.BobMaxSpeed;
	bEnableCameraHeadBob = InSettings.bEnableCameraHeadBob;
	CameraBobVerticalAmplitude = InSettings.CameraBobVerticalAmplitude;
	CameraBobHorizontalAmplitude = InSettings.CameraBobHorizontalAmplitude;
	CameraBobForwardAmplitude = InSettings.CameraBobForwardAmplitude;
	bEnableCameraLookTilt = InSettings.bEnableCameraLookTilt;
	CameraLookTiltAngle = InSettings.CameraLookTiltAngle;
	CameraLookTiltBlendSpeed = InSettings.CameraLookTiltBlendSpeed;
	bEnableSurfaceAvoidance = InSettings.bEnableSurfaceAvoidance;
	SurfaceAvoidanceDistance = InSettings.SurfaceAvoidanceDistance;
	SurfaceAvoidanceRadius = InSettings.SurfaceAvoidanceRadius;
	SurfaceAvoidanceLocationOffset = InSettings.SurfaceAvoidanceLocationOffset;
	SurfaceAvoidanceRotationOffset = InSettings.SurfaceAvoidanceRotationOffset;
	SurfaceAvoidanceBlendSpeed = InSettings.SurfaceAvoidanceBlendSpeed;
	MovementSourceMode = InSettings.MovementSourceMode;
	MovementVelocityNormalization = InSettings.MovementVelocityNormalization;
	CameraRotationNormalization = InSettings.CameraRotationNormalization;
	DirectionalSwayWeight = InSettings.DirectionalSwayWeight;
	DirectionalSways = InSettings.DirectionalSways;
	bOverrideRelativeDirections = InSettings.bOverrideRelativeDirections;
	OverrideForwardDirection = InSettings.OverrideForwardDirection;
	OverrideRightDirection = InSettings.OverrideRightDirection;
	OverrideUpDirection = InSettings.OverrideUpDirection;

	bEnableLandingImpact = InSettings.bEnableLandingImpact;
	LandingImpactScale = InSettings.LandingImpactScale;
	bEnableLandingCameraTilt = InSettings.bEnableLandingCameraTilt;
	LandingCameraTiltSpring = InSettings.LandingCameraTiltSpring;
	LandingCameraTiltSpring.ApplyTo(LandingCameraTiltSpringState, bResetRuntimeState);
	LandingCameraPitchScale = InSettings.LandingCameraPitchScale;
	LandingCameraRollScale = InSettings.LandingCameraRollScale;
	bEnableLandingCameraShake = InSettings.bEnableLandingCameraShake;
	LandingCameraShakeDuration = InSettings.LandingCameraShakeDuration;
	LandingCameraShakeFrequency = InSettings.LandingCameraShakeFrequency;
	LandingCameraShakeImpactScale = InSettings.LandingCameraShakeImpactScale;
	LandingCameraShakeLocationAmplitude = InSettings.LandingCameraShakeLocationAmplitude;
	LandingCameraShakeRotationAmplitude = InSettings.LandingCameraShakeRotationAmplitude;

	MaxHealth = FMath::Max(InSettings.MaxHealth, 1.0f);
	StartingHealth = FMath::Clamp(InSettings.StartingHealth, 0.0f, MaxHealth);
	DamageInvulnerabilityWindow = InSettings.DamageInvulnerabilityWindow;
	bCanDie = InSettings.bCanDie;
	bAutoEnableOwnerDamage = InSettings.bAutoEnableOwnerDamage;
	bDisableMovementOnDeath = InSettings.bDisableMovementOnDeath;
	bDisableControllerInputOnDeath = InSettings.bDisableControllerInputOnDeath;

	RecentHitBlendDuration = InSettings.RecentHitBlendDuration;
	DamageTranslationImpulseScale = InSettings.DamageTranslationImpulseScale;
	DamageVerticalImpulseScale = InSettings.DamageVerticalImpulseScale;
	DamageRotationImpulseScale = InSettings.DamageRotationImpulseScale;
	MovementIntensityBonus = InSettings.MovementIntensityBonus;
	MovementBobAmplitudeBonus = InSettings.MovementBobAmplitudeBonus;
	MovementBobFrequencyBonus = InSettings.MovementBobFrequencyBonus;
	AirborneIntensityBonus = InSettings.AirborneIntensityBonus;
	LowHealthIntensityBonus = InSettings.LowHealthIntensityBonus;
	LowHealthBobAmplitudeBonus = InSettings.LowHealthBobAmplitudeBonus;
	RecentHitIntensityBonus = InSettings.RecentHitIntensityBonus;
	RecentHitBobFrequencyBonus = InSettings.RecentHitBobFrequencyBonus;
	MasterIntensity = InSettings.MasterIntensity;
	BlendSpeed = InSettings.BlendSpeed;
	bShowDebugHUD = InSettings.bShowDebugHUD;

	if (bResetRuntimeState)
	{
		CurrentHealth = FMath::Clamp(StartingHealth > 0.0f ? StartingHealth : MaxHealth, 0.0f, MaxHealth);
		bIsDeadState = CurrentHealth <= 0.0f && bCanDie;
		LastDamageTime = -BIG_NUMBER;
		RecentHitTimeRemaining = 0.0f;
		bHasQueuedDamageDirection = false;
		BobPhase = 0.0f;
		ResetSprings();
		SetSwayEnabled(!bIsDeadState);
	}
	else
	{
		CurrentHealth = FMath::Clamp(CurrentHealth, 0.0f, MaxHealth);
	}

	bVitalsDefaultsCached = false;
	EnsureDirectionalSwayRuntimeState();
	CacheVitalsDefaults();
}

void UProceduralSwayComponent::CacheVitalsDefaults()
{
	if (bVitalsDefaultsCached)
	{
		return;
	}

	BaseMasterIntensity = MasterIntensity;
	BaseBlendSpeed = BlendSpeed;
	BaseTranslationForceScale = TranslationForceScale;
	BaseRotationForceScale = RotationForceScale;
	BaseBobFrequency = BobFrequency;
	BaseBobAmplitude = BobAmplitude;
	BaseBobHorizontalAmplitude = BobHorizontalAmplitude;
	BaseBobRollAmplitude = BobRollAmplitude;
	bVitalsDefaultsCached = true;
}

// Helpers

FRotator UProceduralSwayComponent::ResolveCurrentCameraRotation() const
{
	if (CameraBobComponent)
	{
		return CameraBobComponent->GetComponentRotation();
	}

	if (OwnerCharacter)
	{
		if (const APlayerController* PC = Cast<APlayerController>(OwnerCharacter->GetController()))
		{
			return PC->GetControlRotation();
		}
	}

	return FRotator::ZeroRotator;
}

FVector UProceduralSwayComponent::ResolveDirectionalBasisForward() const
{
	if (bOverrideRelativeDirections)
	{
		return SafeNormalOrFallback(OverrideForwardDirection, FVector::ForwardVector);
	}

	if (TargetComponent)
	{
		return TargetComponent->GetForwardVector();
	}

	if (OwnerCharacter)
	{
		return OwnerCharacter->GetActorForwardVector();
	}

	return FVector::ForwardVector;
}

FVector UProceduralSwayComponent::ResolveDirectionalBasisRight() const
{
	if (bOverrideRelativeDirections)
	{
		FVector Forward = SafeNormalOrFallback(OverrideForwardDirection, FVector::ForwardVector);
		FVector Right = SafeNormalOrFallback(OverrideRightDirection, FVector::RightVector);
		Right = (Right - Forward * FVector::DotProduct(Right, Forward)).GetSafeNormal();
		if (Right.IsNearlyZero())
		{
			Right = FVector::CrossProduct(SafeNormalOrFallback(OverrideUpDirection, FVector::UpVector), Forward).GetSafeNormal();
		}
		return SafeNormalOrFallback(Right, FVector::RightVector);
	}

	if (TargetComponent)
	{
		return TargetComponent->GetRightVector();
	}

	if (OwnerCharacter)
	{
		return OwnerCharacter->GetActorRightVector();
	}

	return FVector::RightVector;
}

FVector UProceduralSwayComponent::ResolveDirectionalBasisUp() const
{
	if (bOverrideRelativeDirections)
	{
		const FVector Forward = ResolveDirectionalBasisForward();
		const FVector Right = ResolveDirectionalBasisRight();
		FVector Up = SafeNormalOrFallback(OverrideUpDirection, FVector::CrossProduct(Forward, Right));
		Up = (Up - Forward * FVector::DotProduct(Up, Forward) - Right * FVector::DotProduct(Up, Right)).GetSafeNormal();
		if (Up.IsNearlyZero())
		{
			Up = FVector::CrossProduct(Forward, Right).GetSafeNormal();
		}
		return SafeNormalOrFallback(Up, FVector::UpVector);
	}

	if (TargetComponent)
	{
		return TargetComponent->GetUpVector();
	}

	if (OwnerCharacter)
	{
		return OwnerCharacter->GetActorUpVector();
	}

	return FVector::UpVector;
}

FVector UProceduralSwayComponent::ResolveMovementSourceVector() const
{
	const FVector Forward = ResolveDirectionalBasisForward();
	const FVector Right = ResolveDirectionalBasisRight();
	const FVector Up = ResolveDirectionalBasisUp();

	auto MakeWorldVectorFromInput = [&](const FVector& InputVector)
	{
		return Forward * InputVector.X + Right * InputVector.Y + Up * InputVector.Z;
	};

	switch (MovementSourceMode)
	{
	case EProceduralSwayMovementSourceMode::CustomInput:
		return MakeWorldVectorFromInput(CustomMovementInputVector);
	case EProceduralSwayMovementSourceMode::EnhancedInputAction:
		if (OwnerCharacter)
		{
			if (const APlayerController* PC = Cast<APlayerController>(OwnerCharacter->GetController()))
			{
				if (const UEnhancedPlayerInput* EnhancedPlayerInput = Cast<UEnhancedPlayerInput>(PC->PlayerInput))
				{
					if (EnhancedMovementInputAction)
					{
						const FInputActionValue ActionValue = EnhancedPlayerInput->GetActionValue(EnhancedMovementInputAction);
						switch (ActionValue.GetValueType())
						{
						case EInputActionValueType::Axis3D:
						{
							const FVector Value = ActionValue.Get<FVector>();
							return MakeWorldVectorFromInput(FVector(Value.Y, Value.X, Value.Z));
						}
						case EInputActionValueType::Axis2D:
						{
							const FVector2D Value = ActionValue.Get<FVector2D>();
							return MakeWorldVectorFromInput(FVector(Value.Y, Value.X, 0.0f));
						}
						case EInputActionValueType::Axis1D:
							return MakeWorldVectorFromInput(FVector(ActionValue.Get<float>(), 0.0f, 0.0f));
						default:
							break;
						}
					}
				}
			}
		}
		return FVector::ZeroVector;
	case EProceduralSwayMovementSourceMode::CustomVelocity:
		return CustomMovementVelocity;
	case EProceduralSwayMovementSourceMode::ActorVelocity:
	default:
		return OwnerCharacter ? OwnerCharacter->GetVelocity() : FVector::ZeroVector;
	}
}

FVector UProceduralSwayComponent::ResolveMovementSourceValues() const
{
	const FVector WorldVector = ResolveMovementSourceVector();

	switch (MovementSourceMode)
	{
	case EProceduralSwayMovementSourceMode::CustomInput:
		return FVector(
			ClampSignedUnit(CustomMovementInputVector.X),
			ClampSignedUnit(CustomMovementInputVector.Y),
			ClampSignedUnit(CustomMovementInputVector.Z));
	case EProceduralSwayMovementSourceMode::EnhancedInputAction:
	{
		const FVector Forward = ResolveDirectionalBasisForward();
		const FVector Right = ResolveDirectionalBasisRight();
		const FVector Up = ResolveDirectionalBasisUp();
		return FVector(
			ClampSignedUnit(FVector::DotProduct(WorldVector, Forward)),
			ClampSignedUnit(FVector::DotProduct(WorldVector, Right)),
			ClampSignedUnit(FVector::DotProduct(WorldVector, Up)));
	}
	case EProceduralSwayMovementSourceMode::CustomVelocity:
	case EProceduralSwayMovementSourceMode::ActorVelocity:
	default:
	{
		const float Normalization = FMath::Max(MovementVelocityNormalization, 1.0f);
		const FVector Forward = ResolveDirectionalBasisForward();
		const FVector Right = ResolveDirectionalBasisRight();
		const FVector Up = ResolveDirectionalBasisUp();
		return FVector(
			ClampSignedUnit(FVector::DotProduct(WorldVector, Forward) / Normalization),
			ClampSignedUnit(FVector::DotProduct(WorldVector, Right) / Normalization),
			ClampSignedUnit(FVector::DotProduct(WorldVector, Up) / Normalization));
	}
	}
}

FVector UProceduralSwayComponent::ComputeAcceleration(float DeltaTime, const FVector& CurrentVelocity)
{
	return (CurrentVelocity - PreviousVelocity) / DeltaTime;
}

FVector UProceduralSwayComponent::ComputeRotationRate(float DeltaTime, const FRotator& CurrentRotation)
{
	const FRotator Delta = (CurrentRotation - PreviousControlRotation).GetNormalized();
	return FVector(Delta.Pitch, Delta.Yaw, Delta.Roll) / DeltaTime;
}

float UProceduralSwayComponent::ResolveDirectionalSwaySourceValue(
	const FProceduralDirectionalSway& DirectionalSway,
	const FVector& MovementSourceValues,
	const FVector& CameraSourceValues) const
{
	float SourceValue = 0.0f;

	if (DirectionalSway.Source == EProceduralSwayInputSource::Movement)
	{
		switch (DirectionalSway.MovementSourceDirection)
		{
		case EProceduralSwayMovementDirection::ForwardBackward:
			SourceValue = MovementSourceValues.X;
			break;
		case EProceduralSwayMovementDirection::LeftRight:
			SourceValue = MovementSourceValues.Y;
			break;
		case EProceduralSwayMovementDirection::UpDown:
			SourceValue = MovementSourceValues.Z;
			break;
		}
	}
	else
	{
		switch (DirectionalSway.CameraSourceDirection)
		{
		case EProceduralSwayCameraDirection::Pitch:
			SourceValue = CameraSourceValues.X;
			break;
		case EProceduralSwayCameraDirection::Yaw:
			SourceValue = CameraSourceValues.Y;
			break;
		case EProceduralSwayCameraDirection::Roll:
			SourceValue = CameraSourceValues.Z;
			break;
		}
	}

	SourceValue *= DirectionalSway.InputScale;
	if (DirectionalSway.bInvert)
	{
		SourceValue *= -1.0f;
	}

	return ClampSignedUnit(SourceValue);
}

float UProceduralSwayComponent::ApplyDirectionalBlend(
	float CurrentValue, float TargetValue, float DeltaTime, const FProceduralDirectionalSway& DirectionalSway) const
{
	if (DirectionalSway.BlendSpeed <= KINDA_SMALL_NUMBER)
	{
		return TargetValue;
	}

	const float StepAlpha = FMath::Clamp(DeltaTime * DirectionalSway.BlendSpeed, 0.0f, 1.0f);
	return FMath::Lerp(CurrentValue, TargetValue, ApplyBlendMode(StepAlpha, DirectionalSway.BlendMode));
}

float UProceduralSwayComponent::ApplyBlendMode(float Alpha, EProceduralSwayBlendMode BlendMode) const
{
	switch (BlendMode)
	{
	case EProceduralSwayBlendMode::EaseIn:
		return Alpha * Alpha;
	case EProceduralSwayBlendMode::EaseOut:
		return 1.0f - FMath::Square(1.0f - Alpha);
	case EProceduralSwayBlendMode::EaseInOut:
		return FMath::InterpEaseInOut(0.0f, 1.0f, Alpha, 2.0f);
	case EProceduralSwayBlendMode::Sinusoidal:
		return FMath::InterpSinInOut(0.0f, 1.0f, Alpha);
	case EProceduralSwayBlendMode::Linear:
	default:
		return Alpha;
	}
}

void UProceduralSwayComponent::AccumulateDirectionalSways(
	float DeltaTime,
	const FVector& MovementSourceValues,
	const FVector& CameraSourceValues,
	FVector& InOutLocationOffset,
	FRotator& InOutRotationOffset)
{
	EnsureDirectionalSwayRuntimeState();

	if (DirectionalSways.IsEmpty() || DirectionalSwayWeight <= KINDA_SMALL_NUMBER)
	{
		return;
	}

	for (int32 Index = 0; Index < DirectionalSways.Num(); ++Index)
	{
		const FProceduralDirectionalSway& DirectionalSway = DirectionalSways[Index];
		if (!DirectionalSway.bEnabled)
		{
			DirectionalSwayRuntimeValues[Index] = 0.0f;
			continue;
		}

		const float SourceValue = ResolveDirectionalSwaySourceValue(
			DirectionalSway, MovementSourceValues, CameraSourceValues);
		const float TargetValue = SourceValue * DirectionalSway.Magnitude
			* DirectionalSway.Weight * DirectionalSwayWeight;
		const float RuntimeValue = ApplyDirectionalBlend(
			DirectionalSwayRuntimeValues[Index], TargetValue, DeltaTime, DirectionalSway);
		DirectionalSwayRuntimeValues[Index] = RuntimeValue;

		if (DirectionalSway.TransformType == EProceduralSwayTransformType::Location)
		{
			switch (DirectionalSway.LocationDirection)
			{
			case EProceduralSwayLocationDirection::Forward:
				InOutLocationOffset.X += RuntimeValue;
				break;
			case EProceduralSwayLocationDirection::Right:
				InOutLocationOffset.Y += RuntimeValue;
				break;
			case EProceduralSwayLocationDirection::Up:
				InOutLocationOffset.Z += RuntimeValue;
				break;
			}
		}
		else
		{
			switch (DirectionalSway.RotationDirection)
			{
			case EProceduralSwayRotationDirection::Pitch:
				InOutRotationOffset.Pitch += RuntimeValue;
				break;
			case EProceduralSwayRotationDirection::Yaw:
				InOutRotationOffset.Yaw += RuntimeValue;
				break;
			case EProceduralSwayRotationDirection::Roll:
				InOutRotationOffset.Roll += RuntimeValue;
				break;
			}
		}
	}
}

void UProceduralSwayComponent::UpdateMasterBlend(float DeltaTime)
{
	if (AutoResumeDelayRemaining >= 0.0f)
	{
		AutoResumeDelayRemaining -= DeltaTime;
		if (AutoResumeDelayRemaining <= 0.0f)
		{
			EnableSway(true, PendingResumeBlendDuration);
		}
	}

	if (bUseBlendDurationOverride && BlendDurationOverride > KINDA_SMALL_NUMBER)
	{
		CurrentBlendAlpha = FMath::FInterpConstantTo(
			CurrentBlendAlpha, TargetBlendAlpha, DeltaTime, 1.0f / BlendDurationOverride);

		if (FMath::IsNearlyEqual(CurrentBlendAlpha, TargetBlendAlpha, KINDA_SMALL_NUMBER))
		{
			CurrentBlendAlpha = TargetBlendAlpha;
			bUseBlendDurationOverride = false;
			BlendDurationOverride = -1.0f;
		}
		return;
	}

	CurrentBlendAlpha = FMath::FInterpTo(CurrentBlendAlpha, TargetBlendAlpha, DeltaTime, BlendSpeed);
}

void UProceduralSwayComponent::UpdateBobPhase(float DeltaTime, float SpeedRatio)
{
	if (SpeedRatio < KINDA_SMALL_NUMBER)
	{
		BobPhase = FMath::FInterpTo(BobPhase, 0.0f, DeltaTime, 4.0f);
		return;
	}

	const float FrequencyScale = FMath::Lerp(0.35f, 1.0f, SpeedRatio);
	BobPhase += DeltaTime * BobFrequency * FrequencyScale * 2.0f * PI;
	BobPhase = FMath::Fmod(BobPhase, 2.0f * PI);
}

FVector UProceduralSwayComponent::ComputeBobOffset(float SpeedRatio) const
{
	if (SpeedRatio < KINDA_SMALL_NUMBER)
	{
		return FVector::ZeroVector;
	}

	const float SwayWave = -FMath::Sin(BobPhase);
	const float StepWave = 0.5f - 0.5f * FMath::Cos(BobPhase * 2.0f);
	const float Vertical = -StepWave * BobAmplitude * SpeedRatio;
	const float Horizontal = SwayWave * BobHorizontalAmplitude * SpeedRatio;
	return FVector(0.0f, Horizontal, Vertical);
}

FRotator UProceduralSwayComponent::ComputeBobRotation(float SpeedRatio) const
{
	if (SpeedRatio < KINDA_SMALL_NUMBER)
	{
		return FRotator::ZeroRotator;
	}

	const float SwayWave = -FMath::Sin(BobPhase);
	const float StepWave = 0.5f - 0.5f * FMath::Cos(BobPhase * 2.0f);

	return FRotator(
		-StepWave * BobRollAmplitude * 0.12f * SpeedRatio,
		SwayWave * BobRollAmplitude * 0.10f * SpeedRatio,
		-SwayWave * BobRollAmplitude * SpeedRatio);
}

FVector UProceduralSwayComponent::ComputeCameraBobOffset(float SpeedRatio, bool bIsInAir) const
{
	if (!bEnableCameraHeadBob || SpeedRatio < KINDA_SMALL_NUMBER)
	{
		return FVector::ZeroVector;
	}

	const float AirborneScale = bIsInAir ? 0.2f : 1.0f;
	const float SwayWave = -FMath::Sin(BobPhase);
	const float StepWave = 0.5f - 0.5f * FMath::Cos(BobPhase * 2.0f);

	return FVector(
		-StepWave * CameraBobForwardAmplitude * SpeedRatio * AirborneScale,
		SwayWave * CameraBobHorizontalAmplitude * SpeedRatio * AirborneScale,
		-StepWave * CameraBobVerticalAmplitude * SpeedRatio * AirborneScale);
}

FRotator UProceduralSwayComponent::ComputeCameraLookTiltOffset() const
{
	if (!bEnableCameraLookTilt || FMath::IsNearlyZero(CurrentCameraLookTiltRoll))
	{
		return FRotator::ZeroRotator;
	}

	return FRotator(0.0f, 0.0f, CurrentCameraLookTiltRoll);
}

FRotator UProceduralSwayComponent::ComputeLandingCameraTiltOffset() const
{
	if (!bEnableLandingCameraTilt)
	{
		return FRotator::ZeroRotator;
	}

	return FRotator(
		LandingCameraTiltSpringState.Displacement.X,
		0.0f,
		LandingCameraTiltSpringState.Displacement.Z);
}

FVector UProceduralSwayComponent::ComputeLandingCameraShakeLocationOffset() const
{
	if (!bEnableLandingCameraShake
		|| LandingCameraShakeTimeRemaining <= KINDA_SMALL_NUMBER
		|| LandingCameraShakeDuration <= KINDA_SMALL_NUMBER
		|| LandingCameraShakeStrength <= KINDA_SMALL_NUMBER)
	{
		return FVector::ZeroVector;
	}

	const float Envelope = FMath::Square(LandingCameraShakeTimeRemaining / LandingCameraShakeDuration);
	const float Oscillation = LandingCameraShakeElapsed * LandingCameraShakeFrequency * UE_TWO_PI;
	const FVector Wave(
		FMath::Sin(Oscillation),
		FMath::Sin(Oscillation * 1.73f + HALF_PI),
		FMath::Cos(Oscillation * 2.12f));

	return FVector(
		Wave.X * LandingCameraShakeLocationAmplitude.X,
		Wave.Y * LandingCameraShakeLocationAmplitude.Y,
		Wave.Z * LandingCameraShakeLocationAmplitude.Z) * (Envelope * LandingCameraShakeStrength);
}

FRotator UProceduralSwayComponent::ComputeLandingCameraShakeRotationOffset() const
{
	if (!bEnableLandingCameraShake
		|| LandingCameraShakeTimeRemaining <= KINDA_SMALL_NUMBER
		|| LandingCameraShakeDuration <= KINDA_SMALL_NUMBER
		|| LandingCameraShakeStrength <= KINDA_SMALL_NUMBER)
	{
		return FRotator::ZeroRotator;
	}

	const float Envelope = FMath::Square(LandingCameraShakeTimeRemaining / LandingCameraShakeDuration);
	const float Oscillation = LandingCameraShakeElapsed * LandingCameraShakeFrequency * UE_TWO_PI;

	return FRotator(
		FMath::Cos(Oscillation * 1.31f) * LandingCameraShakeRotationAmplitude.Pitch,
		FMath::Sin(Oscillation * 1.11f) * LandingCameraShakeRotationAmplitude.Yaw,
		FMath::Sin(Oscillation * 1.89f + HALF_PI) * LandingCameraShakeRotationAmplitude.Roll)
		* (Envelope * LandingCameraShakeStrength);
}

float UProceduralSwayComponent::EvaluateSurfaceAvoidanceTargetAlpha() const
{
	if (!bEnableSurfaceAvoidance || SurfaceAvoidanceDistance <= KINDA_SMALL_NUMBER)
	{
		return 0.0f;
	}

	const UWorld* World = GetWorld();
	if (!World)
	{
		return 0.0f;
	}

	FVector TraceStart = FVector::ZeroVector;
	FVector TraceDirection = FVector::ForwardVector;

	if (CameraBobComponent)
	{
		TraceStart = CameraBobComponent->GetComponentLocation();
		TraceDirection = CameraBobComponent->GetForwardVector();
	}
	else if (OwnerCharacter)
	{
		TraceStart = OwnerCharacter->GetPawnViewLocation();
		TraceDirection = OwnerCharacter->GetViewRotation().Vector();
	}
	else if (const AActor* Owner = GetOwner())
	{
		TraceStart = Owner->GetActorLocation();
		TraceDirection = Owner->GetActorForwardVector();
	}
	else
	{
		return 0.0f;
	}

	const FVector TraceEnd = TraceStart + TraceDirection * SurfaceAvoidanceDistance;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ProceduralSwaySurfaceAvoidance), false, GetOwner());
	if (const UPrimitiveComponent* PrimitiveTargetComponent = Cast<UPrimitiveComponent>(TargetComponent))
	{
		QueryParams.AddIgnoredComponent(PrimitiveTargetComponent);
	}

	FHitResult HitResult;
	const bool bHit = SurfaceAvoidanceRadius > KINDA_SMALL_NUMBER
		? World->SweepSingleByChannel(
			HitResult,
			TraceStart,
			TraceEnd,
			FQuat::Identity,
			ECC_Visibility,
			FCollisionShape::MakeSphere(SurfaceAvoidanceRadius),
			QueryParams)
		: World->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams);

	if (!bHit)
	{
		return 0.0f;
	}

	const float HitDistance = HitResult.bBlockingHit ? HitResult.Distance : 0.0f;
	return 1.0f - FMath::Clamp(HitDistance / SurfaceAvoidanceDistance, 0.0f, 1.0f);
}

void UProceduralSwayComponent::UpdateSurfaceAvoidance(float DeltaTime)
{
	if (!bEnableSurfaceAvoidance)
	{
		SurfaceAvoidanceAlpha = FMath::FInterpTo(SurfaceAvoidanceAlpha, 0.0f, DeltaTime, SurfaceAvoidanceBlendSpeed);
		return;
	}

	const float TargetAlpha = EvaluateSurfaceAvoidanceTargetAlpha();
	SurfaceAvoidanceAlpha = FMath::FInterpTo(
		SurfaceAvoidanceAlpha,
		TargetAlpha,
		DeltaTime,
		FMath::Max(SurfaceAvoidanceBlendSpeed, 0.0f));
}

void UProceduralSwayComponent::DetectLanding(bool bIsInAir, float FallSpeed)
{
	if (bWasInAir && !bIsInAir)
	{
		const float Force = FMath::Abs(FallSpeed) * LandingImpactScale;
		TranslationSpring.Velocity += FVector(0.0f, 0.0f, -Force);
		RotationSpring.Velocity += FVector(Force * 0.3f, 0.0f, 0.0f);
		if (bEnableLandingCameraTilt)
		{
			const FVector MovementValues = ResolveMovementSourceValues();
			LandingCameraTiltSpringState.Velocity += FVector(
				Force * LandingCameraPitchScale,
				0.0f,
				Force * LandingCameraRollScale * MovementValues.Y);
		}
		if (bEnableLandingCameraShake && LandingCameraShakeDuration > KINDA_SMALL_NUMBER)
		{
			LandingCameraShakeTimeRemaining = LandingCameraShakeDuration;
			LandingCameraShakeElapsed = 0.0f;
			LandingCameraShakeStrength = FMath::Max(
				LandingCameraShakeStrength,
				FMath::Clamp(Force * LandingCameraShakeImpactScale, 0.0f, 2.0f));
		}
	}
}

void UProceduralSwayComponent::UpdateVitalsDrivenTuning(float DeltaTime, float SpeedRatio, bool bIsInAir)
{
	CacheVitalsDefaults();

	if (RecentHitTimeRemaining > 0.0f)
	{
		RecentHitTimeRemaining = FMath::Max(RecentHitTimeRemaining - DeltaTime, 0.0f);
	}

	if (bIsDeadState)
	{
		return;
	}

	const float HealthStressAlpha = 1.0f - GetHealthRatio();
	const float RecentHitAlpha = RecentHitBlendDuration > KINDA_SMALL_NUMBER
		? RecentHitTimeRemaining / RecentHitBlendDuration
		: 0.0f;
	const float AirborneAlpha = bIsInAir ? 1.0f : 0.0f;

	const float TargetMasterIntensity = BaseMasterIntensity
		+ SpeedRatio * MovementIntensityBonus
		+ AirborneAlpha * AirborneIntensityBonus
		+ HealthStressAlpha * LowHealthIntensityBonus
		+ RecentHitAlpha * RecentHitIntensityBonus;

	const float TargetTranslationForceScale = BaseTranslationForceScale
		* (1.0f + SpeedRatio * 0.2f + RecentHitAlpha * 0.4f);

	const float TargetRotationForceScale = BaseRotationForceScale
		* (1.0f + SpeedRatio * 0.15f + HealthStressAlpha * 0.15f + RecentHitAlpha * 0.45f);

	const float TargetBobFrequency = BaseBobFrequency
		* (1.0f + SpeedRatio * MovementBobFrequencyBonus + RecentHitAlpha * RecentHitBobFrequencyBonus);

	const float TargetBobAmplitude = BaseBobAmplitude
		* (1.0f + SpeedRatio * MovementBobAmplitudeBonus
			+ HealthStressAlpha * LowHealthBobAmplitudeBonus
			+ RecentHitAlpha * 0.15f);

	const float TargetBobHorizontalAmplitude = BaseBobHorizontalAmplitude
		* (1.0f + SpeedRatio * MovementBobAmplitudeBonus * 0.65f + RecentHitAlpha * 0.1f);
	const float TargetBobRollAmplitude = BaseBobRollAmplitude
		* (1.0f + SpeedRatio * MovementBobAmplitudeBonus * 0.5f + RecentHitAlpha * 0.08f);

	const float TargetBlendSpeed = BaseBlendSpeed * (1.0f + RecentHitAlpha * 0.35f);

	MasterIntensity = FMath::FInterpTo(MasterIntensity, TargetMasterIntensity, DeltaTime, 6.0f);
	TranslationForceScale = FMath::FInterpTo(TranslationForceScale, TargetTranslationForceScale, DeltaTime, 6.0f);
	RotationForceScale = FMath::FInterpTo(RotationForceScale, TargetRotationForceScale, DeltaTime, 6.0f);
	BobFrequency = FMath::FInterpTo(BobFrequency, TargetBobFrequency, DeltaTime, 5.0f);
	BobAmplitude = FMath::FInterpTo(BobAmplitude, TargetBobAmplitude, DeltaTime, 5.0f);
	BobHorizontalAmplitude = FMath::FInterpTo(BobHorizontalAmplitude, TargetBobHorizontalAmplitude, DeltaTime, 5.0f);
	BobRollAmplitude = FMath::FInterpTo(BobRollAmplitude, TargetBobRollAmplitude, DeltaTime, 5.0f);
	BlendSpeed = FMath::FInterpTo(BlendSpeed, TargetBlendSpeed, DeltaTime, 6.0f);
}

void UProceduralSwayComponent::HandleDeath(AActor* DamageCauser)
{
	if (bIsDeadState)
	{
		return;
	}

	bIsDeadState = true;
	CurrentHealth = 0.0f;
	RecentHitTimeRemaining = 0.0f;

	if (OwnerCharacter)
	{
		if (UCharacterMovementComponent* MovementComponent = OwnerCharacter->GetCharacterMovement())
		{
			MovementComponent->StopMovementImmediately();
			if (bDisableMovementOnDeath)
			{
				MovementComponent->DisableMovement();
			}
		}

		if (bDisableControllerInputOnDeath)
		{
			if (APlayerController* PlayerController = Cast<APlayerController>(OwnerCharacter->GetController()))
			{
				PlayerController->SetIgnoreMoveInput(true);
				PlayerController->SetIgnoreLookInput(true);
				OwnerCharacter->DisableInput(PlayerController);
			}
		}
	}

	SetSwayEnabled(false);
	OnDeath.Broadcast(this);
}

void UProceduralSwayComponent::RestoreFromDeath()
{
	if (!OwnerCharacter)
	{
		return;
	}

	if (UCharacterMovementComponent* MovementComponent = OwnerCharacter->GetCharacterMovement())
	{
		if (bDisableMovementOnDeath)
		{
			MovementComponent->SetMovementMode(MOVE_Walking);
		}
	}

	if (bDisableControllerInputOnDeath)
	{
		if (APlayerController* PlayerController = Cast<APlayerController>(OwnerCharacter->GetController()))
		{
			PlayerController->SetIgnoreMoveInput(false);
			PlayerController->SetIgnoreLookInput(false);
			OwnerCharacter->EnableInput(PlayerController);
		}
	}
}

void UProceduralSwayComponent::QueueDamageDirection(const FVector& WorldDirection)
{
	if (!WorldDirection.IsNearlyZero())
	{
		bHasQueuedDamageDirection = true;
		QueuedDamageDirection = WorldDirection.GetSafeNormal();
	}
}

FVector UProceduralSwayComponent::ConsumeQueuedDamageDirection(AActor* DamageCauser)
{
	if (bHasQueuedDamageDirection)
	{
		bHasQueuedDamageDirection = false;
		return QueuedDamageDirection.GetSafeNormal();
	}

	return ResolveFallbackDamageDirection(DamageCauser);
}

FVector UProceduralSwayComponent::ResolveFallbackDamageDirection(AActor* DamageCauser) const
{
	if (DamageCauser && GetOwner())
	{
		const FVector Direction = (GetOwner()->GetActorLocation() - DamageCauser->GetActorLocation()).GetSafeNormal();
		if (!Direction.IsNearlyZero())
		{
			return Direction;
		}
	}

	return GetOwner() ? -GetOwner()->GetActorForwardVector() : FVector::ForwardVector;
}

float UProceduralSwayComponent::ConsumeDamage(
	float DamageAmount, AActor* DamageCauser, const FVector& WorldDirectionOverride)
{
	if (DamageAmount <= 0.0f || bIsDeadState || MaxHealth <= 0.0f)
	{
		bHasQueuedDamageDirection = false;
		return 0.0f;
	}

	const UWorld* World = GetWorld();
	const float CurrentTimeSeconds = World ? World->GetTimeSeconds() : 0.0f;
	if (DamageInvulnerabilityWindow > 0.0f &&
		(CurrentTimeSeconds - LastDamageTime) < DamageInvulnerabilityWindow)
	{
		bHasQueuedDamageDirection = false;
		return 0.0f;
	}

	LastDamageTime = CurrentTimeSeconds;

	const FVector DamageDirection = WorldDirectionOverride.IsNearlyZero()
		? ConsumeQueuedDamageDirection(DamageCauser)
		: WorldDirectionOverride.GetSafeNormal();

	const float PreviousHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaxHealth);
	const float AppliedDamage = PreviousHealth - CurrentHealth;

	if (AppliedDamage <= 0.0f)
	{
		return 0.0f;
	}

	RecentHitTimeRemaining = RecentHitBlendDuration;

	const FVector LocalDirection = GetOwner()
		? GetOwner()->GetActorTransform().InverseTransformVectorNoScale(DamageDirection).GetSafeNormal()
		: FVector::ForwardVector;

	AddTranslationImpulse(FVector(
		LocalDirection.X * DamageTranslationImpulseScale * AppliedDamage,
		LocalDirection.Y * DamageTranslationImpulseScale * AppliedDamage,
		-DamageVerticalImpulseScale * AppliedDamage));

	AddRotationImpulse(FVector(
		-DamageRotationImpulseScale * AppliedDamage,
		LocalDirection.Y * DamageRotationImpulseScale * AppliedDamage,
		-LocalDirection.Y * DamageRotationImpulseScale * AppliedDamage * 0.9f));

	OnDamaged.Broadcast(this, AppliedDamage, DamageDirection, DamageCauser);
	OnHealthChanged.Broadcast(this, CurrentHealth, MaxHealth, -AppliedDamage);

	if (bCanDie && CurrentHealth <= 0.0f)
	{
		HandleDeath(DamageCauser);
	}

	return AppliedDamage;
}

void UProceduralSwayComponent::HandleAnyDamage(
	AActor* DamagedActor, float Damage, const UDamageType* DamageType,
	AController* InstigatedBy, AActor* DamageCauser)
{
	ConsumeDamage(Damage, DamageCauser, FVector::ZeroVector);
}

void UProceduralSwayComponent::HandlePointDamage(
	AActor* DamagedActor, float Damage, AController* InstigatedBy,
	FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName,
	FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser)
{
	QueueDamageDirection(ShotFromDirection);
}

void UProceduralSwayComponent::HandleRadialDamage(
	AActor* DamagedActor, float Damage, const UDamageType* DamageType,
	FVector Origin, const FHitResult& HitInfo, AController* InstigatedBy,
	AActor* DamageCauser)
{
	if (DamagedActor)
	{
		QueueDamageDirection((DamagedActor->GetActorLocation() - Origin).GetSafeNormal());
	}
}

void UProceduralSwayComponent::DrawDebugHUD()
{
	if (!GEngine || !OwnerCharacter)
	{
		return;
	}

	const float Speed = OwnerCharacter->GetVelocity().Size();
	GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Green,
		FString::Printf(TEXT("Speed: %.0f cm/s"), Speed));
	GEngine->AddOnScreenDebugMessage(2, 0.0f, FColor::Cyan,
		FString::Printf(TEXT("HP: %.0f/%.0f  Hit: %.2f"),
			CurrentHealth,
			MaxHealth,
			RecentHitBlendDuration > KINDA_SMALL_NUMBER ? RecentHitTimeRemaining / RecentHitBlendDuration : 0.0f));
	GEngine->AddOnScreenDebugMessage(3, 0.0f, FColor::Cyan,
		FString::Printf(TEXT("Sway T: %.1f %.1f %.1f  R: %.1f %.1f %.1f"),
			TranslationSpring.Displacement.X,
			TranslationSpring.Displacement.Y,
			TranslationSpring.Displacement.Z,
			RotationSpring.Displacement.X,
			RotationSpring.Displacement.Y,
			RotationSpring.Displacement.Z));
}
