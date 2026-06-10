#include "Commands/UnrealMCPUMGCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "Editor.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "WidgetBlueprint.h"
// We'll create widgets using regular Factory classes
#include "Factories/Factory.h"
// Remove problematic includes that don't exist in UE 5.5
// #include "UMGEditorSubsystem.h"
// #include "WidgetBlueprintFactory.h"
#include "WidgetBlueprintEditor.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "JsonObjectConverter.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/Border.h"
#include "Components/Overlay.h"
#include "Components/HorizontalBox.h"
#include "Components/VerticalBox.h"
#include "Components/ScrollBox.h"
#include "Components/SizeBox.h"
#include "Components/ScaleBox.h"
#include "Components/ProgressBar.h"
#include "Components/RichTextBlock.h"
#include "Components/CheckBox.h"
#include "Components/Slider.h"
#include "Components/EditableTextBox.h"
#include "Components/GridPanel.h"
#include "Components/GridSlot.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/BorderSlot.h"
#include "Components/OverlaySlot.h"
#include "Components/SizeBoxSlot.h"
#include "Components/ScaleBoxSlot.h"
#include "Components/UniformGridSlot.h"
#include "Layout/Margin.h"
#include "Components/Spacer.h"
#include "Components/ListView.h"
#include "Engine/Font.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInterface.h"
#include "Styling/SlateTypes.h"
#include "Styling/SlateBrush.h"
#include "Fonts/SlateFontInfo.h"
#include "Animation/WidgetAnimation.h"
#include "Animation/WidgetAnimationBinding.h"
#include "Animation/MovieScene2DTransformTrack.h"
#include "Animation/MovieScene2DTransformSection.h"
#include "MovieScene.h"
#include "MovieSceneSection.h"
#include "Tracks/MovieSceneFloatTrack.h"
#include "Sections/MovieSceneFloatSection.h"
#include "Tracks/MovieSceneColorTrack.h"
#include "Sections/MovieSceneColorSection.h"
#include "Channels/MovieSceneFloatChannel.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "Misc/FrameRate.h"
#include "Misc/FrameTime.h"
#include "Misc/FrameNumber.h"
#include "K2Node_FunctionEntry.h"
#include "K2Node_CallFunction.h"
#include "K2Node_VariableGet.h"
#include "K2Node_VariableSet.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "K2Node_Event.h"
#include "EdGraphSchema_K2.h"
#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphPin.h"

FUnrealMCPUMGCommands::FUnrealMCPUMGCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleCommand(const FString& CommandName, const TSharedPtr<FJsonObject>& Params)
{
	if (CommandName == TEXT("create_umg_widget_blueprint"))
	{
		return HandleCreateUMGWidgetBlueprint(Params);
	}
	else if (CommandName == TEXT("add_text_block_to_widget"))
	{
		return HandleAddTextBlockToWidget(Params);
	}
	else if (CommandName == TEXT("add_widget_to_viewport"))
	{
		return HandleAddWidgetToViewport(Params);
	}
	else if (CommandName == TEXT("add_button_to_widget"))
	{
		return HandleAddButtonToWidget(Params);
	}
	else if (CommandName == TEXT("bind_widget_event"))
	{
		return HandleBindWidgetEvent(Params);
	}
	else if (CommandName == TEXT("set_text_block_binding"))
	{
		return HandleSetTextBlockBinding(Params);
	}
	// Phase 1: Additional widget types and management
	else if (CommandName == TEXT("add_widget_to_widget"))
	{
		return HandleAddWidgetToWidget(Params);
	}
	else if (CommandName == TEXT("get_widget_tree"))
	{
		return HandleGetWidgetTree(Params);
	}
	else if (CommandName == TEXT("remove_widget_from_tree"))
	{
		return HandleRemoveWidgetFromTree(Params);
	}
	else if (CommandName == TEXT("set_widget_properties"))
	{
		return HandleSetWidgetProperties(Params);
	}
	else if (CommandName == TEXT("set_widget_slot_properties"))
	{
		return HandleSetWidgetSlotProperties(Params);
	}
	// Phase 2: Styling, querying, functions, animations
	else if (CommandName == TEXT("set_widget_style"))
	{
		return HandleSetWidgetStyle(Params);
	}
	else if (CommandName == TEXT("find_widgets_in_blueprint"))
	{
		return HandleFindWidgets(Params);
	}
	else if (CommandName == TEXT("create_widget_function"))
	{
		return HandleCreateWidgetFunction(Params);
	}
	else if (CommandName == TEXT("create_widget_animation"))
	{
		return HandleCreateWidgetAnimation(Params);
	}
	else if (CommandName == TEXT("list_widget_animations"))
	{
		return HandleListWidgetAnimations(Params);
	}
	else if (CommandName == TEXT("add_widget_animation_track"))
	{
		return HandleAddWidgetAnimationTrack(Params);
	}
	else if (CommandName == TEXT("add_widget_animation_keyframe"))
	{
		return HandleAddWidgetAnimationKeyframe(Params);
	}
	else if (CommandName == TEXT("create_widget_property_binding"))
	{
		return HandleCreateWidgetPropertyBinding(Params);
	}
	else if (CommandName == TEXT("set_widget_slot_size_rule"))
	{
		return HandleSetWidgetSlotSizeRule(Params);
	}
	else if (CommandName == TEXT("add_widget_animation_play_node"))
	{
		return HandleAddWidgetAnimationPlayNode(Params);
	}

	return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown UMG command: %s"), *CommandName));
}

// Forward declaration: project-wide Widget Blueprint resolver (defined later in this TU's
// anonymous namespace). Lets the early handlers resolve a widget BP by short name or path
// instead of assuming a hardcoded /Game/Widgets/ location.
namespace { UWidgetBlueprint* FindWidgetBlueprint(const FString& WidgetName); }

