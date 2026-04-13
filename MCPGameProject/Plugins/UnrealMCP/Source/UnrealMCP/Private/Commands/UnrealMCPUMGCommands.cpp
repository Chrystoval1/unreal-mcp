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
#include "K2Node_FunctionEntry.h"
#include "K2Node_CallFunction.h"
#include "K2Node_VariableGet.h"
#include "K2Node_VariableSet.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "K2Node_Event.h"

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

	return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown UMG command: %s"), *CommandName));
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleCreateUMGWidgetBlueprint(const TSharedPtr<FJsonObject>& Params)
{
	// Get required parameters
	FString BlueprintName;
	if (!Params->TryGetStringField(TEXT("name"), BlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
	}

	// Create the full asset path
	FString PackagePath = TEXT("/Game/Widgets/");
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

	// Create Widget Blueprint using KismetEditorUtilities
	UBlueprint* NewBlueprint = FKismetEditorUtilities::CreateBlueprint(
		UUserWidget::StaticClass(),  // Parent class
		Package,                     // Outer package
		FName(*AssetName),           // Blueprint name
		BPTYPE_Normal,               // Blueprint type
		UBlueprint::StaticClass(),   // Blueprint class
		UBlueprintGeneratedClass::StaticClass(), // Generated class
		FName("CreateUMGWidget")     // Creation method name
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
	// Get required parameters
	FString BlueprintName;
	if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
	}

	FString WidgetName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'widget_name' parameter"));
	}

	// Find the Widget Blueprint
	FString FullPath = TEXT("/Game/Widgets/") + BlueprintName;
	UWidgetBlueprint* WidgetBlueprint = Cast<UWidgetBlueprint>(UEditorAssetLibrary::LoadAsset(FullPath));
	if (!WidgetBlueprint)
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Widget Blueprint '%s' not found"), *BlueprintName));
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
	// Get required parameters
	FString BlueprintName;
	if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
	{
		return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
	}

	// Find the Widget Blueprint
	FString FullPath = TEXT("/Game/Widgets/") + BlueprintName;
	UWidgetBlueprint* WidgetBlueprint = Cast<UWidgetBlueprint>(UEditorAssetLibrary::LoadAsset(FullPath));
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

	// Get required parameters
	FString BlueprintName;
	if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing blueprint_name parameter"));
		return Response;
	}

	FString WidgetName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing widget_name parameter"));
		return Response;
	}

	FString ButtonText;
	if (!Params->TryGetStringField(TEXT("text"), ButtonText))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing text parameter"));
		return Response;
	}

	// Load the Widget Blueprint
	const FString BlueprintPath = FString::Printf(TEXT("/Game/Widgets/%s.%s"), *BlueprintName, *BlueprintName);
	UWidgetBlueprint* WidgetBlueprint = Cast<UWidgetBlueprint>(UEditorAssetLibrary::LoadAsset(BlueprintPath));
	if (!WidgetBlueprint)
	{
		Response->SetStringField(TEXT("error"), FString::Printf(TEXT("Failed to load Widget Blueprint: %s"), *BlueprintPath));
		return Response;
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
	UEditorAssetLibrary::SaveAsset(BlueprintPath, false);

	Response->SetBoolField(TEXT("success"), true);
	Response->SetStringField(TEXT("widget_name"), WidgetName);
	return Response;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleBindWidgetEvent(const TSharedPtr<FJsonObject>& Params)
{
	TSharedPtr<FJsonObject> Response = MakeShared<FJsonObject>();

	// Get required parameters
	FString BlueprintName;
	if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing blueprint_name parameter"));
		return Response;
	}

	FString WidgetName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing widget_name parameter"));
		return Response;
	}

	FString EventName;
	if (!Params->TryGetStringField(TEXT("event_name"), EventName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing event_name parameter"));
		return Response;
	}

	// Load the Widget Blueprint
	const FString BlueprintPath = FString::Printf(TEXT("/Game/Widgets/%s.%s"), *BlueprintName, *BlueprintName);
	UWidgetBlueprint* WidgetBlueprint = Cast<UWidgetBlueprint>(UEditorAssetLibrary::LoadAsset(BlueprintPath));
	if (!WidgetBlueprint)
	{
		Response->SetStringField(TEXT("error"), FString::Printf(TEXT("Failed to load Widget Blueprint: %s"), *BlueprintPath));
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
	UEditorAssetLibrary::SaveAsset(BlueprintPath, false);

	Response->SetBoolField(TEXT("success"), true);
	Response->SetStringField(TEXT("event_name"), EventName);
	return Response;
}

TSharedPtr<FJsonObject> FUnrealMCPUMGCommands::HandleSetTextBlockBinding(const TSharedPtr<FJsonObject>& Params)
{
	TSharedPtr<FJsonObject> Response = MakeShared<FJsonObject>();

	// Get required parameters
	FString BlueprintName;
	if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing blueprint_name parameter"));
		return Response;
	}

	FString WidgetName;
	if (!Params->TryGetStringField(TEXT("widget_name"), WidgetName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing widget_name parameter"));
		return Response;
	}

	FString BindingName;
	if (!Params->TryGetStringField(TEXT("binding_name"), BindingName))
	{
		Response->SetStringField(TEXT("error"), TEXT("Missing binding_name parameter"));
		return Response;
	}

	// Load the Widget Blueprint
	const FString BlueprintPath = FString::Printf(TEXT("/Game/Widgets/%s.%s"), *BlueprintName, *BlueprintName);
	UWidgetBlueprint* WidgetBlueprint = Cast<UWidgetBlueprint>(UEditorAssetLibrary::LoadAsset(BlueprintPath));
	if (!WidgetBlueprint)
	{
		Response->SetStringField(TEXT("error"), FString::Printf(TEXT("Failed to load Widget Blueprint: %s"), *BlueprintPath));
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
		EntryNode->NodePosX = 0;
		EntryNode->NodePosY = 0;
		EntryNode->FunctionReference.SetExternalMember(FName(*FunctionName), WidgetBlueprint->GeneratedClass);
		EntryNode->AllocateDefaultPins();

		// Create get variable node
		UK2Node_VariableGet* GetVarNode = NewObject<UK2Node_VariableGet>(FuncGraph);
		GetVarNode->VariableReference.SetSelfMember(FName(*BindingName));
		FuncGraph->AddNode(GetVarNode, false, false);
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
	UEditorAssetLibrary::SaveAsset(BlueprintPath, false);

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