#pragma once

#include "Modules/ModuleManager.h"

class FProceduralWeaponAnimModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
