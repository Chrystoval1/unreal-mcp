#include "UnrealMCPModule.h"
#include "UnrealMCPBridge.h"
#include "Host/FPythonHostManager.h"
#include "UI/SUnrealMCPChatPanel.h"

#include "Modules/ModuleManager.h"
#include "EditorSubsystem.h"
#include "Editor.h"
#include "ToolMenus.h"
#include "Framework/Docking/TabManager.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/Docking/SDockTab.h"
#include "Textures/SlateIcon.h"

#define LOCTEXT_NAMESPACE "FUnrealMCPModule"

static const FName UnrealMCPChatTabId("UnrealMCPChat");

void FUnrealMCPModule::StartupModule()
{
	UE_LOG(LogTemp, Display, TEXT("Unreal MCP Module has started"));

	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(
			UnrealMCPChatTabId,
			FOnSpawnTab::CreateRaw(this, &FUnrealMCPModule::OnSpawnChatTab))
		.SetDisplayName(LOCTEXT("ChatTabTitle", "MCP Chat"))
		.SetTooltipText(LOCTEXT("ChatTabTooltip", "Chat with an AI that drives the Unreal MCP tools."))
		.SetMenuType(ETabSpawnerMenuType::Hidden);

	// Defer the Window-menu entry until ToolMenus is ready.
	UToolMenus::RegisterStartupCallback(
		FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FUnrealMCPModule::RegisterMenus));
}

void FUnrealMCPModule::ShutdownModule()
{
	UE_LOG(LogTemp, Display, TEXT("Unreal MCP Module has shut down"));

	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);

	if (FSlateApplication::IsInitialized())
	{
		FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(UnrealMCPChatTabId);
	}

	if (HostManager.IsValid())
	{
		HostManager->Stop();
		HostManager.Reset();
	}
}

void FUnrealMCPModule::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);

	UToolMenus* ToolMenus = UToolMenus::Get();
	if (!ToolMenus)
	{
		return;
	}

	UToolMenu* WindowMenu = ToolMenus->ExtendMenu("LevelEditor.MainMenu.Window");
	if (!WindowMenu)
	{
		return;
	}

	FToolMenuSection& Section = WindowMenu->FindOrAddSection(
		"UnrealMCP", LOCTEXT("MCPMenuSection", "Unreal MCP"));
	Section.AddMenuEntry(
		"OpenMCPChat",
		LOCTEXT("OpenMCPChat", "MCP Chat"),
		LOCTEXT("OpenMCPChatTip", "Open the in-editor AI chat panel."),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateLambda([]()
		{
			FGlobalTabmanager::Get()->TryInvokeTab(UnrealMCPChatTabId);
		})));
}

TSharedRef<SDockTab> FUnrealMCPModule::OnSpawnChatTab(const FSpawnTabArgs& Args)
{
	if (!HostManager.IsValid())
	{
		HostManager = MakeShared<FPythonHostManager>();
	}
	HostManager->Start();  // idempotent; launches the bundled Python host if needed

	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SUnrealMCPChatPanel, HostManager)
		];
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FUnrealMCPModule, UnrealMCP)
