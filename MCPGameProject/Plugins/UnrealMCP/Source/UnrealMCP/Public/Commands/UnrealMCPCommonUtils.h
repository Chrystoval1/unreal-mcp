#pragma once

#include "CoreMinimal.h"
#include "Json.h"
#include "EdGraph/EdGraphPin.h" // FEdGraphPinType

// Forward declarations
class AActor;
class UBlueprint;
class UEdGraph;
class UEdGraphNode;
class UEdGraphPin;
class UK2Node_Event;
class UK2Node_CallFunction;
class UK2Node_VariableGet;
class UK2Node_VariableSet;
class UK2Node_InputAction;
class UK2Node_Self;
class UFunction;

/**
 * Common utilities for UnrealMCP commands
 */
class UNREALMCP_API FUnrealMCPCommonUtils
{
public:
    // JSON utilities
    static TSharedPtr<FJsonObject> CreateErrorResponse(const FString& Message);
    static TSharedPtr<FJsonObject> CreateSuccessResponse(const TSharedPtr<FJsonObject>& Data = nullptr);
    static void GetIntArrayFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName, TArray<int32>& OutArray);
    static void GetFloatArrayFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName, TArray<float>& OutArray);
    static FVector2D GetVector2DFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName);
    static FVector GetVectorFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName);
    static FRotator GetRotatorFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName);
    
    // Actor utilities
    static TSharedPtr<FJsonValue> ActorToJson(AActor* Actor);
    static TSharedPtr<FJsonObject> ActorToJsonObject(AActor* Actor, bool bDetailed = false);
    
    // Blueprint utilities
    static UBlueprint* FindBlueprint(const FString& BlueprintName);
    static UBlueprint* FindBlueprintByName(const FString& BlueprintName);
    static UEdGraph* FindOrCreateEventGraph(UBlueprint* Blueprint);
    
    // Blueprint node utilities
    static UK2Node_Event* CreateEventNode(UEdGraph* Graph, const FString& EventName, const FVector2D& Position);
    static UK2Node_CallFunction* CreateFunctionCallNode(UEdGraph* Graph, UFunction* Function, const FVector2D& Position);
    static UK2Node_VariableGet* CreateVariableGetNode(UEdGraph* Graph, UBlueprint* Blueprint, const FString& VariableName, const FVector2D& Position);
    static UK2Node_VariableSet* CreateVariableSetNode(UEdGraph* Graph, UBlueprint* Blueprint, const FString& VariableName, const FVector2D& Position);
    static UK2Node_InputAction* CreateInputActionNode(UEdGraph* Graph, const FString& ActionName, const FVector2D& Position);
    static UK2Node_Self* CreateSelfReferenceNode(UEdGraph* Graph, const FVector2D& Position);
    static bool ConnectGraphNodes(UEdGraph* Graph, UEdGraphNode* SourceNode, const FString& SourcePinName, 
                                UEdGraphNode* TargetNode, const FString& TargetPinName);
    static UEdGraphPin* FindPin(UEdGraphNode* Node, const FString& PinName, EEdGraphPinDirection Direction = EGPD_MAX);
    static UK2Node_Event* FindExistingEventNode(UEdGraph* Graph, const FString& EventName);

    // Property utilities
    static bool SetObjectProperty(UObject* Object, const FString& PropertyName,
                                 const TSharedPtr<FJsonValue>& Value, FString& OutErrorMessage);

    /**
     * Recursively set the value of a single FProperty located at ValuePtr from a JSON value.
     * Supports scalars (bool/int/int64/float/double/name/string/text), enums, class/soft-class refs,
     * object/soft-object/asset refs, structs (recursively, including nested), arrays, maps and sets.
     * @param Property   The property describing the memory at ValuePtr.
     * @param ValuePtr   Pointer to the value's storage (NOT the container; already offset).
     * @param Value      JSON value to assign.
     * @param OwnerObject Optional owning object (used as outer for text import); may be null.
     * @param OutErrorMessage Filled with a description on failure.
     */
    static bool SetPropertyValueFromJson(FProperty* Property, void* ValuePtr,
                                         const TSharedPtr<FJsonValue>& Value, UObject* OwnerObject,
                                         FString& OutErrorMessage);

    /**
     * Resolve a string path/name to a UObject* with several fallbacks:
     * StaticLoadObject by path, FindObject, then asset registry name lookup.
     * Returns nullptr if nothing matched.
     */
    static UObject* ResolveObjectFromPath(const FString& Path);

    /**
     * Resolve a string path/name to a UClass* with fallbacks for Blueprint generated
     * classes (appends _C) and native /Script paths.
     */
    static UClass* ResolveClassFromPath(const FString& Path);

    /**
     * Resolve a user-supplied type string to a Blueprint pin type.
     * Supports:
     *   - primitives: bool, int, int64, float/double, byte, string, name, text
     *   - common structs: Vector, Rotator, Transform, Color/LinearColor, Vector2D
     *   - any struct by name or asset path (e.g. "S_InventoryItem" or "/Game/Blueprints/S_InventoryItem")
     *   - enums by name
     *   - object/class references by class name or path (e.g. "object:StaticMesh", "class:Actor")
     *   - array containers via a trailing "[]" (e.g. "int[]", "/Game/.../S_Item[]")
     * Returns a pin type with PinCategory == NAME_None when the type cannot be
     * resolved — callers MUST treat that as an error, never fall back silently.
     */
    static FEdGraphPinType ResolvePinType(const FString& TypeString);
};