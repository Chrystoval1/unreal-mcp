#include "ProceduralWeaponAnimSettings.h"

FName UProceduralWeaponAnimSettings::GetCategoryName() const
{
	return TEXT("Plugins");
}

#if WITH_EDITOR
FText UProceduralWeaponAnimSettings::GetSectionText() const
{
	return NSLOCTEXT("ProceduralWeaponAnim", "SettingsSectionName", "Procedural Weapon Anim");
}

FText UProceduralWeaponAnimSettings::GetSectionDescription() const
{
	return NSLOCTEXT(
		"ProceduralWeaponAnim",
		"SettingsSectionDescription",
		"Global fallback defaults loaded from config files when no Procedural Sway Profile data asset is assigned. Preferred workflow: create Procedural Sway Profile assets per weapon or character in the Content Browser.");
}

void UProceduralWeaponAnimSettings::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	SaveConfig();
}
#endif
