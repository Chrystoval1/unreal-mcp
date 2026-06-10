#include "Commands/UnrealMCPBlueprintCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"
#include "Engine/Blueprint.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Factories/BlueprintFactory.h"
#include "EdGraphSchema_K2.h"
#include "K2Node_Event.h"
#include "K2Node_VariableGet.h"
#include "K2Node_VariableSet.h"
#include "K2Node_FunctionResult.h"
#include "K2Node_FunctionEntry.h"
#include "K2Node_Tunnel.h"
#include "K2Node_BaseMCDelegate.h"
#include "K2Node_CallDelegate.h"
#include "K2Node_AddDelegate.h"
#include "K2Node_RemoveDelegate.h"
#include "Components/MeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Engine/SimpleConstructionScript.h"
#include "Engine/SCS_Node.h"
#include "UObject/Field.h"
#include "UObject/FieldPath.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"

FUnrealMCPBlueprintCommands::FUnrealMCPBlueprintCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("create_blueprint"))
    {
        return HandleCreateBlueprint(Params);
    }
    else if (CommandType == TEXT("add_component_to_blueprint"))
    {
        return HandleAddComponentToBlueprint(Params);
    }
    else if (CommandType == TEXT("set_component_property"))
    {
        return HandleSetComponentProperty(Params);
    }
    else if (CommandType == TEXT("set_physics_properties"))
    {
        return HandleSetPhysicsProperties(Params);
    }
    else if (CommandType == TEXT("compile_blueprint"))
    {
        return HandleCompileBlueprint(Params);
    }
    else if (CommandType == TEXT("spawn_blueprint_actor"))
    {
        return HandleSpawnBlueprintActor(Params);
    }
    else if (CommandType == TEXT("set_blueprint_property"))
    {
        return HandleSetBlueprintProperty(Params);
    }
    else if (CommandType == TEXT("set_static_mesh_properties"))
    {
        return HandleSetStaticMeshProperties(Params);
    }
    else if (CommandType == TEXT("apply_material_to_blueprint"))
    {
        return HandleApplyMaterialToBlueprint(Params);
    }
    else if (CommandType == TEXT("set_pawn_properties"))
    {
        return HandleSetPawnProperties(Params);
    }
    else if (CommandType == TEXT("attach_blueprint_component"))
    {
        return HandleAttachBlueprintComponent(Params);
    }
    else if (CommandType == TEXT("read_blueprint_content"))
    {
        return HandleReadBlueprintContent(Params);
    }
    else if (CommandType == TEXT("analyze_blueprint_graph"))
    {
        return HandleAnalyzeBlueprintGraph(Params);
    }
    else if (CommandType == TEXT("get_blueprint_variable_details"))
    {
        return HandleGetBlueprintVariableDetails(Params);
    }
    else if (CommandType == TEXT("get_blueprint_function_details"))
    {
        return HandleGetBlueprintFunctionDetails(Params);
    }
    // Phase 1: Blueprint function lifecycle
    else if (CommandType == TEXT("create_blueprint_function"))
    {
        return HandleCreateBlueprintFunction(Params);
    }
    else if (CommandType == TEXT("delete_blueprint_function"))
    {
        return HandleDeleteBlueprintFunction(Params);
    }
    else if (CommandType == TEXT("rename_blueprint_function"))
    {
        return HandleRenameBlueprintFunction(Params);
    }
    // Phase 1: Blueprint variable metadata
    else if (CommandType == TEXT("set_blueprint_variable_properties"))
    {
        return HandleSetBlueprintVariableProperties(Params);
    }
    // Phase 2: Function parameter management
    else if (CommandType == TEXT("add_function_parameter"))
    {
        return HandleAddFunctionParameter(Params);
    }
    else if (CommandType == TEXT("remove_function_parameter"))
    {
        return HandleRemoveFunctionParameter(Params);
    }
    // Phase 2: Variable lifecycle
    else if (CommandType == TEXT("rename_blueprint_variable"))
    {
        return HandleRenameBlueprintVariable(Params);
    }
    else if (CommandType == TEXT("change_blueprint_variable_type"))
    {
        return HandleChangeBlueprintVariableType(Params);
    }
    // Phase 2: Interface support
    else if (CommandType == TEXT("add_blueprint_interface"))
    {
        return HandleAddBlueprintInterface(Params);
    }
    else if (CommandType == TEXT("remove_blueprint_interface"))
    {
        return HandleRemoveBlueprintInterface(Params);
    }
    // Phase 2: Variable default values and event dispatchers
    else if (CommandType == TEXT("set_blueprint_variable_default_value"))
    {
        return HandleSetBlueprintVariableDefaultValue(Params);
    }
    else if (CommandType == TEXT("create_event_dispatcher"))
    {
        return HandleCreateEventDispatcher(Params);
    }
    else if (CommandType == TEXT("add_blueprint_local_variable"))
    {
        return HandleAddBlueprintLocalVariable(Params);
    }
    else if (CommandType == TEXT("list_blueprint_graphs"))
    {
        return HandleListBlueprintGraphs(Params);
    }
    else if (CommandType == TEXT("create_blueprint_macro"))
    {
        return HandleCreateBlueprintMacro(Params);
    }
    else if (CommandType == TEXT("add_function_return_value"))
    {
        return HandleAddFunctionReturnValue(Params);
    }
    else if (CommandType == TEXT("implement_interface_function"))
    {
        return HandleImplementInterfaceFunction(Params);
    }
    else if (CommandType == TEXT("add_macro_input"))
    {
        return HandleAddMacroInput(Params);
    }
    else if (CommandType == TEXT("add_macro_output"))
    {
        return HandleAddMacroOutput(Params);
    }
    else if (CommandType == TEXT("inspect_macro_graph"))
    {
        return HandleInspectMacroGraph(Params);
    }
    else if (CommandType == TEXT("add_dispatcher_node"))
    {
        return HandleAddDispatcherNode(Params);
    }
    else if (CommandType == TEXT("reparent_blueprint"))
    {
        return HandleReparentBlueprint(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown blueprint command: %s"), *CommandType));
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleCreateBlueprint(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    // Check if blueprint already exists
    FString PackagePath = TEXT("/Game/Blueprints/");
    FString AssetName = BlueprintName;
    if (UEditorAssetLibrary::DoesAssetExist(PackagePath + AssetName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint already exists: %s"), *BlueprintName));
    }

    // Create the blueprint factory
    UBlueprintFactory* Factory = NewObject<UBlueprintFactory>();
    
    // Handle parent class
    FString ParentClass;
    Params->TryGetStringField(TEXT("parent_class"), ParentClass);
    
    // Default to Actor if no parent class specified
    UClass* SelectedParentClass = AActor::StaticClass();
    
    // Try to find the specified parent class
    if (!ParentClass.IsEmpty())
    {
        FString ClassName = ParentClass;
        if (!ClassName.StartsWith(TEXT("A")))
        {
            ClassName = TEXT("A") + ClassName;
        }
        
        // First try direct StaticClass lookup for common classes
        UClass* FoundClass = nullptr;
        if (ClassName == TEXT("APawn"))
        {
            FoundClass = APawn::StaticClass();
        }
        else if (ClassName == TEXT("AActor"))
        {
            FoundClass = AActor::StaticClass();
        }
        else if (ClassName == TEXT("ACharacter"))
        {
            FoundClass = ACharacter::StaticClass();
        }
        else if (ClassName == TEXT("AGameModeBase"))
        {
            FoundClass = AGameModeBase::StaticClass();
        }
        else if (ClassName == TEXT("APlayerController"))
        {
            FoundClass = APlayerController::StaticClass();
        }
        else
        {
            // Try loading the class from multiple modules
            const FString ModulePaths[] = {
                FString::Printf(TEXT("/Script/Engine.%s"), *ClassName),
                FString::Printf(TEXT("/Script/MCPGameProject.%s"), *ClassName),
                FString::Printf(TEXT("/Script/Game.%s"), *ClassName),
            };
            for (const FString& ClassPath : ModulePaths)
            {
                FoundClass = LoadClass<AActor>(nullptr, *ClassPath);
                if (FoundClass) break;
            }
            // Last resort: search all classes by name
            if (!FoundClass)
            {
                for (TObjectIterator<UClass> It; It; ++It)
                {
                    if (It->GetName() == ClassName && It->IsChildOf(AActor::StaticClass()))
                    {
                        FoundClass = *It;
                        break;
                    }
                }
            }
        }

        if (FoundClass)
        {
            SelectedParentClass = FoundClass;
            UE_LOG(LogTemp, Log, TEXT("Successfully set parent class to '%s'"), *ClassName);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Could not find specified parent class '%s' at paths: /Script/Engine.%s or /Script/Game.%s, defaulting to AActor"), 
                *ClassName, *ClassName, *ClassName);
        }
    }
    
    Factory->ParentClass = SelectedParentClass;

    // Create the blueprint
    UPackage* Package = CreatePackage(*(PackagePath + AssetName));
    UBlueprint* NewBlueprint = Cast<UBlueprint>(Factory->FactoryCreateNew(UBlueprint::StaticClass(), Package, *AssetName, RF_Standalone | RF_Public, nullptr, GWarn));

    if (NewBlueprint)
    {
        // Notify the asset registry
        FAssetRegistryModule::AssetCreated(NewBlueprint);

        // Mark the package dirty
        Package->MarkPackageDirty();

        TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
        ResultObj->SetStringField(TEXT("name"), AssetName);
        ResultObj->SetStringField(TEXT("path"), PackagePath + AssetName);
        return ResultObj;
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create blueprint"));
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAddComponentToBlueprint(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ComponentType;
    if (!Params->TryGetStringField(TEXT("component_type"), ComponentType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'type' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'name' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Create the component - dynamically find the component class by name
    UClass* ComponentClass = nullptr;

    // Try to find the class with exact name first
    ComponentClass = FindFirstObject<UClass>(*ComponentType, EFindFirstObjectOptions::EnsureIfAmbiguous);

    // If not found, try with "Component" suffix
    if (!ComponentClass && !ComponentType.EndsWith(TEXT("Component")))
    {
        FString ComponentTypeWithSuffix = ComponentType + TEXT("Component");
        ComponentClass = FindFirstObject<UClass>(*ComponentTypeWithSuffix, EFindFirstObjectOptions::EnsureIfAmbiguous);
    }

    // If still not found, try with "U" prefix
    if (!ComponentClass && !ComponentType.StartsWith(TEXT("U")))
    {
        FString ComponentTypeWithPrefix = TEXT("U") + ComponentType;
        ComponentClass = FindFirstObject<UClass>(*ComponentTypeWithPrefix, EFindFirstObjectOptions::EnsureIfAmbiguous);

        // Try with both prefix and suffix
        if (!ComponentClass && !ComponentType.EndsWith(TEXT("Component")))
        {
            FString ComponentTypeWithBoth = TEXT("U") + ComponentType + TEXT("Component");
            ComponentClass = FindFirstObject<UClass>(*ComponentTypeWithBoth, EFindFirstObjectOptions::EnsureIfAmbiguous);
        }
    }
    
    // Verify that the class is a valid component type
    if (!ComponentClass || !ComponentClass->IsChildOf(UActorComponent::StaticClass()))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown component type: %s"), *ComponentType));
    }

    // Add the component to the blueprint
    USCS_Node* NewNode = Blueprint->SimpleConstructionScript->CreateNode(ComponentClass, *ComponentName);
    if (NewNode)
    {
        // Set transform if provided
        USceneComponent* SceneComponent = Cast<USceneComponent>(NewNode->ComponentTemplate);
        if (SceneComponent)
        {
            if (Params->HasField(TEXT("location")))
            {
                SceneComponent->SetRelativeLocation(FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("location")));
            }
            if (Params->HasField(TEXT("rotation")))
            {
                SceneComponent->SetRelativeRotation(FUnrealMCPCommonUtils::GetRotatorFromJson(Params, TEXT("rotation")));
            }
            if (Params->HasField(TEXT("scale")))
            {
                SceneComponent->SetRelativeScale3D(FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("scale")));
            }
        }

        // Add to root if no parent specified
        Blueprint->SimpleConstructionScript->AddNode(NewNode);

        // Compile the blueprint
        FKismetEditorUtilities::CompileBlueprint(Blueprint);

        TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
        ResultObj->SetStringField(TEXT("component_name"), ComponentName);
        ResultObj->SetStringField(TEXT("component_type"), ComponentType);
        return ResultObj;
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add component to blueprint"));
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleSetComponentProperty(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
    }

    FString PropertyName;
    if (!Params->TryGetStringField(TEXT("property_name"), PropertyName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_name' parameter"));
    }

    // Log all input parameters for debugging
    UE_LOG(LogTemp, Warning, TEXT("SetComponentProperty - Blueprint: %s, Component: %s, Property: %s"), 
        *BlueprintName, *ComponentName, *PropertyName);
    
    // Log property_value if available
    if (Params->HasField(TEXT("property_value")))
    {
        TSharedPtr<FJsonValue> JsonValue = Params->Values.FindRef(TEXT("property_value"));
        FString ValueType;
        
        switch(JsonValue->Type)
        {
            case EJson::Boolean: ValueType = FString::Printf(TEXT("Boolean: %s"), JsonValue->AsBool() ? TEXT("true") : TEXT("false")); break;
            case EJson::Number: ValueType = FString::Printf(TEXT("Number: %f"), JsonValue->AsNumber()); break;
            case EJson::String: ValueType = FString::Printf(TEXT("String: %s"), *JsonValue->AsString()); break;
            case EJson::Array: ValueType = TEXT("Array"); break;
            case EJson::Object: ValueType = TEXT("Object"); break;
            default: ValueType = TEXT("Unknown"); break;
        }
        
        UE_LOG(LogTemp, Warning, TEXT("SetComponentProperty - Value Type: %s"), *ValueType);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("SetComponentProperty - No property_value provided"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Blueprint not found: %s"), *BlueprintName);
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Blueprint found: %s (Class: %s)"), 
            *BlueprintName, 
            Blueprint->GeneratedClass ? *Blueprint->GeneratedClass->GetName() : TEXT("NULL"));
    }

    // Find the component
    USCS_Node* ComponentNode = nullptr;
    UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Searching for component %s in blueprint nodes"), *ComponentName);
    
    if (!Blueprint->SimpleConstructionScript)
    {
        UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - SimpleConstructionScript is NULL for blueprint %s"), *BlueprintName);
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid blueprint construction script"));
    }
    
    for (USCS_Node* Node : Blueprint->SimpleConstructionScript->GetAllNodes())
    {
        if (Node)
        {
            UE_LOG(LogTemp, Verbose, TEXT("SetComponentProperty - Found node: %s"), *Node->GetVariableName().ToString());
            if (Node->GetVariableName().ToString() == ComponentName)
            {
                ComponentNode = Node;
                break;
            }
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("SetComponentProperty - Found NULL node in blueprint"));
        }
    }

    if (!ComponentNode)
    {
        UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Component not found: %s"), *ComponentName);
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Component not found: %s"), *ComponentName));
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Component found: %s (Class: %s)"), 
            *ComponentName, 
            ComponentNode->ComponentTemplate ? *ComponentNode->ComponentTemplate->GetClass()->GetName() : TEXT("NULL"));
    }

    // Get the component template
    UObject* ComponentTemplate = ComponentNode->ComponentTemplate;
    if (!ComponentTemplate)
    {
        UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Component template is NULL for %s"), *ComponentName);
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Invalid component template"));
    }

    // Check if this is a Spring Arm component and log special debug info
    if (ComponentTemplate->GetClass()->GetName().Contains(TEXT("SpringArm")))
    {
        UE_LOG(LogTemp, Warning, TEXT("SetComponentProperty - SpringArm component detected! Class: %s"), 
            *ComponentTemplate->GetClass()->GetPathName());
            
        // Log all properties of the SpringArm component class
        UE_LOG(LogTemp, Warning, TEXT("SetComponentProperty - SpringArm properties:"));
        for (TFieldIterator<FProperty> PropIt(ComponentTemplate->GetClass()); PropIt; ++PropIt)
        {
            FProperty* Prop = *PropIt;
            UE_LOG(LogTemp, Warning, TEXT("  - %s (%s)"), *Prop->GetName(), *Prop->GetCPPType());
        }

        // Special handling for Spring Arm properties
        if (Params->HasField(TEXT("property_value")))
        {
            TSharedPtr<FJsonValue> JsonValue = Params->Values.FindRef(TEXT("property_value"));
            
            // Get the property using the new FField system
            FProperty* Property = FindFProperty<FProperty>(ComponentTemplate->GetClass(), *PropertyName);
            if (!Property)
            {
                UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Property %s not found on SpringArm component"), *PropertyName);
                return FUnrealMCPCommonUtils::CreateErrorResponse(
                    FString::Printf(TEXT("Property %s not found on SpringArm component"), *PropertyName));
            }

            // Create a scope guard to ensure property cleanup
            struct FScopeGuard
            {
                UObject* Object;
                FScopeGuard(UObject* InObject) : Object(InObject) 
                {
                    if (Object)
                    {
                        Object->Modify();
                    }
                }
                ~FScopeGuard()
                {
                    if (Object)
                    {
                        Object->PostEditChange();
                    }
                }
            } ScopeGuard(ComponentTemplate);

            bool bSuccess = false;
            FString ErrorMessage;

            // Handle specific Spring Arm property types
            if (FFloatProperty* FloatProp = CastField<FFloatProperty>(Property))
            {
                if (JsonValue->Type == EJson::Number)
                {
                    const float Value = JsonValue->AsNumber();
                    UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Setting float property %s to %f"), *PropertyName, Value);
                    FloatProp->SetPropertyValue_InContainer(ComponentTemplate, Value);
                    bSuccess = true;
                }
            }
            else if (FBoolProperty* BoolProp = CastField<FBoolProperty>(Property))
            {
                if (JsonValue->Type == EJson::Boolean)
                {
                    const bool Value = JsonValue->AsBool();
                    UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Setting bool property %s to %d"), *PropertyName, Value);
                    BoolProp->SetPropertyValue_InContainer(ComponentTemplate, Value);
                    bSuccess = true;
                }
            }
            else if (FStructProperty* StructProp = CastField<FStructProperty>(Property))
            {
                UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Handling struct property %s of type %s"), 
                    *PropertyName, *StructProp->Struct->GetName());
                
                // Special handling for common Spring Arm struct properties
                if (StructProp->Struct == TBaseStructure<FVector>::Get())
                {
                    if (JsonValue->Type == EJson::Array)
                    {
                        const TArray<TSharedPtr<FJsonValue>>& Arr = JsonValue->AsArray();
                        if (Arr.Num() == 3)
                        {
                            FVector Vec(
                                Arr[0]->AsNumber(),
                                Arr[1]->AsNumber(),
                                Arr[2]->AsNumber()
                            );
                            void* PropertyAddr = StructProp->ContainerPtrToValuePtr<void>(ComponentTemplate);
                            StructProp->CopySingleValue(PropertyAddr, &Vec);
                            bSuccess = true;
                        }
                    }
                }
                else if (StructProp->Struct == TBaseStructure<FRotator>::Get())
                {
                    if (JsonValue->Type == EJson::Array)
                    {
                        const TArray<TSharedPtr<FJsonValue>>& Arr = JsonValue->AsArray();
                        if (Arr.Num() == 3)
                        {
                            FRotator Rot(
                                Arr[0]->AsNumber(),
                                Arr[1]->AsNumber(),
                                Arr[2]->AsNumber()
                            );
                            void* PropertyAddr = StructProp->ContainerPtrToValuePtr<void>(ComponentTemplate);
                            StructProp->CopySingleValue(PropertyAddr, &Rot);
                            bSuccess = true;
                        }
                    }
                }
            }

            if (bSuccess)
            {
                // Mark the blueprint as modified
                UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Successfully set SpringArm property %s"), *PropertyName);
                FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

                TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
                ResultObj->SetStringField(TEXT("component"), ComponentName);
                ResultObj->SetStringField(TEXT("property"), PropertyName);
                ResultObj->SetBoolField(TEXT("success"), true);
                return ResultObj;
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Failed to set SpringArm property %s"), *PropertyName);
                return FUnrealMCPCommonUtils::CreateErrorResponse(
                    FString::Printf(TEXT("Failed to set SpringArm property %s"), *PropertyName));
            }
        }
    }

    // Regular property handling for non-Spring Arm components continues...

    // Set the property value
    if (Params->HasField(TEXT("property_value")))
    {
        TSharedPtr<FJsonValue> JsonValue = Params->Values.FindRef(TEXT("property_value"));
        
        // Get the property
        FProperty* Property = FindFProperty<FProperty>(ComponentTemplate->GetClass(), *PropertyName);
        if (!Property)
        {
            UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Property %s not found on component %s"), 
                *PropertyName, *ComponentName);
            
            // List all available properties for this component
            UE_LOG(LogTemp, Warning, TEXT("SetComponentProperty - Available properties for %s:"), *ComponentName);
            for (TFieldIterator<FProperty> PropIt(ComponentTemplate->GetClass()); PropIt; ++PropIt)
            {
                FProperty* Prop = *PropIt;
                UE_LOG(LogTemp, Warning, TEXT("  - %s (%s)"), *Prop->GetName(), *Prop->GetCPPType());
            }
            
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Property %s not found on component %s"), *PropertyName, *ComponentName));
        }
        else
        {
            UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Property found: %s (Type: %s)"), 
                *PropertyName, *Property->GetCPPType());
        }

        bool bSuccess = false;
        FString ErrorMessage;

        // Handle different property types
        UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Attempting to set property %s"), *PropertyName);
        
        // Add try-catch block to catch and log any crashes
        try
        {
            if (FStructProperty* StructProp = CastField<FStructProperty>(Property))
            {
                // Handle vector properties
                UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Property is a struct: %s"), 
                    StructProp->Struct ? *StructProp->Struct->GetName() : TEXT("NULL"));
                    
                if (StructProp->Struct == TBaseStructure<FVector>::Get())
                {
                    if (JsonValue->Type == EJson::Array)
                    {
                        // Handle array input [x, y, z]
                        const TArray<TSharedPtr<FJsonValue>>& Arr = JsonValue->AsArray();
                        if (Arr.Num() == 3)
                        {
                            FVector Vec(
                                Arr[0]->AsNumber(),
                                Arr[1]->AsNumber(),
                                Arr[2]->AsNumber()
                            );
                            void* PropertyAddr = StructProp->ContainerPtrToValuePtr<void>(ComponentTemplate);
                            UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Setting Vector(%f, %f, %f)"), 
                                Vec.X, Vec.Y, Vec.Z);
                            StructProp->CopySingleValue(PropertyAddr, &Vec);
                            bSuccess = true;
                        }
                        else
                        {
                            ErrorMessage = FString::Printf(TEXT("Vector property requires 3 values, got %d"), Arr.Num());
                            UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - %s"), *ErrorMessage);
                        }
                    }
                    else if (JsonValue->Type == EJson::Number)
                    {
                        // Handle scalar input (sets all components to same value)
                        float Value = JsonValue->AsNumber();
                        FVector Vec(Value, Value, Value);
                        void* PropertyAddr = StructProp->ContainerPtrToValuePtr<void>(ComponentTemplate);
                        UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Setting Vector(%f, %f, %f) from scalar"), 
                            Vec.X, Vec.Y, Vec.Z);
                        StructProp->CopySingleValue(PropertyAddr, &Vec);
                        bSuccess = true;
                    }
                    else
                    {
                        ErrorMessage = TEXT("Vector property requires either a single number or array of 3 numbers");
                        UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - %s"), *ErrorMessage);
                    }
                }
                else
                {
                    // Handle other struct properties using default handler
                    UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Using generic struct handler for %s"), 
                        *PropertyName);
                    bSuccess = FUnrealMCPCommonUtils::SetObjectProperty(ComponentTemplate, PropertyName, JsonValue, ErrorMessage);
                    if (!bSuccess)
                    {
                        UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Failed to set struct property: %s"), *ErrorMessage);
                    }
                }
            }
            else if (FEnumProperty* EnumProp = CastField<FEnumProperty>(Property))
            {
                // Handle enum properties
                UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Property is an enum"));
                if (JsonValue->Type == EJson::String)
                {
                    FString EnumValueName = JsonValue->AsString();
                    UEnum* Enum = EnumProp->GetEnum();
                    UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Setting enum from string: %s"), *EnumValueName);
                    
                    if (Enum)
                    {
                        int64 EnumValue = Enum->GetValueByNameString(EnumValueName);
                        
                        if (EnumValue != INDEX_NONE)
                        {
                            UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Found enum value: %lld"), EnumValue);
                            EnumProp->GetUnderlyingProperty()->SetIntPropertyValue(
                                ComponentTemplate, 
                                EnumValue
                            );
                            bSuccess = true;
                        }
                        else
                        {
                            // List all possible enum values
                            UE_LOG(LogTemp, Warning, TEXT("SetComponentProperty - Available enum values for %s:"), 
                                *Enum->GetName());
                            for (int32 i = 0; i < Enum->NumEnums(); i++)
                            {
                                UE_LOG(LogTemp, Warning, TEXT("  - %s (%lld)"), 
                                    *Enum->GetNameStringByIndex(i),
                                    Enum->GetValueByIndex(i));
                            }
                            
                            ErrorMessage = FString::Printf(TEXT("Invalid enum value '%s' for property %s"), 
                                *EnumValueName, *PropertyName);
                            UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - %s"), *ErrorMessage);
                        }
                    }
                    else
                    {
                        ErrorMessage = TEXT("Enum object is NULL");
                        UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - %s"), *ErrorMessage);
                    }
                }
                else if (JsonValue->Type == EJson::Number)
                {
                    // Allow setting enum by integer value
                    int64 EnumValue = JsonValue->AsNumber();
                    UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Setting enum from number: %lld"), EnumValue);
                    EnumProp->GetUnderlyingProperty()->SetIntPropertyValue(
                        ComponentTemplate, 
                        EnumValue
                    );
                    bSuccess = true;
                }
                else
                {
                    ErrorMessage = TEXT("Enum property requires either a string name or integer value");
                    UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - %s"), *ErrorMessage);
                }
            }
            else if (FNumericProperty* NumericProp = CastField<FNumericProperty>(Property))
            {
                // Handle numeric properties
                UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Property is numeric: IsInteger=%d, IsFloat=%d"), 
                    NumericProp->IsInteger(), NumericProp->IsFloatingPoint());
                    
                if (JsonValue->Type == EJson::Number)
                {
                    double Value = JsonValue->AsNumber();
                    UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Setting numeric value: %f"), Value);
                    
                    if (NumericProp->IsInteger())
                    {
                        NumericProp->SetIntPropertyValue(ComponentTemplate, (int64)Value);
                        UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Set integer value: %lld"), (int64)Value);
                        bSuccess = true;
                    }
                    else if (NumericProp->IsFloatingPoint())
                    {
                        NumericProp->SetFloatingPointPropertyValue(ComponentTemplate, Value);
                        UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Set float value: %f"), Value);
                        bSuccess = true;
                    }
                }
                else
                {
                    ErrorMessage = TEXT("Numeric property requires a number value");
                    UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - %s"), *ErrorMessage);
                }
            }
            else
            {
                // Handle all other property types using default handler
                UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Using generic property handler for %s (Type: %s)"), 
                    *PropertyName, *Property->GetCPPType());
                bSuccess = FUnrealMCPCommonUtils::SetObjectProperty(ComponentTemplate, PropertyName, JsonValue, ErrorMessage);
                if (!bSuccess)
                {
                    UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Failed to set property: %s"), *ErrorMessage);
                }
            }
        }
        catch (const std::exception& Ex)
        {
            UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - EXCEPTION: %s"), ANSI_TO_TCHAR(Ex.what()));
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Exception while setting property %s: %s"), *PropertyName, ANSI_TO_TCHAR(Ex.what())));
        }
        catch (...)
        {
            UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - UNKNOWN EXCEPTION occurred while setting property %s"), *PropertyName);
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("Unknown exception while setting property %s"), *PropertyName));
        }

        if (bSuccess)
        {
            // Mark the blueprint as modified
            UE_LOG(LogTemp, Log, TEXT("SetComponentProperty - Successfully set property %s on component %s"), 
                *PropertyName, *ComponentName);
            FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

            TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
            ResultObj->SetStringField(TEXT("component"), ComponentName);
            ResultObj->SetStringField(TEXT("property"), PropertyName);
            ResultObj->SetBoolField(TEXT("success"), true);
            return ResultObj;
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Failed to set property %s: %s"), 
                *PropertyName, *ErrorMessage);
            return FUnrealMCPCommonUtils::CreateErrorResponse(ErrorMessage);
        }
    }

    UE_LOG(LogTemp, Error, TEXT("SetComponentProperty - Missing 'property_value' parameter"));
    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_value' parameter"));
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleSetPhysicsProperties(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Find the component
    USCS_Node* ComponentNode = nullptr;
    for (USCS_Node* Node : Blueprint->SimpleConstructionScript->GetAllNodes())
    {
        if (Node && Node->GetVariableName().ToString() == ComponentName)
        {
            ComponentNode = Node;
            break;
        }
    }

    if (!ComponentNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Component not found: %s"), *ComponentName));
    }

    UPrimitiveComponent* PrimComponent = Cast<UPrimitiveComponent>(ComponentNode->ComponentTemplate);
    if (!PrimComponent)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Component is not a primitive component"));
    }

    // Set physics properties
    if (Params->HasField(TEXT("simulate_physics")))
    {
        PrimComponent->SetSimulatePhysics(Params->GetBoolField(TEXT("simulate_physics")));
    }

    if (Params->HasField(TEXT("mass")))
    {
        float Mass = Params->GetNumberField(TEXT("mass"));
        // In UE5.5, use proper overrideMass instead of just scaling
        PrimComponent->SetMassOverrideInKg(NAME_None, Mass);
        UE_LOG(LogTemp, Display, TEXT("Set mass for component %s to %f kg"), *ComponentName, Mass);
    }

    if (Params->HasField(TEXT("linear_damping")))
    {
        PrimComponent->SetLinearDamping(Params->GetNumberField(TEXT("linear_damping")));
    }

    if (Params->HasField(TEXT("angular_damping")))
    {
        PrimComponent->SetAngularDamping(Params->GetNumberField(TEXT("angular_damping")));
    }

    // Mark the blueprint as modified
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("component"), ComponentName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleCompileBlueprint(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Compile the blueprint
    FKismetEditorUtilities::CompileBlueprint(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("name"), BlueprintName);
    ResultObj->SetBoolField(TEXT("compiled"), true);

    // Include compile status and diagnostics
    bool bHasError = (Blueprint->Status == BS_Error);
    ResultObj->SetStringField(TEXT("compile_status"),
        bHasError ? TEXT("Error") :
        (Blueprint->Status == BS_UpToDateWithWarnings ? TEXT("WarningsPresent") : TEXT("Success")));

    // Collect compiler results from the blueprint's message log
    TArray<TSharedPtr<FJsonValue>> DiagnosticsArray;
    if (Blueprint->UpgradeNotesLog.IsValid())
    {
        for (const TSharedRef<FTokenizedMessage>& Msg : Blueprint->UpgradeNotesLog->Messages)
        {
            TSharedPtr<FJsonObject> DiagObj = MakeShared<FJsonObject>();
            DiagObj->SetStringField(TEXT("message"), Msg->ToText().ToString());
            const EMessageSeverity::Type Sev = Msg->GetSeverity();
            DiagObj->SetStringField(TEXT("severity"),
                Sev == EMessageSeverity::Error ? TEXT("Error") : TEXT("Warning"));
            DiagnosticsArray.Add(MakeShared<FJsonValueObject>(DiagObj));
        }
    }
    ResultObj->SetArrayField(TEXT("diagnostics"), DiagnosticsArray);
    ResultObj->SetBoolField(TEXT("has_errors"), bHasError);

    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleSpawnBlueprintActor(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'actor_name' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Get transform parameters
    FVector Location(0.0f, 0.0f, 0.0f);
    FRotator Rotation(0.0f, 0.0f, 0.0f);

    if (Params->HasField(TEXT("location")))
    {
        Location = FUnrealMCPCommonUtils::GetVectorFromJson(Params, TEXT("location"));
    }
    if (Params->HasField(TEXT("rotation")))
    {
        Rotation = FUnrealMCPCommonUtils::GetRotatorFromJson(Params, TEXT("rotation"));
    }

    // Spawn the actor
    UWorld* World = GEditor->GetEditorWorldContext().World();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get editor world"));
    }

    FTransform SpawnTransform;
    SpawnTransform.SetLocation(Location);
    SpawnTransform.SetRotation(FQuat(Rotation));

    AActor* NewActor = World->SpawnActor<AActor>(Blueprint->GeneratedClass, SpawnTransform);
    if (NewActor)
    {
        NewActor->SetActorLabel(*ActorName);
        return FUnrealMCPCommonUtils::ActorToJsonObject(NewActor, true);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to spawn blueprint actor"));
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleSetBlueprintProperty(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString PropertyName;
    if (!Params->TryGetStringField(TEXT("property_name"), PropertyName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_name' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Get the default object
    UObject* DefaultObject = Blueprint->GeneratedClass->GetDefaultObject();
    if (!DefaultObject)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get default object"));
    }

    // Set the property value
    if (Params->HasField(TEXT("property_value")))
    {
        TSharedPtr<FJsonValue> JsonValue = Params->Values.FindRef(TEXT("property_value"));
        
        FString ErrorMessage;
        if (FUnrealMCPCommonUtils::SetObjectProperty(DefaultObject, PropertyName, JsonValue, ErrorMessage))
        {
            // Mark the blueprint as modified
            FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

            TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
            ResultObj->SetStringField(TEXT("property"), PropertyName);
            ResultObj->SetBoolField(TEXT("success"), true);
            return ResultObj;
        }
        else
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(ErrorMessage);
        }
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'property_value' parameter"));
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleSetStaticMeshProperties(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Find the component - first in SCS (Blueprint-added), then in CDO (C++ inherited)
    UStaticMeshComponent* MeshComponent = nullptr;

    // 1. Search SCS nodes (components added in Blueprint editor)
    if (Blueprint->SimpleConstructionScript)
    {
        for (USCS_Node* Node : Blueprint->SimpleConstructionScript->GetAllNodes())
        {
            if (Node && Node->GetVariableName().ToString() == ComponentName)
            {
                MeshComponent = Cast<UStaticMeshComponent>(Node->ComponentTemplate);
                break;
            }
        }
    }

    // 2. If not found in SCS, search inherited C++ components via CDO
    if (!MeshComponent)
    {
        AActor* CDO = Blueprint->GeneratedClass ? Cast<AActor>(Blueprint->GeneratedClass->GetDefaultObject()) : nullptr;
        if (CDO)
        {
            TArray<UActorComponent*> Components;
            CDO->GetComponents(Components);
            for (UActorComponent* Comp : Components)
            {
                if (Comp && Comp->GetName() == ComponentName)
                {
                    MeshComponent = Cast<UStaticMeshComponent>(Comp);
                    break;
                }
            }
        }
    }

    if (!MeshComponent)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("StaticMeshComponent not found: %s (searched SCS and CDO)"), *ComponentName));
    }

    // Set static mesh properties
    if (Params->HasField(TEXT("static_mesh")))
    {
        FString MeshPath = Params->GetStringField(TEXT("static_mesh"));
        UObject* LoadedAsset = UEditorAssetLibrary::LoadAsset(MeshPath);
        if (!LoadedAsset)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to load asset at path: %s"), *MeshPath));
        }
        UStaticMesh* Mesh = Cast<UStaticMesh>(LoadedAsset);
        if (!Mesh)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Asset is not a StaticMesh: %s (actual type: %s)"), *MeshPath, *LoadedAsset->GetClass()->GetName()));
        }
        MeshComponent->SetStaticMesh(Mesh);
        UE_LOG(LogTemp, Display, TEXT("UnrealMCP: Set static mesh on %s to %s"), *ComponentName, *MeshPath);
    }

    if (Params->HasField(TEXT("material")))
    {
        FString MaterialPath = Params->GetStringField(TEXT("material"));
        UObject* LoadedMat = UEditorAssetLibrary::LoadAsset(MaterialPath);
        if (!LoadedMat)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to load material at path: %s"), *MaterialPath));
        }
        UMaterialInterface* Material = Cast<UMaterialInterface>(LoadedMat);
        if (!Material)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Asset is not a Material: %s (actual type: %s)"), *MaterialPath, *LoadedMat->GetClass()->GetName()));
        }
        MeshComponent->SetMaterial(0, Material);
    }

    // Mark the blueprint as modified and compile
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);
    FKismetEditorUtilities::CompileBlueprint(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("component"), ComponentName);
    ResultObj->SetStringField(TEXT("message"), TEXT("Static mesh properties set and blueprint compiled"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleApplyMaterialToBlueprint(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
    }

    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'material_path' parameter"));
    }

    int32 MaterialSlot = 0;
    Params->TryGetNumberField(TEXT("material_slot"), MaterialSlot);

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    if (!Blueprint->SimpleConstructionScript)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint has no SimpleConstructionScript"));
    }

    USCS_Node* ComponentNode = nullptr;
    for (USCS_Node* Node : Blueprint->SimpleConstructionScript->GetAllNodes())
    {
        if (Node && Node->GetVariableName().ToString() == ComponentName)
        {
            ComponentNode = Node;
            break;
        }
    }

    if (!ComponentNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Component not found: %s"), *ComponentName));
    }

    UMeshComponent* MeshComponent = Cast<UMeshComponent>(ComponentNode->ComponentTemplate);
    if (!MeshComponent)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Component is not a mesh component"));
    }

    UObject* LoadedAsset = UEditorAssetLibrary::LoadAsset(MaterialPath);
    UMaterialInterface* Material = Cast<UMaterialInterface>(LoadedAsset);
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Asset is not a material interface: %s"), *MaterialPath));
    }

    MeshComponent->Modify();
    MeshComponent->SetMaterial(MaterialSlot, Material);
    MeshComponent->MarkPackageDirty();

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);
    FKismetEditorUtilities::CompileBlueprint(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("blueprint_name"), BlueprintName);
    ResultObj->SetStringField(TEXT("component_name"), ComponentName);
    ResultObj->SetStringField(TEXT("material_path"), MaterialPath);
    ResultObj->SetNumberField(TEXT("material_slot"), MaterialSlot);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleSetPawnProperties(const TSharedPtr<FJsonObject>& Params)
{
    // Get required parameters
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Get the default object
    UObject* DefaultObject = Blueprint->GeneratedClass->GetDefaultObject();
    if (!DefaultObject)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to get default object"));
    }

    // Track if any properties were set successfully
    bool bAnyPropertiesSet = false;
    TSharedPtr<FJsonObject> ResultsObj = MakeShared<FJsonObject>();
    
    // Set auto possess player if specified
    if (Params->HasField(TEXT("auto_possess_player")))
    {
        TSharedPtr<FJsonValue> AutoPossessValue = Params->Values.FindRef(TEXT("auto_possess_player"));
        
        FString ErrorMessage;
        if (FUnrealMCPCommonUtils::SetObjectProperty(DefaultObject, TEXT("AutoPossessPlayer"), AutoPossessValue, ErrorMessage))
        {
            bAnyPropertiesSet = true;
            TSharedPtr<FJsonObject> PropResultObj = MakeShared<FJsonObject>();
            PropResultObj->SetBoolField(TEXT("success"), true);
            ResultsObj->SetObjectField(TEXT("AutoPossessPlayer"), PropResultObj);
        }
        else
        {
            TSharedPtr<FJsonObject> PropResultObj = MakeShared<FJsonObject>();
            PropResultObj->SetBoolField(TEXT("success"), false);
            PropResultObj->SetStringField(TEXT("error"), ErrorMessage);
            ResultsObj->SetObjectField(TEXT("AutoPossessPlayer"), PropResultObj);
        }
    }
    
    // Set controller rotation properties
    const TCHAR* RotationProps[] = {
        TEXT("bUseControllerRotationYaw"),
        TEXT("bUseControllerRotationPitch"),
        TEXT("bUseControllerRotationRoll")
    };
    
    const TCHAR* ParamNames[] = {
        TEXT("use_controller_rotation_yaw"),
        TEXT("use_controller_rotation_pitch"),
        TEXT("use_controller_rotation_roll")
    };
    
    for (int32 i = 0; i < 3; i++)
    {
        if (Params->HasField(ParamNames[i]))
        {
            TSharedPtr<FJsonValue> Value = Params->Values.FindRef(ParamNames[i]);
            
            FString ErrorMessage;
            if (FUnrealMCPCommonUtils::SetObjectProperty(DefaultObject, RotationProps[i], Value, ErrorMessage))
            {
                bAnyPropertiesSet = true;
                TSharedPtr<FJsonObject> PropResultObj = MakeShared<FJsonObject>();
                PropResultObj->SetBoolField(TEXT("success"), true);
                ResultsObj->SetObjectField(RotationProps[i], PropResultObj);
            }
            else
            {
                TSharedPtr<FJsonObject> PropResultObj = MakeShared<FJsonObject>();
                PropResultObj->SetBoolField(TEXT("success"), false);
                PropResultObj->SetStringField(TEXT("error"), ErrorMessage);
                ResultsObj->SetObjectField(RotationProps[i], PropResultObj);
            }
        }
    }
    
    // Set can be damaged property
    if (Params->HasField(TEXT("can_be_damaged")))
    {
        TSharedPtr<FJsonValue> Value = Params->Values.FindRef(TEXT("can_be_damaged"));
        
        FString ErrorMessage;
        if (FUnrealMCPCommonUtils::SetObjectProperty(DefaultObject, TEXT("bCanBeDamaged"), Value, ErrorMessage))
        {
            bAnyPropertiesSet = true;
            TSharedPtr<FJsonObject> PropResultObj = MakeShared<FJsonObject>();
            PropResultObj->SetBoolField(TEXT("success"), true);
            ResultsObj->SetObjectField(TEXT("bCanBeDamaged"), PropResultObj);
        }
        else
        {
            TSharedPtr<FJsonObject> PropResultObj = MakeShared<FJsonObject>();
            PropResultObj->SetBoolField(TEXT("success"), false);
            PropResultObj->SetStringField(TEXT("error"), ErrorMessage);
            ResultsObj->SetObjectField(TEXT("bCanBeDamaged"), PropResultObj);
        }
    }

    // Mark the blueprint as modified if any properties were set
    if (bAnyPropertiesSet)
    {
        FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);
    }
    else if (ResultsObj->Values.Num() == 0)
    {
        // No properties were specified
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No properties specified to set"));
    }

    TSharedPtr<FJsonObject> ResponseObj = MakeShared<FJsonObject>();
    ResponseObj->SetStringField(TEXT("blueprint"), BlueprintName);
    ResponseObj->SetBoolField(TEXT("success"), bAnyPropertiesSet);
    ResponseObj->SetObjectField(TEXT("results"), ResultsObj);
    return ResponseObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAttachBlueprintComponent(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    FString ComponentName;
    if (!Params->TryGetStringField(TEXT("component_name"), ComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'component_name' parameter"));
    }

    FString ParentComponentName;
    if (!Params->TryGetStringField(TEXT("parent_component_name"), ParentComponentName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'parent_component_name' parameter"));
    }

    // Find the blueprint
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    if (!Blueprint->SimpleConstructionScript)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint has no SimpleConstructionScript"));
    }

    // Find child and parent SCS nodes
    USCS_Node* ChildNode = nullptr;
    USCS_Node* ParentNode = nullptr;

    const TArray<USCS_Node*>& AllNodes = Blueprint->SimpleConstructionScript->GetAllNodes();
    for (USCS_Node* Node : AllNodes)
    {
        if (Node && Node->GetVariableName().ToString() == ComponentName)
        {
            ChildNode = Node;
        }
        if (Node && Node->GetVariableName().ToString() == ParentComponentName)
        {
            ParentNode = Node;
        }
    }

    if (!ChildNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Child component not found: %s"), *ComponentName));
    }

    if (!ParentNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Parent component not found: %s"), *ParentComponentName));
    }

    // Remove the child node from its current parent and attach to the new parent
    Blueprint->SimpleConstructionScript->RemoveNode(ChildNode);
    ParentNode->AddChildNode(ChildNode);

    // Optional socket attachment (Phase 2)
    FString SocketName;
    if (Params->TryGetStringField(TEXT("socket_name"), SocketName) && !SocketName.IsEmpty())
    {
        ChildNode->AttachToName = FName(*SocketName);
    }

    // Mark the blueprint as modified
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Attached '%s' to '%s' in Blueprint '%s'"), *ComponentName, *ParentComponentName, *BlueprintName));
    if (!SocketName.IsEmpty())
    {
        ResultObj->SetStringField(TEXT("socket"), SocketName);
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleReadBlueprintContent(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintPath;
    if (!Params->TryGetStringField(TEXT("blueprint_path"), BlueprintPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_path' parameter"));
    }

    bool bIncludeEventGraph = true;
    bool bIncludeFunctions = true;
    bool bIncludeVariables = true;
    bool bIncludeComponents = true;
    bool bIncludeInterfaces = true;

    Params->TryGetBoolField(TEXT("include_event_graph"), bIncludeEventGraph);
    Params->TryGetBoolField(TEXT("include_functions"), bIncludeFunctions);
    Params->TryGetBoolField(TEXT("include_variables"), bIncludeVariables);
    Params->TryGetBoolField(TEXT("include_components"), bIncludeComponents);
    Params->TryGetBoolField(TEXT("include_interfaces"), bIncludeInterfaces);

    UBlueprint* Blueprint = Cast<UBlueprint>(UEditorAssetLibrary::LoadAsset(BlueprintPath));
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to load blueprint: %s"), *BlueprintPath));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("blueprint_path"), BlueprintPath);
    ResultObj->SetStringField(TEXT("blueprint_name"), Blueprint->GetName());
    ResultObj->SetStringField(TEXT("parent_class"), Blueprint->ParentClass ? Blueprint->ParentClass->GetName() : TEXT("None"));

    if (bIncludeVariables)
    {
        TArray<TSharedPtr<FJsonValue>> VariableArray;
        for (const FBPVariableDescription& Variable : Blueprint->NewVariables)
        {
            TSharedPtr<FJsonObject> VarObj = MakeShared<FJsonObject>();
            VarObj->SetStringField(TEXT("name"), Variable.VarName.ToString());
            VarObj->SetStringField(TEXT("type"), Variable.VarType.PinCategory.ToString());
            VarObj->SetStringField(TEXT("default_value"), Variable.DefaultValue);
            VarObj->SetBoolField(TEXT("is_editable"), (Variable.PropertyFlags & CPF_Edit) != 0);
            VariableArray.Add(MakeShared<FJsonValueObject>(VarObj));
        }
        ResultObj->SetArrayField(TEXT("variables"), VariableArray);
    }

    if (bIncludeFunctions)
    {
        TArray<TSharedPtr<FJsonValue>> FunctionArray;
        for (UEdGraph* Graph : Blueprint->FunctionGraphs)
        {
            if (!Graph)
            {
                continue;
            }

            TSharedPtr<FJsonObject> FuncObj = MakeShared<FJsonObject>();
            FuncObj->SetStringField(TEXT("name"), Graph->GetName());
            FuncObj->SetStringField(TEXT("graph_type"), TEXT("Function"));
            FuncObj->SetNumberField(TEXT("node_count"), Graph->Nodes.Num());
            FunctionArray.Add(MakeShared<FJsonValueObject>(FuncObj));
        }
        ResultObj->SetArrayField(TEXT("functions"), FunctionArray);
    }

    if (bIncludeEventGraph)
    {
        TSharedPtr<FJsonObject> EventGraphObj = MakeShared<FJsonObject>();

        for (UEdGraph* Graph : Blueprint->UbergraphPages)
        {
            if (!Graph || Graph->GetName() != TEXT("EventGraph"))
            {
                continue;
            }

            EventGraphObj->SetStringField(TEXT("name"), Graph->GetName());
            EventGraphObj->SetNumberField(TEXT("node_count"), Graph->Nodes.Num());

            TArray<TSharedPtr<FJsonValue>> NodeArray;
            for (UEdGraphNode* Node : Graph->Nodes)
            {
                if (!Node)
                {
                    continue;
                }

                TSharedPtr<FJsonObject> NodeObj = MakeShared<FJsonObject>();
                NodeObj->SetStringField(TEXT("name"), Node->GetName());
                NodeObj->SetStringField(TEXT("class"), Node->GetClass()->GetName());
                NodeObj->SetStringField(TEXT("title"), Node->GetNodeTitle(ENodeTitleType::FullTitle).ToString());
                NodeArray.Add(MakeShared<FJsonValueObject>(NodeObj));
            }

            EventGraphObj->SetArrayField(TEXT("nodes"), NodeArray);
            break;
        }

        ResultObj->SetObjectField(TEXT("event_graph"), EventGraphObj);
    }

    if (bIncludeComponents)
    {
        TArray<TSharedPtr<FJsonValue>> ComponentArray;
        if (Blueprint->SimpleConstructionScript)
        {
            for (USCS_Node* Node : Blueprint->SimpleConstructionScript->GetAllNodes())
            {
                if (!Node || !Node->ComponentTemplate)
                {
                    continue;
                }

                TSharedPtr<FJsonObject> CompObj = MakeShared<FJsonObject>();
                CompObj->SetStringField(TEXT("name"), Node->GetVariableName().ToString());
                CompObj->SetStringField(TEXT("class"), Node->ComponentTemplate->GetClass()->GetName());
                CompObj->SetBoolField(TEXT("is_root"), Node == Blueprint->SimpleConstructionScript->GetDefaultSceneRootNode());
                ComponentArray.Add(MakeShared<FJsonValueObject>(CompObj));
            }
        }
        ResultObj->SetArrayField(TEXT("components"), ComponentArray);
    }

    if (bIncludeInterfaces)
    {
        TArray<TSharedPtr<FJsonValue>> InterfaceArray;
        for (const FBPInterfaceDescription& Interface : Blueprint->ImplementedInterfaces)
        {
            TSharedPtr<FJsonObject> InterfaceObj = MakeShared<FJsonObject>();
            InterfaceObj->SetStringField(TEXT("name"), Interface.Interface ? Interface.Interface->GetName() : TEXT("Unknown"));
            InterfaceArray.Add(MakeShared<FJsonValueObject>(InterfaceObj));
        }
        ResultObj->SetArrayField(TEXT("interfaces"), InterfaceArray);
    }

    ResultObj->SetBoolField(TEXT("success"), true);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAnalyzeBlueprintGraph(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintPath;
    if (!Params->TryGetStringField(TEXT("blueprint_path"), BlueprintPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_path' parameter"));
    }

    FString GraphName = TEXT("EventGraph");
    Params->TryGetStringField(TEXT("graph_name"), GraphName);

    bool bIncludeNodeDetails = true;
    bool bIncludePinConnections = true;
    bool bTraceExecutionFlow = true;

    Params->TryGetBoolField(TEXT("include_node_details"), bIncludeNodeDetails);
    Params->TryGetBoolField(TEXT("include_pin_connections"), bIncludePinConnections);
    Params->TryGetBoolField(TEXT("trace_execution_flow"), bTraceExecutionFlow);

    UBlueprint* Blueprint = Cast<UBlueprint>(UEditorAssetLibrary::LoadAsset(BlueprintPath));
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to load blueprint: %s"), *BlueprintPath));
    }

    UEdGraph* TargetGraph = nullptr;

    for (UEdGraph* Graph : Blueprint->UbergraphPages)
    {
        if (Graph && Graph->GetName() == GraphName)
        {
            TargetGraph = Graph;
            break;
        }
    }

    if (!TargetGraph)
    {
        for (UEdGraph* Graph : Blueprint->FunctionGraphs)
        {
            if (Graph && Graph->GetName() == GraphName)
            {
                TargetGraph = Graph;
                break;
            }
        }
    }

    if (!TargetGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Graph not found: %s"), *GraphName));
    }

    TSharedPtr<FJsonObject> GraphData = MakeShared<FJsonObject>();
    GraphData->SetStringField(TEXT("graph_name"), TargetGraph->GetName());
    GraphData->SetStringField(TEXT("graph_type"), TargetGraph->GetClass()->GetName());
    GraphData->SetBoolField(TEXT("trace_execution_flow"), bTraceExecutionFlow);

    TArray<TSharedPtr<FJsonValue>> NodeArray;
    TArray<TSharedPtr<FJsonValue>> ConnectionArray;

    for (UEdGraphNode* Node : TargetGraph->Nodes)
    {
        if (!Node)
        {
            continue;
        }

        TSharedPtr<FJsonObject> NodeObj = MakeShared<FJsonObject>();
        NodeObj->SetStringField(TEXT("name"), Node->GetName());
        NodeObj->SetStringField(TEXT("class"), Node->GetClass()->GetName());
        NodeObj->SetStringField(TEXT("title"), Node->GetNodeTitle(ENodeTitleType::FullTitle).ToString());

        if (bIncludeNodeDetails)
        {
            NodeObj->SetNumberField(TEXT("pos_x"), Node->NodePosX);
            NodeObj->SetNumberField(TEXT("pos_y"), Node->NodePosY);
            NodeObj->SetBoolField(TEXT("can_rename"), Node->bCanRenameNode);
        }

        if (bIncludePinConnections)
        {
            TArray<TSharedPtr<FJsonValue>> PinArray;
            for (UEdGraphPin* Pin : Node->Pins)
            {
                if (!Pin)
                {
                    continue;
                }

                TSharedPtr<FJsonObject> PinObj = MakeShared<FJsonObject>();
                PinObj->SetStringField(TEXT("name"), Pin->PinName.ToString());
                PinObj->SetStringField(TEXT("type"), Pin->PinType.PinCategory.ToString());
                PinObj->SetStringField(TEXT("direction"), Pin->Direction == EGPD_Input ? TEXT("Input") : TEXT("Output"));
                PinObj->SetNumberField(TEXT("connections"), Pin->LinkedTo.Num());

                for (UEdGraphPin* LinkedPin : Pin->LinkedTo)
                {
                    if (!LinkedPin || !LinkedPin->GetOwningNode())
                    {
                        continue;
                    }

                    TSharedPtr<FJsonObject> ConnObj = MakeShared<FJsonObject>();
                    ConnObj->SetStringField(TEXT("from_node"), Pin->GetOwningNode()->GetName());
                    ConnObj->SetStringField(TEXT("from_pin"), Pin->PinName.ToString());
                    ConnObj->SetStringField(TEXT("to_node"), LinkedPin->GetOwningNode()->GetName());
                    ConnObj->SetStringField(TEXT("to_pin"), LinkedPin->PinName.ToString());
                    ConnectionArray.Add(MakeShared<FJsonValueObject>(ConnObj));
                }

                PinArray.Add(MakeShared<FJsonValueObject>(PinObj));
            }
            NodeObj->SetArrayField(TEXT("pins"), PinArray);
        }

        NodeArray.Add(MakeShared<FJsonValueObject>(NodeObj));
    }

    GraphData->SetArrayField(TEXT("nodes"), NodeArray);
    GraphData->SetArrayField(TEXT("connections"), ConnectionArray);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("blueprint_path"), BlueprintPath);
    ResultObj->SetObjectField(TEXT("graph_data"), GraphData);
    ResultObj->SetBoolField(TEXT("success"), true);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleGetBlueprintVariableDetails(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintPath;
    if (!Params->TryGetStringField(TEXT("blueprint_path"), BlueprintPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_path' parameter"));
    }

    FString VariableName;
    const bool bSpecificVariable = Params->TryGetStringField(TEXT("variable_name"), VariableName);

    UBlueprint* Blueprint = Cast<UBlueprint>(UEditorAssetLibrary::LoadAsset(BlueprintPath));
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to load blueprint: %s"), *BlueprintPath));
    }

    TArray<TSharedPtr<FJsonValue>> VariableArray;
    for (const FBPVariableDescription& Variable : Blueprint->NewVariables)
    {
        if (bSpecificVariable && Variable.VarName.ToString() != VariableName)
        {
            continue;
        }

        TSharedPtr<FJsonObject> VarObj = MakeShared<FJsonObject>();
        VarObj->SetStringField(TEXT("name"), Variable.VarName.ToString());
        VarObj->SetStringField(TEXT("type"), Variable.VarType.PinCategory.ToString());
        VarObj->SetStringField(TEXT("sub_category"), Variable.VarType.PinSubCategory.ToString());
        VarObj->SetStringField(TEXT("default_value"), Variable.DefaultValue);
        VarObj->SetStringField(TEXT("friendly_name"), Variable.FriendlyName.IsEmpty() ? Variable.VarName.ToString() : Variable.FriendlyName);

        FString TooltipValue;
        if (Variable.HasMetaData(FBlueprintMetadata::MD_Tooltip))
        {
            TooltipValue = Variable.GetMetaData(FBlueprintMetadata::MD_Tooltip);
        }

        VarObj->SetStringField(TEXT("tooltip"), TooltipValue);
        VarObj->SetStringField(TEXT("category"), Variable.Category.ToString());
        VarObj->SetBoolField(TEXT("is_editable"), (Variable.PropertyFlags & CPF_Edit) != 0);
        VarObj->SetBoolField(TEXT("is_blueprint_visible"), (Variable.PropertyFlags & CPF_BlueprintVisible) != 0);
        VarObj->SetBoolField(TEXT("is_editable_in_instance"), (Variable.PropertyFlags & CPF_DisableEditOnInstance) == 0);
        VarObj->SetBoolField(TEXT("is_config"), (Variable.PropertyFlags & CPF_Config) != 0);
        VarObj->SetNumberField(TEXT("replication"), static_cast<int32>(Variable.ReplicationCondition));

        VariableArray.Add(MakeShared<FJsonValueObject>(VarObj));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("blueprint_path"), BlueprintPath);

    if (bSpecificVariable)
    {
        ResultObj->SetStringField(TEXT("variable_name"), VariableName);
        if (VariableArray.Num() == 0)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Variable not found: %s"), *VariableName));
        }

        ResultObj->SetObjectField(TEXT("variable"), VariableArray[0]->AsObject());
    }
    else
    {
        ResultObj->SetArrayField(TEXT("variables"), VariableArray);
        ResultObj->SetNumberField(TEXT("variable_count"), VariableArray.Num());
    }

    ResultObj->SetBoolField(TEXT("success"), true);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleGetBlueprintFunctionDetails(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintPath;
    if (!Params->TryGetStringField(TEXT("blueprint_path"), BlueprintPath))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_path' parameter"));
    }

    FString FunctionName;
    const bool bSpecificFunction = Params->TryGetStringField(TEXT("function_name"), FunctionName);

    bool bIncludeGraph = true;
    Params->TryGetBoolField(TEXT("include_graph"), bIncludeGraph);

    UBlueprint* Blueprint = Cast<UBlueprint>(UEditorAssetLibrary::LoadAsset(BlueprintPath));
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to load blueprint: %s"), *BlueprintPath));
    }

    TArray<TSharedPtr<FJsonValue>> FunctionArray;
    for (UEdGraph* Graph : Blueprint->FunctionGraphs)
    {
        if (!Graph)
        {
            continue;
        }

        if (bSpecificFunction && Graph->GetName() != FunctionName)
        {
            continue;
        }

        TSharedPtr<FJsonObject> FuncObj = MakeShared<FJsonObject>();
        FuncObj->SetStringField(TEXT("name"), Graph->GetName());
        FuncObj->SetStringField(TEXT("graph_type"), TEXT("Function"));

        TArray<TSharedPtr<FJsonValue>> InputPins;
        TArray<TSharedPtr<FJsonValue>> OutputPins;

        for (UEdGraphNode* Node : Graph->Nodes)
        {
            if (!Node)
            {
                continue;
            }

            if (Node->GetClass()->GetName().Contains(TEXT("FunctionEntry")))
            {
                for (UEdGraphPin* Pin : Node->Pins)
                {
                    if (!Pin || Pin->Direction != EGPD_Output || Pin->PinName == TEXT("then"))
                    {
                        continue;
                    }

                    TSharedPtr<FJsonObject> PinObj = MakeShared<FJsonObject>();
                    PinObj->SetStringField(TEXT("name"), Pin->PinName.ToString());
                    PinObj->SetStringField(TEXT("type"), Pin->PinType.PinCategory.ToString());
                    InputPins.Add(MakeShared<FJsonValueObject>(PinObj));
                }
            }
            else if (Node->GetClass()->GetName().Contains(TEXT("FunctionResult")))
            {
                for (UEdGraphPin* Pin : Node->Pins)
                {
                    if (!Pin || Pin->Direction != EGPD_Input || Pin->PinName == TEXT("exec"))
                    {
                        continue;
                    }

                    TSharedPtr<FJsonObject> PinObj = MakeShared<FJsonObject>();
                    PinObj->SetStringField(TEXT("name"), Pin->PinName.ToString());
                    PinObj->SetStringField(TEXT("type"), Pin->PinType.PinCategory.ToString());
                    OutputPins.Add(MakeShared<FJsonValueObject>(PinObj));
                }
            }
        }

        FuncObj->SetArrayField(TEXT("input_parameters"), InputPins);
        FuncObj->SetArrayField(TEXT("output_parameters"), OutputPins);
        FuncObj->SetNumberField(TEXT("node_count"), Graph->Nodes.Num());

        if (bIncludeGraph)
        {
            TArray<TSharedPtr<FJsonValue>> NodeArray;
            for (UEdGraphNode* Node : Graph->Nodes)
            {
                if (!Node)
                {
                    continue;
                }

                TSharedPtr<FJsonObject> NodeObj = MakeShared<FJsonObject>();
                NodeObj->SetStringField(TEXT("name"), Node->GetName());
                NodeObj->SetStringField(TEXT("class"), Node->GetClass()->GetName());
                NodeObj->SetStringField(TEXT("title"), Node->GetNodeTitle(ENodeTitleType::FullTitle).ToString());
                NodeArray.Add(MakeShared<FJsonValueObject>(NodeObj));
            }
            FuncObj->SetArrayField(TEXT("graph_nodes"), NodeArray);
        }

        FunctionArray.Add(MakeShared<FJsonValueObject>(FuncObj));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetStringField(TEXT("blueprint_path"), BlueprintPath);

    if (bSpecificFunction)
    {
        ResultObj->SetStringField(TEXT("function_name"), FunctionName);
        if (FunctionArray.Num() == 0)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function not found: %s"), *FunctionName));
        }

        ResultObj->SetObjectField(TEXT("function"), FunctionArray[0]->AsObject());
    }
    else
    {
        ResultObj->SetArrayField(TEXT("functions"), FunctionArray);
        ResultObj->SetNumberField(TEXT("function_count"), FunctionArray.Num());
    }

    ResultObj->SetBoolField(TEXT("success"), true);
    return ResultObj;
}

// =====================================================================
// Phase 1: Blueprint function lifecycle
// =====================================================================

// Shared resolver — supports primitives, custom structs/enums by name or path,
// object/class refs and "[]" array containers. Returns PinCategory == NAME_None
// for unknown types: callers must surface an error, never coerce silently
// (the old silent fall-back-to-String here caused tools to report success while
// leaving variables typed as String).
static FEdGraphPinType ResolvePinTypeFromString(const FString& TypeStr)
{
    return FUnrealMCPCommonUtils::ResolvePinType(TypeStr);
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleCreateBlueprintFunction(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("name"), BlueprintName))
    {
        Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    }
    FString FunctionName;
    Params->TryGetStringField(TEXT("function_name"), FunctionName);

    if (BlueprintName.IsEmpty() || FunctionName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and function_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* FunctionGraph = FBlueprintEditorUtils::CreateNewGraph(
        Blueprint,
        FName(*FunctionName),
        UEdGraph::StaticClass(),
        UEdGraphSchema_K2::StaticClass()
    );

    if (!FunctionGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create function graph"));
    }

    FBlueprintEditorUtils::AddFunctionGraph<UClass>(Blueprint, FunctionGraph, false, nullptr);

    // Add input parameters if provided
    const TArray<TSharedPtr<FJsonValue>>* InputsArray;
    if (Params->TryGetArrayField(TEXT("inputs"), InputsArray))
    {
        for (const auto& InputValue : *InputsArray)
        {
            TSharedPtr<FJsonObject> InputObj = InputValue->AsObject();
            if (!InputObj) continue;

            FString ParamName, ParamType;
            InputObj->TryGetStringField(TEXT("name"), ParamName);
            InputObj->TryGetStringField(TEXT("type"), ParamType);
            if (ParamName.IsEmpty() || ParamType.IsEmpty()) continue;

            FEdGraphPinType PinType = ResolvePinTypeFromString(ParamType);
            if (PinType.PinCategory.IsNone()) continue;

            for (UEdGraphNode* Node : FunctionGraph->Nodes)
            {
                if (Node->GetClass()->GetName().Contains(TEXT("FunctionEntry")))
                {
                    Node->CreatePin(EGPD_Output, PinType, FName(*ParamName));
                    break;
                }
            }
        }
    }

    // Add output parameters if provided
    const TArray<TSharedPtr<FJsonValue>>* OutputsArray;
    if (Params->TryGetArrayField(TEXT("outputs"), OutputsArray))
    {
        for (const auto& OutputValue : *OutputsArray)
        {
            TSharedPtr<FJsonObject> OutputObj = OutputValue->AsObject();
            if (!OutputObj) continue;

            FString ParamName, ParamType;
            OutputObj->TryGetStringField(TEXT("name"), ParamName);
            OutputObj->TryGetStringField(TEXT("type"), ParamType);
            if (ParamName.IsEmpty() || ParamType.IsEmpty()) continue;

            FEdGraphPinType PinType = ResolvePinTypeFromString(ParamType);
            if (PinType.PinCategory.IsNone()) continue;

            for (UEdGraphNode* Node : FunctionGraph->Nodes)
            {
                if (Node->GetClass()->GetName().Contains(TEXT("FunctionResult")))
                {
                    Node->CreatePin(EGPD_Input, PinType, FName(*ParamName));
                    break;
                }
            }
        }
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("function_name"), FunctionName);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleDeleteBlueprintFunction(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, FunctionName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("function_name"), FunctionName);

    if (BlueprintName.IsEmpty() || FunctionName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and function_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* FunctionGraph = nullptr;
    for (UEdGraph* Graph : Blueprint->FunctionGraphs)
    {
        if (Graph && Graph->GetFName() == FName(*FunctionName))
        {
            FunctionGraph = Graph;
            break;
        }
    }

    if (!FunctionGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function '%s' not found"), *FunctionName));
    }

    FBlueprintEditorUtils::RemoveGraph(Blueprint, FunctionGraph);
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("deleted_function"), FunctionName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleRenameBlueprintFunction(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, OldName, NewName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("old_name"), OldName);
    Params->TryGetStringField(TEXT("new_name"), NewName);

    if (BlueprintName.IsEmpty() || OldName.IsEmpty() || NewName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, old_name, and new_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* FunctionGraph = nullptr;
    for (UEdGraph* Graph : Blueprint->FunctionGraphs)
    {
        if (Graph && Graph->GetFName() == FName(*OldName))
        {
            FunctionGraph = Graph;
            break;
        }
    }

    if (!FunctionGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function '%s' not found"), *OldName));
    }

    FBlueprintEditorUtils::RenameGraph(FunctionGraph, NewName);
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("old_name"), OldName);
    ResultObj->SetStringField(TEXT("new_name"), NewName);
    return ResultObj;
}

// =====================================================================
// Phase 1: Blueprint variable metadata
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleSetBlueprintVariableProperties(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, VariableName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("variable_name"), VariableName);

    if (BlueprintName.IsEmpty() || VariableName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and variable_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    FName VarName(*VariableName);
    int32 VarIndex = FBlueprintEditorUtils::FindNewVariableIndex(Blueprint, VarName);
    if (VarIndex == INDEX_NONE)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Variable '%s' not found"), *VariableName));
    }

    FString Category;
    if (Params->TryGetStringField(TEXT("category"), Category) && !Category.IsEmpty())
    {
        FBlueprintEditorUtils::SetBlueprintVariableCategory(Blueprint, VarName, nullptr, FText::FromString(Category));
    }

    FString Tooltip;
    if (Params->TryGetStringField(TEXT("tooltip"), Tooltip) && !Tooltip.IsEmpty())
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr, TEXT("tooltip"), Tooltip);
    }

    bool bValue;
    if (Params->TryGetBoolField(TEXT("is_instance_editable"), bValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            FBlueprintMetadata::MD_Private, bValue ? TEXT("false") : TEXT("true"));
    }

    if (Params->TryGetBoolField(TEXT("is_blueprint_read_only"), bValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("BlueprintReadOnly"), bValue ? TEXT("true") : TEXT("false"));
    }

    if (Params->TryGetBoolField(TEXT("expose_on_spawn"), bValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            FBlueprintMetadata::MD_ExposeOnSpawn, bValue ? TEXT("true") : TEXT("false"));
    }

    if (Params->TryGetBoolField(TEXT("replicated"), bValue))
    {
        if (VarIndex < Blueprint->NewVariables.Num())
        {
            if (bValue)
                Blueprint->NewVariables[VarIndex].PropertyFlags |= CPF_Net;
            else
                Blueprint->NewVariables[VarIndex].PropertyFlags &= ~CPF_Net;
        }
    }

    // Expose to Cinematics (Sequencer)
    if (Params->TryGetBoolField(TEXT("expose_to_cinematics"), bValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("ExposeOnSpawn"), bValue ? TEXT("true") : TEXT("false"));
        // Interp flag
        if (VarIndex < Blueprint->NewVariables.Num())
        {
            if (bValue)
                Blueprint->NewVariables[VarIndex].PropertyFlags |= CPF_Interp;
            else
                Blueprint->NewVariables[VarIndex].PropertyFlags &= ~CPF_Interp;
        }
    }

    // UI slider/clamp metadata
    double NumValue;
    if (Params->TryGetNumberField(TEXT("ui_min"), NumValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("UIMin"), FString::SanitizeFloat(NumValue));
    }
    if (Params->TryGetNumberField(TEXT("ui_max"), NumValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("UIMax"), FString::SanitizeFloat(NumValue));
    }
    if (Params->TryGetNumberField(TEXT("clamp_min"), NumValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("ClampMin"), FString::SanitizeFloat(NumValue));
    }
    if (Params->TryGetNumberField(TEXT("clamp_max"), NumValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("ClampMax"), FString::SanitizeFloat(NumValue));
    }

    // Bitmask metadata
    if (Params->TryGetBoolField(TEXT("bitmask"), bValue))
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("Bitmask"), bValue ? TEXT("true") : TEXT("false"));
    }
    FString BitmaskEnum;
    if (Params->TryGetStringField(TEXT("bitmask_enum"), BitmaskEnum) && !BitmaskEnum.IsEmpty())
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("BitmaskEnum"), BitmaskEnum);
    }

    // Units metadata
    FString Units;
    if (Params->TryGetStringField(TEXT("units"), Units) && !Units.IsEmpty())
    {
        FBlueprintEditorUtils::SetBlueprintVariableMetaData(Blueprint, VarName, nullptr,
            TEXT("Units"), Units);
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("variable"), VariableName);
    return ResultObj;
}

