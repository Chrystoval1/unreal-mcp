#include "Commands/UnrealMCPCommonUtils.h"
#include "GameFramework/Actor.h"
#include "Engine/Blueprint.h"
#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"
#include "EdGraph/EdGraphPin.h"
#include "K2Node_Event.h"
#include "K2Node_CallFunction.h"
#include "K2Node_VariableGet.h"
#include "K2Node_VariableSet.h"
#include "K2Node_InputAction.h"
#include "K2Node_Self.h"
#include "EdGraphSchema_K2.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Components/StaticMeshComponent.h"
#include "Components/LightComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SceneComponent.h"
#include "UObject/UObjectIterator.h"
#include "Engine/Selection.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "BlueprintNodeSpawner.h"
#include "BlueprintActionDatabase.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "UObject/UnrealType.h"
#include "UObject/EnumProperty.h"
#include "UObject/TextProperty.h"
#include "UObject/Class.h"
#include "UObject/SoftObjectPath.h"
#include "UObject/SoftObjectPtr.h"
#include "Misc/OutputDeviceNull.h"

// JSON Utilities
TSharedPtr<FJsonObject> FUnrealMCPCommonUtils::CreateErrorResponse(const FString& Message)
{
    TSharedPtr<FJsonObject> ResponseObject = MakeShared<FJsonObject>();
    ResponseObject->SetBoolField(TEXT("success"), false);
    ResponseObject->SetStringField(TEXT("error"), Message);
    return ResponseObject;
}

TSharedPtr<FJsonObject> FUnrealMCPCommonUtils::CreateSuccessResponse(const TSharedPtr<FJsonObject>& Data)
{
    TSharedPtr<FJsonObject> ResponseObject = MakeShared<FJsonObject>();
    ResponseObject->SetBoolField(TEXT("success"), true);
    
    if (Data.IsValid())
    {
        ResponseObject->SetObjectField(TEXT("data"), Data);
    }
    
    return ResponseObject;
}

void FUnrealMCPCommonUtils::GetIntArrayFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName, TArray<int32>& OutArray)
{
    OutArray.Reset();
    
    if (!JsonObject->HasField(FieldName))
    {
        return;
    }
    
    const TArray<TSharedPtr<FJsonValue>>* JsonArray;
    if (JsonObject->TryGetArrayField(FieldName, JsonArray))
    {
        for (const TSharedPtr<FJsonValue>& Value : *JsonArray)
        {
            OutArray.Add((int32)Value->AsNumber());
        }
    }
}

void FUnrealMCPCommonUtils::GetFloatArrayFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName, TArray<float>& OutArray)
{
    OutArray.Reset();
    
    if (!JsonObject->HasField(FieldName))
    {
        return;
    }
    
    const TArray<TSharedPtr<FJsonValue>>* JsonArray;
    if (JsonObject->TryGetArrayField(FieldName, JsonArray))
    {
        for (const TSharedPtr<FJsonValue>& Value : *JsonArray)
        {
            OutArray.Add((float)Value->AsNumber());
        }
    }
}

FVector2D FUnrealMCPCommonUtils::GetVector2DFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName)
{
    FVector2D Result(0.0f, 0.0f);
    
    if (!JsonObject->HasField(FieldName))
    {
        return Result;
    }
    
    const TArray<TSharedPtr<FJsonValue>>* JsonArray;
    if (JsonObject->TryGetArrayField(FieldName, JsonArray) && JsonArray->Num() >= 2)
    {
        Result.X = (float)(*JsonArray)[0]->AsNumber();
        Result.Y = (float)(*JsonArray)[1]->AsNumber();
    }
    
    return Result;
}

FVector FUnrealMCPCommonUtils::GetVectorFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName)
{
    FVector Result(0.0f, 0.0f, 0.0f);
    
    if (!JsonObject->HasField(FieldName))
    {
        return Result;
    }
    
    const TArray<TSharedPtr<FJsonValue>>* JsonArray;
    if (JsonObject->TryGetArrayField(FieldName, JsonArray) && JsonArray->Num() >= 3)
    {
        Result.X = (float)(*JsonArray)[0]->AsNumber();
        Result.Y = (float)(*JsonArray)[1]->AsNumber();
        Result.Z = (float)(*JsonArray)[2]->AsNumber();
    }
    
    return Result;
}

FRotator FUnrealMCPCommonUtils::GetRotatorFromJson(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName)
{
    FRotator Result(0.0f, 0.0f, 0.0f);
    
    if (!JsonObject->HasField(FieldName))
    {
        return Result;
    }
    
    const TArray<TSharedPtr<FJsonValue>>* JsonArray;
    if (JsonObject->TryGetArrayField(FieldName, JsonArray) && JsonArray->Num() >= 3)
    {
        Result.Pitch = (float)(*JsonArray)[0]->AsNumber();
        Result.Yaw = (float)(*JsonArray)[1]->AsNumber();
        Result.Roll = (float)(*JsonArray)[2]->AsNumber();
    }
    
    return Result;
}

// Blueprint Utilities
UBlueprint* FUnrealMCPCommonUtils::FindBlueprint(const FString& BlueprintName)
{
    return FindBlueprintByName(BlueprintName);
}