// Resolve the widget-blueprint identifier from either 'blueprint_name' (legacy) or
// 'widget_name' (canonical, sent by the Python tools), then locate it project-wide.
static UWidgetBlueprint* ResolveWidgetBlueprintParam(const TSharedPtr<FJsonObject>& Params, FString& OutName)
{
	OutName.Reset();
	Params->TryGetStringField(TEXT("blueprint_name"), OutName);
	if (OutName.IsEmpty())
	{
		Params->TryGetStringField(TEXT("widget_name"), OutName);
	}
	if (OutName.IsEmpty())
	{
		return nullptr;
	}
	return FindWidgetBlueprint(OutName);
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleCreateUMGWidgetBlueprint(const TSharedPtr<FJsonObject>& Params)
{
	// Get required parameters (accept both 'widget_name' (canonical, matches the Python
	// tool and the other UMG commands) and the legacy 'name').
	FString BlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), BlueprintName) || BlueprintName.IsEmpty())
	{
		if (!Params->TryGetStringField(TEXT("name"), BlueprintName) || BlueprintName.IsEmpty())
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
		}
	}

	// Resolve destination path (honor 'path'/'package_path', default /Game/Widgets).
	FString PackagePath;
	if (!Params->TryGetStringField(TEXT("path"), PackagePath) || PackagePath.IsEmpty())
	{
		Params->TryGetStringField(TEXT("package_path"), PackagePath);
	}
	if (PackagePath.IsEmpty())
	{
		PackagePath = TEXT("/Game/Widgets");
	}
	if (!PackagePath.EndsWith(TEXT("/")))
	{
		PackagePath += TEXT("/");
	}
	FString AssetName = BlueprintName;
	FString FullPath = PackagePath + AssetName;

	// Check if asset already exists
	if (UEditorAssetLibrary::DoesAssetExist(FullPath))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint '%s' already exists"), *BlueprintName));
	}

	// Create package
	UPackage* Package = CreatePackage(*FullPath);
	if (!Package)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create package"));
	}

	// Create Widget Blueprint using KismetEditorUtilities. A UMG widget must be created
	// as a UWidgetBlueprint with a UWidgetBlueprintGeneratedClass — using the plain
	// UBlueprint/UBlueprintGeneratedClass here produces a non-widget Blueprint and the
	// Cast<UWidgetBlueprint> below fails (this was the long-standing creation bug).
	UBlueprint* NewBlueprint = FKismetEditorUtilities::CreateBlueprint(
		UUserWidget::StaticClass(),                    // Parent class
		Package,                                       // Outer package
		FName(*AssetName),                             // Blueprint name
		BPTYPE_Normal,                                 // Blueprint type
		UWidgetBlueprint::StaticClass(),               // Blueprint class
		UWidgetBlueprintGeneratedClass::StaticClass(), // Generated class
		FName("CreateUMGWidget")                       // Creation method name
	);

	// Make sure the Blueprint was created successfully
	UWidgetBlueprint* WidgetBlueprint = Cast<UWidgetBlueprint>(NewBlueprint);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create Widget Blueprint"));
	}

	// Add a default Canvas Panel if one doesn't exist
	if (!WidgetBlueprint->WidgetTree->RootWidget)
	{
		UCanvasPanel* RootCanvas = WidgetBlueprint->WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass());
		WidgetBlueprint->WidgetTree->RootWidget = RootCanvas;
	}

	// Mark the package dirty and notify asset registry
	Package->MarkPackageDirty();
	FAssetRegistryModule::AssetCreated(WidgetBlueprint);

	// Compile the blueprint
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);

	// Create success response
	TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
	ResultObj->SetStringField(TEXT("name"), BlueprintName);
	ResultObj->SetStringField(TEXT("path"), FullPath);
	return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleAddTextBlockToWidget(const TSharedPtr<FJsonObject>& Params)
{
	// Resolve the widget blueprint (accepts blueprint_name or widget_name, located project-wide).
	FString BlueprintName;
	UWidgetBlueprint* WidgetBlueprint = ResolveWidgetBlueprintParam(Params, BlueprintName);
	if (BlueprintName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' (or 'blueprint_name') parameter"));
	}
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint '%s' not found"), *BlueprintName));
	}

	// Child element name: prefer 'text_block_name' (Python tool). In the legacy calling
	// style the BP came from 'blueprint_name', so 'widget_name' is the child element name.
	FString WidgetName;
	Params->TryGetStringField(TEXT("text_block_name"), WidgetName);
	if (WidgetName.IsEmpty())
	{
		FString LegacyBP;
		if (Params->TryGetStringField(TEXT("blueprint_name"), LegacyBP) && !LegacyBP.IsEmpty())
		{
			Params->TryGetStringField(TEXT("widget_name"), WidgetName);
		}
	}
	if (WidgetName.IsEmpty())
	{
		WidgetName = TEXT("TextBlock");
	}

	// Get optional parameters
	FString InitialText = TEXT("New Text Block");
	Params->TryGetStringField(TEXT("text"), InitialText);

	FVector2D Position(0.0f, 0.0f);
	if (Params->HasField(TEXT("position")))
	{
		const TArray<TSharedPtr<FJsonValue>>* PosArray;
		if (Params->TryGetArrayField(TEXT("position"), PosArray) && PosArray->Num() >= 2)
		{
			Position.X = (*PosArray)[0]->AsNumber();
			Position.Y = (*PosArray)[1]->AsNumber();
		}
	}

	// Create Text Block widget
	UTextBlock* TextBlock = WidgetBlueprint->WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), *WidgetName);
	if (!TextBlock)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create Text Block widget"));
	}

	// Set initial text
	TextBlock->SetText(FText::FromString(InitialText));

	// Add to canvas panel
	UCanvasPanel* RootCanvas = Cast<UCanvasPanel>(WidgetBlueprint->WidgetTree->RootWidget);
	if (!RootCanvas)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Root Canvas Panel not found"));
	}

	UCanvasPanelSlot* PanelSlot = RootCanvas->AddChildToCanvas(TextBlock);
	PanelSlot->SetPosition(Position);

	// Mark the package dirty and compile
	WidgetBlueprint->MarkPackageDirty();
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);

	// Create success response
	TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
	ResultObj->SetStringField(TEXT("widget_name"), WidgetName);
	ResultObj->SetStringField(TEXT("text"), InitialText);
	return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleAddWidgetToViewport(const TSharedPtr<FJsonObject>& Params)
{
	// Resolve the widget blueprint (accepts blueprint_name or widget_name, located project-wide).
	FString BlueprintName;
	UWidgetBlueprint* WidgetBlueprint = ResolveWidgetBlueprintParam(Params, BlueprintName);
	if (BlueprintName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' (or 'blueprint_name') parameter"));
	}
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint '%s' not found"), *BlueprintName));
	}

	// Get optional Z-order parameter
	int32 ZOrder = 0;
	Params->TryGetNumberField(TEXT("z_order"), ZOrder);

	// Create widget instance
	UClass* WidgetClass = WidgetBlueprint->GeneratedClass;
	if (!WidgetClass)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get widget class"));
	}

	// Note: This creates the widget but doesn't add it to viewport
	// The actual addition to viewport should be done through Blueprint nodes
	// as it requires a game context

	// Create success response with instructions
	TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
	ResultObj->SetStringField(TEXT("blueprint_name"), BlueprintName);
	ResultObj->SetStringField(TEXT("class_path"), WidgetClass->GetPathName());
	ResultObj->SetNumberField(TEXT("z_order"), ZOrder);
	ResultObj->SetStringField(TEXT("note"), TEXT("Widget class ready. Use CreateWidget and AddToViewport nodes in Blueprint to display in game."));
	return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleAddButtonToWidget(const TSharedPtr<FJsonObject>& Params)
{
	TSharedPtr<FJsonObject> Response = MakeShared<FJsonObject>();

	// Resolve the widget blueprint (accepts blueprint_name or widget_name, project-wide).
	FString BlueprintName;
	UWidgetBlueprint* WidgetBlueprint = ResolveWidgetBlueprintParam(Params, BlueprintName);
	if (BlueprintName.IsEmpty())
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing widget_name (or blueprint_name) parameter"));
		return Response;
	}
	if (!WidgetBlueprint)
	{
		Response->SetStringField(TEXT("error"), FString::Printf(TEXT("Widget Blueprint '%s' not found"), *BlueprintName));
		return Response;
	}

	// Button element name: prefer 'button_name' (Python tool), fall back to legacy 'widget_name'.
	FString WidgetName;
	Params->TryGetStringField(TEXT("button_name"), WidgetName);
	if (WidgetName.IsEmpty())
	{
		FString LegacyBP;
		if (Params->TryGetStringField(TEXT("blueprint_name"), LegacyBP) && !LegacyBP.IsEmpty())
		{
			Params->TryGetStringField(TEXT("widget_name"), WidgetName);
		}
	}
	if (WidgetName.IsEmpty())
	{
		WidgetName = TEXT("Button");
	}

	FString ButtonText;
	if (!Params->TryGetStringField(TEXT("text"), ButtonText))
	{
		ButtonText = TEXT("Button");
	}

	// Create Button widget
	UButton* Button = NewObject<UButton>(WidgetBlueprint->GeneratedClass->GetDefaultObject(), UButton::StaticClass(), *WidgetName);
	if (!Button)
	{
		Response->SetStringField(TEXT("error"), TEXT("Failed to create Button widget"));
		return Response;
	}

	// Set button text
	UTextBlock* ButtonTextBlock = NewObject<UTextBlock>(Button, UTextBlock::StaticClass(), *(WidgetName + TEXT("_Text")));
	if (ButtonTextBlock)
	{
		ButtonTextBlock->SetText(FText::FromString(ButtonText));
		Button->AddChild(ButtonTextBlock);
	}

	// Get canvas panel and add button
	UCanvasPanel* RootCanvas = Cast<UCanvasPanel>(WidgetBlueprint->WidgetTree->RootWidget);
	if (!RootCanvas)
	{
		Response->SetStringField(TEXT("error"), TEXT("Root widget is not a Canvas Panel"));
		return Response;
	}

	// Add to canvas and set position
	UCanvasPanelSlot* ButtonSlot = RootCanvas->AddChildToCanvas(Button);
	if (ButtonSlot)
	{
		const TArray<TSharedPtr<FJsonValue>>* Position;
		if (Params->TryGetArrayField(TEXT("position"), Position) && Position->Num() >= 2)
		{
			FVector2D Pos(
				(*Position)[0]->AsNumber(),
				(*Position)[1]->AsNumber()
			);
			ButtonSlot->SetPosition(Pos);
		}
	}

	// Save the Widget Blueprint
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);
	UEditorAssetLibrary::SaveAsset(WidgetBlueprint->GetPackage()->GetName(), false);

	Response->SetBoolField(TEXT("success"), true);
	Response->SetStringField(TEXT("widget_name"), WidgetName);
	return Response;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleBindWidgetEvent(const TSharedPtr<FJsonObject>& Params)
{
	TSharedPtr<FJsonObject> Response = MakeShared<FJsonObject>();

	// Resolve the widget blueprint (accepts blueprint_name or widget_name, project-wide).
	FString BlueprintName;
	UWidgetBlueprint* WidgetBlueprint = ResolveWidgetBlueprintParam(Params, BlueprintName);
	if (BlueprintName.IsEmpty())
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing widget_name (or blueprint_name) parameter"));
		return Response;
	}
	if (!WidgetBlueprint)
	{
		Response->SetStringField(TEXT("error"), FString::Printf(TEXT("Widget Blueprint '%s' not found"), *BlueprintName));
		return Response;
	}

	// Target component name: prefer 'widget_component_name' (Python tool), fall back to legacy 'widget_name'.
	FString WidgetName;
	Params->TryGetStringField(TEXT("widget_component_name"), WidgetName);
	if (WidgetName.IsEmpty())
	{
		FString LegacyBP;
		if (Params->TryGetStringField(TEXT("blueprint_name"), LegacyBP) && !LegacyBP.IsEmpty())
		{
			Params->TryGetStringField(TEXT("widget_name"), WidgetName);
		}
	}
	if (WidgetName.IsEmpty())
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing 'widget_component_name' parameter"));
		return Response;
	}

	FString EventName;
	if (!Params->TryGetStringField(TEXT("event_name"), EventName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing event_name parameter"));
		return Response;
	}

	// Create the event graph if it doesn't exist
	UEdGraph* EventGraph = FBlueprintEditorUtils::FindEventGraph(WidgetBlueprint);
	if (!EventGraph)
	{
		Response->SetStringField(TEXT("error"), TEXT("Failed to find or create event graph"));
		return Response;
	}

	// Find the widget in the blueprint
	UWidget* Widget = WidgetBlueprint->WidgetTree->FindWidget(*WidgetName);
	if (!Widget)
	{
		Response->SetStringField(TEXT("error"), FString::Printf(TEXT("Failed to find widget: %s"), *WidgetName));
		return Response;
	}

	// Create the event node (e.g., OnClicked for buttons)
	UK2Node_Event* EventNode = nullptr;
	
	// Find existing nodes first
	TArray<UK2Node_Event*> AllEventNodes;
	FBlueprintEditorUtils::GetAllNodesOfClass<UK2Node_Event>(WidgetBlueprint, AllEventNodes);
	
	for (UK2Node_Event* Node : AllEventNodes)
	{
		if (Node->CustomFunctionName == FName(*EventName) && Node->EventReference.GetMemberParentClass() == Widget->GetClass())
		{
			EventNode = Node;
			break;
		}
	}

	// If no existing node, create a new one
	if (!EventNode)
	{
		// Calculate position - place it below existing nodes
		float MaxHeight = 0.0f;
		for (UEdGraphNode* Node : EventGraph->Nodes)
		{
			MaxHeight = FMath::Max(MaxHeight, Node->NodePosY);
		}
		
		const FVector2D NodePos(200, MaxHeight + 200);

		// Call CreateNewBoundEventForClass, which returns void, so we can't capture the return value directly
		// We'll need to find the node after creating it
		FKismetEditorUtilities::CreateNewBoundEventForClass(
			Widget->GetClass(),
			FName(*EventName),
			WidgetBlueprint,
			nullptr  // We don't need a specific property binding
		);

		// Now find the newly created node
		TArray<UK2Node_Event*> UpdatedEventNodes;
		FBlueprintEditorUtils::GetAllNodesOfClass<UK2Node_Event>(WidgetBlueprint, UpdatedEventNodes);
		
		for (UK2Node_Event* Node : UpdatedEventNodes)
		{
			if (Node->CustomFunctionName == FName(*EventName) && Node->EventReference.GetMemberParentClass() == Widget->GetClass())
			{
				EventNode = Node;
				
				// Set position of the node
				EventNode->NodePosX = NodePos.X;
				EventNode->NodePosY = NodePos.Y;
				
				break;
			}
		}
	}

	if (!EventNode)
	{
		Response->SetStringField(TEXT("error"), TEXT("Failed to create event node"));
		return Response;
	}

	// Save the Widget Blueprint
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);
	UEditorAssetLibrary::SaveAsset(WidgetBlueprint->GetPackage()->GetName(), false);

	Response->SetBoolField(TEXT("success"), true);
	Response->SetStringField(TEXT("event_name"), EventName);
	return Response;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleSetTextBlockBinding(const TSharedPtr<FJsonObject>& Params)
{
	TSharedPtr<FJsonObject> Response = MakeShared<FJsonObject>();

	// Resolve the widget blueprint (accepts blueprint_name or widget_name, project-wide).
	FString BlueprintName;
	UWidgetBlueprint* WidgetBlueprint = ResolveWidgetBlueprintParam(Params, BlueprintName);
	if (BlueprintName.IsEmpty())
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing widget_name (or blueprint_name) parameter"));
		return Response;
	}
	if (!WidgetBlueprint)
	{
		Response->SetStringField(TEXT("error"), FString::Printf(TEXT("Widget Blueprint '%s' not found"), *BlueprintName));
		return Response;
	}

	// Text block element name: prefer 'text_block_name' (Python tool), fall back to legacy 'widget_name'.
	FString WidgetName;
	Params->TryGetStringField(TEXT("text_block_name"), WidgetName);
	if (WidgetName.IsEmpty())
	{
		FString LegacyBP;
		if (Params->TryGetStringField(TEXT("blueprint_name"), LegacyBP) && !LegacyBP.IsEmpty())
		{
			Params->TryGetStringField(TEXT("widget_name"), WidgetName);
		}
	}
	if (WidgetName.IsEmpty())
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing 'text_block_name' parameter"));
		return Response;
	}

	// Binding name: accept 'binding_name' (legacy) or 'binding_property' (Python tool).
	FString BindingName;
	if ((!Params->TryGetStringField(TEXT("binding_name"), BindingName) || BindingName.IsEmpty()) &&
	    (!Params->TryGetStringField(TEXT("binding_property"), BindingName) || BindingName.IsEmpty()))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing 'binding_property' parameter"));
		return Response;
	}

	// Create a variable for binding if it doesn't exist
	FBlueprintEditorUtils::AddMemberVariable(
		WidgetBlueprint,
		FName(*BindingName),
		FEdGraphPinType(UEdGraphSchema_K2::PC_Text, NAME_None, nullptr, EPinContainerType::None, false, FEdGraphTerminalType())
	);

	// Find the TextBlock widget
	UTextBlock* TextBlock = Cast<UTextBlock>(WidgetBlueprint->WidgetTree->FindWidget(FName(*WidgetName)));
	if (!TextBlock)
	{
		Response->SetStringField(TEXT("error"), FString::Printf(TEXT("Failed to find TextBlock widget: %s"), *WidgetName));
		return Response;
	}

	// Create binding function
	const FString FunctionName = FString::Printf(TEXT("Get%s"), *BindingName);
	UEdGraph* FuncGraph = FBlueprintEditorUtils::CreateNewGraph(
		WidgetBlueprint,
		FName(*FunctionName),
		UEdGraph::StaticClass(),
		UEdGraphSchema_K2::StaticClass()
	);

	if (FuncGraph)
	{
		// Add the function to the blueprint with proper template parameter
		// Template requires null for last parameter when not using a signature-source
		FBlueprintEditorUtils::AddFunctionGraph<UClass>(WidgetBlueprint, FuncGraph, false, nullptr);

		// Create entry node
		UK2Node_FunctionEntry* EntryNode = nullptr;
		
		// Create entry node - use the API that exists in UE 5.5
		EntryNode = NewObject<UK2Node_FunctionEntry>(FuncGraph);
		FuncGraph->AddNode(EntryNode, false, false);
		EntryNode->CreateNewGuid();
		EntryNode->NodePosX = 0;
		EntryNode->NodePosY = 0;
		EntryNode->FunctionReference.SetExternalMember(FName(*FunctionName), WidgetBlueprint->GeneratedClass);
		EntryNode->AllocateDefaultPins();

		// Create get variable node
		UK2Node_VariableGet* GetVarNode = NewObject<UK2Node_VariableGet>(FuncGraph);
		GetVarNode->VariableReference.SetSelfMember(FName(*BindingName));
		FuncGraph->AddNode(GetVarNode, false, false);
		GetVarNode->CreateNewGuid();
		GetVarNode->NodePosX = 200;
		GetVarNode->NodePosY = 0;
		GetVarNode->AllocateDefaultPins();

		// Connect nodes
		UEdGraphPin* EntryThenPin = EntryNode->FindPin(UEdGraphSchema_K2::PN_Then);
		UEdGraphPin* GetVarOutPin = GetVarNode->FindPin(UEdGraphSchema_K2::PN_ReturnValue);
		if (EntryThenPin && GetVarOutPin)
		{
			EntryThenPin->MakeLinkTo(GetVarOutPin);
		}
	}

	// Save the Widget Blueprint
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);
	UEditorAssetLibrary::SaveAsset(WidgetBlueprint->GetPackage()->GetName(), false);

	Response->SetBoolField(TEXT("success"), true);
	Response->SetStringField(TEXT("binding_name"), BindingName);
	return Response;
}

