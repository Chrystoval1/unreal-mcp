#pragma once

#include "CoreMinimal.h"
#include "SpringDamperState.generated.h"

/**
 * Describes a critically-damped or under-damped spring on a single FVector channel.
 * Used internally by UProceduralSwayComponent to simulate oscillation.
 *
 * Physics model per axis:
 *   Force     = -Stiffness * Displacement - Damping * Velocity + ExternalForce
 *   Accel     = Force / Mass
 *   Velocity += Accel * DeltaTime
 *   Displacement += Velocity * DeltaTime
 */
USTRUCT(BlueprintType)
struct PROCEDURALWEAPONANIM_API FSpringDamperState
{
	GENERATED_BODY()

	/** Current displacement from rest position (cm). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector Displacement = FVector::ZeroVector;

	/** Current velocity of the spring (cm/s). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector Velocity = FVector::ZeroVector;

	/** Spring constant (higher = stiffer, snappier return). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0"))
	float Stiffness = 120.0f;

	/** Damping coefficient (higher = less oscillation). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0"))
	float Damping = 10.0f;

	/** Virtual mass of the weapon tip (higher = more inertia). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.01"))
	float Mass = 1.0f;

	/** Hard clamp on displacement magnitude (cm). Prevents blow-up. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0"))
	float MaxDisplacement = 15.0f;

	/**
	 * Advance the spring by DeltaTime seconds under ExternalForce.
	 * Uses semi-implicit Euler for stability.
	 */
	void Tick(float DeltaTime, const FVector& ExternalForce)
	{
		const FVector SpringForce = -Stiffness * Displacement;
		const FVector DampingForce = -Damping * Velocity;
		const FVector TotalForce = SpringForce + DampingForce + ExternalForce;
		const FVector Acceleration = TotalForce / Mass;

		// Semi-implicit Euler: update velocity first, then position.
		Velocity += Acceleration * DeltaTime;
		Displacement += Velocity * DeltaTime;

		// Clamp displacement to prevent spring blow-up.
		const float DisplacementLen = Displacement.Size();
		if (DisplacementLen > MaxDisplacement)
		{
			Displacement = Displacement.GetSafeNormal() * MaxDisplacement;
			// Kill velocity component along displacement to prevent fighting the clamp.
			const FVector Dir = Displacement.GetSafeNormal();
			const float VelAlongDisp = FVector::DotProduct(Velocity, Dir);
			if (VelAlongDisp > 0.0f)
			{
				Velocity -= Dir * VelAlongDisp;
			}
		}
	}

	/** Reset to rest. */
	void Reset()
	{
		Displacement = FVector::ZeroVector;
		Velocity = FVector::ZeroVector;
	}
};