// =====================================================================
// Phase 2: Function parameter management
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAddFunctionParameter(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, FunctionName, ParamName, ParamType, DirectionStr;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("function_name"), FunctionName);
    Params->TryGetStringField(TEXT("param_name"), ParamName);
    Params->TryGetStringField(TEXT("param_type"), ParamType);
    Params->TryGetStringField(TEXT("direction"), DirectionStr);

    if (BlueprintName.IsEmpty() || FunctionName.IsEmpty() || ParamName.IsEmpty() || ParamType.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, function_name, param_name, and param_type are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* FunctionGraph = nullptr;
    for (UEdGraph* Graph : Blueprint->FunctionGraphs)
    {
        if (Graph && Graph->GetFName() == FName(*FunctionName))
        {
            FunctionGraph = Graph;
            break;
        }
    }

    if (!FunctionGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function '%s' not found"), *FunctionName));
    }

    FEdGraphPinType PinType = ResolvePinTypeFromString(ParamType);
    if (PinType.PinCategory.IsNone())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown type: %s"), *ParamType));
    }

    bool bIsOutput = DirectionStr.Equals(TEXT("output"), ESearchCase::IgnoreCase) ||
                     DirectionStr.Equals(TEXT("out"), ESearchCase::IgnoreCase);

    FString TargetNodeType = bIsOutput ? TEXT("FunctionResult") : TEXT("FunctionEntry");
    UEdGraphNode* TargetNode = nullptr;
    for (UEdGraphNode* Node : FunctionGraph->Nodes)
    {
        if (Node->GetClass()->GetName().Contains(*TargetNodeType))
        {
            TargetNode = Node;
            break;
        }
    }

    if (!TargetNode)
    {
        if (bIsOutput)
            return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Function result node not found. Add a return node first."));
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Function entry node not found"));
    }

    EEdGraphPinDirection PinDir = bIsOutput ? EGPD_Input : EGPD_Output;
    TargetNode->CreatePin(PinDir, PinType, FName(*ParamName));
    TargetNode->GetGraph()->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("param_name"), ParamName);
    ResultObj->SetStringField(TEXT("param_type"), ParamType);
    ResultObj->SetStringField(TEXT("direction"), bIsOutput ? TEXT("output") : TEXT("input"));
    ResultObj->SetStringField(TEXT("function"), FunctionName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleRemoveFunctionParameter(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, FunctionName, ParamName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("function_name"), FunctionName);
    Params->TryGetStringField(TEXT("param_name"), ParamName);

    if (BlueprintName.IsEmpty() || FunctionName.IsEmpty() || ParamName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, function_name, and param_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* FunctionGraph = nullptr;
    for (UEdGraph* Graph : Blueprint->FunctionGraphs)
    {
        if (Graph && Graph->GetFName() == FName(*FunctionName))
        {
            FunctionGraph = Graph;
            break;
        }
    }

    if (!FunctionGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function '%s' not found"), *FunctionName));
    }

    bool bFound = false;
    for (UEdGraphNode* Node : FunctionGraph->Nodes)
    {
        FString ClassName = Node->GetClass()->GetName();
        if (ClassName.Contains(TEXT("FunctionEntry")) || ClassName.Contains(TEXT("FunctionResult")))
        {
            UEdGraphPin* PinToRemove = Node->FindPin(FName(*ParamName));
            if (PinToRemove)
            {
                PinToRemove->BreakAllPinLinks();
                Node->RemovePin(PinToRemove);
                bFound = true;
                break;
            }
        }
    }

    if (!bFound)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Parameter '%s' not found in function '%s'"), *ParamName, *FunctionName));
    }

    FunctionGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("removed_param"), ParamName);
    ResultObj->SetStringField(TEXT("function"), FunctionName);
    return ResultObj;
}