// -----------------------------------------------------------------------
// Phase 1: Generic widget addition
// -----------------------------------------------------------------------

namespace
{
	UWidgetBlueprint* FindWidgetBlueprint(const FString& WidgetName)
	{
		// Try multiple search paths
		TArray<FString> SearchPaths;
		SearchPaths.Add(FString::Printf(TEXT("/Game/UI/%s.%s"), *WidgetName, *WidgetName));
		SearchPaths.Add(FString::Printf(TEXT("/Game/Widgets/%s.%s"), *WidgetName, *WidgetName));
		SearchPaths.Add(FString::Printf(TEXT("/Game/%s.%s"), *WidgetName, *WidgetName));

		// If the name already looks like a path, use directly
		if (WidgetName.Contains(TEXT("/")))
		{
			FString CleanPath = WidgetName;
			if (!CleanPath.Contains(TEXT(".")))
			{
				FString AssetName = FPaths::GetBaseFilename(CleanPath);
				CleanPath = FString::Printf(TEXT("%s.%s"), *CleanPath, *AssetName);
			}
			SearchPaths.Insert(CleanPath, 0);
		}

		for (const FString& Path : SearchPaths)
		{
			UWidgetBlueprint* WBP = LoadObject<UWidgetBlueprint>(nullptr, *Path);
			if (WBP)
			{
				return WBP;
			}
		}

		// Fallback: search asset registry
		FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
		IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

		TArray<FAssetData> Assets;
		AssetRegistry.GetAssetsByClass(UWidgetBlueprint::StaticClass()->GetClassPathName(), Assets, true);
		for (const FAssetData& Asset : Assets)
		{
			if (Asset.AssetName.ToString() == WidgetName)
			{
				return Cast<UWidgetBlueprint>(Asset.GetAsset());
			}
		}

		return nullptr;
	}

	void SerializeWidgetRecursive(UWidget* Widget, TSharedPtr<FJsonObject>& OutObj)
	{
		if (!Widget) return;

		OutObj->SetStringField(TEXT("name"), Widget->GetName());
		OutObj->SetStringField(TEXT("class"), Widget->GetClass()->GetName());
		OutObj->SetBoolField(TEXT("is_visible"), Widget->IsVisible());

		// If it's a panel, serialize children
		UPanelWidget* Panel = Cast<UPanelWidget>(Widget);
		if (Panel)
		{
			TArray<TSharedPtr<FJsonValue>> ChildArray;
			for (int32 i = 0; i < Panel->GetChildrenCount(); i++)
			{
				UWidget* Child = Panel->GetChildAt(i);
				if (Child)
				{
					TSharedPtr<FJsonObject> ChildObj = MakeShared<FJsonObject>();
					SerializeWidgetRecursive(Child, ChildObj);
					ChildArray.Add(MakeShared<FJsonValueObject>(ChildObj));
				}
			}
			OutObj->SetArrayField(TEXT("children"), ChildArray);
		}
	}
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleAddWidgetToWidget(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString WidgetType;
	if (!Params->TryGetStringField(TEXT("widget_type"), WidgetType))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_type' parameter"));
	}

