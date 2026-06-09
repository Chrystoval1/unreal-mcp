// Copyright Epic Games, Inc. All Rights Reserved.

#include "Host/FPythonHostManager.h"

#include "UnrealMCPBridge.h"
#include "Editor.h"
#include "Misc/Guid.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformFileManager.h"
#include "GenericPlatform/GenericPlatformFile.h"
#include "Interfaces/IPluginManager.h"
#include "Sockets.h"
#include "SocketSubsystem.h"
#include "Interfaces/IPv4/IPv4Endpoint.h"
#include "Interfaces/IPv4/IPv4Address.h"

FPythonHostManager::~FPythonHostManager()
{
	Stop();
}

bool FPythonHostManager::IsRunning() const
{
	return ProcHandle.IsValid() && FPlatformProcess::IsProcRunning(const_cast<FProcHandle&>(ProcHandle));
}

bool FPythonHostManager::Start()
{
	if (IsRunning())
	{
		return true;
	}

	FString Program;
	FString ArgsPrefix;
	if (!ResolveInterpreterAndScript(Program, ArgsPrefix))
	{
		UE_LOG(LogTemp, Error, TEXT("FPythonHostManager: could not locate the Python host. Is the plugin Python/ folder present?"));
		return false;
	}

	Port = FindFreeLoopbackPort();
	if (Port <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("FPythonHostManager: failed to find a free loopback port"));
		return false;
	}

	SessionToken = MakeToken();
	BridgeToken = MakeToken();

	// Token handoff via a 0600 temp file the host reads once and unlinks (§2.10).
	const FString TokenFile = FPaths::CreateTempFilename(*FPaths::ProjectIntermediateDir(), TEXT("mcpchat_"), TEXT(".json"));
	if (!WriteTokenFile(TokenFile))
	{
		UE_LOG(LogTemp, Error, TEXT("FPythonHostManager: failed to write token file"));
		return false;
	}

	// Install the bridge token so the TCP bridge rejects unauthenticated callers.
	if (GEditor)
	{
		if (UUnrealMCPBridge* Bridge = GEditor->GetEditorSubsystem<UUnrealMCPBridge>())
		{
			Bridge->SetBridgeToken(BridgeToken);
		}
	}

	const FString Args = FString::Printf(
		TEXT("%s--host 127.0.0.1 --port %d --token-file \"%s\""),
		*ArgsPrefix, Port, *TokenFile);

	const bool bLaunchHidden = true;
	const bool bLaunchReallyHidden = true;
	uint32 OutProcId = 0;
	ProcHandle = FPlatformProcess::CreateProc(
		*Program, *Args, /*bLaunchDetached*/ false, bLaunchHidden, bLaunchReallyHidden,
		&OutProcId, /*PriorityModifier*/ 0, /*OptionalWorkingDirectory*/ nullptr, /*PipeWrite*/ nullptr);

	if (!ProcHandle.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("FPythonHostManager: CreateProc failed for %s"), *Program);
		return false;
	}

	ProcId = OutProcId;
	URL = FString::Printf(TEXT("http://127.0.0.1:%d"), Port);
	UE_LOG(LogTemp, Display, TEXT("FPythonHostManager: launched host (pid %u) at %s"), ProcId, *URL);
	return true;
}

void FPythonHostManager::Stop()
{
	if (ProcHandle.IsValid())
	{
		if (FPlatformProcess::IsProcRunning(ProcHandle))
		{
			FPlatformProcess::TerminateProc(ProcHandle, /*KillTree*/ true);
		}
		FPlatformProcess::CloseProc(ProcHandle);
		ProcHandle.Reset();
	}
	ProcId = 0;
	URL.Reset();
	SessionToken.Reset();
}

bool FPythonHostManager::ResolveInterpreterAndScript(FString& OutProgram, FString& OutArgsPrefix) const
{
	TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("UnrealMCP"));
	if (!Plugin.IsValid())
	{
		return false;
	}
	const FString PluginDir = Plugin->GetBaseDir();
	const FString PythonDir = FPaths::Combine(PluginDir, TEXT("Python"));
	const FString Script = FPaths::Combine(PythonDir, TEXT("web_host.py"));
	IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();

	// 1) Bundled, self-contained interpreter shipped with the plugin (preferred).
#if PLATFORM_WINDOWS
	const FString BundledPy = FPaths::Combine(PluginDir, TEXT("Binaries"), TEXT("Win64"), TEXT("PythonHost"), TEXT("python.exe"));
	const FString VenvPy = FPaths::Combine(PythonDir, TEXT(".venv"), TEXT("Scripts"), TEXT("python.exe"));
#else
	const FString BundledPy = FPaths::Combine(PluginDir, TEXT("Binaries"),
#if PLATFORM_MAC
		TEXT("Mac"),
#else
		TEXT("Linux"),
#endif
		TEXT("PythonHost"), TEXT("bin"), TEXT("python3"));
	const FString VenvPy = FPaths::Combine(PythonDir, TEXT(".venv"), TEXT("bin"), TEXT("python3"));
#endif

	if (PlatformFile.FileExists(*Script))
	{
		if (PlatformFile.FileExists(*BundledPy))
		{
			OutProgram = BundledPy;
			OutArgsPrefix = FString::Printf(TEXT("\"%s\" "), *Script);
			return true;
		}
		// 2) Developer virtualenv next to the script.
		if (PlatformFile.FileExists(*VenvPy))
		{
			OutProgram = VenvPy;
			OutArgsPrefix = FString::Printf(TEXT("\"%s\" "), *Script);
			return true;
		}
		// 3) System Python on PATH (developer fallback).
#if PLATFORM_WINDOWS
		OutProgram = TEXT("python.exe");
#else
		OutProgram = TEXT("python3");
#endif
		OutArgsPrefix = FString::Printf(TEXT("\"%s\" "), *Script);
		return true;
	}
	return false;
}

int32 FPythonHostManager::FindFreeLoopbackPort()
{
	ISocketSubsystem* SocketSub = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
	if (!SocketSub)
	{
		return 0;
	}
	FSocket* Socket = SocketSub->CreateSocket(NAME_Stream, TEXT("MCPPortProbe"), false);
	if (!Socket)
	{
		return 0;
	}
	int32 Port = 0;
	FIPv4Endpoint Endpoint(FIPv4Address(127, 0, 0, 1), 0);
	if (Socket->Bind(*Endpoint.ToInternetAddr()))
	{
		TSharedRef<FInternetAddr> Bound = SocketSub->CreateInternetAddr();
		Socket->GetAddress(*Bound);
		Port = Bound->GetPort();
	}
	Socket->Close();
	SocketSub->DestroySocket(Socket);
	return Port;
}

FString FPythonHostManager::MakeToken()
{
	// 256 bits of entropy: two GUIDs, hex, no dashes.
	return (FGuid::NewGuid().ToString(EGuidFormats::Digits) + FGuid::NewGuid().ToString(EGuidFormats::Digits)).ToLower();
}

bool FPythonHostManager::WriteTokenFile(const FString& Path) const
{
	const FString Json = FString::Printf(
		TEXT("{\"session_token\": \"%s\", \"bridge_token\": \"%s\"}"), *SessionToken, *BridgeToken);
	if (!FFileHelper::SaveStringToFile(Json, *Path, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM))
	{
		return false;
	}
#if PLATFORM_MAC || PLATFORM_LINUX
	// Best-effort owner-only permissions on the token file.
	IFileManager::Get().GetTimeStamp(*Path); // ensure exists
	chmod(TCHAR_TO_UTF8(*Path), 0600);
#endif
	return true;
}