// =====================================================================
// Phase 2: Variable lifecycle
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleRenameBlueprintVariable(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, OldName, NewName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("old_name"), OldName);
    Params->TryGetStringField(TEXT("new_name"), NewName);

    if (BlueprintName.IsEmpty() || OldName.IsEmpty() || NewName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, old_name, and new_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    FName OldVarName(*OldName);
    int32 VarIndex = FBlueprintEditorUtils::FindNewVariableIndex(Blueprint, OldVarName);
    if (VarIndex == INDEX_NONE)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Variable '%s' not found"), *OldName));
    }

    FBlueprintEditorUtils::RenameMemberVariable(Blueprint, OldVarName, FName(*NewName));
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("old_name"), OldName);
    ResultObj->SetStringField(TEXT("new_name"), NewName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleChangeBlueprintVariableType(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, VariableName, NewType;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("variable_name"), VariableName);
    Params->TryGetStringField(TEXT("new_type"), NewType);

    if (BlueprintName.IsEmpty() || VariableName.IsEmpty() || NewType.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, variable_name, and new_type are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    FName VarName(*VariableName);
    int32 VarIndex = FBlueprintEditorUtils::FindNewVariableIndex(Blueprint, VarName);
    if (VarIndex == INDEX_NONE)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Variable '%s' not found"), *VariableName));
    }

    FEdGraphPinType PinType = ResolvePinTypeFromString(NewType);
    if (PinType.PinCategory.IsNone())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown type: %s"), *NewType));
    }

    FBlueprintEditorUtils::ChangeMemberVariableType(Blueprint, VarName, PinType);
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("variable"), VariableName);
    ResultObj->SetStringField(TEXT("new_type"), NewType);
    return ResultObj;
}