	FString ComponentName;
	if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
	}

	FString ParentName;
	Params->TryGetStringField(TEXT("parent_name"), ParentName);

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	// Resolve the widget class
	UClass* WidgetClass = nullptr;

	// Map common short names to classes
	static TMap<FString, UClass*> WidgetClassMap;
	if (WidgetClassMap.Num() == 0)
	{
		WidgetClassMap.Add(TEXT("Image"), UImage::StaticClass());
		WidgetClassMap.Add(TEXT("Border"), UBorder::StaticClass());
		WidgetClassMap.Add(TEXT("Overlay"), UOverlay::StaticClass());
		WidgetClassMap.Add(TEXT("HorizontalBox"), UHorizontalBox::StaticClass());
		WidgetClassMap.Add(TEXT("VerticalBox"), UVerticalBox::StaticClass());
		WidgetClassMap.Add(TEXT("ScrollBox"), UScrollBox::StaticClass());
		WidgetClassMap.Add(TEXT("SizeBox"), USizeBox::StaticClass());
		WidgetClassMap.Add(TEXT("ScaleBox"), UScaleBox::StaticClass());
		WidgetClassMap.Add(TEXT("ProgressBar"), UProgressBar::StaticClass());
		WidgetClassMap.Add(TEXT("RichTextBlock"), URichTextBlock::StaticClass());
		WidgetClassMap.Add(TEXT("CheckBox"), UCheckBox::StaticClass());
		WidgetClassMap.Add(TEXT("Slider"), USlider::StaticClass());
		WidgetClassMap.Add(TEXT("EditableTextBox"), UEditableTextBox::StaticClass());
		WidgetClassMap.Add(TEXT("CanvasPanel"), UCanvasPanel::StaticClass());
		WidgetClassMap.Add(TEXT("GridPanel"), UGridPanel::StaticClass());
		WidgetClassMap.Add(TEXT("TextBlock"), UTextBlock::StaticClass());
		WidgetClassMap.Add(TEXT("Button"), UButton::StaticClass());
		WidgetClassMap.Add(TEXT("Spacer"), USpacer::StaticClass());
		WidgetClassMap.Add(TEXT("ListView"), UListView::StaticClass());
	}

	UClass** FoundClass = WidgetClassMap.Find(WidgetType);
	if (FoundClass)
	{
		WidgetClass = *FoundClass;
	}
	else
	{
		// Try loading by class path
		WidgetClass = LoadClass<UWidget>(nullptr, *WidgetType);
	}

	if (!WidgetClass)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown widget type: %s"), *WidgetType));
	}

	// Find parent widget
	UPanelWidget* ParentWidget = nullptr;
	if (!ParentName.IsEmpty())
	{
		ParentWidget = Cast<UPanelWidget>(WidgetTree->FindWidget(FName(*ParentName)));
		if (!ParentWidget)
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Parent widget not found or not a panel: %s"), *ParentName));
		}
	}
	else
	{
		ParentWidget = Cast<UPanelWidget>(WidgetTree->RootWidget);
	}

	if (!ParentWidget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No suitable parent panel found"));
	}

	// Create the widget
	UWidget* NewWidget = WidgetTree->ConstructWidget<UWidget>(WidgetClass, FName(*ComponentName));
	if (!NewWidget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to construct widget of type: %s"), *WidgetType));
	}

	UPanelSlot* Slot = ParentWidget->AddChild(NewWidget);
	if (!Slot)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add widget to parent"));
	}

	// Set canvas panel slot position if applicable
	UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(Slot);
	if (CanvasSlot)
	{
		FVector2D Position = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("position"));
		CanvasSlot->SetPosition(Position);

		FVector2D Size = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("size"));
		if (Size.X > 0 && Size.Y > 0)
		{
			CanvasSlot->SetSize(Size);
		}
	}

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetStringField(TEXT("message"), FString::Printf(TEXT("Added %s '%s' to widget '%s'"), *WidgetType, *ComponentName, *WidgetBlueprintName));
	Result->SetStringField(TEXT("widget_type"), WidgetType);
	Result->SetStringField(TEXT("widget_name"), ComponentName);
	return Result;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleGetWidgetTree(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree || !WidgetTree->RootWidget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree is empty"));
	}

	TSharedPtr<FJsonObject> TreeObj = MakeShared<FJsonObject>();
	SerializeWidgetRecursive(WidgetTree->RootWidget, TreeObj);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetObjectField(TEXT("tree"), TreeObj);
	Result->SetStringField(TEXT("blueprint_name"), WidgetBlueprintName);
	return Result;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleRemoveWidgetFromTree(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString ComponentName;
	if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	UWidget* Widget = WidgetTree->FindWidget(FName(*ComponentName));
	if (!Widget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget not found: %s"), *ComponentName));
	}

	WidgetTree->RemoveWidget(Widget);
	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetStringField(TEXT("message"), FString::Printf(TEXT("Removed widget '%s' from '%s'"), *ComponentName, *WidgetBlueprintName));
	return Result;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleSetWidgetProperties(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString ComponentName;
	if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	UWidget* Widget = WidgetTree->FindWidget(FName(*ComponentName));
	if (!Widget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget not found: %s"), *ComponentName));
	}

	// Apply visibility
	FString Visibility;
	if (Params->TryGetStringField(TEXT("visibility"), Visibility))
	{
		if (Visibility == TEXT("Visible"))
		{
			Widget->SetVisibility(ESlateVisibility::Visible);
		}
		else if (Visibility == TEXT("Collapsed"))
		{
			Widget->SetVisibility(ESlateVisibility::Collapsed);
		}
		else if (Visibility == TEXT("Hidden"))
		{
			Widget->SetVisibility(ESlateVisibility::Hidden);
		}
		else if (Visibility == TEXT("HitTestInvisible"))
		{
			Widget->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else if (Visibility == TEXT("SelfHitTestInvisible"))
		{
			Widget->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		}
	}

	// Apply tooltip
	FString Tooltip;
	if (Params->TryGetStringField(TEXT("tooltip"), Tooltip))
	{
		Widget->SetToolTipText(FText::FromString(Tooltip));
	}

	// Apply is_enabled
	bool bIsEnabled;
	if (Params->TryGetBoolField(TEXT("is_enabled"), bIsEnabled))
	{
		Widget->SetIsEnabled(bIsEnabled);
	}

	// Type-specific styling
	auto ParseColor = [&Params](const FString& Field, FLinearColor& Out) -> bool
	{
		const TArray<TSharedPtr<FJsonValue>>* Arr = nullptr;
		if (Params->TryGetArrayField(Field, Arr) && Arr->Num() >= 3)
		{
			Out.R = (*Arr)[0]->AsNumber();
			Out.G = (*Arr)[1]->AsNumber();
			Out.B = (*Arr)[2]->AsNumber();
			Out.A = Arr->Num() >= 4 ? (*Arr)[3]->AsNumber() : 1.0f;
			return true;
		}
		return false;
	};

	if (UTextBlock* TextBlock = Cast<UTextBlock>(Widget))
	{
		FString TextValue;
		if (Params->TryGetStringField(TEXT("text"), TextValue))
		{
			TextBlock->SetText(FText::FromString(TextValue));
		}
		FLinearColor Color;
		if (ParseColor(TEXT("color"), Color))
		{
			TextBlock->SetColorAndOpacity(FSlateColor(Color));
		}
		double FontSize;
		if (Params->TryGetNumberField(TEXT("font_size"), FontSize))
		{
			FSlateFontInfo Font = TextBlock->GetFont();
			Font.Size = FontSize;
			TextBlock->SetFont(Font);
		}
		FString Justification;
		if (Params->TryGetStringField(TEXT("justification"), Justification))
		{
			if (Justification == TEXT("Left")) TextBlock->SetJustification(ETextJustify::Left);
			else if (Justification == TEXT("Center")) TextBlock->SetJustification(ETextJustify::Center);
			else if (Justification == TEXT("Right")) TextBlock->SetJustification(ETextJustify::Right);
		}
	}
	else if (UButton* Button = Cast<UButton>(Widget))
	{
		FLinearColor Color;
		if (ParseColor(TEXT("color"), Color))
		{
			Button->SetColorAndOpacity(Color);
		}
		FLinearColor BgColor;
		if (ParseColor(TEXT("background_color"), BgColor))
		{
			Button->SetBackgroundColor(BgColor);
		}
	}
	else if (UImage* Image = Cast<UImage>(Widget))
	{
		FLinearColor Color;
		if (ParseColor(TEXT("color"), Color))
		{
			Image->SetColorAndOpacity(Color);
		}
	}
	else if (UBorder* Border = Cast<UBorder>(Widget))
	{
		FLinearColor BgColor;
		if (ParseColor(TEXT("background_color"), BgColor))
		{
			Border->SetBrushColor(BgColor);
		}
		FLinearColor ContentColor;
		if (ParseColor(TEXT("content_color"), ContentColor))
		{
			Border->SetContentColorAndOpacity(ContentColor);
		}
	}
	else if (UProgressBar* ProgressBar = Cast<UProgressBar>(Widget))
	{
		double Percent;
		if (Params->TryGetNumberField(TEXT("percent"), Percent))
		{
			ProgressBar->SetPercent(Percent);
		}
		FLinearColor FillColor;
		if (ParseColor(TEXT("fill_color"), FillColor))
		{
			ProgressBar->SetFillColorAndOpacity(FillColor);
		}
	}
	else if (UCheckBox* CheckBox = Cast<UCheckBox>(Widget))
	{
		bool bIsChecked;
		if (Params->TryGetBoolField(TEXT("is_checked"), bIsChecked))
		{
			CheckBox->SetIsChecked(bIsChecked);
		}
	}
	else if (USlider* Slider = Cast<USlider>(Widget))
	{
		double SliderValue;
		if (Params->TryGetNumberField(TEXT("value"), SliderValue)) Slider->SetValue(SliderValue);
		double MinValue;
		if (Params->TryGetNumberField(TEXT("min_value"), MinValue)) Slider->SetMinValue(MinValue);
		double MaxValue;
		if (Params->TryGetNumberField(TEXT("max_value"), MaxValue)) Slider->SetMaxValue(MaxValue);
	}

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetStringField(TEXT("message"), FString::Printf(TEXT("Updated properties on widget '%s'"), *ComponentName));
	return Result;
}

namespace
{
	static EHorizontalAlignment ParseHAlign(const FString& In)
	{
		if (In == TEXT("Left")) return HAlign_Left;
		if (In == TEXT("Center")) return HAlign_Center;
		if (In == TEXT("Right")) return HAlign_Right;
		if (In == TEXT("Fill")) return HAlign_Fill;
		return HAlign_Fill;
	}

	static EVerticalAlignment ParseVAlign(const FString& In)
	{
		if (In == TEXT("Top")) return VAlign_Top;
		if (In == TEXT("Center")) return VAlign_Center;
		if (In == TEXT("Bottom")) return VAlign_Bottom;
		if (In == TEXT("Fill")) return VAlign_Fill;
		return VAlign_Fill;
	}

	static FMargin ParseMargin(const TSharedPtr<FJsonObject>& Params, const FString& Field)
	{
		FMargin M;
		const TArray<TSharedPtr<FJsonValue>>* Arr = nullptr;
		if (Params->TryGetArrayField(Field, Arr))
		{
			if (Arr->Num() == 4)
			{
				M.Left = (*Arr)[0]->AsNumber();
				M.Top = (*Arr)[1]->AsNumber();
				M.Right = (*Arr)[2]->AsNumber();
				M.Bottom = (*Arr)[3]->AsNumber();
			}
			else if (Arr->Num() == 2)
			{
				M.Left = M.Right = (*Arr)[0]->AsNumber();
				M.Top = M.Bottom = (*Arr)[1]->AsNumber();
			}
			else if (Arr->Num() == 1)
			{
				const float V = (*Arr)[0]->AsNumber();
				M.Left = M.Right = M.Top = M.Bottom = V;
			}
		}
		return M;
	}
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleSetWidgetSlotProperties(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString ComponentName;
	if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	UWidget* Widget = WidgetTree->FindWidget(FName(*ComponentName));
	if (!Widget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget not found: %s"), *ComponentName));
	}

	UPanelSlot* Slot = Widget->Slot;
	if (!Slot)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget has no parent slot"));
	}

	FString SlotType = TEXT("Unknown");

	FString HAlignStr, VAlignStr;
	const bool bHasHAlign = Params->TryGetStringField(TEXT("h_align"), HAlignStr);
	const bool bHasVAlign = Params->TryGetStringField(TEXT("v_align"), VAlignStr);

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(Slot))
	{
		SlotType = TEXT("Canvas");
		const TArray<TSharedPtr<FJsonValue>>* PosArr = nullptr;
		if (Params->TryGetArrayField(TEXT("position"), PosArr) && PosArr->Num() >= 2)
		{
			CanvasSlot->SetPosition(FVector2D((*PosArr)[0]->AsNumber(), (*PosArr)[1]->AsNumber()));
		}
		const TArray<TSharedPtr<FJsonValue>>* SizeArr = nullptr;
		if (Params->TryGetArrayField(TEXT("size"), SizeArr) && SizeArr->Num() >= 2)
		{
			CanvasSlot->SetSize(FVector2D((*SizeArr)[0]->AsNumber(), (*SizeArr)[1]->AsNumber()));
		}
		const TArray<TSharedPtr<FJsonValue>>* AnchorMinArr = nullptr;
		const TArray<TSharedPtr<FJsonValue>>* AnchorMaxArr = nullptr;
		FAnchors Anchors = CanvasSlot->GetAnchors();
		if (Params->TryGetArrayField(TEXT("anchor_min"), AnchorMinArr) && AnchorMinArr->Num() >= 2)
		{
			Anchors.Minimum = FVector2D((*AnchorMinArr)[0]->AsNumber(), (*AnchorMinArr)[1]->AsNumber());
		}
		if (Params->TryGetArrayField(TEXT("anchor_max"), AnchorMaxArr) && AnchorMaxArr->Num() >= 2)
		{
			Anchors.Maximum = FVector2D((*AnchorMaxArr)[0]->AsNumber(), (*AnchorMaxArr)[1]->AsNumber());
		}
		CanvasSlot->SetAnchors(Anchors);
		const TArray<TSharedPtr<FJsonValue>>* AlignArr = nullptr;
		if (Params->TryGetArrayField(TEXT("alignment"), AlignArr) && AlignArr->Num() >= 2)
		{
			CanvasSlot->SetAlignment(FVector2D((*AlignArr)[0]->AsNumber(), (*AlignArr)[1]->AsNumber()));
		}
		int32 ZOrder;
		if (Params->TryGetNumberField(TEXT("z_order"), ZOrder))
		{
			CanvasSlot->SetZOrder(ZOrder);
		}
		bool bSizeToContent;
		if (Params->TryGetBoolField(TEXT("size_to_content"), bSizeToContent))
		{
			CanvasSlot->SetAutoSize(bSizeToContent);
		}
	}
	else if (UHorizontalBoxSlot* HBoxSlot = Cast<UHorizontalBoxSlot>(Slot))
	{
		SlotType = TEXT("HorizontalBox");
		if (Params->HasField(TEXT("padding"))) HBoxSlot->SetPadding(ParseMargin(Params, TEXT("padding")));
		if (bHasHAlign) HBoxSlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) HBoxSlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
		FString SizeRule;
		if (Params->TryGetStringField(TEXT("size_rule"), SizeRule))
		{
			FSlateChildSize S;
			S.SizeRule = (SizeRule == TEXT("Fill")) ? ESlateSizeRule::Fill : ESlateSizeRule::Automatic;
			double FillVal;
			if (Params->TryGetNumberField(TEXT("fill_value"), FillVal)) S.Value = FillVal;
			HBoxSlot->SetSize(S);
		}
	}
	else if (UVerticalBoxSlot* VBoxSlot = Cast<UVerticalBoxSlot>(Slot))
	{
		SlotType = TEXT("VerticalBox");
		if (Params->HasField(TEXT("padding"))) VBoxSlot->SetPadding(ParseMargin(Params, TEXT("padding")));
		if (bHasHAlign) VBoxSlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) VBoxSlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
		FString SizeRule;
		if (Params->TryGetStringField(TEXT("size_rule"), SizeRule))
		{
			FSlateChildSize S;
			S.SizeRule = (SizeRule == TEXT("Fill")) ? ESlateSizeRule::Fill : ESlateSizeRule::Automatic;
			double FillVal;
			if (Params->TryGetNumberField(TEXT("fill_value"), FillVal)) S.Value = FillVal;
			VBoxSlot->SetSize(S);
		}
	}
	else if (UGridSlot* GridSlot = Cast<UGridSlot>(Slot))
	{
		SlotType = TEXT("Grid");
		if (Params->HasField(TEXT("padding"))) GridSlot->SetPadding(ParseMargin(Params, TEXT("padding")));
		if (bHasHAlign) GridSlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) GridSlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
		int32 Row, Column, RowSpan, ColumnSpan, Layer;
		if (Params->TryGetNumberField(TEXT("row"), Row)) GridSlot->SetRow(Row);
		if (Params->TryGetNumberField(TEXT("column"), Column)) GridSlot->SetColumn(Column);
		if (Params->TryGetNumberField(TEXT("row_span"), RowSpan)) GridSlot->SetRowSpan(RowSpan);
		if (Params->TryGetNumberField(TEXT("column_span"), ColumnSpan)) GridSlot->SetColumnSpan(ColumnSpan);
		if (Params->TryGetNumberField(TEXT("layer"), Layer)) GridSlot->SetLayer(Layer);
	}
	else if (UUniformGridSlot* UGridSlot = Cast<UUniformGridSlot>(Slot))
	{
		SlotType = TEXT("UniformGrid");
		if (bHasHAlign) UGridSlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) UGridSlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
		int32 Row, Column;
		if (Params->TryGetNumberField(TEXT("row"), Row)) UGridSlot->SetRow(Row);
		if (Params->TryGetNumberField(TEXT("column"), Column)) UGridSlot->SetColumn(Column);
	}
	else if (UScrollBoxSlot* ScrollSlot = Cast<UScrollBoxSlot>(Slot))
	{
		SlotType = TEXT("ScrollBox");
		if (Params->HasField(TEXT("padding"))) ScrollSlot->SetPadding(ParseMargin(Params, TEXT("padding")));
		if (bHasHAlign) ScrollSlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) ScrollSlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
	}
	else if (UBorderSlot* BorderSlot = Cast<UBorderSlot>(Slot))
	{
		SlotType = TEXT("Border");
		if (Params->HasField(TEXT("padding"))) BorderSlot->SetPadding(ParseMargin(Params, TEXT("padding")));
		if (bHasHAlign) BorderSlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) BorderSlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
	}
	else if (UOverlaySlot* OverlaySlot = Cast<UOverlaySlot>(Slot))
	{
		SlotType = TEXT("Overlay");
		if (Params->HasField(TEXT("padding"))) OverlaySlot->SetPadding(ParseMargin(Params, TEXT("padding")));
		if (bHasHAlign) OverlaySlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) OverlaySlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
	}
	else if (USizeBoxSlot* SizeBoxSlot = Cast<USizeBoxSlot>(Slot))
	{
		SlotType = TEXT("SizeBox");
		if (Params->HasField(TEXT("padding"))) SizeBoxSlot->SetPadding(ParseMargin(Params, TEXT("padding")));
		if (bHasHAlign) SizeBoxSlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) SizeBoxSlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
	}
	else if (UScaleBoxSlot* ScaleBoxSlot = Cast<UScaleBoxSlot>(Slot))
	{
		SlotType = TEXT("ScaleBox");
		if (Params->HasField(TEXT("padding"))) ScaleBoxSlot->SetPadding(ParseMargin(Params, TEXT("padding")));
		if (bHasHAlign) ScaleBoxSlot->SetHorizontalAlignment(ParseHAlign(HAlignStr));
		if (bHasVAlign) ScaleBoxSlot->SetVerticalAlignment(ParseVAlign(VAlignStr));
	}

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("widget_name"), ComponentName);
	Result->SetStringField(TEXT("slot_type"), SlotType);
	return Result;
}

