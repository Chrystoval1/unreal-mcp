#pragma once

#include "CoreMinimal.h"
#include "EditorSubsystem.h"
#include "Sockets.h"
#include "SocketSubsystem.h"
#include "Http.h"
#include "Json.h"
#include "Interfaces/IPv4/IPv4Address.h"
#include "Interfaces/IPv4/IPv4Endpoint.h"
#include "Commands/UnrealMCPEditorCommands.h"
#include "Commands/UnrealMCPBlueprintCommands.h"
#include "Commands/UnrealMCPBlueprintNodeCommands.h"
#include "Commands/UnrealMCPProjectCommands.h"
#include "Commands/UnrealMCPUMGCommands.h"
#include "Commands/UnrealMCPSequencerCommands.h"
#include "Commands/UnrealMCPAnimationCommands.h"
#include "Commands/UnrealMCPGameplayDataCommands.h"
#include "Commands/UnrealMCPAICommands.h"
#include "Commands/UnrealMCPFXAudioCommands.h"
#include "Commands/UnrealMCPWorldCommands.h"
#include "Commands/UnrealMCPAdvancedCommands.h"
#include "UnrealMCPBridge.generated.h"

class FMCPServerRunnable;

/**
 * Editor subsystem for MCP Bridge
 * Handles communication between external tools and the Unreal Editor
 * through a TCP socket connection. Commands are received as JSON and
 * routed to appropriate command handlers.
 */
UCLASS()
class UNREALMCP_API UUnrealMCPBridge : public UEditorSubsystem
{
	GENERATED_BODY()

public:
	UUnrealMCPBridge();
	virtual ~UUnrealMCPBridge();

	// UEditorSubsystem implementation
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// Server functions
	void StartServer();
	void StopServer();
	bool IsRunning() const { return bIsRunning; }

	// Command execution
	FString ExecuteCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

	// --- Hardening (Phase 4) ---
	/** Set the shared-secret token required on every command (empty = legacy/no auth). */
	void SetBridgeToken(const FString& InToken);
	/** True if no token is configured (legacy) or the supplied token matches. */
	bool IsBridgeTokenValid(const FString& InToken) const;
	/** True if the editor is in a state where mutating commands are unsafe (PIE, etc.). */
	bool IsEditorBusy(FString& OutReason) const;

	// Synchronous dispatch helpers (must be called on the Game Thread).
	// RouteCommand maps a command name to its handler class and returns the raw handler result.
	TSharedPtr<FJsonObject> RouteCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);
	// DispatchWithMeta layers tracing, dry-run, undo/redo and batch grouping on top of RouteCommand.
	TSharedPtr<FJsonObject> DispatchWithMeta(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);
	// HandleBatch executes an array of sub-commands, optionally inside a single undo transaction.
	TSharedPtr<FJsonObject> HandleBatch(const TSharedPtr<FJsonObject>& Params);

private:
	// Server state
	bool bIsRunning;
	TSharedPtr<FSocket> ListenerSocket;
	TSharedPtr<FSocket> ConnectionSocket;
	FRunnableThread* ServerThread;

	// Server configuration
	FIPv4Address ServerAddress;
	uint16 Port;

	// Shared-secret token for the hardened bridge handshake (guarded for cross-thread access).
	FString BridgeToken;
	mutable FCriticalSection BridgeTokenLock;

	// Command handler instances
	TSharedPtr<FUnrealMCPEditorCommands> EditorCommands;
	TSharedPtr<FUnrealMCPBlueprintCommands> BlueprintCommands;
	TSharedPtr<FUnrealMCPBlueprintNodeCommands> BlueprintNodeCommands;
	TSharedPtr<FUnrealMCPProjectCommands> ProjectCommands;
	TSharedPtr<FUnrealMCPUMGCommands> UMGCommands;
	TSharedPtr<FUnrealMCPSequencerCommands> SequencerCommands;
	TSharedPtr<FUnrealMCPAnimationCommands> AnimationCommands;
	TSharedPtr<FUnrealMCPGameplayDataCommands> GameplayDataCommands;
	TSharedPtr<FUnrealMCPAICommands> AICommands;
	TSharedPtr<FUnrealMCPFXAudioCommands> FXAudioCommands;
	TSharedPtr<FUnrealMCPWorldCommands> WorldCommands;
	TSharedPtr<FUnrealMCPAdvancedCommands> AdvancedCommands;
};