UBlueprint* FUnrealMCPCommonUtils::FindBlueprintByName(const FString& BlueprintName)
{
    // If a full path is provided (starts with /), use it directly
    if (BlueprintName.StartsWith(TEXT("/")))
    {
        UBlueprint* BP = LoadObject<UBlueprint>(nullptr, *BlueprintName);
        if (BP) return BP;
    }

    // Try the legacy /Game/Blueprints/ path first for backwards compatibility
    {
        FString AssetPath = TEXT("/Game/Blueprints/") + BlueprintName;
        UBlueprint* BP = LoadObject<UBlueprint>(nullptr, *AssetPath);
        if (BP) return BP;
    }

    // Search the Asset Registry for the blueprint by name anywhere in the project
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

    TArray<FAssetData> AssetResults;
    AssetRegistry.GetAssetsByClass(FTopLevelAssetPath(TEXT("/Script/Engine"), TEXT("Blueprint")), AssetResults);

    for (const FAssetData& Asset : AssetResults)
    {
        if (Asset.AssetName.ToString() == BlueprintName)
        {
            UBlueprint* BP = Cast<UBlueprint>(Asset.GetAsset());
            if (BP)
            {
                UE_LOG(LogTemp, Display, TEXT("UnrealMCP: Found blueprint '%s' at '%s'"), *BlueprintName, *Asset.GetObjectPathString());
                return BP;
            }
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("UnrealMCP: Blueprint not found: '%s'"), *BlueprintName);
    return nullptr;
}

UEdGraph* FUnrealMCPCommonUtils::FindOrCreateEventGraph(UBlueprint* Blueprint)
{
    if (!Blueprint)
    {
        return nullptr;
    }
    
    // Try to find the event graph
    for (UEdGraph* Graph : Blueprint->UbergraphPages)
    {
        if (Graph->GetName().Contains(TEXT("EventGraph")))
        {
            return Graph;
        }
    }
    
    // Create a new event graph if none exists
    UEdGraph* NewGraph = FBlueprintEditorUtils::CreateNewGraph(Blueprint, FName(TEXT("EventGraph")), UEdGraph::StaticClass(), UEdGraphSchema_K2::StaticClass());
    FBlueprintEditorUtils::AddUbergraphPage(Blueprint, NewGraph);
    return NewGraph;
}

// Blueprint node utilities
UK2Node_Event* FUnrealMCPCommonUtils::CreateEventNode(UEdGraph* Graph, const FString& EventName, const FVector2D& Position)
{
    if (!Graph)
    {
        return nullptr;
    }
    
    UBlueprint* Blueprint = FBlueprintEditorUtils::FindBlueprintForGraph(Graph);
    if (!Blueprint)
    {
        return nullptr;
    }
    
    // Resolve common event aliases. Blueprint-overridable native events are exposed as
    // Receive* UFunctions (e.g. "BeginPlay" -> "ReceiveBeginPlay", "Tick" -> "ReceiveTick").
    // Try the name as given first, then the "Receive"-prefixed variant.
    UClass* BlueprintClass = Blueprint->GeneratedClass;
    FName ResolvedEventName(*EventName);
    UFunction* EventFunction = BlueprintClass->FindFunctionByName(ResolvedEventName);
    if (!EventFunction && !EventName.StartsWith(TEXT("Receive")))
    {
        const FName ReceiveVariant(*(FString(TEXT("Receive")) + EventName));
        if (UFunction* ReceiveFn = BlueprintClass->FindFunctionByName(ReceiveVariant))
        {
            EventFunction = ReceiveFn;
            ResolvedEventName = ReceiveVariant;
        }
    }

    // Check for an existing event node for the resolved event.
    for (UEdGraphNode* Node : Graph->Nodes)
    {
        UK2Node_Event* ExistingEventNode = Cast<UK2Node_Event>(Node);
        if (ExistingEventNode && ExistingEventNode->EventReference.GetMemberName() == ResolvedEventName)
        {
            // Repair nodes saved with a zero guid (created before guids were assigned);
            // a zero guid is not unique, so lookups by id would hit arbitrary nodes.
            if (!ExistingEventNode->NodeGuid.IsValid())
            {
                ExistingEventNode->CreateNewGuid();
            }
            UE_LOG(LogTemp, Display, TEXT("Using existing event node with name %s (ID: %s)"),
                *ResolvedEventName.ToString(), *ExistingEventNode->NodeGuid.ToString());
            return ExistingEventNode;
        }
    }

    // No existing node found, create a new one.
    UK2Node_Event* EventNode = nullptr;
    if (EventFunction)
    {
        EventNode = NewObject<UK2Node_Event>(Graph);
        EventNode->EventReference.SetExternalMember(ResolvedEventName, BlueprintClass);
        EventNode->NodePosX = Position.X;
        EventNode->NodePosY = Position.Y;
        Graph->AddNode(EventNode, true);
        EventNode->CreateNewGuid();
        EventNode->PostPlacedNewNode();
        EventNode->AllocateDefaultPins();
        UE_LOG(LogTemp, Display, TEXT("Created new event node with name %s (ID: %s)"),
            *ResolvedEventName.ToString(), *EventNode->NodeGuid.ToString());
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to find function for event name: %s"), *EventName);
    }

    return EventNode;
}

UK2Node_CallFunction* FUnrealMCPCommonUtils::CreateFunctionCallNode(UEdGraph* Graph, UFunction* Function, const FVector2D& Position)
{
    if (!Graph || !Function)
    {
        return nullptr;
    }
    
    UK2Node_CallFunction* FunctionNode = NewObject<UK2Node_CallFunction>(Graph);
    FunctionNode->SetFromFunction(Function);
    FunctionNode->NodePosX = Position.X;
    FunctionNode->NodePosY = Position.Y;
    Graph->AddNode(FunctionNode, true);
    FunctionNode->CreateNewGuid();
    FunctionNode->PostPlacedNewNode();
    FunctionNode->AllocateDefaultPins();
    
    return FunctionNode;
}

UK2Node_VariableGet* FUnrealMCPCommonUtils::CreateVariableGetNode(UEdGraph* Graph, UBlueprint* Blueprint, const FString& VariableName, const FVector2D& Position)
{
    if (!Graph || !Blueprint)
    {
        return nullptr;
    }
    
    UK2Node_VariableGet* VariableGetNode = NewObject<UK2Node_VariableGet>(Graph);
    
    FName VarName(*VariableName);
    FProperty* Property = FindFProperty<FProperty>(Blueprint->GeneratedClass, VarName);
    
    if (Property)
    {
        VariableGetNode->VariableReference.SetFromField<FProperty>(Property, false);
        VariableGetNode->NodePosX = Position.X;
        VariableGetNode->NodePosY = Position.Y;
        Graph->AddNode(VariableGetNode, true);
        VariableGetNode->CreateNewGuid();
        VariableGetNode->PostPlacedNewNode();
        VariableGetNode->AllocateDefaultPins();
        
        return VariableGetNode;
    }
    
    return nullptr;
}

UK2Node_VariableSet* FUnrealMCPCommonUtils::CreateVariableSetNode(UEdGraph* Graph, UBlueprint* Blueprint, const FString& VariableName, const FVector2D& Position)
{
    if (!Graph || !Blueprint)
    {
        return nullptr;
    }
    
    UK2Node_VariableSet* VariableSetNode = NewObject<UK2Node_VariableSet>(Graph);
    
    FName VarName(*VariableName);
    FProperty* Property = FindFProperty<FProperty>(Blueprint->GeneratedClass, VarName);
    
    if (Property)
    {
        VariableSetNode->VariableReference.SetFromField<FProperty>(Property, false);
        VariableSetNode->NodePosX = Position.X;
        VariableSetNode->NodePosY = Position.Y;
        Graph->AddNode(VariableSetNode, true);
        VariableSetNode->CreateNewGuid();
        VariableSetNode->PostPlacedNewNode();
        VariableSetNode->AllocateDefaultPins();
        
        return VariableSetNode;
    }
    
    return nullptr;
}

UK2Node_InputAction* FUnrealMCPCommonUtils::CreateInputActionNode(UEdGraph* Graph, const FString& ActionName, const FVector2D& Position)
{
    if (!Graph)
    {
        return nullptr;
    }
    
    UK2Node_InputAction* InputActionNode = NewObject<UK2Node_InputAction>(Graph);
    InputActionNode->InputActionName = FName(*ActionName);
    InputActionNode->NodePosX = Position.X;
    InputActionNode->NodePosY = Position.Y;
    Graph->AddNode(InputActionNode, true);
    InputActionNode->CreateNewGuid();
    InputActionNode->PostPlacedNewNode();
    InputActionNode->AllocateDefaultPins();
    
    return InputActionNode;
}

UK2Node_Self* FUnrealMCPCommonUtils::CreateSelfReferenceNode(UEdGraph* Graph, const FVector2D& Position)
{
    if (!Graph)
    {
        return nullptr;
    }
    
    UK2Node_Self* SelfNode = NewObject<UK2Node_Self>(Graph);
    SelfNode->NodePosX = Position.X;
    SelfNode->NodePosY = Position.Y;
    Graph->AddNode(SelfNode, true);
    SelfNode->CreateNewGuid();
    SelfNode->PostPlacedNewNode();
    SelfNode->AllocateDefaultPins();
    
    return SelfNode;
}

bool FUnrealMCPCommonUtils::ConnectGraphNodes(UEdGraph* Graph, UEdGraphNode* SourceNode, const FString& SourcePinName, 
                                           UEdGraphNode* TargetNode, const FString& TargetPinName)
{
    if (!Graph || !SourceNode || !TargetNode)
    {
        return false;
    }
    
    UEdGraphPin* SourcePin = FindPin(SourceNode, SourcePinName, EGPD_Output);
    UEdGraphPin* TargetPin = FindPin(TargetNode, TargetPinName, EGPD_Input);
    
    if (SourcePin && TargetPin)
    {
        SourcePin->MakeLinkTo(TargetPin);
        return true;
    }
    
    return false;
}

UEdGraphPin* FUnrealMCPCommonUtils::FindPin(UEdGraphNode* Node, const FString& PinName, EEdGraphPinDirection Direction)
{
    if (!Node)
    {
        return nullptr;
    }
    
    // Log all pins for debugging
    UE_LOG(LogTemp, Display, TEXT("FindPin: Looking for pin '%s' (Direction: %d) in node '%s'"), 
           *PinName, (int32)Direction, *Node->GetName());
    
    for (UEdGraphPin* Pin : Node->Pins)
    {
        UE_LOG(LogTemp, Display, TEXT("  - Available pin: '%s', Direction: %d, Category: %s"), 
               *Pin->PinName.ToString(), (int32)Pin->Direction, *Pin->PinType.PinCategory.ToString());
    }
    
    // First try exact match
    for (UEdGraphPin* Pin : Node->Pins)
    {
        if (Pin->PinName.ToString() == PinName && (Direction == EGPD_MAX || Pin->Direction == Direction))
        {
            UE_LOG(LogTemp, Display, TEXT("  - Found exact matching pin: '%s'"), *Pin->PinName.ToString());
            return Pin;
        }
    }
    
    // If no exact match and we're looking for a component reference, try case-insensitive match
    for (UEdGraphPin* Pin : Node->Pins)
    {
        if (Pin->PinName.ToString().Equals(PinName, ESearchCase::IgnoreCase) && 
            (Direction == EGPD_MAX || Pin->Direction == Direction))
        {
            UE_LOG(LogTemp, Display, TEXT("  - Found case-insensitive matching pin: '%s'"), *Pin->PinName.ToString());
            return Pin;
        }
    }
    
    // If we're looking for a component output and didn't find it by name, try to find the first data output pin
    if (Direction == EGPD_Output && Cast<UK2Node_VariableGet>(Node) != nullptr)
    {
        for (UEdGraphPin* Pin : Node->Pins)
        {
            if (Pin->Direction == EGPD_Output && Pin->PinType.PinCategory != UEdGraphSchema_K2::PC_Exec)
            {
                UE_LOG(LogTemp, Display, TEXT("  - Found fallback data output pin: '%s'"), *Pin->PinName.ToString());
                return Pin;
            }
        }
    }
    
    UE_LOG(LogTemp, Warning, TEXT("  - No matching pin found for '%s'"), *PinName);
    return nullptr;
}

// Actor utilities
TSharedPtr<FJsonValue> FUnrealMCPCommonUtils::ActorToJson(AActor* Actor)
{
    if (!Actor)
    {
        return MakeShared<FJsonValueNull>();
    }
    
    TSharedPtr<FJsonObject> ActorObject = MakeShared<FJsonObject>();
    ActorObject->SetStringField(TEXT("name"), Actor->GetName());
    ActorObject->SetStringField(TEXT("class"), Actor->GetClass()->GetName());
    
    FVector Location = Actor->GetActorLocation();
    TArray<TSharedPtr<FJsonValue>> LocationArray;
    LocationArray.Add(MakeShared<FJsonValueNumber>(Location.X));
    LocationArray.Add(MakeShared<FJsonValueNumber>(Location.Y));
    LocationArray.Add(MakeShared<FJsonValueNumber>(Location.Z));
    ActorObject->SetArrayField(TEXT("location"), LocationArray);
    
    FRotator Rotation = Actor->GetActorRotation();
    TArray<TSharedPtr<FJsonValue>> RotationArray;
    RotationArray.Add(MakeShared<FJsonValueNumber>(Rotation.Pitch));
    RotationArray.Add(MakeShared<FJsonValueNumber>(Rotation.Yaw));
    RotationArray.Add(MakeShared<FJsonValueNumber>(Rotation.Roll));
    ActorObject->SetArrayField(TEXT("rotation"), RotationArray);
    
    FVector Scale = Actor->GetActorScale3D();
    TArray<TSharedPtr<FJsonValue>> ScaleArray;
    ScaleArray.Add(MakeShared<FJsonValueNumber>(Scale.X));
    ScaleArray.Add(MakeShared<FJsonValueNumber>(Scale.Y));
    ScaleArray.Add(MakeShared<FJsonValueNumber>(Scale.Z));
    ActorObject->SetArrayField(TEXT("scale"), ScaleArray);
    
    return MakeShared<FJsonValueObject>(ActorObject);
}

TSharedPtr<FJsonObject> FUnrealMCPCommonUtils::ActorToJsonObject(AActor* Actor, bool bDetailed)
{
    if (!Actor)
    {
        return nullptr;
    }
    
    TSharedPtr<FJsonObject> ActorObject = MakeShared<FJsonObject>();
    ActorObject->SetStringField(TEXT("name"), Actor->GetName());
    ActorObject->SetStringField(TEXT("class"), Actor->GetClass()->GetName());
    
    FVector Location = Actor->GetActorLocation();
    TArray<TSharedPtr<FJsonValue>> LocationArray;
    LocationArray.Add(MakeShared<FJsonValueNumber>(Location.X));
    LocationArray.Add(MakeShared<FJsonValueNumber>(Location.Y));
    LocationArray.Add(MakeShared<FJsonValueNumber>(Location.Z));
    ActorObject->SetArrayField(TEXT("location"), LocationArray);
    
    FRotator Rotation = Actor->GetActorRotation();
    TArray<TSharedPtr<FJsonValue>> RotationArray;
    RotationArray.Add(MakeShared<FJsonValueNumber>(Rotation.Pitch));
    RotationArray.Add(MakeShared<FJsonValueNumber>(Rotation.Yaw));
    RotationArray.Add(MakeShared<FJsonValueNumber>(Rotation.Roll));
    ActorObject->SetArrayField(TEXT("rotation"), RotationArray);
    
    FVector Scale = Actor->GetActorScale3D();
    TArray<TSharedPtr<FJsonValue>> ScaleArray;
    ScaleArray.Add(MakeShared<FJsonValueNumber>(Scale.X));
    ScaleArray.Add(MakeShared<FJsonValueNumber>(Scale.Y));
    ScaleArray.Add(MakeShared<FJsonValueNumber>(Scale.Z));
    ActorObject->SetArrayField(TEXT("scale"), ScaleArray);
    
    return ActorObject;
}

UK2Node_Event* FUnrealMCPCommonUtils::FindExistingEventNode(UEdGraph* Graph, const FString& EventName)
{
    if (!Graph)
    {
        return nullptr;
    }

    // Look for existing event nodes
    for (UEdGraphNode* Node : Graph->Nodes)
    {
        UK2Node_Event* EventNode = Cast<UK2Node_Event>(Node);
        if (EventNode && EventNode->EventReference.GetMemberName() == FName(*EventName))
        {
            UE_LOG(LogTemp, Display, TEXT("Found existing event node with name: %s"), *EventName);
            return EventNode;
        }
    }

    return nullptr;
}

UClass* FUnrealMCPCommonUtils::ResolveClassFromPath(const FString& Path)
{
    if (Path.IsEmpty())
    {
        return nullptr;
    }

    UClass* LoadedClass = nullptr;

    // 1) Already a generated-class path or native path: try directly.
    LoadedClass = LoadClass<UObject>(nullptr, *Path);
    if (LoadedClass)
    {
        return LoadedClass;
    }

    // 2) Blueprint asset path without the _C suffix (e.g. "/Game/Blueprints/BP_Foo").
    if (!Path.EndsWith(TEXT("_C")))
    {
        FString BPClassPath = Path + TEXT("_C");
        LoadedClass = LoadClass<UObject>(nullptr, *BPClassPath);
        if (LoadedClass)
        {
            return LoadedClass;
        }
    }

    // 3) Simple Blueprint name placed in the legacy /Game/Blueprints/ folder.
    {
        FString SimpleBPPath = FString::Printf(TEXT("/Game/Blueprints/%s.%s_C"), *Path, *Path);
        LoadedClass = LoadClass<UObject>(nullptr, *SimpleBPPath);
        if (LoadedClass)
        {
            return LoadedClass;
        }
    }

    // 4) Native class by short name lookup (e.g. "Actor", "PlayerController").
    LoadedClass = FindFirstObject<UClass>(*Path, EFindFirstObjectOptions::None);
    return LoadedClass;
}

UObject* FUnrealMCPCommonUtils::ResolveObjectFromPath(const FString& Path)
{
    if (Path.IsEmpty())
    {
        return nullptr;
    }

    // 1) Direct load by full object path (e.g. "/Game/Meshes/SM_Cube.SM_Cube").
    UObject* Obj = StaticLoadObject(UObject::StaticClass(), nullptr, *Path);
    if (Obj)
    {
        return Obj;
    }

    // 2) Already-loaded object lookup by path.
    Obj = StaticFindObject(UObject::StaticClass(), nullptr, *Path);
    if (Obj)
    {
        return Obj;
    }

    // 3) Asset registry lookup by full object path string.
    {
        FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
        IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();
        FAssetData AssetData = AssetRegistry.GetAssetByObjectPath(FSoftObjectPath(Path));
        if (AssetData.IsValid())
        {
            UObject* Loaded = AssetData.GetAsset();
            if (Loaded)
            {
                return Loaded;
            }
        }
    }

    // 4) Last resort: find first object with this short name anywhere.
    Obj = FindFirstObject<UObject>(*Path, EFindFirstObjectOptions::None);
    return Obj;
}

// Internal helper: resolve an enum integer value from a JSON value (number, numeric string, or enum name).
static bool ResolveEnumValueFromJson(UEnum* EnumDef, const TSharedPtr<FJsonValue>& Value, int64& OutValue)
{
    if (!EnumDef || !Value.IsValid())
    {
        return false;
    }

    if (Value->Type == EJson::Number)
    {
        OutValue = static_cast<int64>(Value->AsNumber());
        return true;
    }

    if (Value->Type == EJson::String)
    {
        FString EnumValueName = Value->AsString();
        if (EnumValueName.IsNumeric())
        {
            OutValue = FCString::Atoi64(*EnumValueName);
            return true;
        }

        FString ShortName = EnumValueName;
        if (ShortName.Contains(TEXT("::")))
        {
            ShortName.Split(TEXT("::"), nullptr, &ShortName);
        }

        int64 EnumValue = EnumDef->GetValueByNameString(ShortName);
        if (EnumValue == INDEX_NONE)
        {
            EnumValue = EnumDef->GetValueByNameString(EnumValueName);
        }
        if (EnumValue != INDEX_NONE)
        {
            OutValue = EnumValue;
            return true;
        }
    }
    return false;
}

bool FUnrealMCPCommonUtils::SetPropertyValueFromJson(FProperty* Property, void* ValuePtr,
                                                     const TSharedPtr<FJsonValue>& Value, UObject* OwnerObject,
                                                     FString& OutErrorMessage)
{
    if (!Property || !ValuePtr)
    {
        OutErrorMessage = TEXT("Invalid property or value pointer");
        return false;
    }
    if (!Value.IsValid())
    {
        OutErrorMessage = TEXT("Invalid JSON value");
        return false;
    }

    // ---- Scalars ----
    if (FBoolProperty* BoolProp = CastField<FBoolProperty>(Property))
    {
        BoolProp->SetPropertyValue(ValuePtr, Value->AsBool());
        return true;
    }
    if (FInt8Property* Int8Prop = CastField<FInt8Property>(Property))
    {
        Int8Prop->SetPropertyValue(ValuePtr, static_cast<int8>(Value->AsNumber()));
        return true;
    }
    if (FInt16Property* Int16Prop = CastField<FInt16Property>(Property))
    {
        Int16Prop->SetPropertyValue(ValuePtr, static_cast<int16>(Value->AsNumber()));
        return true;
    }
    if (FIntProperty* IntProp = CastField<FIntProperty>(Property))
    {
        IntProp->SetPropertyValue(ValuePtr, static_cast<int32>(Value->AsNumber()));
        return true;
    }
    if (FInt64Property* Int64Prop = CastField<FInt64Property>(Property))
    {
        if (Value->Type == EJson::String && Value->AsString().IsNumeric())
        {
            Int64Prop->SetPropertyValue(ValuePtr, FCString::Atoi64(*Value->AsString()));
        }
        else
        {
            Int64Prop->SetPropertyValue(ValuePtr, static_cast<int64>(Value->AsNumber()));
        }
        return true;
    }
    if (FFloatProperty* FloatProp = CastField<FFloatProperty>(Property))
    {
        FloatProp->SetPropertyValue(ValuePtr, static_cast<float>(Value->AsNumber()));
        return true;
    }
    if (FDoubleProperty* DoubleProp = CastField<FDoubleProperty>(Property))
    {
        DoubleProp->SetPropertyValue(ValuePtr, Value->AsNumber());
        return true;
    }
    if (FStrProperty* StrProp = CastField<FStrProperty>(Property))
    {
        StrProp->SetPropertyValue(ValuePtr, Value->AsString());
        return true;
    }
    if (FNameProperty* NameProp = CastField<FNameProperty>(Property))
    {
        NameProp->SetPropertyValue(ValuePtr, FName(*Value->AsString()));
        return true;
    }
    if (FTextProperty* TextProp = CastField<FTextProperty>(Property))
    {
        TextProp->SetPropertyValue(ValuePtr, FText::FromString(Value->AsString()));
        return true;
    }

    // ---- Enums ----
    if (FByteProperty* ByteProp = CastField<FByteProperty>(Property))
    {
        UEnum* EnumDef = ByteProp->GetIntPropertyEnum();
        if (EnumDef)
        {
            int64 EnumValue = 0;
            if (ResolveEnumValueFromJson(EnumDef, Value, EnumValue))
            {
                ByteProp->SetPropertyValue(ValuePtr, static_cast<uint8>(EnumValue));
                return true;
            }
            OutErrorMessage = FString::Printf(TEXT("Could not resolve enum value for byte property '%s'"), *Property->GetName());
            return false;
        }
        // Plain byte
        ByteProp->SetPropertyValue(ValuePtr, static_cast<uint8>(Value->AsNumber()));
        return true;
    }
    if (FEnumProperty* EnumProp = CastField<FEnumProperty>(Property))
    {
        UEnum* EnumDef = EnumProp->GetEnum();
        FNumericProperty* UnderlyingNumericProp = EnumProp->GetUnderlyingProperty();
        if (EnumDef && UnderlyingNumericProp)
        {
            int64 EnumValue = 0;
            if (ResolveEnumValueFromJson(EnumDef, Value, EnumValue))
            {
                UnderlyingNumericProp->SetIntPropertyValue(ValuePtr, EnumValue);
                return true;
            }
            OutErrorMessage = FString::Printf(TEXT("Could not resolve enum value for property '%s'"), *Property->GetName());
            return false;
        }
    }

    // ---- Class references (FClassProperty / FSoftClassProperty) ----
    // NOTE: FClassProperty derives from FObjectProperty and FSoftClassProperty derives from
    // FSoftObjectProperty, so these checks must come BEFORE the generic object/soft-object checks.
    if (FClassProperty* ClassProp = CastField<FClassProperty>(Property))
    {
        if (Value->Type == EJson::String)
        {
            UClass* LoadedClass = ResolveClassFromPath(Value->AsString());
            if (LoadedClass)
            {
                ClassProp->SetPropertyValue(ValuePtr, LoadedClass);
                return true;
            }
            OutErrorMessage = FString::Printf(TEXT("Could not resolve class for path: %s"), *Value->AsString());
            return false;
        }
        OutErrorMessage = TEXT("Class property requires a string path value");
        return false;
    }
    if (FSoftClassProperty* SoftClassProp = CastField<FSoftClassProperty>(Property))
    {
        if (Value->Type == EJson::String)
        {
            FString ClassPath = Value->AsString();
            if (!ClassPath.IsEmpty() && !ClassPath.EndsWith(TEXT("_C")) && ClassPath.StartsWith(TEXT("/")))
            {
                // Soft class paths usually reference the generated class.
                ClassPath += TEXT("_C");
            }
            SoftClassProp->SetPropertyValue(ValuePtr, FSoftObjectPtr(FSoftObjectPath(ClassPath)));
            return true;
        }
        OutErrorMessage = TEXT("Soft class property requires a string path value");
        return false;
    }

    // ---- Soft object references ----
    if (FSoftObjectProperty* SoftObjProp = CastField<FSoftObjectProperty>(Property))
    {
        if (Value->Type == EJson::String)
        {
            SoftObjProp->SetPropertyValue(ValuePtr, FSoftObjectPtr(FSoftObjectPath(Value->AsString())));
            return true;
        }
        OutErrorMessage = TEXT("Soft object property requires a string path value");
        return false;
    }

    // ---- Hard object / asset references ----
    if (FObjectProperty* ObjProp = CastField<FObjectProperty>(Property))
    {
        if (Value->Type == EJson::String)
        {
            const FString ObjPath = Value->AsString();
            if (ObjPath.IsEmpty())
            {
                ObjProp->SetObjectPropertyValue(ValuePtr, nullptr);
                return true;
            }
            UObject* Resolved = ResolveObjectFromPath(ObjPath);
            if (Resolved)
            {
                UClass* RequiredClass = ObjProp->PropertyClass;
                if (RequiredClass && !Resolved->IsA(RequiredClass))
                {
                    OutErrorMessage = FString::Printf(TEXT("Object '%s' is not a %s"), *ObjPath, *RequiredClass->GetName());
                    return false;
                }
                ObjProp->SetObjectPropertyValue(ValuePtr, Resolved);
                return true;
            }
            OutErrorMessage = FString::Printf(TEXT("Could not resolve object for path: %s"), *ObjPath);
            return false;
        }
        OutErrorMessage = TEXT("Object property requires a string path value");
        return false;
    }

    // ---- Structs (recursive, incl. nested) ----
    if (FStructProperty* StructProp = CastField<FStructProperty>(Property))
    {
        UScriptStruct* ScriptStruct = StructProp->Struct;
        // If a JSON object was supplied, set each named field recursively.
        if (Value->Type == EJson::Object)
        {
            const TSharedPtr<FJsonObject>& StructObj = Value->AsObject();
            if (!StructObj.IsValid() || !ScriptStruct)
            {
                OutErrorMessage = TEXT("Invalid struct JSON or struct type");
                return false;
            }
            bool bAny = false;
            for (TFieldIterator<FProperty> It(ScriptStruct); It; ++It)
            {
                FProperty* InnerProp = *It;
                const FString FieldName = InnerProp->GetName();
                const FString AuthoredName = InnerProp->GetAuthoredName();
                TSharedPtr<FJsonValue> FieldValue;
                if (StructObj->HasField(FieldName))
                {
                    FieldValue = StructObj->TryGetField(FieldName);
                }
                else if (!AuthoredName.IsEmpty() && StructObj->HasField(AuthoredName))
                {
                    FieldValue = StructObj->TryGetField(AuthoredName);
                }
                if (FieldValue.IsValid())
                {
                    void* InnerPtr = InnerProp->ContainerPtrToValuePtr<void>(ValuePtr);
                    FString InnerError;
                    if (!SetPropertyValueFromJson(InnerProp, InnerPtr, FieldValue, OwnerObject, InnerError))
                    {
                        OutErrorMessage = FString::Printf(TEXT("Struct field '%s': %s"), *FieldName, *InnerError);
                        return false;
                    }
                    bAny = true;
                }
            }
            if (!bAny)
            {
                UE_LOG(LogTemp, Warning, TEXT("Struct property '%s' received an object with no matching fields"), *Property->GetName());
            }
            return true;
        }
        // Allow array form for common math structs ([X,Y,Z] etc.) and string form via ImportText.
        if (Value->Type == EJson::Array || Value->Type == EJson::String)
        {
            FString TextValue;
            if (Value->Type == EJson::String)
            {
                TextValue = Value->AsString();
            }
            else
            {
                const TArray<TSharedPtr<FJsonValue>>& Arr = Value->AsArray();
                TArray<FString> Parts;
                for (const TSharedPtr<FJsonValue>& Elem : Arr)
                {
                    Parts.Add(FString::SanitizeFloat(Elem->AsNumber()));
                }
                // Build a UE struct literal like "(X=..,Y=..,Z=..)" only for known 3-component math types.
                const FString StructName = ScriptStruct ? ScriptStruct->GetName() : FString();
                if ((StructName == TEXT("Vector") || StructName == TEXT("Rotator")) && Parts.Num() >= 3)
                {
                    if (StructName == TEXT("Vector"))
                    {
                        TextValue = FString::Printf(TEXT("(X=%s,Y=%s,Z=%s)"), *Parts[0], *Parts[1], *Parts[2]);
                    }
                    else
                    {
                        TextValue = FString::Printf(TEXT("(Pitch=%s,Yaw=%s,Roll=%s)"), *Parts[0], *Parts[1], *Parts[2]);
                    }
                }
                else
                {
                    OutErrorMessage = FString::Printf(TEXT("Unsupported array form for struct '%s'"), *StructName);
                    return false;
                }
            }
            FOutputDeviceNull DevNull;
            const TCHAR* Result = StructProp->ImportText_Direct(*TextValue, ValuePtr, OwnerObject, PPF_None, &DevNull);
            if (Result != nullptr)
            {
                return true;
            }
            OutErrorMessage = FString::Printf(TEXT("Failed to import struct text '%s' for '%s'"), *TextValue, *Property->GetName());
            return false;
        }
        OutErrorMessage = FString::Printf(TEXT("Unsupported JSON type for struct property '%s'"), *Property->GetName());
        return false;
    }

    // ---- Arrays ----
    if (FArrayProperty* ArrayProp = CastField<FArrayProperty>(Property))
    {
        if (Value->Type != EJson::Array)
        {
            OutErrorMessage = FString::Printf(TEXT("Array property '%s' requires a JSON array"), *Property->GetName());
            return false;
        }
        const TArray<TSharedPtr<FJsonValue>>& JsonArray = Value->AsArray();
        FScriptArrayHelper Helper(ArrayProp, ValuePtr);
        Helper.EmptyValues();
        Helper.AddValues(JsonArray.Num());
        for (int32 Index = 0; Index < JsonArray.Num(); ++Index)
        {
            void* ElemPtr = Helper.GetRawPtr(Index);
            FString InnerError;
            if (!SetPropertyValueFromJson(ArrayProp->Inner, ElemPtr, JsonArray[Index], OwnerObject, InnerError))
            {
                OutErrorMessage = FString::Printf(TEXT("Array element %d: %s"), Index, *InnerError);
                return false;
            }
        }
        return true;
    }

    // ---- Sets ----
    if (FSetProperty* SetProp = CastField<FSetProperty>(Property))
    {
        if (Value->Type != EJson::Array)
        {
            OutErrorMessage = FString::Printf(TEXT("Set property '%s' requires a JSON array"), *Property->GetName());
            return false;
        }
        const TArray<TSharedPtr<FJsonValue>>& JsonArray = Value->AsArray();
        FScriptSetHelper Helper(SetProp, ValuePtr);
        Helper.EmptyElements();
        for (int32 Index = 0; Index < JsonArray.Num(); ++Index)
        {
            // Build the element into a temporary buffer, then add (handles uniqueness/hashing).
            FProperty* ElemProp = SetProp->ElementProp;
            void* TempElem = FMemory::Malloc(static_cast<SIZE_T>(ElemProp->GetSize()), static_cast<uint32>(ElemProp->GetMinAlignment()));
            ElemProp->InitializeValue(TempElem);
            FString InnerError;
            bool bOk = SetPropertyValueFromJson(ElemProp, TempElem, JsonArray[Index], OwnerObject, InnerError);
            if (bOk)
            {
                Helper.AddElement(TempElem);
            }
            ElemProp->DestroyValue(TempElem);
            FMemory::Free(TempElem);
            if (!bOk)
            {
                OutErrorMessage = FString::Printf(TEXT("Set element %d: %s"), Index, *InnerError);
                return false;
            }
        }
        return true;
    }

    // ---- Maps ----
    if (FMapProperty* MapProp = CastField<FMapProperty>(Property))
    {
        if (Value->Type != EJson::Object)
        {
            OutErrorMessage = FString::Printf(TEXT("Map property '%s' requires a JSON object"), *Property->GetName());
            return false;
        }
        const TSharedPtr<FJsonObject>& MapObj = Value->AsObject();
        if (!MapObj.IsValid())
        {
            OutErrorMessage = TEXT("Invalid map JSON object");
            return false;
        }
        FScriptMapHelper Helper(MapProp, ValuePtr);
        Helper.EmptyValues();
        FProperty* KeyProp = MapProp->KeyProp;
        FProperty* ValProp = MapProp->ValueProp;
        for (const TPair<FString, TSharedPtr<FJsonValue>>& Pair : MapObj->Values)
        {
            // Build a temporary key from the JSON object's string key.
            void* TempKey = FMemory::Malloc(static_cast<SIZE_T>(KeyProp->GetSize()), static_cast<uint32>(KeyProp->GetMinAlignment()));
            KeyProp->InitializeValue(TempKey);
            void* TempVal = FMemory::Malloc(static_cast<SIZE_T>(ValProp->GetSize()), static_cast<uint32>(ValProp->GetMinAlignment()));
            ValProp->InitializeValue(TempVal);

            TSharedPtr<FJsonValue> KeyJson = MakeShared<FJsonValueString>(Pair.Key);
            FString InnerError;
            bool bOk = SetPropertyValueFromJson(KeyProp, TempKey, KeyJson, OwnerObject, InnerError);
            if (bOk)
            {
                bOk = SetPropertyValueFromJson(ValProp, TempVal, Pair.Value, OwnerObject, InnerError);
            }
            if (bOk)
            {
                Helper.AddPair(TempKey, TempVal);
            }
            KeyProp->DestroyValue(TempKey);
            FMemory::Free(TempKey);
            ValProp->DestroyValue(TempVal);
            FMemory::Free(TempVal);
            if (!bOk)
            {
                OutErrorMessage = FString::Printf(TEXT("Map entry '%s': %s"), *Pair.Key, *InnerError);
                return false;
            }
        }
        Helper.Rehash();
        return true;
    }

    // ---- Fallback: try UE's native text import for anything else ----
    if (Value->Type == EJson::String)
    {
        FOutputDeviceNull DevNull;
        const TCHAR* Result = Property->ImportText_Direct(*Value->AsString(), ValuePtr, OwnerObject, PPF_None, &DevNull);
        if (Result != nullptr)
        {
            return true;
        }
    }

    OutErrorMessage = FString::Printf(TEXT("Unsupported property type: %s for property %s"),
                                    *Property->GetClass()->GetName(), *Property->GetName());
    return false;
}

bool FUnrealMCPCommonUtils::SetObjectProperty(UObject* Object, const FString& PropertyName,
                                     const TSharedPtr<FJsonValue>& Value, FString& OutErrorMessage)
{
    if (!Object)
    {
        OutErrorMessage = TEXT("Invalid object");
        return false;
    }

    FProperty* Property = Object->GetClass()->FindPropertyByName(*PropertyName);
    if (!Property)
    {
        OutErrorMessage = FString::Printf(TEXT("Property not found: %s"), *PropertyName);
        return false;
    }

    void* PropertyAddr = Property->ContainerPtrToValuePtr<void>(Object);
    return SetPropertyValueFromJson(Property, PropertyAddr, Value, Object, OutErrorMessage);
} 
FEdGraphPinType FUnrealMCPCommonUtils::ResolvePinType(const FString& TypeString)
{
    FEdGraphPinType PinType;
    PinType.PinCategory = NAME_None;

    FString TypeStr = TypeString.TrimStartAndEnd();
    if (TypeStr.IsEmpty())
    {
        return PinType;
    }

    // Container: trailing "[]" or an "array:" prefix marks an array of the inner type.
    bool bIsArray = false;
    if (TypeStr.EndsWith(TEXT("[]")))
    {
        bIsArray = true;
        TypeStr = TypeStr.LeftChop(2).TrimStartAndEnd();
    }
    else if (TypeStr.StartsWith(TEXT("array:"), ESearchCase::IgnoreCase))
    {
        bIsArray = true;
        TypeStr = TypeStr.RightChop(6).TrimStartAndEnd();
    }

    const FString Lower = TypeStr.ToLower();

    if (Lower == TEXT("bool") || Lower == TEXT("boolean"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Boolean;
    }
    else if (Lower == TEXT("int") || Lower == TEXT("integer") || Lower == TEXT("int32"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Int;
    }
    else if (Lower == TEXT("int64"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Int64;
    }
    else if (Lower == TEXT("float") || Lower == TEXT("double") || Lower == TEXT("real"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Real;
        PinType.PinSubCategory = UEdGraphSchema_K2::PC_Double;
    }
    else if (Lower == TEXT("byte") || Lower == TEXT("uint8"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Byte;
    }
    else if (Lower == TEXT("string") || Lower == TEXT("fstring"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_String;
    }
    else if (Lower == TEXT("name") || Lower == TEXT("fname"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Name;
    }
    else if (Lower == TEXT("text") || Lower == TEXT("ftext"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Text;
    }
    else if (Lower == TEXT("vector") || Lower == TEXT("fvector"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FVector>::Get();
    }
    else if (Lower == TEXT("vector2d") || Lower == TEXT("fvector2d"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FVector2D>::Get();
    }
    else if (Lower == TEXT("rotator") || Lower == TEXT("frotator"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FRotator>::Get();
    }
    else if (Lower == TEXT("transform") || Lower == TEXT("ftransform"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FTransform>::Get();
    }
    else if (Lower == TEXT("color") || Lower == TEXT("linearcolor") || Lower == TEXT("flinearcolor"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FLinearColor>::Get();
    }
    else if (TypeStr.StartsWith(TEXT("class:"), ESearchCase::IgnoreCase))
    {
        if (UClass* Class = ResolveClassFromPath(TypeStr.RightChop(6).TrimStartAndEnd()))
        {
            PinType.PinCategory = UEdGraphSchema_K2::PC_Class;
            PinType.PinSubCategoryObject = Class;
        }
    }
    else if (TypeStr.StartsWith(TEXT("object:"), ESearchCase::IgnoreCase))
    {
        if (UClass* Class = ResolveClassFromPath(TypeStr.RightChop(7).TrimStartAndEnd()))
        {
            PinType.PinCategory = UEdGraphSchema_K2::PC_Object;
            PinType.PinSubCategoryObject = Class;
        }
    }
    else
    {
        // Struct (user-defined or native), enum, then object class — by path or name.
        UScriptStruct* Struct = nullptr;
        UEnum* Enum = nullptr;
        if (TypeStr.StartsWith(TEXT("/")))
        {
            UObject* Loaded = ResolveObjectFromPath(TypeStr);
            Struct = Cast<UScriptStruct>(Loaded);
            Enum = Cast<UEnum>(Loaded);
        }
        else
        {
            Struct = FindFirstObject<UScriptStruct>(*TypeStr, EFindFirstObjectOptions::None);
            if (!Struct && TypeStr.StartsWith(TEXT("F")))
            {
                Struct = FindFirstObject<UScriptStruct>(*TypeStr.RightChop(1), EFindFirstObjectOptions::None);
            }
            if (!Struct)
            {
                Enum = FindFirstObject<UEnum>(*TypeStr, EFindFirstObjectOptions::None);
            }
        }

        if (Struct)
        {
            PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
            PinType.PinSubCategoryObject = Struct;
        }
        else if (Enum)
        {
            PinType.PinCategory = UEdGraphSchema_K2::PC_Byte;
            PinType.PinSubCategoryObject = Enum;
        }
        else if (UClass* Class = ResolveClassFromPath(TypeStr))
        {
            PinType.PinCategory = UEdGraphSchema_K2::PC_Object;
            PinType.PinSubCategoryObject = Class;
        }
    }

    if (!PinType.PinCategory.IsNone() && bIsArray)
    {
        PinType.ContainerType = EPinContainerType::Array;
    }
    return PinType;
}
