// Copyright Epic Games, Inc. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "HAL/PlatformProcess.h"

/**
 * Owns the lifecycle of the bundled Python web-chat host process.
 *
 * Responsibilities:
 *   - pick a free loopback port,
 *   - generate a per-session token + a bridge handshake token,
 *   - hand both to the host via a 0600 token file (read-once-then-unlink),
 *   - install the bridge token on the running UUnrealMCPBridge,
 *   - launch the host (hidden) and keep its handle,
 *   - terminate it on shutdown (no orphan process).
 *
 * The SPA polls /health for readiness; this manager only needs to start/stop
 * the process and expose the URL + session token to the chat panel.
 *
 * NOTE: editor-only C++; must be compiled inside Unreal Engine 5.5+.
 */
class FPythonHostManager
{
public:
	FPythonHostManager() = default;
	~FPythonHostManager();

	/** Launch the host if not already running. Returns true on a live process. */
	bool Start();

	/** Terminate the host process (idempotent). */
	void Stop();

	/** True if the child process is currently alive. */
	bool IsRunning() const;

	/** http://127.0.0.1:<port> once started, otherwise empty. */
	const FString& GetURL() const { return URL; }

	/** The per-session bearer token the SPA must present, or empty. */
	const FString& GetSessionToken() const { return SessionToken; }

private:
	bool ResolveInterpreterAndScript(FString& OutProgram, FString& OutArgsPrefix) const;
	static int32 FindFreeLoopbackPort();
	static FString MakeToken();
	bool WriteTokenFile(const FString& Path) const;

	FProcHandle ProcHandle;
	uint32 ProcId = 0;
	int32 Port = 0;
	FString URL;
	FString SessionToken;
	FString BridgeToken;
};
