// Copyright Epic Games, Inc. All Rights Reserved.

#include "UnrealMCPSettings.h"

UUnrealMCPSettings::UUnrealMCPSettings(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, Host(TEXT("127.0.0.1"))
	, Port(55557)
	, bAutoStartServer(true)
	, LogLevel(EMCPLogLevel::Display)
	, CommandTimeoutSeconds(0.0f)
	, bEnableCommandTracing(false)
{
}

FName UUnrealMCPSettings::GetCategoryName() const
{
	static const FName NAME_Plugins("Plugins");
	return NAME_Plugins;
}