// -----------------------------------------------------------------------
// Phase 2: Styling helpers + handler
// -----------------------------------------------------------------------

namespace
{
	static bool ParseLinearColorFromJson(const TSharedPtr<FJsonObject>& Params, const FString& Field, FLinearColor& Out)
	{
		const TArray<TSharedPtr<FJsonValue>>* Arr = nullptr;
		if (Params->TryGetArrayField(Field, Arr) && Arr->Num() >= 3)
		{
			Out.R = (*Arr)[0]->AsNumber();
			Out.G = (*Arr)[1]->AsNumber();
			Out.B = (*Arr)[2]->AsNumber();
			Out.A = Arr->Num() >= 4 ? (*Arr)[3]->AsNumber() : 1.0f;
			return true;
		}
		return false;
	}

	// Resolve a UObject asset (texture/material/font) from a path string.
	static UObject* LoadResourceObject(const FString& AssetPath)
	{
		if (AssetPath.IsEmpty())
		{
			return nullptr;
		}
		return UEditorAssetLibrary::LoadAsset(AssetPath);
	}

	// Build a brush from JSON params (image_asset/material_asset path + optional tint + size).
	// Returns true if any brush-related field was supplied and a brush was produced.
	static bool BuildBrushFromJson(const TSharedPtr<FJsonObject>& Params, FSlateBrush& OutBrush)
	{
		bool bModified = false;

		FString ImageAsset;
		if (Params->TryGetStringField(TEXT("image_asset"), ImageAsset) && !ImageAsset.IsEmpty())
		{
			if (UTexture2D* Texture = Cast<UTexture2D>(LoadResourceObject(ImageAsset)))
			{
				OutBrush.SetResourceObject(Texture);
				OutBrush.DrawAs = ESlateBrushDrawType::Image;
				bModified = true;
			}
		}

		FString MaterialAsset;
		if (Params->TryGetStringField(TEXT("material_asset"), MaterialAsset) && !MaterialAsset.IsEmpty())
		{
			if (UMaterialInterface* Material = Cast<UMaterialInterface>(LoadResourceObject(MaterialAsset)))
			{
				OutBrush.SetResourceObject(Material);
				OutBrush.DrawAs = ESlateBrushDrawType::Image;
				bModified = true;
			}
		}

		FLinearColor Tint;
		if (ParseLinearColorFromJson(Params, TEXT("tint"), Tint))
		{
			OutBrush.TintColor = FSlateColor(Tint);
			bModified = true;
		}

		const TArray<TSharedPtr<FJsonValue>>* SizeArr = nullptr;
		if (Params->TryGetArrayField(TEXT("brush_size"), SizeArr) && SizeArr->Num() >= 2)
		{
			OutBrush.SetImageSize(FVector2D((*SizeArr)[0]->AsNumber(), (*SizeArr)[1]->AsNumber()));
			bModified = true;
		}

		return bModified;
	}
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleSetWidgetStyle(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString ComponentName;
	if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	UWidget* Widget = WidgetTree->FindWidget(FName(*ComponentName));
	if (!Widget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget not found: %s"), *ComponentName));
	}

	FString StyledAs = TEXT("None");

	if (UTextBlock* TextBlock = Cast<UTextBlock>(Widget))
	{
		StyledAs = TEXT("TextBlock");
		FSlateFontInfo Font = TextBlock->GetFont();

		FString FontAsset;
		if (Params->TryGetStringField(TEXT("font_asset"), FontAsset) && !FontAsset.IsEmpty())
		{
			if (UObject* FontObj = LoadResourceObject(FontAsset))
			{
				Font.FontObject = FontObj;
			}
		}

		FString TypefaceName;
		if (Params->TryGetStringField(TEXT("typeface"), TypefaceName) && !TypefaceName.IsEmpty())
		{
			Font.TypefaceFontName = FName(*TypefaceName);
		}

		double FontSize;
		if (Params->TryGetNumberField(TEXT("font_size"), FontSize))
		{
			Font.Size = FontSize;
		}
		TextBlock->SetFont(Font);

		FLinearColor Color;
		if (ParseLinearColorFromJson(Params, TEXT("color"), Color))
		{
			TextBlock->SetColorAndOpacity(FSlateColor(Color));
		}
	}
	else if (UButton* Button = Cast<UButton>(Widget))
	{
		StyledAs = TEXT("Button");
		FButtonStyle Style = Button->GetStyle();

		FLinearColor NormalTint, HoveredTint, PressedTint, DisabledTint;
		if (ParseLinearColorFromJson(Params, TEXT("normal_color"), NormalTint))
		{
			Style.Normal.TintColor = FSlateColor(NormalTint);
		}
		if (ParseLinearColorFromJson(Params, TEXT("hovered_color"), HoveredTint))
		{
			Style.Hovered.TintColor = FSlateColor(HoveredTint);
		}
		if (ParseLinearColorFromJson(Params, TEXT("pressed_color"), PressedTint))
		{
			Style.Pressed.TintColor = FSlateColor(PressedTint);
		}
		if (ParseLinearColorFromJson(Params, TEXT("disabled_color"), DisabledTint))
		{
			Style.Disabled.TintColor = FSlateColor(DisabledTint);
		}

		// Optional brush asset applied to all states
		FString ImageAsset, MaterialAsset;
		UObject* BrushResource = nullptr;
		if (Params->TryGetStringField(TEXT("image_asset"), ImageAsset) && !ImageAsset.IsEmpty())
		{
			BrushResource = Cast<UTexture2D>(LoadResourceObject(ImageAsset));
		}
		else if (Params->TryGetStringField(TEXT("material_asset"), MaterialAsset) && !MaterialAsset.IsEmpty())
		{
			BrushResource = Cast<UMaterialInterface>(LoadResourceObject(MaterialAsset));
		}
		if (BrushResource)
		{
			Style.Normal.SetResourceObject(BrushResource);
			Style.Normal.DrawAs = ESlateBrushDrawType::Image;
			Style.Hovered.SetResourceObject(BrushResource);
			Style.Hovered.DrawAs = ESlateBrushDrawType::Image;
			Style.Pressed.SetResourceObject(BrushResource);
			Style.Pressed.DrawAs = ESlateBrushDrawType::Image;
		}

		Button->SetStyle(Style);
	}
	else if (UImage* Image = Cast<UImage>(Widget))
	{
		StyledAs = TEXT("Image");
		FSlateBrush Brush = Image->GetBrush();
		if (BuildBrushFromJson(Params, Brush))
		{
			Image->SetBrush(Brush);
		}
		FLinearColor Color;
		if (ParseLinearColorFromJson(Params, TEXT("color"), Color))
		{
			Image->SetColorAndOpacity(Color);
		}
	}
	else if (UBorder* Border = Cast<UBorder>(Widget))
	{
		StyledAs = TEXT("Border");
		FString ImageAsset, MaterialAsset;
		if (Params->TryGetStringField(TEXT("image_asset"), ImageAsset) && !ImageAsset.IsEmpty())
		{
			if (UTexture2D* Texture = Cast<UTexture2D>(LoadResourceObject(ImageAsset)))
			{
				Border->SetBrushFromTexture(Texture);
			}
		}
		else if (Params->TryGetStringField(TEXT("material_asset"), MaterialAsset) && !MaterialAsset.IsEmpty())
		{
			if (UMaterialInterface* Material = Cast<UMaterialInterface>(LoadResourceObject(MaterialAsset)))
			{
				Border->SetBrushFromMaterial(Material);
			}
		}
		FLinearColor BrushColor;
		if (ParseLinearColorFromJson(Params, TEXT("color"), BrushColor))
		{
			Border->SetBrushColor(BrushColor);
		}
	}
	else
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Styling not supported for widget type: %s"), *Widget->GetClass()->GetName()));
	}

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("widget_name"), ComponentName);
	Result->SetStringField(TEXT("styled_as"), StyledAs);
	return Result;
}

