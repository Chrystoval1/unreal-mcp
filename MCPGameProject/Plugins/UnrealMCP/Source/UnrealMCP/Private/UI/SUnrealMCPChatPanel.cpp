// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/SUnrealMCPChatPanel.h"
#include "Host/FPythonHostManager.h"

#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBox.h"
#include "Misc/Paths.h"
#include "HAL/PlatformProcess.h"
#include "Async/Async.h"

#if WITH_EDITOR
#include "SWebBrowser.h"
#endif

#define LOCTEXT_NAMESPACE "UnrealMCPChat"

namespace
{
	constexpr int32 IndexBrowser = 0;
	constexpr int32 IndexFallback = 1;
}

void SUnrealMCPChatPanel::Construct(const FArguments& InArgs, TSharedPtr<FPythonHostManager> InHost)
{
	Host = InHost;
	URL = Host.IsValid() ? Host->GetURL() : FString();
	SessionToken = Host.IsValid() ? Host->GetSessionToken() : FString();

	TSharedRef<SWidget> FallbackWidget =
		SNew(SBox)
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(8)
			[
				SNew(STextBlock)
				.AutoWrapText(true)
				.Text(LOCTEXT("CefUnavailable",
					"The embedded web view is unavailable. You can open the chat in your default browser instead."))
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(8)
			[
				SNew(SButton)
				.Text(LOCTEXT("OpenInBrowser", "Open chat in browser"))
				.OnClicked(this, &SUnrealMCPChatPanel::OnOpenInBrowserClicked)
			]
		];

	TSharedRef<SWidget> BrowserWidget = FallbackWidget;
#if WITH_EDITOR
	SAssignNew(Browser, SWebBrowser)
		.InitialURL(URL)
		.ShowControls(false)
		.SupportsTransparency(false)
		.OnLoadCompleted(FSimpleDelegate::CreateSP(this, &SUnrealMCPChatPanel::OnLoadCompleted))
		.OnLoadError(FSimpleDelegate::CreateSP(this, &SUnrealMCPChatPanel::OnLoadError));
	if (Browser.IsValid())
	{
		BrowserWidget = Browser.ToSharedRef();
	}
#endif

	ChildSlot
	[
		SAssignNew(Switcher, SWidgetSwitcher)
		.WidgetIndex(Browser.IsValid() ? IndexBrowser : IndexFallback)
		+ SWidgetSwitcher::Slot()[BrowserWidget]
		+ SWidgetSwitcher::Slot()[FallbackWidget]
	];
}

void SUnrealMCPChatPanel::OnLoadCompleted()
{
	// The native web view (WebKit on Mac, CEF elsewhere) can fire this delegate
	// off the game thread; Slate access must be marshalled back or
	// SetActiveWidgetIndex asserts.
	TWeakPtr<SUnrealMCPChatPanel> WeakSelf = SharedThis(this);
	auto Apply = [WeakSelf]()
	{
		TSharedPtr<SUnrealMCPChatPanel> Self = WeakSelf.Pin();
		if (!Self.IsValid())
		{
			return;
		}
#if WITH_EDITOR
		// Inject the per-session token as a JS global BEFORE the SPA fires its API
		// calls (it polls window.__MCP_SESSION_TOKEN__). This is the reliable handshake
		// path; it avoids BindUObject name-casing pitfalls.
		if (Self->Browser.IsValid() && !Self->SessionToken.IsEmpty())
		{
			const FString Js = FString::Printf(TEXT("window.__MCP_SESSION_TOKEN__ = '%s';"), *Self->SessionToken);
			Self->Browser->ExecuteJavascript(Js);
		}
#endif
		if (Self->Switcher.IsValid())
		{
			Self->Switcher->SetActiveWidgetIndex(IndexBrowser);
		}
	};
	if (IsInGameThread())
	{
		Apply();
	}
	else
	{
		AsyncTask(ENamedThreads::GameThread, MoveTemp(Apply));
	}
}

void SUnrealMCPChatPanel::OnLoadError()
{
	TWeakPtr<SUnrealMCPChatPanel> WeakSelf = SharedThis(this);
	auto Apply = [WeakSelf]()
	{
		TSharedPtr<SUnrealMCPChatPanel> Self = WeakSelf.Pin();
		if (Self.IsValid() && Self->Switcher.IsValid())
		{
			Self->Switcher->SetActiveWidgetIndex(IndexFallback);
		}
	};
	if (IsInGameThread())
	{
		Apply();
	}
	else
	{
		AsyncTask(ENamedThreads::GameThread, MoveTemp(Apply));
	}
}

FReply SUnrealMCPChatPanel::OnOpenInBrowserClicked()
{
	if (!URL.IsEmpty())
	{
		// The system browser cannot get the token via JS injection; append it as a
		// query param the SPA also accepts (?token=). Loopback-only origin.
		const FString WithToken = SessionToken.IsEmpty() ? URL : FString::Printf(TEXT("%s/?token=%s"), *URL, *SessionToken);
		FPlatformProcess::LaunchURL(*WithToken, nullptr, nullptr);
	}
	return FReply::Handled();
}

#undef LOCTEXT_NAMESPACE