// =====================================================================
// Phase 2: Interface support
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAddBlueprintInterface(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, InterfaceName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("interface_name"), InterfaceName);

    if (BlueprintName.IsEmpty() || InterfaceName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and interface_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    // Find the interface class
    UClass* InterfaceClass = FindObject<UClass>(nullptr, *InterfaceName);
    if (!InterfaceClass)
    {
        FString InterfacePath = FString::Printf(TEXT("/Script/Engine.%s"), *InterfaceName);
        InterfaceClass = FindObject<UClass>(nullptr, *InterfacePath);
    }
    if (!InterfaceClass)
    {
        FString WithPrefix = InterfaceName.StartsWith(TEXT("U")) ? InterfaceName : FString::Printf(TEXT("U%s"), *InterfaceName);
        InterfaceClass = FindFirstObject<UClass>(*WithPrefix, EFindFirstObjectOptions::ExactClass);
    }

    if (!InterfaceClass || !InterfaceClass->IsChildOf(UInterface::StaticClass()))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Interface '%s' not found or not a valid interface class"), *InterfaceName));
    }

    // Check if already implemented
    for (const FBPInterfaceDescription& Desc : Blueprint->ImplementedInterfaces)
    {
        if (Desc.Interface == InterfaceClass)
        {
            TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
            ResultObj->SetBoolField(TEXT("success"), true);
            ResultObj->SetStringField(TEXT("message"), TEXT("Interface already implemented"));
            ResultObj->SetStringField(TEXT("interface"), InterfaceName);
            return ResultObj;
        }
    }

    FBlueprintEditorUtils::ImplementNewInterface(Blueprint, FName(*InterfaceClass->GetPathName()));
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("interface"), InterfaceName);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleRemoveBlueprintInterface(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, InterfaceName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("interface_name"), InterfaceName);

    if (BlueprintName.IsEmpty() || InterfaceName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and interface_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UClass* InterfaceClass = nullptr;
    for (const FBPInterfaceDescription& Desc : Blueprint->ImplementedInterfaces)
    {
        if (Desc.Interface && Desc.Interface->GetName().Contains(InterfaceName))
        {
            InterfaceClass = Desc.Interface;
            break;
        }
    }

    if (!InterfaceClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Interface '%s' not implemented by this Blueprint"), *InterfaceName));
    }

    FBlueprintEditorUtils::RemoveInterface(Blueprint, FName(*InterfaceClass->GetPathName()));
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("removed_interface"), InterfaceName);
    return ResultObj;
}

