// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UnrealMCPSettings.generated.h"

/**
 * Log verbosity levels for the Unreal MCP plugin.
 * Mirrors the meaningful subset of ELogVerbosity for project-settings exposure.
 */
UENUM()
enum class EMCPLogLevel : uint8
{
	/** Only errors are logged. */
	Error UMETA(DisplayName = "Error"),
	/** Errors and warnings are logged. */
	Warning UMETA(DisplayName = "Warning"),
	/** Errors, warnings and standard display messages are logged. */
	Display UMETA(DisplayName = "Display"),
	/** All of the above plus verbose diagnostic messages are logged. */
	Verbose UMETA(DisplayName = "Verbose")
};

/**
 * Project settings for the Unreal MCP plugin.
 *
 * Exposed under Project Settings -> Plugins -> Unreal MCP. Stored in the
 * Engine config (DefaultEngine.ini) via the `config=Engine, defaultconfig`
 * specifiers. The MCP bridge and server runnable read these values to
 * configure the listen host/port, command timeout, and tracing/log behavior.
 */
UCLASS(config = Engine, defaultconfig, meta = (DisplayName = "Unreal MCP"))
class UNREALMCP_API UUnrealMCPSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UUnrealMCPSettings(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** Convenience accessor for the mutable default settings object. */
	static UUnrealMCPSettings* Get()
	{
		return GetMutableDefault<UUnrealMCPSettings>();
	}

	/** UDeveloperSettings interface: place this section under the "Plugins" category. */
	virtual FName GetCategoryName() const override;

	/** Host/interface the MCP TCP server binds to. */
	UPROPERTY(config, EditAnywhere, Category = "Connection", meta = (ToolTip = "Host/interface address the MCP TCP server binds to."))
	FString Host;

	/** TCP port the MCP server listens on. */
	UPROPERTY(config, EditAnywhere, Category = "Connection", meta = (ClampMin = "1", ClampMax = "65535", ToolTip = "TCP port the MCP server listens on."))
	int32 Port;

	/** Whether the MCP server should start automatically when the plugin loads. */
	UPROPERTY(config, EditAnywhere, Category = "Connection", meta = (ToolTip = "Automatically start the MCP server when the plugin loads."))
	bool bAutoStartServer;

	/** Verbosity level used by the MCP plugin's logging. */
	UPROPERTY(config, EditAnywhere, Category = "Diagnostics", meta = (ToolTip = "Verbosity level used by the MCP plugin's logging."))
	EMCPLogLevel LogLevel;

	/** Per-command timeout override in seconds. 0 means no override (use default behavior). */
	UPROPERTY(config, EditAnywhere, Category = "Diagnostics", meta = (ClampMin = "0.0", ToolTip = "Per-command timeout override in seconds. 0 means no override."))
	float CommandTimeoutSeconds;

	/** When enabled, each incoming command and its response are logged for tracing. */
	UPROPERTY(config, EditAnywhere, Category = "Diagnostics", meta = (ToolTip = "Log each incoming command and its response for tracing/debugging."))
	bool bEnableCommandTracing;
};