// -----------------------------------------------------------------------
// Phase 2: Find widgets by name substring and/or class
// -----------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleFindWidgets(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	FString NameContains;
	Params->TryGetStringField(TEXT("name_contains"), NameContains);
	FString ClassName;
	Params->TryGetStringField(TEXT("widget_class"), ClassName);

	TArray<UWidget*> AllWidgets;
	WidgetTree->GetAllWidgets(AllWidgets);

	TArray<TSharedPtr<FJsonValue>> Matches;
	for (UWidget* W : AllWidgets)
	{
		if (!W)
		{
			continue;
		}

		const FString WName = W->GetName();
		const FString WClass = W->GetClass()->GetName();

		if (!NameContains.IsEmpty() && !WName.Contains(NameContains))
		{
			continue;
		}
		if (!ClassName.IsEmpty() && !WClass.Equals(ClassName, ESearchCase::IgnoreCase) && !WClass.Contains(ClassName))
		{
			continue;
		}

		TSharedPtr<FJsonObject> Obj = MakeShared<FJsonObject>();
		Obj->SetStringField(TEXT("name"), WName);
		Obj->SetStringField(TEXT("class"), WClass);
		Obj->SetBoolField(TEXT("is_visible"), W->IsVisible());
		Matches.Add(MakeShared<FJsonValueObject>(Obj));
	}

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetArrayField(TEXT("widgets"), Matches);
	Result->SetNumberField(TEXT("count"), Matches.Num());
	return Result;
}

// -----------------------------------------------------------------------
// Phase 2: Create a function graph in a Widget Blueprint
// -----------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleCreateWidgetFunction(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString FunctionName;
	if (!Params->TryGetStringField(TEXT("function_name"), FunctionName) || FunctionName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'function_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	// Guard against a duplicate function graph of the same name.
	for (UEdGraph* Graph : WidgetBlueprint->FunctionGraphs)
	{
		if (Graph && Graph->GetFName() == FName(*FunctionName))
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function '%s' already exists"), *FunctionName));
		}
	}

	UEdGraph* FunctionGraph = FBlueprintEditorUtils::CreateNewGraph(
		WidgetBlueprint,
		FName(*FunctionName),
		UEdGraph::StaticClass(),
		UEdGraphSchema_K2::StaticClass()
	);

	if (!FunctionGraph)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create function graph"));
	}

	FBlueprintEditorUtils::AddFunctionGraph<UClass>(WidgetBlueprint, FunctionGraph, false, nullptr);

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("function_name"), FunctionName);
	Result->SetStringField(TEXT("widget_name"), WidgetBlueprintName);
	return Result;
}

// -----------------------------------------------------------------------
// Phase 2: UMG animations
// -----------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleCreateWidgetAnimation(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString AnimationName;
	if (!Params->TryGetStringField(TEXT("animation_name"), AnimationName) || AnimationName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'animation_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	// Guard: do not create a duplicate animation with the same name.
	for (UWidgetAnimation* Existing : WidgetBlueprint->Animations)
	{
		if (Existing && Existing->GetName() == AnimationName)
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Animation '%s' already exists"), *AnimationName));
		}
	}
	if (FindObject<UWidgetAnimation>(WidgetBlueprint, *AnimationName, true) != nullptr)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("An object named '%s' already exists in the blueprint"), *AnimationName));
	}

	// Optional duration in seconds (default 1.0).
	double Duration = 1.0;
	Params->TryGetNumberField(TEXT("duration"), Duration);
	if (Duration <= 0.0)
	{
		Duration = 1.0;
	}

	// Mirror the editor's animation-creation pattern (AnimationTabSummoner.cpp).
	UWidgetAnimation* NewAnimation = NewObject<UWidgetAnimation>(WidgetBlueprint, FName(), RF_Transactional);
	const FName NewFName(*AnimationName);
	NewAnimation->SetDisplayLabel(AnimationName);
	NewAnimation->Rename(*AnimationName, nullptr, REN_DontCreateRedirectors);

	NewAnimation->MovieScene = NewObject<UMovieScene>(NewAnimation, NewFName, RF_Transactional);
	NewAnimation->MovieScene->SetDisplayRate(FFrameRate(20, 1));

	const FFrameTime InFrame = 0.0 * NewAnimation->MovieScene->GetTickResolution();
	const FFrameTime OutFrame = Duration * NewAnimation->MovieScene->GetTickResolution();
	NewAnimation->MovieScene->SetPlaybackRange(TRange<FFrameNumber>(InFrame.FrameNumber, OutFrame.FrameNumber + 1));
	NewAnimation->MovieScene->GetEditorData().WorkStart = 0.0;
	NewAnimation->MovieScene->GetEditorData().WorkEnd = Duration;

	WidgetBlueprint->Animations.Add(NewAnimation);

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("animation_name"), NewAnimation->GetName());
	Result->SetNumberField(TEXT("duration"), Duration);
	Result->SetStringField(TEXT("widget_name"), WidgetBlueprintName);
	return Result;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleListWidgetAnimations(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	TArray<TSharedPtr<FJsonValue>> AnimArray;
	for (UWidgetAnimation* Anim : WidgetBlueprint->Animations)
	{
		if (!Anim)
		{
			continue;
		}
		TSharedPtr<FJsonObject> Obj = MakeShared<FJsonObject>();
		Obj->SetStringField(TEXT("name"), Anim->GetName());
		Obj->SetStringField(TEXT("display_label"), Anim->GetDisplayLabel());
		AnimArray.Add(MakeShared<FJsonValueObject>(Obj));
	}

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetArrayField(TEXT("animations"), AnimArray);
	Result->SetNumberField(TEXT("count"), AnimArray.Num());
	return Result;
}

// -----------------------------------------------------------------------
// Phase 2: UMG animation track authoring + keyframes + property binding
// -----------------------------------------------------------------------

namespace
{
	// Locate an animation by name on a Widget Blueprint.
	UWidgetAnimation* FindWidgetAnimation(UWidgetBlueprint* WidgetBlueprint, const FString& AnimationName)
	{
		if (!WidgetBlueprint)
		{
			return nullptr;
		}
		for (UWidgetAnimation* Anim : WidgetBlueprint->Animations)
		{
			if (Anim && Anim->GetName() == AnimationName)
			{
				return Anim;
			}
		}
		return nullptr;
	}

	// Find an existing widget-animation possessable binding (Guid) for a widget name,
	// or create one (AddPossessable on the MovieScene + FWidgetAnimationBinding entry).
	// Mirrors UWidgetAnimation::BindPossessableObject for the non-slot case.
	FGuid FindOrCreateWidgetBinding(UWidgetAnimation* Animation, UMovieScene* MovieScene, UWidget* TargetWidget, bool bIsRoot)
	{
		if (!Animation || !MovieScene || !TargetWidget)
		{
			return FGuid();
		}

		const FName TargetFName = TargetWidget->GetFName();

		// Reuse an existing binding for this widget if one exists.
		for (const FWidgetAnimationBinding& Existing : Animation->AnimationBindings)
		{
			if (Existing.WidgetName == TargetFName && Existing.SlotWidgetName == NAME_None)
			{
				if (MovieScene->FindPossessable(Existing.AnimationGuid) != nullptr)
				{
					return Existing.AnimationGuid;
				}
			}
		}

		// Create a new possessable in the MovieScene and a matching widget binding.
		const FGuid NewGuid = MovieScene->AddPossessable(TargetWidget->GetName(), TargetWidget->GetClass());
		if (!NewGuid.IsValid())
		{
			return FGuid();
		}

		FWidgetAnimationBinding NewBinding;
		NewBinding.AnimationGuid = NewGuid;
		NewBinding.WidgetName = TargetFName;
		NewBinding.bIsRootWidget = bIsRoot;
		Animation->AnimationBindings.Add(NewBinding);

		return NewGuid;
	}

	// Normalize a property string to one of the supported track categories.
	// Returns one of: "float", "color", "transform", or "" if unsupported.
	FString ResolveTrackCategory(const FString& Property)
	{
		if (Property.Equals(TEXT("RenderOpacity"), ESearchCase::IgnoreCase))
		{
			return TEXT("float");
		}
		if (Property.Equals(TEXT("ColorAndOpacity"), ESearchCase::IgnoreCase) ||
			Property.Equals(TEXT("BackgroundColor"), ESearchCase::IgnoreCase) ||
			Property.Equals(TEXT("ContentColorAndOpacity"), ESearchCase::IgnoreCase))
		{
			return TEXT("color");
		}
		if (Property.Equals(TEXT("RenderTransform"), ESearchCase::IgnoreCase))
		{
			return TEXT("transform");
		}
		return FString();
	}
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleAddWidgetAnimationTrack(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString AnimationName;
	if (!Params->TryGetStringField(TEXT("animation_name"), AnimationName) || AnimationName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'animation_name' parameter"));
	}

	FString TargetWidgetName;
	if (!Params->TryGetStringField(TEXT("target_widget_name"), TargetWidgetName) || TargetWidgetName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'target_widget_name' parameter"));
	}

	FString Property;
	if (!Params->TryGetStringField(TEXT("property"), Property) || Property.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property' parameter"));
	}

	const FString Category = ResolveTrackCategory(Property);
	if (Category.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unsupported animation property '%s'. Supported: RenderOpacity, ColorAndOpacity, RenderTransform"), *Property));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetAnimation* Animation = FindWidgetAnimation(WidgetBlueprint, AnimationName);
	if (!Animation)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Animation '%s' not found. Create it first with create_widget_animation."), *AnimationName));
	}

	UMovieScene* MovieScene = Animation->GetMovieScene();
	if (!MovieScene)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Animation has no MovieScene"));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	UWidget* TargetWidget = WidgetTree->FindWidget(FName(*TargetWidgetName));
	if (!TargetWidget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Target widget not found: %s"), *TargetWidgetName));
	}

	const bool bIsRoot = (WidgetTree->RootWidget == TargetWidget);

	Animation->Modify();
	MovieScene->Modify();

	const FGuid BindingGuid = FindOrCreateWidgetBinding(Animation, MovieScene, TargetWidget, bIsRoot);
	if (!BindingGuid.IsValid())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create widget possessable binding"));
	}

	FString TrackTypeStr;