// =====================================================================
// Phase 2: Variable default values and event dispatchers
// =====================================================================

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleSetBlueprintVariableDefaultValue(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, VariableName, DefaultValue;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("variable_name"), VariableName);
    // Accept any JSON scalar for default_value (number/bool/string) — clients
    // naturally send 20 rather than "20" for int variables.
    if (const TSharedPtr<FJsonValue> RawDefault = Params->TryGetField(TEXT("default_value")))
    {
        if (!RawDefault->TryGetString(DefaultValue))
        {
            switch (RawDefault->Type)
            {
            case EJson::Number:
            {
                const double Num = RawDefault->AsNumber();
                DefaultValue = (FMath::FloorToDouble(Num) == Num)
                    ? FString::Printf(TEXT("%lld"), static_cast<int64>(Num))
                    : FString::SanitizeFloat(Num);
                break;
            }
            case EJson::Boolean:
                DefaultValue = RawDefault->AsBool() ? TEXT("true") : TEXT("false");
                break;
            default:
                break;
            }
        }
    }

    if (BlueprintName.IsEmpty() || VariableName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and variable_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    FName VarName(*VariableName);
    int32 VarIndex = FBlueprintEditorUtils::FindNewVariableIndex(Blueprint, VarName);
    if (VarIndex == INDEX_NONE)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Variable '%s' not found"), *VariableName));
    }

    // Compile once so the CDO reflects the current variable list
    FKismetEditorUtilities::CompileBlueprint(Blueprint);

    UClass* GeneratedClass = Blueprint->GeneratedClass;
    if (!GeneratedClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint has no generated class"));
    }

    UObject* CDO = GeneratedClass->GetDefaultObject();
    if (!CDO)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint has no class default object"));
    }

    FProperty* Property = FindFProperty<FProperty>(GeneratedClass, VarName);
    if (!Property)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Property '%s' not found on generated class"), *VariableName));
    }

    void* ValuePtr = Property->ContainerPtrToValuePtr<void>(CDO);
    const TCHAR* ImportResult = Property->ImportText_Direct(*DefaultValue, ValuePtr, CDO, PPF_None);
    if (!ImportResult)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Failed to parse default_value '%s' for variable '%s'"), *DefaultValue, *VariableName));
    }

    // Mirror the parsed default on the Blueprint's stored DefaultValue string
    if (VarIndex < Blueprint->NewVariables.Num())
    {
        Blueprint->NewVariables[VarIndex].DefaultValue = DefaultValue;
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("variable"), VariableName);
    ResultObj->SetStringField(TEXT("default_value"), DefaultValue);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleCreateEventDispatcher(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, DispatcherName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("dispatcher_name"), DispatcherName);

    if (BlueprintName.IsEmpty() || DispatcherName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and dispatcher_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    // Reject duplicates
    for (UEdGraph* ExistingGraph : Blueprint->DelegateSignatureGraphs)
    {
        if (ExistingGraph && ExistingGraph->GetFName() == FName(*DispatcherName))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Event dispatcher '%s' already exists"), *DispatcherName));
        }
    }

    const FName DispatcherFName(*DispatcherName);

    // A dispatcher is a member variable of multicast-delegate type backed by a
    // delegate signature graph. Without the member variable, compiling never
    // generates the FMulticastDelegateProperty and Broadcast/Bind nodes can't
    // resolve the dispatcher. (Mirrors FBlueprintEditor::AddNewDelegate.)
    FEdGraphPinType DelegateType;
    DelegateType.PinCategory = UEdGraphSchema_K2::PC_MCDelegate;
    if (!FBlueprintEditorUtils::AddMemberVariable(Blueprint, DispatcherFName, DelegateType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Failed to add dispatcher variable '%s' (name may already be in use)"), *DispatcherName));
    }

    UEdGraph* NewGraph = FBlueprintEditorUtils::CreateNewGraph(
        Blueprint,
        DispatcherFName,
        UEdGraph::StaticClass(),
        UEdGraphSchema_K2::StaticClass()
    );

    if (!NewGraph)
    {
        FBlueprintEditorUtils::RemoveMemberVariable(Blueprint, DispatcherFName);
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create dispatcher graph"));
    }

    NewGraph->bEditable = false;

    const UEdGraphSchema_K2* K2Schema = GetDefault<UEdGraphSchema_K2>();
    K2Schema->CreateDefaultNodesForGraph(*NewGraph);
    K2Schema->CreateFunctionGraphTerminators(*NewGraph, (UClass*)nullptr);
    K2Schema->AddExtraFunctionFlags(NewGraph, (FUNC_BlueprintCallable | FUNC_BlueprintEvent | FUNC_Public));
    K2Schema->MarkFunctionEntryAsEditable(NewGraph, true);

    Blueprint->DelegateSignatureGraphs.Add(NewGraph);

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("dispatcher"), DispatcherName);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAddBlueprintLocalVariable(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, FunctionName, VariableName, VariableType;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("function_name"), FunctionName);
    Params->TryGetStringField(TEXT("variable_name"), VariableName);
    Params->TryGetStringField(TEXT("variable_type"), VariableType);

    if (BlueprintName.IsEmpty() || FunctionName.IsEmpty() || VariableName.IsEmpty() || VariableType.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, function_name, variable_name, and variable_type are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* FunctionGraph = nullptr;
    for (UEdGraph* Graph : Blueprint->FunctionGraphs)
    {
        if (Graph && Graph->GetFName() == FName(*FunctionName))
        {
            FunctionGraph = Graph;
            break;
        }
    }
    if (!FunctionGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function graph '%s' not found"), *FunctionName));
    }

    FEdGraphPinType PinType;
    PinType.PinCategory = UEdGraphSchema_K2::PC_Boolean;
    const FString LowerType = VariableType.ToLower();
    if (LowerType == TEXT("bool") || LowerType == TEXT("boolean"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Boolean;
    }
    else if (LowerType == TEXT("int") || LowerType == TEXT("integer"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Int;
    }
    else if (LowerType == TEXT("float") || LowerType == TEXT("double"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Real;
        PinType.PinSubCategory = UEdGraphSchema_K2::PC_Double;
    }
    else if (LowerType == TEXT("string"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_String;
    }
    else if (LowerType == TEXT("name"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Name;
    }
    else if (LowerType == TEXT("text"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Text;
    }
    else if (LowerType == TEXT("vector"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FVector>::Get();
    }
    else if (LowerType == TEXT("rotator"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FRotator>::Get();
    }
    else if (LowerType == TEXT("transform"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FTransform>::Get();
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unsupported variable_type '%s'"), *VariableType));
    }

    const bool bAdded = FBlueprintEditorUtils::AddLocalVariable(Blueprint, FunctionGraph, FName(*VariableName), PinType, TEXT(""));
    if (!bAdded)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add local variable"));
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("variable"), VariableName);
    ResultObj->SetStringField(TEXT("type"), VariableType);
    ResultObj->SetStringField(TEXT("function"), FunctionName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleCreateBlueprintMacro(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, MacroName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }
    if (!Params->TryGetStringField(TEXT("macro_name"), MacroName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'macro_name' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    // Reject duplicates
    for (UEdGraph* ExistingGraph : Blueprint->MacroGraphs)
    {
        if (ExistingGraph && ExistingGraph->GetFName() == FName(*MacroName))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Macro '%s' already exists"), *MacroName));
        }
    }

    UEdGraph* NewGraph = FBlueprintEditorUtils::CreateNewGraph(
        Blueprint,
        FName(*MacroName),
        UEdGraph::StaticClass(),
        UEdGraphSchema_K2::StaticClass()
    );
    if (!NewGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create macro graph"));
    }

    FBlueprintEditorUtils::AddMacroGraph(Blueprint, NewGraph, /*bIsUserCreated*/ true, nullptr);
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("macro"), MacroName);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAddFunctionReturnValue(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, FunctionName, ParamName, ParamType;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("function_name"), FunctionName);
    Params->TryGetStringField(TEXT("param_name"), ParamName);
    Params->TryGetStringField(TEXT("param_type"), ParamType);

    if (BlueprintName.IsEmpty() || FunctionName.IsEmpty() || ParamName.IsEmpty() || ParamType.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, function_name, param_name, param_type are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* FunctionGraph = nullptr;
    for (UEdGraph* Graph : Blueprint->FunctionGraphs)
    {
        if (Graph && Graph->GetFName() == FName(*FunctionName))
        {
            FunctionGraph = Graph;
            break;
        }
    }
    if (!FunctionGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function '%s' not found"), *FunctionName));
    }

    // Find or create the FunctionResult node
    UK2Node_FunctionResult* ResultNode = nullptr;
    for (UEdGraphNode* Node : FunctionGraph->Nodes)
    {
        if (UK2Node_FunctionResult* R = Cast<UK2Node_FunctionResult>(Node))
        {
            ResultNode = R;
            break;
        }
    }

    if (!ResultNode)
    {
        // Locate entry to position the result node after it
        UK2Node_FunctionEntry* EntryNode = nullptr;
        for (UEdGraphNode* Node : FunctionGraph->Nodes)
        {
            if (UK2Node_FunctionEntry* E = Cast<UK2Node_FunctionEntry>(Node))
            {
                EntryNode = E;
                break;
            }
        }

        ResultNode = NewObject<UK2Node_FunctionResult>(FunctionGraph);
        FunctionGraph->AddNode(ResultNode, /*bFromUI*/ false, /*bSelectNewNode*/ false);
        ResultNode->CreateNewGuid();
        ResultNode->PostPlacedNewNode();
        ResultNode->AllocateDefaultPins();
        ResultNode->NodePosX = EntryNode ? EntryNode->NodePosX + 400 : 0;
        ResultNode->NodePosY = EntryNode ? EntryNode->NodePosY : 0;
    }

    FEdGraphPinType PinType;
    const FString LowerType = ParamType.ToLower();
    if (LowerType == TEXT("bool") || LowerType == TEXT("boolean"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Boolean;
    }
    else if (LowerType == TEXT("int") || LowerType == TEXT("integer"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Int;
    }
    else if (LowerType == TEXT("float") || LowerType == TEXT("double"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Real;
        PinType.PinSubCategory = UEdGraphSchema_K2::PC_Double;
    }
    else if (LowerType == TEXT("string"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_String;
    }
    else if (LowerType == TEXT("name"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Name;
    }
    else if (LowerType == TEXT("text"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Text;
    }
    else if (LowerType == TEXT("vector"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FVector>::Get();
    }
    else if (LowerType == TEXT("rotator"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FRotator>::Get();
    }
    else if (LowerType == TEXT("transform"))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FTransform>::Get();
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unsupported param_type '%s'"), *ParamType));
    }

    ResultNode->CreateUserDefinedPin(FName(*ParamName), PinType, EGPD_Input);
    ResultNode->ReconstructNode();
    FunctionGraph->NotifyGraphChanged();
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("return_param"), ParamName);
    ResultObj->SetStringField(TEXT("return_type"), ParamType);
    ResultObj->SetStringField(TEXT("function"), FunctionName);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleListBlueprintGraphs(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    auto SerializeGraphs = [](const TArray<UEdGraph*>& Graphs, const FString& Category) -> TArray<TSharedPtr<FJsonValue>>
    {
        TArray<TSharedPtr<FJsonValue>> Out;
        for (UEdGraph* Graph : Graphs)
        {
            if (!Graph) continue;
            TSharedPtr<FJsonObject> Obj = MakeShared<FJsonObject>();
            Obj->SetStringField(TEXT("name"), Graph->GetName());
            Obj->SetStringField(TEXT("category"), Category);
            Obj->SetNumberField(TEXT("node_count"), Graph->Nodes.Num());
            Out.Add(MakeShared<FJsonValueObject>(Obj));
        }
        return Out;
    };

    TArray<TSharedPtr<FJsonValue>> AllGraphs;
    AllGraphs.Append(SerializeGraphs(Blueprint->UbergraphPages, TEXT("ubergraph")));
    AllGraphs.Append(SerializeGraphs(Blueprint->FunctionGraphs, TEXT("function")));
    AllGraphs.Append(SerializeGraphs(Blueprint->MacroGraphs, TEXT("macro")));
    AllGraphs.Append(SerializeGraphs(Blueprint->DelegateSignatureGraphs, TEXT("dispatcher")));
    AllGraphs.Append(SerializeGraphs(Blueprint->IntermediateGeneratedGraphs, TEXT("intermediate")));

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    ResultObj->SetArrayField(TEXT("graphs"), AllGraphs);
    ResultObj->SetNumberField(TEXT("count"), AllGraphs.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleImplementInterfaceFunction(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, InterfaceName, FunctionName;
    Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName);
    Params->TryGetStringField(TEXT("interface_name"), InterfaceName);
    Params->TryGetStringField(TEXT("function_name"), FunctionName);

    if (BlueprintName.IsEmpty() || InterfaceName.IsEmpty() || FunctionName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, interface_name and function_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    // Find the interface in the blueprint's implemented interfaces
    UClass* InterfaceClass = nullptr;
    for (const FBPInterfaceDescription& Desc : Blueprint->ImplementedInterfaces)
    {
        if (Desc.Interface && (Desc.Interface->GetName() == InterfaceName || Desc.Interface->GetName().Contains(InterfaceName)))
        {
            InterfaceClass = Desc.Interface;
            break;
        }
    }

    if (!InterfaceClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Interface '%s' is not implemented by blueprint '%s'"), *InterfaceName, *BlueprintName));
    }

    // Find the function in the interface class
    UFunction* InterfaceFunction = InterfaceClass->FindFunctionByName(FName(*FunctionName));
    if (!InterfaceFunction)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Function '%s' not found on interface '%s'"), *FunctionName, *InterfaceName));
    }

    // Check if graph already exists
    for (UEdGraph* Graph : Blueprint->FunctionGraphs)
    {
        if (Graph && Graph->GetFName() == FName(*FunctionName))
        {
            TSharedPtr<FJsonObject> Existing = MakeShareable(new FJsonObject);
            Existing->SetBoolField(TEXT("success"), true);
            Existing->SetStringField(TEXT("message"), TEXT("Function graph already exists"));
            Existing->SetStringField(TEXT("function"), FunctionName);
            return Existing;
        }
    }

    // Create new graph and add as function graph with interface signature
    UEdGraph* NewGraph = FBlueprintEditorUtils::CreateNewGraph(
        Blueprint,
        FName(*FunctionName),
        UEdGraph::StaticClass(),
        UEdGraphSchema_K2::StaticClass());

    FBlueprintEditorUtils::AddFunctionGraph<UClass>(Blueprint, NewGraph, /*bIsUserCreated*/ false, InterfaceClass);
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    ResultObj->SetStringField(TEXT("interface"), InterfaceName);
    ResultObj->SetStringField(TEXT("function"), FunctionName);
    return ResultObj;
}

// Shared helper lives in UnrealMCPBlueprintNodeCommands.cpp
static FEdGraphPinType BuildMacroPinType(const FString& TypeStr)
{
    FEdGraphPinType PinType;
    if (TypeStr.Equals(TEXT("bool"), ESearchCase::IgnoreCase) || TypeStr.Equals(TEXT("boolean"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Boolean;
    else if (TypeStr.Equals(TEXT("int"), ESearchCase::IgnoreCase) || TypeStr.Equals(TEXT("integer"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Int;
    else if (TypeStr.Equals(TEXT("float"), ESearchCase::IgnoreCase) || TypeStr.Equals(TEXT("double"), ESearchCase::IgnoreCase))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Real;
        PinType.PinSubCategory = UEdGraphSchema_K2::PC_Double;
    }
    else if (TypeStr.Equals(TEXT("string"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_String;
    else if (TypeStr.Equals(TEXT("name"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Name;
    else if (TypeStr.Equals(TEXT("text"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Text;
    else if (TypeStr.Equals(TEXT("vector"), ESearchCase::IgnoreCase))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FVector>::Get();
    }
    else if (TypeStr.Equals(TEXT("rotator"), ESearchCase::IgnoreCase))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FRotator>::Get();
    }
    else if (TypeStr.Equals(TEXT("transform"), ESearchCase::IgnoreCase))
    {
        PinType.PinCategory = UEdGraphSchema_K2::PC_Struct;
        PinType.PinSubCategoryObject = TBaseStructure<FTransform>::Get();
    }
    else if (TypeStr.Equals(TEXT("exec"), ESearchCase::IgnoreCase))
        PinType.PinCategory = UEdGraphSchema_K2::PC_Exec;
    else
        PinType.PinCategory = UEdGraphSchema_K2::PC_String;
    return PinType;
}

static UEdGraph* FindMacroGraph(UBlueprint* Blueprint, const FString& MacroName)
{
    if (!Blueprint) return nullptr;
    for (UEdGraph* Graph : Blueprint->MacroGraphs)
    {
        if (Graph && Graph->GetFName() == FName(*MacroName))
        {
            return Graph;
        }
    }
    return nullptr;
}

// Entry tunnel: acts as source (outputs data into the macro body). bCanHaveOutputs=true, bCanHaveInputs=false.
// Exit tunnel: acts as sink (inputs data from the macro body). bCanHaveInputs=true, bCanHaveOutputs=false.
static UK2Node_Tunnel* FindMacroTunnel(UEdGraph* MacroGraph, bool bEntry)
{
    if (!MacroGraph) return nullptr;
    for (UEdGraphNode* Node : MacroGraph->Nodes)
    {
        if (UK2Node_Tunnel* Tunnel = Cast<UK2Node_Tunnel>(Node))
        {
            if (bEntry && Tunnel->bCanHaveOutputs && !Tunnel->bCanHaveInputs)
            {
                return Tunnel;
            }
            if (!bEntry && Tunnel->bCanHaveInputs && !Tunnel->bCanHaveOutputs)
            {
                return Tunnel;
            }
        }
    }
    return nullptr;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAddMacroInput(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, MacroName, PinName, PinType;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName) ||
        !Params->TryGetStringField(TEXT("macro_name"), MacroName) ||
        !Params->TryGetStringField(TEXT("pin_name"), PinName) ||
        !Params->TryGetStringField(TEXT("pin_type"), PinType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, macro_name, pin_name, pin_type are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* MacroGraph = FindMacroGraph(Blueprint, MacroName);
    if (!MacroGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Macro '%s' not found"), *MacroName));
    }

    UK2Node_Tunnel* EntryTunnel = FindMacroTunnel(MacroGraph, true);
    if (!EntryTunnel)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Macro entry tunnel node not found"));
    }

    const FEdGraphPinType NewPinType = BuildMacroPinType(PinType);
    // Macro INPUT = user pin on the entry tunnel, direction=Output (data flows OUT of entry into the body)
    UEdGraphPin* NewPin = EntryTunnel->CreateUserDefinedPin(FName(*PinName), NewPinType, EGPD_Output);
    if (!NewPin)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add macro input pin"));
    }

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("macro"), MacroName);
    ResultObj->SetStringField(TEXT("pin_name"), PinName);
    ResultObj->SetStringField(TEXT("pin_type"), PinType);
    ResultObj->SetStringField(TEXT("direction"), TEXT("input"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAddMacroOutput(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, MacroName, PinName, PinType;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName) ||
        !Params->TryGetStringField(TEXT("macro_name"), MacroName) ||
        !Params->TryGetStringField(TEXT("pin_name"), PinName) ||
        !Params->TryGetStringField(TEXT("pin_type"), PinType))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name, macro_name, pin_name, pin_type are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* MacroGraph = FindMacroGraph(Blueprint, MacroName);
    if (!MacroGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Macro '%s' not found"), *MacroName));
    }

    UK2Node_Tunnel* ExitTunnel = FindMacroTunnel(MacroGraph, false);
    if (!ExitTunnel)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Macro exit tunnel node not found"));
    }

    const FEdGraphPinType NewPinType = BuildMacroPinType(PinType);
    // Macro OUTPUT = user pin on the exit tunnel, direction=Input (data flows IN to exit from body)
    UEdGraphPin* NewPin = ExitTunnel->CreateUserDefinedPin(FName(*PinName), NewPinType, EGPD_Input);
    if (!NewPin)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to add macro output pin"));
    }

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("macro"), MacroName);
    ResultObj->SetStringField(TEXT("pin_name"), PinName);
    ResultObj->SetStringField(TEXT("pin_type"), PinType);
    ResultObj->SetStringField(TEXT("direction"), TEXT("output"));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleInspectMacroGraph(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, MacroName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName) ||
        !Params->TryGetStringField(TEXT("macro_name"), MacroName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and macro_name are required"));
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UEdGraph* MacroGraph = FindMacroGraph(Blueprint, MacroName);
    if (!MacroGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Macro '%s' not found"), *MacroName));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    ResultObj->SetStringField(TEXT("macro"), MacroName);

    auto PinToJson = [](const UEdGraphPin* Pin) -> TSharedPtr<FJsonObject>
    {
        TSharedPtr<FJsonObject> Obj = MakeShareable(new FJsonObject);
        Obj->SetStringField(TEXT("name"), Pin->PinName.ToString());
        Obj->SetStringField(TEXT("category"), Pin->PinType.PinCategory.ToString());
        if (Pin->PinType.PinSubCategoryObject.IsValid())
        {
            Obj->SetStringField(TEXT("sub_category_object"), Pin->PinType.PinSubCategoryObject->GetName());
        }
        return Obj;
    };

    UK2Node_Tunnel* EntryTunnel = FindMacroTunnel(MacroGraph, true);
    UK2Node_Tunnel* ExitTunnel = FindMacroTunnel(MacroGraph, false);

    TArray<TSharedPtr<FJsonValue>> InputsArr;
    if (EntryTunnel)
    {
        for (UEdGraphPin* Pin : EntryTunnel->Pins)
        {
            if (Pin && Pin->Direction == EGPD_Output && Pin->PinName != UEdGraphSchema_K2::PN_Then)
            {
                InputsArr.Add(MakeShareable(new FJsonValueObject(PinToJson(Pin))));
            }
        }
    }
    TArray<TSharedPtr<FJsonValue>> OutputsArr;
    if (ExitTunnel)
    {
        for (UEdGraphPin* Pin : ExitTunnel->Pins)
        {
            if (Pin && Pin->Direction == EGPD_Input && Pin->PinName != UEdGraphSchema_K2::PN_Execute)
            {
                OutputsArr.Add(MakeShareable(new FJsonValueObject(PinToJson(Pin))));
            }
        }
    }

    ResultObj->SetArrayField(TEXT("inputs"), InputsArr);
    ResultObj->SetArrayField(TEXT("outputs"), OutputsArr);
    ResultObj->SetNumberField(TEXT("node_count"), MacroGraph->Nodes.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleAddDispatcherNode(const TSharedPtr<FJsonObject>& Params)
{
    FString BlueprintName, DispatcherName, NodeType;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName) ||
        !Params->TryGetStringField(TEXT("dispatcher_name"), DispatcherName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("blueprint_name and dispatcher_name are required"));
    }

    // node_type: "call" (Broadcast), "bind" (AddDelegate), or "unbind" (RemoveDelegate). Default: call.
    if (!Params->TryGetStringField(TEXT("node_type"), NodeType) || NodeType.IsEmpty())
    {
        NodeType = TEXT("call");
    }
    NodeType = NodeType.ToLower();

    float NodeX = 0.0f, NodeY = 0.0f;
    {
        double TmpX = 0.0, TmpY = 0.0;
        if (Params->TryGetNumberField(TEXT("node_x"), TmpX)) NodeX = static_cast<float>(TmpX);
        if (Params->TryGetNumberField(TEXT("node_y"), TmpY)) NodeY = static_cast<float>(TmpY);
    }

    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint '%s' not found"), *BlueprintName));
    }

    UClass* BlueprintClass = Blueprint->GeneratedClass;
    if (!BlueprintClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Blueprint has no generated class; compile it first"));
    }

    // Find the multicast delegate property that backs the dispatcher.
    FMulticastDelegateProperty* DelegateProp = FindFProperty<FMulticastDelegateProperty>(BlueprintClass, FName(*DispatcherName));
    if (!DelegateProp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Event dispatcher '%s' not found on blueprint '%s'"), *DispatcherName, *BlueprintName));
    }

    UEdGraph* EventGraph = FUnrealMCPCommonUtils::FindOrCreateEventGraph(Blueprint);
    if (!EventGraph)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Could not find or create the event graph"));
    }

    UK2Node_BaseMCDelegate* DelegateNode = nullptr;
    if (NodeType == TEXT("bind") || NodeType == TEXT("add"))
    {
        DelegateNode = NewObject<UK2Node_AddDelegate>(EventGraph);
    }
    else if (NodeType == TEXT("unbind") || NodeType == TEXT("remove"))
    {
        DelegateNode = NewObject<UK2Node_RemoveDelegate>(EventGraph);
    }
    else if (NodeType == TEXT("call") || NodeType == TEXT("broadcast"))
    {
        DelegateNode = NewObject<UK2Node_CallDelegate>(EventGraph);
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Invalid node_type '%s' (expected call, bind, or unbind)"), *NodeType));
    }

    if (!DelegateNode)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to allocate dispatcher node"));
    }

    DelegateNode->SetFromProperty(DelegateProp, true, BlueprintClass);
    DelegateNode->NodePosX = NodeX;
    DelegateNode->NodePosY = NodeY;
    EventGraph->AddNode(DelegateNode, true);
    DelegateNode->CreateNewGuid();
    DelegateNode->PostPlacedNewNode();
    DelegateNode->AllocateDefaultPins();

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    ResultObj->SetStringField(TEXT("dispatcher"), DispatcherName);
    ResultObj->SetStringField(TEXT("node_type"), NodeType);
    ResultObj->SetStringField(TEXT("node_id"), DelegateNode->NodeGuid.ToString());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPBlueprintCommands::HandleReparentBlueprint(const TSharedPtr<FJsonObject>& Params)
{
    // Required: blueprint_name
    FString BlueprintName;
    if (!Params->TryGetStringField(TEXT("blueprint_name"), BlueprintName))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'blueprint_name' parameter"));
    }

    // Required: new_parent_class (class name, /Script path, or Blueprint generated class path)
    FString NewParentClassName;
    if (!Params->TryGetStringField(TEXT("new_parent_class"), NewParentClassName) || NewParentClassName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Missing 'new_parent_class' parameter"));
    }

    // Resolve the Blueprint to reparent.
    UBlueprint* Blueprint = FUnrealMCPCommonUtils::FindBlueprint(BlueprintName);
    if (!Blueprint)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Blueprint not found: %s"), *BlueprintName));
    }

    // Resolve the new parent class via the shared helper (handles short names,
    // /Script paths, and Blueprint generated-class paths).
    UClass* NewParentClass = FUnrealMCPCommonUtils::ResolveClassFromPath(NewParentClassName);
    if (!NewParentClass)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Could not resolve new parent class: %s"), *NewParentClassName));
    }

    // Guard against invalid reparents.
    if (NewParentClass->HasAnyClassFlags(CLASS_Deprecated | CLASS_NewerVersionExists))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("New parent class is not usable as a parent: %s"), *NewParentClassName));
    }

    // The generated class of this Blueprint cannot be its own parent (self / circular).
    UClass* GeneratedClass = Blueprint->GeneratedClass;
    if (NewParentClass == GeneratedClass ||
        (GeneratedClass && NewParentClass->IsChildOf(GeneratedClass)))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(
            FString::Printf(TEXT("Cannot reparent '%s' to '%s': would create a circular hierarchy"),
                *BlueprintName, *NewParentClassName));
    }

    UClass* OldParentClass = Blueprint->ParentClass;
    const FString OldParentName = OldParentClass ? OldParentClass->GetPathName() : TEXT("");

    if (OldParentClass == NewParentClass)
    {
        // Nothing to do; report the no-op explicitly.
        TSharedPtr<FJsonObject> NoOpObj = MakeShared<FJsonObject>();
        NoOpObj->SetBoolField(TEXT("success"), true);
        NoOpObj->SetStringField(TEXT("blueprint"), BlueprintName);
        NoOpObj->SetStringField(TEXT("old_parent"), OldParentName);
        NoOpObj->SetStringField(TEXT("new_parent"), NewParentClass->GetPathName());
        NoOpObj->SetBoolField(TEXT("reparented"), false);
        NoOpObj->SetStringField(TEXT("message"), TEXT("Blueprint already has the requested parent class"));
        return NoOpObj;
    }

    // Perform the manual reparent: set the parent, refresh nodes, mark structural change,
    // then recompile. There is no exported FBlueprintEditorUtils::ReparentBlueprint in
    // UE 5.5 (only the interactive OpenReparentBlueprintMenu), so this mirrors what the
    // editor does internally.
    Blueprint->Modify();
    Blueprint->ParentClass = NewParentClass;

    FBlueprintEditorUtils::RefreshAllNodes(Blueprint);
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);

    FKismetEditorUtilities::CompileBlueprint(Blueprint);

    // Persist the change to disk (best-effort; do not fail the command on save errors).
    const bool bSaved = UEditorAssetLibrary::SaveLoadedAsset(Blueprint, false);

    TSharedPtr<FJsonObject> ResultObj = MakeShared<FJsonObject>();
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("blueprint"), BlueprintName);
    ResultObj->SetStringField(TEXT("old_parent"), OldParentName);
    ResultObj->SetStringField(TEXT("new_parent"), NewParentClass->GetPathName());
    ResultObj->SetBoolField(TEXT("reparented"), true);
    ResultObj->SetBoolField(TEXT("saved"), bSaved);
    return ResultObj;
}
