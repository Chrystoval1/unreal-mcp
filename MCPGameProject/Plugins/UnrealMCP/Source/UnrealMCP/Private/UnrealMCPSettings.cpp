// Copyright Epic Games, Inc. All Rights Reserved.

#include "UnrealMCPSettings.h"

UUnrealMCPSettings::UUnrealMCPSettings(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, Host(TEXT("127.0.0.1"))
	, bBlockCommandsDuringPlay(true)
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

#if WITH_EDITOR
void UUnrealMCPSettings::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	const FName PropertyName = PropertyChangedEvent.GetPropertyName();
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UUnrealMCPSettings, Host))
	{
		const bool bLoopback = Host.IsEmpty() || Host == TEXT("127.0.0.1") || Host == TEXT("localhost") || Host == TEXT("::1");
		if (!bLoopback)
		{
			UE_LOG(LogTemp, Warning,
				TEXT("UnrealMCP SECURITY WARNING: bridge Host is set to '%s' (not loopback). This exposes editor control — which can execute code — to your network and enables DNS-rebinding attacks. Set it back to 127.0.0.1 unless you fully understand the risk."),
				*Host);
		}
	}
}
#endif