	if (Category == TEXT("float"))
	{
		UMovieSceneFloatTrack* Track = MovieScene->FindTrack<UMovieSceneFloatTrack>(BindingGuid, FName(*Property));
		if (!Track)
		{
			Track = MovieScene->AddTrack<UMovieSceneFloatTrack>(BindingGuid);
			if (!Track)
			{
				return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add float track"));
			}
			Track->SetPropertyNameAndPath(FName(*Property), Property);
			UMovieSceneFloatSection* Section = Cast<UMovieSceneFloatSection>(Track->CreateNewSection());
			if (!Section)
			{
				return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create float section"));
			}
			Track->AddSection(*Section);
			Section->SetRange(MovieScene->GetPlaybackRange());
		}
		TrackTypeStr = TEXT("Float");
	}
	else if (Category == TEXT("color"))
	{
		UMovieSceneColorTrack* Track = MovieScene->FindTrack<UMovieSceneColorTrack>(BindingGuid, FName(*Property));
		if (!Track)
		{
			Track = MovieScene->AddTrack<UMovieSceneColorTrack>(BindingGuid);
			if (!Track)
			{
				return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add color track"));
			}
			Track->SetPropertyNameAndPath(FName(*Property), Property);
			UMovieSceneColorSection* Section = Cast<UMovieSceneColorSection>(Track->CreateNewSection());
			if (!Section)
			{
				return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create color section"));
			}
			Track->AddSection(*Section);
			Section->SetRange(MovieScene->GetPlaybackRange());
		}
		TrackTypeStr = TEXT("Color");
	}
	else // transform
	{
		UMovieScene2DTransformTrack* Track = MovieScene->FindTrack<UMovieScene2DTransformTrack>(BindingGuid, FName(*Property));
		if (!Track)
		{
			Track = MovieScene->AddTrack<UMovieScene2DTransformTrack>(BindingGuid);
			if (!Track)
			{
				return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add 2D transform track"));
			}
			Track->SetPropertyNameAndPath(FName(*Property), Property);
			UMovieScene2DTransformSection* Section = Cast<UMovieScene2DTransformSection>(Track->CreateNewSection());
			if (!Section)
			{
				return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create 2D transform section"));
			}
			Track->AddSection(*Section);
			Section->SetRange(MovieScene->GetPlaybackRange());
		}
		TrackTypeStr = TEXT("2DTransform");
	}

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("animation_name"), AnimationName);
	Result->SetStringField(TEXT("target_widget_name"), TargetWidgetName);
	Result->SetStringField(TEXT("property"), Property);
	Result->SetStringField(TEXT("track_type"), TrackTypeStr);
	Result->SetStringField(TEXT("binding_id"), BindingGuid.ToString());
	return Result;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleAddWidgetAnimationKeyframe(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString AnimationName;
	if (!Params->TryGetStringField(TEXT("animation_name"), AnimationName) || AnimationName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'animation_name' parameter"));
	}

	FString TargetWidgetName;
	if (!Params->TryGetStringField(TEXT("target_widget_name"), TargetWidgetName) || TargetWidgetName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'target_widget_name' parameter"));
	}

	FString Property;
	if (!Params->TryGetStringField(TEXT("property"), Property) || Property.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property' parameter"));
	}

	const FString Category = ResolveTrackCategory(Property);
	if (Category.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unsupported animation property '%s'"), *Property));
	}

	double Time = 0.0;
	Params->TryGetNumberField(TEXT("time"), Time);

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetAnimation* Animation = FindWidgetAnimation(WidgetBlueprint, AnimationName);
	if (!Animation)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Animation '%s' not found"), *AnimationName));
	}

	UMovieScene* MovieScene = Animation->GetMovieScene();
	if (!MovieScene)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Animation has no MovieScene"));
	}

	// Locate the widget binding Guid (do not create one here; track must already exist).
	const FName TargetFName(*TargetWidgetName);
	FGuid BindingGuid;
	for (const FWidgetAnimationBinding& Binding : Animation->AnimationBindings)
	{
		if (Binding.WidgetName == TargetFName && Binding.SlotWidgetName == NAME_None)
		{
			BindingGuid = Binding.AnimationGuid;
			break;
		}
	}
	if (!BindingGuid.IsValid())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No binding for target widget. Call add_widget_animation_track first."));
	}

	const FFrameRate TickResolution = MovieScene->GetTickResolution();
	const FFrameNumber Frame = TickResolution.AsFrameNumber(Time);

	Animation->Modify();
	MovieScene->Modify();

	if (Category == TEXT("float"))
	{
		UMovieSceneFloatTrack* Track = MovieScene->FindTrack<UMovieSceneFloatTrack>(BindingGuid, FName(*Property));
		if (!Track || Track->GetAllSections().Num() == 0)
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Float track/section not found. Call add_widget_animation_track first."));
		}
		UMovieSceneFloatSection* Section = Cast<UMovieSceneFloatSection>(Track->GetAllSections()[0]);
		if (!Section)
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Float section not found"));
		}
		double Value = 0.0;
		Params->TryGetNumberField(TEXT("value"), Value);
		Section->GetChannel().AddCubicKey(Frame, static_cast<float>(Value));
	}
	else if (Category == TEXT("color"))
	{
		UMovieSceneColorTrack* Track = MovieScene->FindTrack<UMovieSceneColorTrack>(BindingGuid, FName(*Property));
		if (!Track || Track->GetAllSections().Num() == 0)
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Color track/section not found. Call add_widget_animation_track first."));
		}
		UMovieSceneColorSection* Section = Cast<UMovieSceneColorSection>(Track->GetAllSections()[0]);
		if (!Section)
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Color section not found"));
		}
		// Read RGBA from "color" array (default opaque white).
		float R = 1.0f, G = 1.0f, B = 1.0f, A = 1.0f;
		const TArray<TSharedPtr<FJsonValue>>* ColorArr = nullptr;
		if (Params->TryGetArrayField(TEXT("color"), ColorArr) && ColorArr->Num() >= 3)
		{
			R = (*ColorArr)[0]->AsNumber();
			G = (*ColorArr)[1]->AsNumber();
			B = (*ColorArr)[2]->AsNumber();
			A = ColorArr->Num() >= 4 ? (float)(*ColorArr)[3]->AsNumber() : 1.0f;
		}
		Section->GetRedChannel().AddCubicKey(Frame, R);
		Section->GetGreenChannel().AddCubicKey(Frame, G);
		Section->GetBlueChannel().AddCubicKey(Frame, B);
		Section->GetAlphaChannel().AddCubicKey(Frame, A);
	}
	else // transform
	{
		UMovieScene2DTransformTrack* Track = MovieScene->FindTrack<UMovieScene2DTransformTrack>(BindingGuid, FName(*Property));
		if (!Track || Track->GetAllSections().Num() == 0)
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("2D transform track/section not found. Call add_widget_animation_track first."));
		}
		UMovieScene2DTransformSection* Section = Cast<UMovieScene2DTransformSection>(Track->GetAllSections()[0]);
		if (!Section)
		{
			return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("2D transform section not found"));
		}
		// translation [x,y], rotation (degrees), scale [x,y] (default 1,1).
		const TArray<TSharedPtr<FJsonValue>>* TransArr = nullptr;
		if (Params->TryGetArrayField(TEXT("translation"), TransArr) && TransArr->Num() >= 2)
		{
			Section->Translation[0].AddCubicKey(Frame, (float)(*TransArr)[0]->AsNumber());
			Section->Translation[1].AddCubicKey(Frame, (float)(*TransArr)[1]->AsNumber());
		}
		double Rotation = 0.0;
		if (Params->TryGetNumberField(TEXT("rotation"), Rotation))
		{
			Section->Rotation.AddCubicKey(Frame, (float)Rotation);
		}
		const TArray<TSharedPtr<FJsonValue>>* ScaleArr = nullptr;
		if (Params->TryGetArrayField(TEXT("scale"), ScaleArr) && ScaleArr->Num() >= 2)
		{
			Section->Scale[0].AddCubicKey(Frame, (float)(*ScaleArr)[0]->AsNumber());
			Section->Scale[1].AddCubicKey(Frame, (float)(*ScaleArr)[1]->AsNumber());
		}
	}

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("animation_name"), AnimationName);
	Result->SetStringField(TEXT("target_widget_name"), TargetWidgetName);
	Result->SetStringField(TEXT("property"), Property);
	Result->SetNumberField(TEXT("time"), Time);
	Result->SetNumberField(TEXT("frame"), Frame.Value);
	return Result;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleCreateWidgetPropertyBinding(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString ComponentName;
	if (!Params->TryGetStringField(TEXT("component_name"), ComponentName) || ComponentName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
	}

	// The delegate property on the widget to bind, e.g. "ColorAndOpacityDelegate", "TextDelegate".
	FString PropertyName;
	if (!Params->TryGetStringField(TEXT("property_name"), PropertyName) || PropertyName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_name' parameter"));
	}

	// The blueprint function that returns the value for the binding.
	FString FunctionName;
	if (!Params->TryGetStringField(TEXT("function_name"), FunctionName) || FunctionName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'function_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	UWidget* Widget = WidgetTree->FindWidget(FName(*ComponentName));
	if (!Widget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget not found: %s"), *ComponentName));
	}

	// Build the editor binding. Mirrors UMGDetailCustomizations binding creation
	// for the EBindingKind::Function case (bind a property to a BP function).
	FDelegateEditorBinding Binding;
	Binding.ObjectName = ComponentName;
	Binding.PropertyName = FName(*PropertyName);
	Binding.FunctionName = FName(*FunctionName);
	Binding.Kind = EBindingKind::Function;

	// Try to resolve the function's GUID for rename-stability (best effort).
	if (WidgetBlueprint->SkeletonGeneratedClass)
	{
		UBlueprint::GetGuidFromClassByFieldName<UFunction>(
			WidgetBlueprint->SkeletonGeneratedClass,
			FName(*FunctionName),
			Binding.MemberGuid);
	}

	WidgetBlueprint->Bindings.Remove(Binding);
	WidgetBlueprint->Bindings.AddUnique(Binding);

	FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("widget_name"), WidgetBlueprintName);
	Result->SetStringField(TEXT("component_name"), ComponentName);
	Result->SetStringField(TEXT("property_name"), PropertyName);
	Result->SetStringField(TEXT("function_name"), FunctionName);
	return Result;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleSetWidgetSlotSizeRule(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString ComponentName;
	if (!Params->TryGetStringField(TEXT("component_name"), ComponentName) || ComponentName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetTree* WidgetTree = WidgetBlueprint->WidgetTree;
	if (!WidgetTree)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Widget tree not found"));
	}

	UWidget* Widget = WidgetTree->FindWidget(FName(*ComponentName));
	if (!Widget)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget not found: %s"), *ComponentName));
	}

	TArray<FString> Applied;

	// SizeBox itself: width/height overrides + min/max desired + aspect ratio.
	if (USizeBox* SizeBox = Cast<USizeBox>(Widget))
	{
		double V;
		if (Params->TryGetNumberField(TEXT("width_override"), V)) { SizeBox->SetWidthOverride((float)V); Applied.Add(TEXT("width_override")); }
		if (Params->TryGetNumberField(TEXT("height_override"), V)) { SizeBox->SetHeightOverride((float)V); Applied.Add(TEXT("height_override")); }
		if (Params->TryGetNumberField(TEXT("min_desired_width"), V)) { SizeBox->SetMinDesiredWidth((float)V); Applied.Add(TEXT("min_desired_width")); }
		if (Params->TryGetNumberField(TEXT("min_desired_height"), V)) { SizeBox->SetMinDesiredHeight((float)V); Applied.Add(TEXT("min_desired_height")); }
		if (Params->TryGetNumberField(TEXT("max_desired_width"), V)) { SizeBox->SetMaxDesiredWidth((float)V); Applied.Add(TEXT("max_desired_width")); }
		if (Params->TryGetNumberField(TEXT("max_desired_height"), V)) { SizeBox->SetMaxDesiredHeight((float)V); Applied.Add(TEXT("max_desired_height")); }
		if (Params->TryGetNumberField(TEXT("min_aspect_ratio"), V)) { SizeBox->SetMinAspectRatio((float)V); Applied.Add(TEXT("min_aspect_ratio")); }
		if (Params->TryGetNumberField(TEXT("max_aspect_ratio"), V)) { SizeBox->SetMaxAspectRatio((float)V); Applied.Add(TEXT("max_aspect_ratio")); }
	}

	// Parent-slot fill rule (HorizontalBox / VerticalBox slots support ESlateSizeRule).
	UPanelSlot* Slot = Widget->Slot;
	FString SlotType = TEXT("None");
	FString SizeRuleStr;
	const bool bHasSizeRule = Params->TryGetStringField(TEXT("size_rule"), SizeRuleStr);
	double FillValue = 1.0;
	const bool bHasFill = Params->TryGetNumberField(TEXT("fill_value"), FillValue);

	auto BuildChildSize = [&](FSlateChildSize& Out)
	{
		Out.SizeRule = SizeRuleStr.Equals(TEXT("Fill"), ESearchCase::IgnoreCase) ? ESlateSizeRule::Fill : ESlateSizeRule::Automatic;
		if (bHasFill)
		{
			Out.Value = (float)FillValue;
		}
	};

	if (Slot && (bHasSizeRule || bHasFill))
	{
		if (UHorizontalBoxSlot* HBoxSlot = Cast<UHorizontalBoxSlot>(Slot))
		{
			SlotType = TEXT("HorizontalBox");
			FSlateChildSize S; BuildChildSize(S);
			HBoxSlot->SetSize(S);
			Applied.Add(TEXT("size_rule"));
		}
		else if (UVerticalBoxSlot* VBoxSlot = Cast<UVerticalBoxSlot>(Slot))
		{
			SlotType = TEXT("VerticalBox");
			FSlateChildSize S; BuildChildSize(S);
			VBoxSlot->SetSize(S);
			Applied.Add(TEXT("size_rule"));
		}
	}

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);

	TArray<TSharedPtr<FJsonValue>> AppliedArr;
	for (const FString& A : Applied)
	{
		AppliedArr.Add(MakeShared<FJsonValueString>(A));
	}

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("widget_name"), ComponentName);
	Result->SetStringField(TEXT("slot_type"), SlotType);
	Result->SetArrayField(TEXT("applied"), AppliedArr);
	return Result;
}

