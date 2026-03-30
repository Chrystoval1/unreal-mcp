#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "ProceduralSwayConfig.h"
#include "ProceduralWeaponAnimSettings.generated.h"

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Procedural Weapon Anim"))
class PROCEDURALWEAPONANIM_API UProceduralWeaponAnimSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	virtual FName GetCategoryName() const override;

#if WITH_EDITOR
	virtual FText GetSectionText() const override;
	virtual FText GetSectionDescription() const override;
	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

	UPROPERTY(EditAnywhere, Config, BlueprintReadOnly, Category = "Defaults", meta = (ShowOnlyInnerProperties))
	FProceduralSwayConfig DefaultSwaySettings;
};
