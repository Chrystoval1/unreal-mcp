#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MCPDamageTestZone.generated.h"

class UBoxComponent;
class UMaterialInstanceDynamic;
class UPointLightComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

UENUM(BlueprintType)
enum class EMCPDamageTestZoneMode : uint8
{
	Damage,
	Heal,
	RestoreFull
};

UCLASS()
class MCPGAMEPROJECT_API AMCPDamageTestZone : public AActor
{
	GENERATED_BODY()

public:
	AMCPDamageTestZone();

	virtual void OnConstruction(const FTransform& Transform) override;

	void ConfigureZone(
		EMCPDamageTestZoneMode InZoneMode,
		float InEffectMagnitude,
		const FLinearColor& InZoneColor,
		const FString& InZoneLabel);

private:
	UFUNCTION()
	void HandleTriggerBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	float ApplyZoneEffect(AActor* OtherActor);
	FString BuildDisplayLabel() const;
	bool CanAffectActor(AActor* OtherActor) const;
	void RefreshVisuals();
	FVector ResolveWorldDirection(AActor* OtherActor) const;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UBoxComponent> TriggerComponent;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> VisualMeshComponent;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UTextRenderComponent> LabelComponent;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UPointLightComponent> AccentLightComponent;

	UPROPERTY(EditAnywhere, Category = "Damage Zone")
	EMCPDamageTestZoneMode ZoneMode = EMCPDamageTestZoneMode::Damage;

	UPROPERTY(EditAnywhere, Category = "Damage Zone", meta = (ClampMin = "0.0"))
	float EffectMagnitude = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Damage Zone")
	FLinearColor ZoneColor = FLinearColor(0.20f, 0.95f, 0.35f, 1.0f);

	UPROPERTY(EditAnywhere, Category = "Damage Zone")
	FString ZoneLabel;

	UPROPERTY(EditAnywhere, Category = "Damage Zone", meta = (ClampMin = "0.1"))
	float RepeatCooldown = 0.75f;

	UPROPERTY(EditAnywhere, Category = "Damage Zone")
	FVector TriggerExtent = FVector(110.0f, 110.0f, 28.0f);

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> ZoneMaterialInstance;

	TMap<TWeakObjectPtr<AActor>, double> LastTriggerTimes;
};