// -----------------------------------------------------------------------
// Phase 2: UMG animation play/stop/pause logic (Blueprint graph node)
//
// "Playing a widget animation" is a runtime concept. Authoring it in the
// editor means emitting the Blueprint graph node that calls the runtime API:
//   UUserWidget::PlayAnimation / StopAnimation / PauseAnimation
// (all BlueprintCallable UFUNCTIONs, UMG module). We create a
// UK2Node_CallFunction for the chosen function and feed the resolved
// UWidgetAnimation into its "InAnimation" pin.
// -----------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleAddWidgetAnimationPlayNode(const TSharedPtr<FJsonObject>& Params)
{
	FString WidgetBlueprintName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetBlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	FString AnimationName;
	if (!Params->TryGetStringField(TEXT("animation_name"), AnimationName) || AnimationName.IsEmpty())
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'animation_name' parameter"));
	}

	// mode: play (default) | stop | pause
	FString Mode = TEXT("play");
	Params->TryGetStringField(TEXT("mode"), Mode);
	Mode = Mode.ToLower();

	FName FunctionName;
	if (Mode == TEXT("play"))
	{
		FunctionName = FName(TEXT("PlayAnimation"));
	}
	else if (Mode == TEXT("stop"))
	{
		FunctionName = FName(TEXT("StopAnimation"));
	}
	else if (Mode == TEXT("pause"))
	{
		FunctionName = FName(TEXT("PauseAnimation"));
	}
	else
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(
			FString::Printf(TEXT("Invalid 'mode' '%s'. Expected 'play', 'stop', or 'pause'."), *Mode));
	}

	UWidgetBlueprint* WidgetBlueprint = FindWidgetBlueprint(WidgetBlueprintName);
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(
			FString::Printf(TEXT("Widget Blueprint not found: %s"), *WidgetBlueprintName));
	}

	UWidgetAnimation* Animation = FindWidgetAnimation(WidgetBlueprint, AnimationName);
	if (!Animation)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(
			FString::Printf(TEXT("Animation '%s' not found on widget '%s'"), *AnimationName, *WidgetBlueprintName));
	}

	// Capture identity before compiling. The animation lives on the source
	// WidgetBlueprint (not the generated class), so it survives compilation, but
	// we snapshot the name to be defensive.
	const FName AnimVarName = Animation->GetFName();

	// Resolve the runtime UFUNCTION on UUserWidget. These are BlueprintCallable in
	// UserWidget.h (UMG module), so reflection lookup + SetFromFunction is safe.
	UFunction* TargetFunction = UUserWidget::StaticClass()->FindFunctionByName(FunctionName);
	if (!TargetFunction)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(
			FString::Printf(TEXT("UUserWidget function '%s' not found via reflection"), *FunctionName.ToString()));
	}

	// Compile first so the animation's auto-generated member variable (an
	// FObjectProperty named after the animation, created by the widget compiler)
	// exists on the generated class for a Get node to reference.
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);

	UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(WidgetBlueprint);
	if (!EventGraph)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to find or create the widget's event graph"));
	}

	// Optional placement.
	FVector2D NodePosition(0.0f, 0.0f);
	if (Params->HasField(TEXT("node_position")))
	{
		NodePosition = FUnrealMCPCommonUtils::GetVector2DFromJson(Params, TEXT("node_position"));
	}

	// Create the call-function node.
	UK2Node_CallFunction* CallNode = FUnrealMCPCommonUtils::CreateFunctionCallNode(EventGraph, TargetFunction, NodePosition);
	if (!CallNode)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create the animation call-function node"));
	}

	// Locate the animation input pin ("InAnimation").
	UEdGraphPin* AnimPin = FUnrealMCPCommonUtils::FindPin(CallNode, TEXT("InAnimation"), EGPD_Input);

	bool bWiredViaVariable = false;
	UK2Node_VariableGet* GetAnimNode = nullptr;

	// Preferred: a member-variable Get node for the animation, connected into the pin.
	const FName VarName = AnimVarName;
	FProperty* AnimProperty = FindFProperty<FProperty>(WidgetBlueprint->GeneratedClass, VarName);
	if (AnimPin && AnimProperty)
	{
		GetAnimNode = FUnrealMCPCommonUtils::CreateVariableGetNode(
			EventGraph, WidgetBlueprint, VarName.ToString(),
			FVector2D(NodePosition.X - 250.0f, NodePosition.Y + 120.0f));

		if (GetAnimNode)
		{
			UEdGraphPin* VarOutPin = FUnrealMCPCommonUtils::FindPin(GetAnimNode, VarName.ToString(), EGPD_Output);
			if (!VarOutPin)
			{
				// Fall back to the first data output on the Get node.
				for (UEdGraphPin* Pin : GetAnimNode->Pins)
				{
					if (Pin && Pin->Direction == EGPD_Output &&
						Pin->PinType.PinCategory != UEdGraphSchema_K2::PC_Exec)
					{
						VarOutPin = Pin;
						break;
					}
				}
			}

			if (VarOutPin)
			{
				VarOutPin->MakeLinkTo(AnimPin);
				bWiredViaVariable = true;
			}
		}
	}

	// Fallback: set the pin's default object directly to the animation asset.
	// UWidgetAnimation is a referenceable UObject, so this is a valid literal.
	bool bWiredViaDefault = false;
	if (!bWiredViaVariable && AnimPin)
	{
		const UEdGraphSchema_K2* K2Schema = Cast<const UEdGraphSchema_K2>(EventGraph->GetSchema());
		if (K2Schema)
		{
			K2Schema->TrySetDefaultObject(*AnimPin, Animation);
		}
		else
		{
			AnimPin->DefaultObject = Animation;
		}
		bWiredViaDefault = (AnimPin->DefaultObject == Animation);
	}

	// Optionally apply scalar inputs for the play mode.
	if (Mode == TEXT("play"))
	{
		const UEdGraphSchema_K2* K2Schema = Cast<const UEdGraphSchema_K2>(EventGraph->GetSchema());

		double NumLoops = 0.0;
		if (Params->TryGetNumberField(TEXT("num_loops_to_play"), NumLoops))
		{
			if (UEdGraphPin* LoopsPin = FUnrealMCPCommonUtils::FindPin(CallNode, TEXT("NumLoopsToPlay"), EGPD_Input))
			{
				const FString LoopsStr = FString::FromInt((int32)NumLoops);
				if (K2Schema) { K2Schema->TrySetDefaultValue(*LoopsPin, LoopsStr); }
				else { LoopsPin->DefaultValue = LoopsStr; }
			}
		}

		double Speed = 0.0;
		if (Params->TryGetNumberField(TEXT("playback_speed"), Speed))
		{
			if (UEdGraphPin* SpeedPin = FUnrealMCPCommonUtils::FindPin(CallNode, TEXT("PlaybackSpeed"), EGPD_Input))
			{
				const FString SpeedStr = FString::SanitizeFloat(Speed);
				if (K2Schema) { K2Schema->TrySetDefaultValue(*SpeedPin, SpeedStr); }
				else { SpeedPin->DefaultValue = SpeedStr; }
			}
		}

		double StartAt = 0.0;
		if (Params->TryGetNumberField(TEXT("start_at_time"), StartAt))
		{
			if (UEdGraphPin* StartPin = FUnrealMCPCommonUtils::FindPin(CallNode, TEXT("StartAtTime"), EGPD_Input))
			{
				const FString StartStr = FString::SanitizeFloat(StartAt);
				if (K2Schema) { K2Schema->TrySetDefaultValue(*StartPin, StartStr); }
				else { StartPin->DefaultValue = StartStr; }
			}
		}
	}

	// Optionally connect an event node's exec output to this call's exec input.
	bool bConnectedEvent = false;
	FString EventName;
	if (Params->TryGetStringField(TEXT("event_name"), EventName) && !EventName.IsEmpty())
	{
		UK2Node_Event* EventNode = FUnrealMCPCommonUtils::CreateEventNode(
			EventGraph, EventName, FVector2D(NodePosition.X - 350.0f, NodePosition.Y));
		if (EventNode)
		{
			bConnectedEvent = FUnrealMCPCommonUtils::ConnectGraphNodes(
				EventGraph, EventNode, UEdGraphSchema_K2::PN_Then.ToString(),
				CallNode, UEdGraphSchema_K2::PN_Execute.ToString());
		}
	}

	FBlueprintEditorUtils::MarkBlueprintAsModified(WidgetBlueprint);
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);

	TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("widget_name"), WidgetBlueprintName);
	Result->SetStringField(TEXT("animation_name"), AnimationName);
	Result->SetStringField(TEXT("mode"), Mode);
	Result->SetStringField(TEXT("function"), FunctionName.ToString());
	Result->SetStringField(TEXT("node_id"), CallNode->NodeGuid.ToString());
	Result->SetBoolField(TEXT("animation_wired_via_variable"), bWiredViaVariable);
	Result->SetBoolField(TEXT("animation_wired_via_default"), bWiredViaDefault);
	Result->SetBoolField(TEXT("connected_to_event"), bConnectedEvent);
	if (!bWiredViaVariable && !bWiredViaDefault)
	{
		Result->SetStringField(TEXT("warning"),
			TEXT("Could not wire the animation into the node's input pin; set it manually in the editor."));
	}
	return Result;
}