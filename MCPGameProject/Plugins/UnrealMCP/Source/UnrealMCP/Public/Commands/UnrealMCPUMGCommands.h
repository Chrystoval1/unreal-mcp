#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handles UMG (Widget Blueprint) related MCP commands
 * Responsible for creating and modifying UMG Widget Blueprints,
 * adding widget components, and managing widget instances in the viewport.
 */
class UNREALMCP_API FUnrealMCPUMGCommands
{
public:
    FUnrealMCPUMGCommands();

    /**
     * Handle UMG-related commands
     * @param CommandType - The type of command to handle
     * @param Params - JSON parameters for the command
     * @return JSON response with results or error
     */
    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    /**
     * Create a new UMG Widget Blueprint
     * @param Params - Must include "name" for the blueprint name
     * @return JSON response with the created blueprint details
     */
    TSharedPtr<FJsonObject> HandleCreateUMGWidgetBlueprint(const TSharedPtr<FJsonObject>& Params);

    /**
     * Add a Text Block widget to a UMG Widget Blueprint
     * @param Params - Must include:
     *                "blueprint_name" - Name of the target Widget Blueprint
     *                "widget_name" - Name for the new Text Block
     *                "text" - Initial text content (optional)
     *                "position" - [X, Y] position in the canvas (optional)
     * @return JSON response with the added widget details
     */
    TSharedPtr<FJsonObject> HandleAddTextBlockToWidget(const TSharedPtr<FJsonObject>& Params);

    /**
     * Add a widget instance to the game viewport
     * @param Params - Must include:
     *                "blueprint_name" - Name of the Widget Blueprint to instantiate
     *                "z_order" - Z-order for widget display (optional)
     * @return JSON response with the widget instance details
     */
    TSharedPtr<FJsonObject> HandleAddWidgetToViewport(const TSharedPtr<FJsonObject>& Params);

    /**
     * Add a Button widget to a UMG Widget Blueprint
     * @param Params - Must include:
     *                "blueprint_name" - Name of the target Widget Blueprint
     *                "widget_name" - Name for the new Button
     *                "text" - Button text
     *                "position" - [X, Y] position in the canvas
     * @return JSON response with the added widget details
     */
    TSharedPtr<FJsonObject> HandleAddButtonToWidget(const TSharedPtr<FJsonObject>& Params);

    /**
     * Bind an event to a widget (e.g. button click)
     * @param Params - Must include:
     *                "blueprint_name" - Name of the target Widget Blueprint
     *                "widget_name" - Name of the widget to bind
     *                "event_name" - Name of the event to bind
     * @return JSON response with the binding details
     */
    TSharedPtr<FJsonObject> HandleBindWidgetEvent(const TSharedPtr<FJsonObject>& Params);

    /**
     * Set up text block binding for dynamic updates
     * @param Params - Must include:
     *                "blueprint_name" - Name of the target Widget Blueprint
     *                "widget_name" - Name of the widget to bind
     *                "binding_name" - Name of the binding to set up
     * @return JSON response with the binding details
     */
    TSharedPtr<FJsonObject> HandleSetTextBlockBinding(const TSharedPtr<FJsonObject>& Params);

    // Phase 1: Additional widget types
    TSharedPtr<FJsonObject> HandleAddWidgetToWidget(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetWidgetTree(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRemoveWidgetFromTree(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetWidgetProperties(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Slot/layout configuration
    TSharedPtr<FJsonObject> HandleSetWidgetSlotProperties(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Styling (fonts, brushes, button states)
    TSharedPtr<FJsonObject> HandleSetWidgetStyle(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Widget hierarchy query (by name substring / class)
    TSharedPtr<FJsonObject> HandleFindWidgets(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Create a function graph inside a Widget Blueprint
    TSharedPtr<FJsonObject> HandleCreateWidgetFunction(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: UMG animations
    TSharedPtr<FJsonObject> HandleCreateWidgetAnimation(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListWidgetAnimations(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: UMG animation authoring (possessable binding + property tracks)
    /**
     * Add a possessable widget binding + property track to a widget animation's MovieScene.
     * @param Params - widget_name (blueprint), animation_name, target_widget_name, property
     *                 property: RenderOpacity | RenderTransform | ColorAndOpacity
     * @return JSON with binding_id (Guid) and track_type, or error.
     */
    TSharedPtr<FJsonObject> HandleAddWidgetAnimationTrack(const TSharedPtr<FJsonObject>& Params);

    /**
     * Write a key into an existing animation property track's channel at a given time.
     * @param Params - widget_name, animation_name, target_widget_name, property, time, value(s)
     * @return JSON describing the key written, or error.
     */
    TSharedPtr<FJsonObject> HandleAddWidgetAnimationKeyframe(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Property binding (bind widget property to a BP function)
    TSharedPtr<FJsonObject> HandleCreateWidgetPropertyBinding(const TSharedPtr<FJsonObject>& Params);

    // Phase 2: Slot size rules (HBox/VBox fill rules, SizeBox overrides, aspect ratio)
    TSharedPtr<FJsonObject> HandleSetWidgetSlotSizeRule(const TSharedPtr<FJsonObject>& Params);

    /**
     * Add a Blueprint graph node that plays/stops/pauses a widget animation at runtime.
     * Creates a UK2Node_CallFunction targeting UUserWidget::PlayAnimation / StopAnimation /
     * PauseAnimation in the Widget Blueprint's event graph, wiring the resolved
     * UWidgetAnimation (via a member-variable Get node, with a default-object fallback) into
     * the animation input pin. Optionally connects the call's exec input to an event node.
     * @param Params - widget_name (blueprint), animation_name, mode (play|stop|pause),
     *                 event_name (optional), num_loops_to_play (optional, play only),
     *                 playback_speed (optional, play only), start_at_time (optional, play only),
     *                 node_position [X,Y] (optional)
     * @return JSON with node_id, function, and connection details, or error.
     */
    TSharedPtr<FJsonObject> HandleAddWidgetAnimationPlayNode(const TSharedPtr<FJsonObject>& Params);
};