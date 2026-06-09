// Copyright Epic Games, Inc. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class FPythonHostManager;
class SWebBrowser;
class SWidgetSwitcher;

/**
 * The dockable "MCP Chat" panel content.
 *
 * Hosts an SWebBrowser (CEF) pointed at the local Python chat host, injecting the
 * per-session token as a JS global on load (window.__MCP_SESSION_TOKEN__). If CEF
 * is unavailable or the page fails to load, it falls back to a native Slate status
 * widget with an "Open in browser" button (FPlatformProcess::LaunchURL).
 *
 * NOTE: editor-only C++; must be compiled inside Unreal Engine 5.5+.
 */
class SUnrealMCPChatPanel : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SUnrealMCPChatPanel) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, TSharedPtr<FPythonHostManager> InHost);

private:
	void OnLoadCompleted();
	void OnLoadError();
	FReply OnOpenInBrowserClicked();

	TSharedPtr<FPythonHostManager> Host;
	TSharedPtr<SWebBrowser> Browser;
	TSharedPtr<SWidgetSwitcher> Switcher;
	FString URL;
	FString SessionToken;
};
