#include "MCPDamageTestZone.h"

#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "ProceduralSwayComponent.h"
#include "UObject/ConstructorHelpers.h"

AMCPDamageTestZone::AMCPDamageTestZone()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(RootScene);

	TriggerComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	TriggerComponent->SetupAttachment(RootComponent);
	TriggerComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerComponent->SetCollisionObjectType(ECC_WorldDynamic);
	TriggerComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TriggerComponent->SetGenerateOverlapEvents(true);
	TriggerComponent->SetBoxExtent(TriggerExtent);
	TriggerComponent->OnComponentBeginOverlap.AddDynamic(this, &AMCPDamageTestZone::HandleTriggerBeginOverlap);

	VisualMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
	VisualMeshComponent->SetupAttachment(RootComponent);
	VisualMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	VisualMeshComponent->SetGenerateOverlapEvents(false);
	VisualMeshComponent->SetCastShadow(false);

	LabelComponent = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
	LabelComponent->SetupAttachment(RootComponent);
	LabelComponent->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	LabelComponent->SetVerticalAlignment(EVerticalTextAligment::EVRTA_TextCenter);
	LabelComponent->SetWorldSize(42.0f);
	LabelComponent->SetText(FText::FromString(TEXT("Damage Zone")));

	AccentLightComponent = CreateDefaultSubobject<UPointLightComponent>(TEXT("AccentLight"));
	AccentLightComponent->SetupAttachment(RootComponent);
	AccentLightComponent->SetCastShadows(false);
	AccentLightComponent->SetIntensity(4000.0f);
	AccentLightComponent->SetAttenuationRadius(300.0f);
	AccentLightComponent->SetSourceRadius(48.0f);
	AccentLightComponent->SetSoftSourceRadius(64.0f);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeFinder.Succeeded())
	{
		VisualMeshComponent->SetStaticMesh(CubeFinder.Object);
	}

	static ConstructorHelpers::FObjectFinderOptional<UMaterialInterface> ShapeMaterialFinder(
		TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (ShapeMaterialFinder.Succeeded())
	{
		VisualMeshComponent->SetMaterial(0, ShapeMaterialFinder.Get());
	}

	RefreshVisuals();
}

void AMCPDamageTestZone::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	RefreshVisuals();
}

void AMCPDamageTestZone::ConfigureZone(
	EMCPDamageTestZoneMode InZoneMode,
	float InEffectMagnitude,
	const FLinearColor& InZoneColor,
	const FString& InZoneLabel)
{
	ZoneMode = InZoneMode;
	EffectMagnitude = FMath::Max(InEffectMagnitude, 0.0f);
	ZoneColor = InZoneColor;
	ZoneLabel = InZoneLabel;
	RefreshVisuals();
}

void AMCPDamageTestZone::HandleTriggerBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (!CanAffectActor(OtherActor))
	{
		return;
	}

	const double CurrentTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0;
	if (const double* LastTriggerTime = LastTriggerTimes.Find(OtherActor))
	{
		if ((CurrentTime - *LastTriggerTime) < RepeatCooldown)
		{
			return;
		}
	}

	const float AppliedAmount = ApplyZoneEffect(OtherActor);
	if (AppliedAmount > 0.0f || ZoneMode == EMCPDamageTestZoneMode::RestoreFull)
	{
		LastTriggerTimes.FindOrAdd(OtherActor) = CurrentTime;
	}
}

float AMCPDamageTestZone::ApplyZoneEffect(AActor* OtherActor)
{
	UProceduralSwayComponent* SwayComponent =
		OtherActor ? OtherActor->FindComponentByClass<UProceduralSwayComponent>() : nullptr;
	if (!SwayComponent)
	{
		return 0.0f;
	}

	switch (ZoneMode)
	{
	case EMCPDamageTestZoneMode::Damage:
		return SwayComponent->ApplyDirectDamage(EffectMagnitude, ResolveWorldDirection(OtherActor), this);

	case EMCPDamageTestZoneMode::Heal:
		return SwayComponent->Heal(EffectMagnitude);

	case EMCPDamageTestZoneMode::RestoreFull:
		SwayComponent->RestoreFullHealth();
		return EffectMagnitude > 0.0f ? EffectMagnitude : SwayComponent->MaxHealth;

	default:
		return 0.0f;
	}
}

FString AMCPDamageTestZone::BuildDisplayLabel() const
{
	const FString Header = ZoneLabel.IsEmpty()
		? TEXT("Damage Test")
		: ZoneLabel;

	switch (ZoneMode)
	{
	case EMCPDamageTestZoneMode::Damage:
		return FString::Printf(TEXT("%s\n-%.0f HP"), *Header, EffectMagnitude);

	case EMCPDamageTestZoneMode::Heal:
		return FString::Printf(TEXT("%s\n+%.0f HP"), *Header, EffectMagnitude);

	case EMCPDamageTestZoneMode::RestoreFull:
		return FString::Printf(TEXT("%s\nFull Reset"), *Header);

	default:
		return Header;
	}
}

bool AMCPDamageTestZone::CanAffectActor(AActor* OtherActor) const
{
	return OtherActor && OtherActor != this && OtherActor->FindComponentByClass<UProceduralSwayComponent>() != nullptr;
}

void AMCPDamageTestZone::RefreshVisuals()
{
	const FVector SafeExtent(
		FMath::Max(TriggerExtent.X, 35.0f),
		FMath::Max(TriggerExtent.Y, 35.0f),
		FMath::Max(TriggerExtent.Z, 12.0f));

	if (TriggerComponent)
	{
		TriggerComponent->SetBoxExtent(SafeExtent);
	}

	if (VisualMeshComponent)
	{
		VisualMeshComponent->SetRelativeScale3D(FVector(
			SafeExtent.X / 50.0f,
			SafeExtent.Y / 50.0f,
			SafeExtent.Z / 50.0f));

		if (!ZoneMaterialInstance)
		{
			ZoneMaterialInstance = VisualMeshComponent->CreateAndSetMaterialInstanceDynamic(0);
		}

		if (ZoneMaterialInstance)
		{
			ZoneMaterialInstance->SetVectorParameterValue(TEXT("Color"), ZoneColor);
			ZoneMaterialInstance->SetVectorParameterValue(TEXT("BaseColor"), ZoneColor);
			ZoneMaterialInstance->SetVectorParameterValue(TEXT("Tint"), ZoneColor);
			ZoneMaterialInstance->SetVectorParameterValue(TEXT("EmissiveColor"), ZoneColor * 0.75f);
		}
	}

	if (LabelComponent)
	{
		LabelComponent->SetRelativeLocation(FVector(0.0f, 0.0f, SafeExtent.Z + 46.0f));
		LabelComponent->SetText(FText::FromString(BuildDisplayLabel()));
		LabelComponent->SetTextRenderColor(ZoneColor.ToFColor(true));
	}

	if (AccentLightComponent)
	{
		AccentLightComponent->SetRelativeLocation(FVector(0.0f, 0.0f, SafeExtent.Z + 32.0f));
		AccentLightComponent->SetLightColor(ZoneColor);
	}
}

FVector AMCPDamageTestZone::ResolveWorldDirection(AActor* OtherActor) const
{
	if (!OtherActor)
	{
		return FVector::ZeroVector;
	}

	const FVector Direction = (OtherActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	return Direction.IsNearlyZero() ? -OtherActor->GetActorForwardVector() : Direction;
}
