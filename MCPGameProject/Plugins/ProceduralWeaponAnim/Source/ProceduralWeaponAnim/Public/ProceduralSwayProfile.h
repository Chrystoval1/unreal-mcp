#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProceduralSwayConfig.h"
#include "ProceduralSwayProfile.generated.h"

UCLASS(BlueprintType, meta = (DisplayName = "Procedural Sway Profile"))
class PROCEDURALWEAPONANIM_API UProceduralSwayProfile : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Procedural Sway")
	FText ProfileDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Procedural Sway", meta = (ShowOnlyInnerProperties))
	FProceduralSwayConfig Settings;
};
