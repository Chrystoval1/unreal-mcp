#include "Commands/UnrealMCPWorldCommands.h"
#include "Commands/UnrealMCPCommonUtils.h"

#include "Editor.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Components/SceneComponent.h"
#include "Components/SplineComponent.h"
#include "UObject/Package.h"

// Landscape
#include "Landscape.h"
#include "LandscapeProxy.h"
#include "LandscapeInfo.h"
#include "LandscapeEdit.h"                 // FHeightmapAccessor / FAlphamapAccessor
#include "LandscapeLayerInfoObject.h"      // ULandscapeLayerInfoObject
#include "LandscapeEditLayer.h"            // ULandscapeEditLayerBase::GetGuid (UE5.7 edit-layer API)
#include "UnrealMCPCompat.h"               // UE_MCP_VERSION_AT_LEAST
#include "Materials/MaterialInterface.h"

// Foliage
#include "InstancedFoliageActor.h"
#include "InstancedFoliage.h"
#include "FoliageType.h"
#include "FoliageType_InstancedStaticMesh.h"
#include "Engine/StaticMesh.h"
#include "AssetRegistry/AssetRegistryModule.h"

// Data Layers
#include "DataLayer/DataLayerEditorSubsystem.h"
#include "WorldPartition/DataLayer/DataLayerManager.h"
#include "WorldPartition/DataLayer/DataLayerInstance.h"
#include "WorldPartition/DataLayer/DataLayerAsset.h"
#include "WorldPartition/DataLayer/DataLayerType.h"
#include "WorldPartition/WorldPartition.h"
#include "EditorAssetLibrary.h"

namespace
{
    // Resolve the active editor world (guarded).
    UWorld* GetEditorWorld()
    {
        return GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    }

    // Find a placed actor in the editor world by label or internal name.
    AActor* FindActorByLabelOrName(UWorld* World, const FString& ActorName)
    {
        if (!World)
        {
            return nullptr;
        }
        for (TActorIterator<AActor> It(World); It; ++It)
        {
            if (It->GetActorLabel() == ActorName || It->GetName() == ActorName)
            {
                return *It;
            }
        }
        return nullptr;
    }

    // Read a [X, Y, Z] vector from a JSON field (returns Default if absent/short).
    FVector ReadVector(const TSharedPtr<FJsonObject>& Params, const FString& Field, const FVector& Default)
    {
        const TArray<TSharedPtr<FJsonValue>>* Arr = nullptr;
        if (Params->TryGetArrayField(Field, Arr) && Arr && Arr->Num() >= 3)
        {
            return FVector(
                (*Arr)[0]->AsNumber(),
                (*Arr)[1]->AsNumber(),
                (*Arr)[2]->AsNumber());
        }
        return Default;
    }

    // Read a [Pitch, Yaw, Roll] rotator from a JSON field.
    FRotator ReadRotator(const TSharedPtr<FJsonObject>& Params, const FString& Field, const FRotator& Default)
    {
        const TArray<TSharedPtr<FJsonValue>>* Arr = nullptr;
        if (Params->TryGetArrayField(Field, Arr) && Arr && Arr->Num() >= 3)
        {
            return FRotator(
                (*Arr)[0]->AsNumber(),
                (*Arr)[1]->AsNumber(),
                (*Arr)[2]->AsNumber());
        }
        return Default;
    }

    TSharedPtr<FJsonObject> VectorToJson(const FVector& V)
    {
        TSharedPtr<FJsonObject> Obj = MakeShareable(new FJsonObject);
        Obj->SetNumberField(TEXT("x"), V.X);
        Obj->SetNumberField(TEXT("y"), V.Y);
        Obj->SetNumberField(TEXT("z"), V.Z);
        return Obj;
    }

    // Read an integer field from a JSON object, returning Default if absent.
    int32 ReadIntField(const TSharedPtr<FJsonObject>& Obj, const FString& Field, int32 Default)
    {
        double Tmp = 0.0;
        if (Obj.IsValid() && Obj->TryGetNumberField(Field, Tmp))
        {
            return FMath::RoundToInt(Tmp);
        }
        return Default;
    }

    // Parse a rectangular region {min_x,min_y,max_x,max_y} from a "region" sub-object,
    // clamped to the inclusive landscape extent [ExtentMinX..ExtentMaxX] x [ExtentMinY..ExtentMaxY].
    // Returns false (with an error message) when the region is missing or empty after clamping.
    bool ParseRegion(
        const TSharedPtr<FJsonObject>& Params,
        int32 ExtentMinX, int32 ExtentMinY, int32 ExtentMaxX, int32 ExtentMaxY,
        int32& OutMinX, int32& OutMinY, int32& OutMaxX, int32& OutMaxY,
        FString& OutError)
    {
        const TSharedPtr<FJsonObject>* RegionObj = nullptr;
        if (!Params->TryGetObjectField(TEXT("region"), RegionObj) || !RegionObj || !RegionObj->IsValid())
        {
            OutError = TEXT("region object {min_x,min_y,max_x,max_y} is required");
            return false;
        }

        int32 MinX = ReadIntField(*RegionObj, TEXT("min_x"), ExtentMinX);
        int32 MinY = ReadIntField(*RegionObj, TEXT("min_y"), ExtentMinY);
        int32 MaxX = ReadIntField(*RegionObj, TEXT("max_x"), ExtentMaxX);
        int32 MaxY = ReadIntField(*RegionObj, TEXT("max_y"), ExtentMaxY);

        // Normalize ordering.
        if (MinX > MaxX) { Swap(MinX, MaxX); }
        if (MinY > MaxY) { Swap(MinY, MaxY); }

        // Clamp to the landscape extent (inclusive).
        MinX = FMath::Clamp(MinX, ExtentMinX, ExtentMaxX);
        MaxX = FMath::Clamp(MaxX, ExtentMinX, ExtentMaxX);
        MinY = FMath::Clamp(MinY, ExtentMinY, ExtentMaxY);
        MaxY = FMath::Clamp(MaxY, ExtentMinY, ExtentMaxY);

        if (MaxX < MinX || MaxY < MinY)
        {
            OutError = TEXT("region is empty after clamping to the landscape extent");
            return false;
        }

        OutMinX = MinX;
        OutMinY = MinY;
        OutMaxX = MaxX;
        OutMaxY = MaxY;
        return true;
    }

    // Resolve the parent ALandscape (edit-layer owner) for any landscape proxy/streaming proxy.
    ALandscape* ResolveOwningLandscape(ALandscapeProxy* Proxy)
    {
        if (!Proxy)
        {
            return nullptr;
        }
        if (ALandscape* AsLandscape = Cast<ALandscape>(Proxy))
        {
            return AsLandscape;
        }
        if (ULandscapeInfo* Info = Proxy->GetLandscapeInfo())
        {
            return Info->LandscapeActor.Get();
        }
        return nullptr;
    }

    // ---- UE version shims for the edit-layer API -------------------------------
    // UE5.6 deprecated the public ALandscape::bCanHaveLayersContent field in favour
    // of the CanHaveLayersContent()/ToggleCanHaveLayersContent() accessors, and
    // UE5.7 moved FLandscapeLayer's GUID onto the owning ULandscapeEditLayerBase.
    bool MCP_CanHaveLayersContent(const ALandscape* Landscape)
    {
#if UE_MCP_VERSION_AT_LEAST(5, 6)
        return Landscape->CanHaveLayersContent();
#else
        return Landscape->bCanHaveLayersContent;
#endif
    }

    void MCP_EnableLayersContent(ALandscape* Landscape)
    {
#if UE_MCP_VERSION_AT_LEAST(5, 6)
        if (!Landscape->CanHaveLayersContent())
        {
            Landscape->ToggleCanHaveLayersContent();
        }
#else
        Landscape->bCanHaveLayersContent = true;
#endif
    }

    FGuid MCP_GetLayerGuid(const FLandscapeLayer& Layer)
    {
#if UE_MCP_VERSION_AT_LEAST(5, 7)
        return Layer.EditLayer ? Layer.EditLayer->GetGuid() : FGuid();
#else
        return Layer.Guid;
#endif
    }
}

FUnrealMCPWorldCommands::FUnrealMCPWorldCommands()
{
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
{
    if (CommandType == TEXT("create_landscape"))
    {
        return HandleCreateLandscape(Params);
    }
    else if (CommandType == TEXT("set_landscape_material"))
    {
        return HandleSetLandscapeMaterial(Params);
    }
    else if (CommandType == TEXT("sculpt_landscape"))
    {
        return HandleSculptLandscape(Params);
    }
    else if (CommandType == TEXT("paint_landscape_layer"))
    {
        return HandlePaintLandscapeLayer(Params);
    }
    else if (CommandType == TEXT("list_foliage_types"))
    {
        return HandleListFoliageTypes(Params);
    }
    else if (CommandType == TEXT("add_foliage_instances"))
    {
        return HandleAddFoliageInstances(Params);
    }
    else if (CommandType == TEXT("remove_foliage_instances"))
    {
        return HandleRemoveFoliageInstances(Params);
    }
    else if (CommandType == TEXT("create_spline_actor"))
    {
        return HandleCreateSplineActor(Params);
    }
    else if (CommandType == TEXT("add_spline_point"))
    {
        return HandleAddSplinePoint(Params);
    }
    else if (CommandType == TEXT("set_spline_points"))
    {
        return HandleSetSplinePoints(Params);
    }
    else if (CommandType == TEXT("get_spline_points"))
    {
        return HandleGetSplinePoints(Params);
    }
    else if (CommandType == TEXT("list_data_layers"))
    {
        return HandleListDataLayers(Params);
    }
    else if (CommandType == TEXT("create_data_layer"))
    {
        return HandleCreateDataLayer(Params);
    }
    else if (CommandType == TEXT("assign_actor_to_data_layer"))
    {
        return HandleAssignActorToDataLayer(Params);
    }
    else if (CommandType == TEXT("set_data_layer_state"))
    {
        return HandleSetDataLayerState(Params);
    }
    else if (CommandType == TEXT("get_world_partition_info"))
    {
        return HandleGetWorldPartitionInfo(Params);
    }
    else if (CommandType == TEXT("list_world_partition_cells"))
    {
        return HandleListWorldPartitionCells(Params);
    }

    return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Unknown World command: %s"), *CommandType));
}

// ---------------------------------------------------------------------------
// Landscape
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleCreateLandscape(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    const FVector Location = ReadVector(Params, TEXT("location"), FVector::ZeroVector);

    // Component layout. Defaults produce a small, fast-to-build flat landscape.
    // SubsectionSizeQuads + 1 must be a power of two (e.g. 63 -> 64).
    int32 SectionSize = 63;
    {
        double Tmp = 0.0;
        if (Params->TryGetNumberField(TEXT("section_size"), Tmp) && Tmp > 0.0)
        {
            SectionSize = FMath::RoundToInt(Tmp);
        }
    }

    int32 NumSubsections = 1;
    {
        double Tmp = 0.0;
        if (Params->TryGetNumberField(TEXT("num_subsections"), Tmp) && (FMath::RoundToInt(Tmp) == 1 || FMath::RoundToInt(Tmp) == 2))
        {
            NumSubsections = FMath::RoundToInt(Tmp);
        }
    }

    int32 ComponentsX = 1;
    int32 ComponentsY = 1;
    {
        double Tmp = 0.0;
        if (Params->TryGetNumberField(TEXT("components_x"), Tmp) && Tmp > 0.0)
        {
            ComponentsX = FMath::Clamp(FMath::RoundToInt(Tmp), 1, 32);
        }
        if (Params->TryGetNumberField(TEXT("components_y"), Tmp) && Tmp > 0.0)
        {
            ComponentsY = FMath::Clamp(FMath::RoundToInt(Tmp), 1, 32);
        }
    }

    const int32 QuadsPerComponent = NumSubsections * SectionSize;
    const int32 SizeX = ComponentsX * QuadsPerComponent + 1;
    const int32 SizeY = ComponentsY * QuadsPerComponent + 1;

    FActorSpawnParameters SpawnParams;
    ALandscape* Landscape = World->SpawnActor<ALandscape>(Location, FRotator::ZeroRotator, SpawnParams);
    if (!Landscape)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to spawn ALandscape actor"));
    }

    MCP_EnableLayersContent(Landscape);

    // Optional landscape material.
    FString MaterialPath;
    UMaterialInterface* LandscapeMaterial = nullptr;
    if (Params->TryGetStringField(TEXT("material_path"), MaterialPath) && !MaterialPath.IsEmpty())
    {
        LandscapeMaterial = Cast<UMaterialInterface>(StaticLoadObject(UMaterialInterface::StaticClass(), nullptr, *MaterialPath));
        if (LandscapeMaterial)
        {
            Landscape->LandscapeMaterial = LandscapeMaterial;
        }
    }

    // Build a flat heightmap (32768 == zero height in the uint16 heightmap encoding).
    TArray<uint16> HeightData;
    HeightData.Init(32768, SizeX * SizeY);

    TMap<FGuid, TArray<uint16>> HeightDataPerLayers;
    HeightDataPerLayers.Add(FGuid(), HeightData);

    // No paint/material layers for the basic flat landscape.
    TMap<FGuid, TArray<FLandscapeImportLayerInfo>> MaterialLayerDataPerLayers;
    MaterialLayerDataPerLayers.Add(FGuid(), TArray<FLandscapeImportLayerInfo>());

    Landscape->Import(
        FGuid::NewGuid(),
        0, 0,
        SizeX - 1, SizeY - 1,
        NumSubsections,
        SectionSize,
        HeightDataPerLayers,
        TEXT(""),
        MaterialLayerDataPerLayers,
        ELandscapeImportAlphamapType::Additive,
        TArrayView<const FLandscapeLayer>());

    ULandscapeInfo* LandscapeInfo = Landscape->GetLandscapeInfo();
    if (LandscapeInfo)
    {
        LandscapeInfo->UpdateLayerInfoMap(Landscape);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), Landscape->GetActorLabel());
    ResultObj->SetStringField(TEXT("actor_name"), Landscape->GetName());
    ResultObj->SetNumberField(TEXT("size_x"), SizeX);
    ResultObj->SetNumberField(TEXT("size_y"), SizeY);
    ResultObj->SetNumberField(TEXT("section_size"), SectionSize);
    ResultObj->SetNumberField(TEXT("num_subsections"), NumSubsections);
    ResultObj->SetNumberField(TEXT("components_x"), ComponentsX);
    ResultObj->SetNumberField(TEXT("components_y"), ComponentsY);
    if (LandscapeMaterial)
    {
        ResultObj->SetStringField(TEXT("material"), MaterialPath);
    }
    ResultObj->SetStringField(TEXT("note"), TEXT("Flat landscape created. Sculpt/paint operations are not supported via MCP."));
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleSetLandscapeMaterial(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName) || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    FString MaterialPath;
    if (!Params->TryGetStringField(TEXT("material_path"), MaterialPath) || MaterialPath.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("material_path is required"));
    }

    AActor* Actor = FindActorByLabelOrName(World, ActorName);
    ALandscapeProxy* Landscape = Cast<ALandscapeProxy>(Actor);
    if (!Landscape)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' is not a Landscape"), *ActorName));
    }

    UMaterialInterface* Material = Cast<UMaterialInterface>(StaticLoadObject(UMaterialInterface::StaticClass(), nullptr, *MaterialPath));
    if (!Material)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Material not found: %s"), *MaterialPath));
    }

    // EditorSetLandscapeMaterial is not DLL-exported; set the public UPROPERTY directly
    // and notify via PostEditChange so the landscape rebuilds its material instances.
    Landscape->LandscapeMaterial = Material;
    Landscape->PostEditChange();

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetStringField(TEXT("material"), MaterialPath);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleSculptLandscape(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName) || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    AActor* Actor = FindActorByLabelOrName(World, ActorName);
    ALandscapeProxy* Proxy = Cast<ALandscapeProxy>(Actor);
    if (!Proxy)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' is not a Landscape"), *ActorName));
    }

    ULandscapeInfo* LandscapeInfo = Proxy->GetLandscapeInfo();
    if (!LandscapeInfo)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Landscape has no ULandscapeInfo (not registered)"));
    }

    // Resolve the full landscape extent (inclusive vertex coordinates).
    int32 ExtentMinX = 0, ExtentMinY = 0, ExtentMaxX = 0, ExtentMaxY = 0;
    if (!LandscapeInfo->GetLandscapeExtent(ExtentMinX, ExtentMinY, ExtentMaxX, ExtentMaxY))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to compute landscape extent"));
    }

    int32 MinX = 0, MinY = 0, MaxX = 0, MaxY = 0;
    FString RegionError;
    if (!ParseRegion(Params, ExtentMinX, ExtentMinY, ExtentMaxX, ExtentMaxY, MinX, MinY, MaxX, MaxY, RegionError))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(RegionError);
    }

    const int32 RegionW = MaxX - MinX + 1;
    const int32 RegionH = MaxY - MinY + 1;
    const int32 NumVerts = RegionW * RegionH;

    // Build the target height buffer. Two input modes are supported:
    //   1) "heights": a flat row-major array of uint16 values (length RegionW*RegionH).
    //   2) "delta":   an int offset applied to the EXISTING heightmap over the region.
    TArray<uint16> HeightData;
    HeightData.SetNumUninitialized(NumVerts);

    const TArray<TSharedPtr<FJsonValue>>* HeightsArr = nullptr;
    const bool bHasHeights = Params->TryGetArrayField(TEXT("heights"), HeightsArr) && HeightsArr;

    int32 AppliedDelta = 0;
    bool bUsedDelta = false;

    if (bHasHeights)
    {
        if (HeightsArr->Num() != NumVerts)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(
                TEXT("heights array length %d does not match region size %d (%dx%d)"),
                HeightsArr->Num(), NumVerts, RegionW, RegionH));
        }
        for (int32 Index = 0; Index < NumVerts; ++Index)
        {
            const double Raw = (*HeightsArr)[Index]->AsNumber();
            HeightData[Index] = (uint16)FMath::Clamp<int32>(FMath::RoundToInt(Raw), 0, 65535);
        }
    }
    else
    {
        // Delta mode: read current heights, then add the (signed) delta.
        double DeltaTmp = 0.0;
        if (!Params->TryGetNumberField(TEXT("delta"), DeltaTmp))
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                TEXT("Provide either a 'heights' uint16 array or a numeric 'delta' to raise/lower the region"));
        }
        AppliedDelta = FMath::RoundToInt(DeltaTmp);
        bUsedDelta = true;

        // FHeightmapAccessor reads/writes inclusive coordinates [X1,Y1]-[X2,Y2].
        // GetDataFast fills a row-major buffer sized (X2-X1+1)*(Y2-Y1+1).
        FHeightmapAccessor<false> ReadAccessor(LandscapeInfo);
        ReadAccessor.GetDataFast(MinX, MinY, MaxX, MaxY, HeightData.GetData());

        for (int32 Index = 0; Index < NumVerts; ++Index)
        {
            const int32 NewVal = (int32)HeightData[Index] + AppliedDelta;
            HeightData[Index] = (uint16)FMath::Clamp(NewVal, 0, 65535);
        }
    }

    // Apply the heights. For landscapes with edit layers, scope the write to the
    // base edit layer (mirrors LandscapeEdMode.cpp) so the change is committed and
    // a content update is requested; otherwise write directly through the accessor.
    ALandscape* OwningLandscape = ResolveOwningLandscape(Proxy);
    bool bUsedEditLayer = false;

    if (OwningLandscape && MCP_CanHaveLayersContent(OwningLandscape))
    {
        TArrayView<const FLandscapeLayer> Layers = OwningLandscape->GetLayers();
        if (Layers.Num() > 0)
        {
            const FGuid LayerGuid = MCP_GetLayerGuid(Layers[0]);
            FScopedSetLandscapeEditingLayer Scope(OwningLandscape, LayerGuid, [OwningLandscape]()
            {
                OwningLandscape->RequestLayersContentUpdate(ELandscapeLayerUpdateMode::Update_Heightmap_All);
            });
            FHeightmapAccessor<false> Accessor(LandscapeInfo);
            Accessor.SetData(MinX, MinY, MaxX, MaxY, HeightData.GetData());
            Accessor.Flush();
            bUsedEditLayer = true;
        }
    }

    if (!bUsedEditLayer)
    {
        FHeightmapAccessor<false> Accessor(LandscapeInfo);
        Accessor.SetData(MinX, MinY, MaxX, MaxY, HeightData.GetData());
        Accessor.Flush();
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetNumberField(TEXT("min_x"), MinX);
    ResultObj->SetNumberField(TEXT("min_y"), MinY);
    ResultObj->SetNumberField(TEXT("max_x"), MaxX);
    ResultObj->SetNumberField(TEXT("max_y"), MaxY);
    ResultObj->SetNumberField(TEXT("vertices_modified"), NumVerts);
    ResultObj->SetStringField(TEXT("mode"), bUsedDelta ? TEXT("delta") : TEXT("heights"));
    if (bUsedDelta)
    {
        ResultObj->SetNumberField(TEXT("delta"), AppliedDelta);
    }
    ResultObj->SetBoolField(TEXT("used_edit_layer"), bUsedEditLayer);
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandlePaintLandscapeLayer(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName) || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    AActor* Actor = FindActorByLabelOrName(World, ActorName);
    ALandscapeProxy* Proxy = Cast<ALandscapeProxy>(Actor);
    if (!Proxy)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' is not a Landscape"), *ActorName));
    }

    ULandscapeInfo* LandscapeInfo = Proxy->GetLandscapeInfo();
    if (!LandscapeInfo)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Landscape has no ULandscapeInfo (not registered)"));
    }

    // Resolve the target weight layer. Two ways:
    //   1) layer_info_path: load a ULandscapeLayerInfoObject asset directly.
    //   2) layer_name: look up an existing layer registered on the landscape.
    ULandscapeLayerInfoObject* LayerInfo = nullptr;
    FString ResolvedLayerName;

    FString LayerInfoPath;
    if (Params->TryGetStringField(TEXT("layer_info_path"), LayerInfoPath) && !LayerInfoPath.IsEmpty())
    {
        LayerInfo = Cast<ULandscapeLayerInfoObject>(
            StaticLoadObject(ULandscapeLayerInfoObject::StaticClass(), nullptr, *LayerInfoPath));
        if (!LayerInfo)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                FString::Printf(TEXT("LandscapeLayerInfoObject not found: %s"), *LayerInfoPath));
        }
        ResolvedLayerName = LayerInfo->LayerName.ToString();
    }
    else
    {
        FString LayerName;
        if (!Params->TryGetStringField(TEXT("layer_name"), LayerName) || LayerName.IsEmpty())
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(
                TEXT("Provide either 'layer_info_path' or 'layer_name'"));
        }
        ResolvedLayerName = LayerName;
        LayerInfo = LandscapeInfo->GetLayerInfoByName(FName(*LayerName), Proxy);
        if (!LayerInfo)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(
                TEXT("Layer '%s' has no ULandscapeLayerInfoObject registered on this landscape. ")
                TEXT("Assign a LayerInfo in the editor or pass 'layer_info_path'."), *LayerName));
        }
    }

    // Resolve extent and region.
    int32 ExtentMinX = 0, ExtentMinY = 0, ExtentMaxX = 0, ExtentMaxY = 0;
    if (!LandscapeInfo->GetLandscapeExtent(ExtentMinX, ExtentMinY, ExtentMaxX, ExtentMaxY))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to compute landscape extent"));
    }

    int32 MinX = 0, MinY = 0, MaxX = 0, MaxY = 0;
    FString RegionError;
    if (!ParseRegion(Params, ExtentMinX, ExtentMinY, ExtentMaxX, ExtentMaxY, MinX, MinY, MaxX, MaxY, RegionError))
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(RegionError);
    }

    const int32 RegionW = MaxX - MinX + 1;
    const int32 RegionH = MaxY - MinY + 1;
    const int32 NumVerts = RegionW * RegionH;

    // Weight value 0-255 (255 == fully painted).
    const int32 Value = FMath::Clamp(ReadIntField(Params, TEXT("value"), 255), 0, 255);

    TArray<uint8> WeightData;
    WeightData.Init((uint8)Value, NumVerts);

    // Apply weights. Scope to the base edit layer for layered landscapes.
    ALandscape* OwningLandscape = ResolveOwningLandscape(Proxy);
    bool bUsedEditLayer = false;

    if (OwningLandscape && MCP_CanHaveLayersContent(OwningLandscape))
    {
        TArrayView<const FLandscapeLayer> Layers = OwningLandscape->GetLayers();
        if (Layers.Num() > 0)
        {
            const FGuid LayerGuid = MCP_GetLayerGuid(Layers[0]);
            FScopedSetLandscapeEditingLayer Scope(OwningLandscape, LayerGuid, [OwningLandscape]()
            {
                OwningLandscape->RequestLayersContentUpdate(ELandscapeLayerUpdateMode::Update_Weightmap_All);
            });
            TAlphamapAccessor<false> Accessor(LandscapeInfo, LayerInfo);
            Accessor.SetData(MinX, MinY, MaxX, MaxY, WeightData.GetData(), ELandscapeLayerPaintingRestriction::None);
            Accessor.Flush();
            bUsedEditLayer = true;
        }
    }

    if (!bUsedEditLayer)
    {
        TAlphamapAccessor<false> Accessor(LandscapeInfo, LayerInfo);
        Accessor.SetData(MinX, MinY, MaxX, MaxY, WeightData.GetData(), ELandscapeLayerPaintingRestriction::None);
        Accessor.Flush();
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetStringField(TEXT("layer"), ResolvedLayerName);
    ResultObj->SetNumberField(TEXT("value"), Value);
    ResultObj->SetNumberField(TEXT("min_x"), MinX);
    ResultObj->SetNumberField(TEXT("min_y"), MinY);
    ResultObj->SetNumberField(TEXT("max_x"), MaxX);
    ResultObj->SetNumberField(TEXT("max_y"), MaxY);
    ResultObj->SetNumberField(TEXT("vertices_modified"), NumVerts);
    ResultObj->SetBoolField(TEXT("used_edit_layer"), bUsedEditLayer);
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Foliage
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleListFoliageTypes(const TSharedPtr<FJsonObject>& Params)
{
    TArray<TSharedPtr<FJsonValue>> TypesArray;

    // UFoliageType assets in the project (asset registry).
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetDataList;
    AssetRegistryModule.Get().GetAssetsByClass(UFoliageType::StaticClass()->GetClassPathName(), AssetDataList, true);

    FString PathFilter;
    Params->TryGetStringField(TEXT("path"), PathFilter);

    for (const FAssetData& AssetData : AssetDataList)
    {
        const FString AssetPath = AssetData.GetObjectPathString();
        if (!PathFilter.IsEmpty() && !AssetPath.Contains(PathFilter))
        {
            continue;
        }
        TSharedPtr<FJsonObject> Obj = MakeShareable(new FJsonObject);
        Obj->SetStringField(TEXT("name"), AssetData.AssetName.ToString());
        Obj->SetStringField(TEXT("path"), AssetPath);
        Obj->SetStringField(TEXT("class"), AssetData.AssetClassPath.GetAssetName().ToString());
        Obj->SetStringField(TEXT("source"), TEXT("asset"));
        TypesArray.Add(MakeShareable(new FJsonValueObject(Obj)));
    }

    // Foliage types placed in the current editor world's InstancedFoliageActor.
    UWorld* World = GetEditorWorld();
    if (World)
    {
        AInstancedFoliageActor* IFA = AInstancedFoliageActor::GetInstancedFoliageActorForCurrentLevel(World, false);
        if (IFA)
        {
            for (const TPair<UFoliageType*, TUniqueObj<FFoliageInfo>>& Pair : IFA->GetFoliageInfos())
            {
                UFoliageType* FoliageType = Pair.Key;
                if (!FoliageType)
                {
                    continue;
                }
                TSharedPtr<FJsonObject> Obj = MakeShareable(new FJsonObject);
                Obj->SetStringField(TEXT("name"), FoliageType->GetName());
                Obj->SetStringField(TEXT("source"), TEXT("world"));
                Obj->SetNumberField(TEXT("instance_count"), Pair.Value->Instances.Num());
                if (UObject* SourceObj = FoliageType->GetSource())
                {
                    Obj->SetStringField(TEXT("mesh"), SourceObj->GetPathName());
                }
                TypesArray.Add(MakeShareable(new FJsonValueObject(Obj)));
            }
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetArrayField(TEXT("foliage_types"), TypesArray);
    ResultObj->SetNumberField(TEXT("count"), TypesArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleAddFoliageInstances(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    // Source: either a UFoliageType asset path or a UStaticMesh path.
    FString FoliageTypePath, MeshPath;
    Params->TryGetStringField(TEXT("foliage_type_path"), FoliageTypePath);
    Params->TryGetStringField(TEXT("mesh_path"), MeshPath);

    const TArray<TSharedPtr<FJsonValue>>* TransformsArray = nullptr;
    if (!Params->TryGetArrayField(TEXT("transforms"), TransformsArray) || !TransformsArray || TransformsArray->Num() == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("transforms (array of {location, rotation, scale}) is required"));
    }

    // Build transforms.
    TArray<FTransform> Transforms;
    Transforms.Reserve(TransformsArray->Num());
    for (const TSharedPtr<FJsonValue>& Val : *TransformsArray)
    {
        const TSharedPtr<FJsonObject>* Entry = nullptr;
        if (!Val->TryGetObject(Entry) || !Entry || !(*Entry).IsValid())
        {
            continue;
        }
        const FVector Loc = ReadVector(*Entry, TEXT("location"), FVector::ZeroVector);
        const FRotator Rot = ReadRotator(*Entry, TEXT("rotation"), FRotator::ZeroRotator);
        const FVector Scale = ReadVector(*Entry, TEXT("scale"), FVector(1.0f, 1.0f, 1.0f));
        Transforms.Add(FTransform(Rot, Loc, Scale));
    }

    if (Transforms.Num() == 0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No valid transforms supplied"));
    }

    UFoliageType* FoliageType = nullptr;
    AInstancedFoliageActor* IFA = AInstancedFoliageActor::Get(World, true);
    if (!IFA)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to obtain InstancedFoliageActor"));
    }

    FFoliageInfo* FoliageInfo = nullptr;

    if (!FoliageTypePath.IsEmpty())
    {
        FoliageType = Cast<UFoliageType>(StaticLoadObject(UFoliageType::StaticClass(), nullptr, *FoliageTypePath));
        if (!FoliageType)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("FoliageType not found: %s"), *FoliageTypePath));
        }
        FoliageInfo = IFA->FindOrAddMesh(FoliageType);
    }
    else if (!MeshPath.IsEmpty())
    {
        UStaticMesh* Mesh = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(), nullptr, *MeshPath));
        if (!Mesh)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("StaticMesh not found: %s"), *MeshPath));
        }
        // AddMesh creates (or returns existing) a UFoliageType for this mesh and returns its info.
        FoliageInfo = IFA->AddMesh(Mesh, &FoliageType);
    }
    else
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Either foliage_type_path or mesh_path is required"));
    }

    if (!FoliageType || !FoliageInfo)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to resolve foliage type/info"));
    }

    // Add each instance through the exported FFoliageInfo::AddInstance entry point
    // (AInstancedFoliageActor::AddInstances is not DLL-exported).
    for (const FTransform& Xform : Transforms)
    {
        FFoliageInstance Instance;
        Instance.Location = Xform.GetLocation();
        Instance.Rotation = Xform.GetRotation().Rotator();
        Instance.DrawScale3D = FVector3f(Xform.GetScale3D());
        FoliageInfo->AddInstance(FoliageType, Instance);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("foliage_type"), FoliageType->GetName());
    ResultObj->SetNumberField(TEXT("added"), Transforms.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleRemoveFoliageInstances(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FString FoliageTypePath;
    Params->TryGetStringField(TEXT("foliage_type_path"), FoliageTypePath);

    const FVector Center = ReadVector(Params, TEXT("center"), FVector::ZeroVector);
    double Radius = 0.0;
    if (!Params->TryGetNumberField(TEXT("radius"), Radius) || Radius <= 0.0)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("radius (> 0) is required"));
    }

    AInstancedFoliageActor* IFA = AInstancedFoliageActor::GetInstancedFoliageActorForCurrentLevel(World, false);
    if (!IFA)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No InstancedFoliageActor in the current level"));
    }

    UFoliageType* TargetType = nullptr;
    if (!FoliageTypePath.IsEmpty())
    {
        TargetType = Cast<UFoliageType>(StaticLoadObject(UFoliageType::StaticClass(), nullptr, *FoliageTypePath));
        if (!TargetType)
        {
            return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("FoliageType not found: %s"), *FoliageTypePath));
        }
    }

    const FSphere Sphere(Center, (float)Radius);
    int32 TotalRemoved = 0;
    int32 TypesAffected = 0;

    IFA->ForEachFoliageInfo([&](UFoliageType* FoliageType, FFoliageInfo& FoliageInfo) -> bool
    {
        if (TargetType && FoliageType != TargetType)
        {
            return true; // continue
        }

        TArray<int32> InstancesToRemove;
        FoliageInfo.GetInstancesInsideSphere(Sphere, InstancesToRemove);
        if (InstancesToRemove.Num() > 0)
        {
            FoliageInfo.RemoveInstances(InstancesToRemove, true);
            TotalRemoved += InstancesToRemove.Num();
            ++TypesAffected;
        }
        return true; // continue
    });

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetNumberField(TEXT("removed"), TotalRemoved);
    ResultObj->SetNumberField(TEXT("types_affected"), TypesAffected);
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Spline
// ---------------------------------------------------------------------------

namespace
{
    // Find a placed actor that owns a USplineComponent and return both.
    USplineComponent* FindSplineComponent(UWorld* World, const FString& ActorName, AActor*& OutActor)
    {
        OutActor = FindActorByLabelOrName(World, ActorName);
        if (!OutActor)
        {
            return nullptr;
        }
        return OutActor->FindComponentByClass<USplineComponent>();
    }
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleCreateSplineActor(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    const FVector Location = ReadVector(Params, TEXT("location"), FVector::ZeroVector);
    const FRotator Rotation = ReadRotator(Params, TEXT("rotation"), FRotator::ZeroRotator);

    FActorSpawnParameters SpawnParams;
    FString ActorName;
    if (Params->TryGetStringField(TEXT("actor_name"), ActorName) && !ActorName.IsEmpty())
    {
        SpawnParams.Name = *ActorName;
    }

    AActor* SplineActor = World->SpawnActor<AActor>(AActor::StaticClass(), Location, Rotation, SpawnParams);
    if (!SplineActor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to spawn spline actor"));
    }

    USplineComponent* SplineComp = NewObject<USplineComponent>(SplineActor, TEXT("SplineComponent"));
    if (!SplineComp)
    {
        SplineActor->Destroy();
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create USplineComponent"));
    }

    SplineActor->SetRootComponent(SplineComp);
    SplineComp->RegisterComponent();
    SplineActor->AddInstanceComponent(SplineComp);

    bool bClosedLoop = false;
    if (Params->TryGetBoolField(TEXT("closed_loop"), bClosedLoop))
    {
        SplineComp->SetClosedLoop(bClosedLoop);
    }

    if (!ActorName.IsEmpty())
    {
        SplineActor->SetActorLabel(ActorName);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), SplineActor->GetActorLabel());
    ResultObj->SetStringField(TEXT("actor_name"), SplineActor->GetName());
    ResultObj->SetStringField(TEXT("component"), SplineComp->GetName());
    ResultObj->SetNumberField(TEXT("num_points"), SplineComp->GetNumberOfSplinePoints());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleAddSplinePoint(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName) || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    AActor* Actor = nullptr;
    USplineComponent* SplineComp = FindSplineComponent(World, ActorName, Actor);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }
    if (!SplineComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Actor does not have a USplineComponent"));
    }

    const FVector Position = ReadVector(Params, TEXT("location"), FVector::ZeroVector);

    // Default to world space; allow "local".
    FString Space;
    Params->TryGetStringField(TEXT("coordinate_space"), Space);
    const ESplineCoordinateSpace::Type CoordSpace = (Space.Equals(TEXT("local"), ESearchCase::IgnoreCase))
        ? ESplineCoordinateSpace::Local
        : ESplineCoordinateSpace::World;

    SplineComp->AddSplinePoint(Position, CoordSpace, true);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetNumberField(TEXT("num_points"), SplineComp->GetNumberOfSplinePoints());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleSetSplinePoints(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName) || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    AActor* Actor = nullptr;
    USplineComponent* SplineComp = FindSplineComponent(World, ActorName, Actor);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }
    if (!SplineComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Actor does not have a USplineComponent"));
    }

    const TArray<TSharedPtr<FJsonValue>>* PointsArray = nullptr;
    if (!Params->TryGetArrayField(TEXT("points"), PointsArray) || !PointsArray)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("points (array of [X,Y,Z] or {location}) is required"));
    }

    FString Space;
    Params->TryGetStringField(TEXT("coordinate_space"), Space);
    const ESplineCoordinateSpace::Type CoordSpace = (Space.Equals(TEXT("local"), ESearchCase::IgnoreCase))
        ? ESplineCoordinateSpace::Local
        : ESplineCoordinateSpace::World;

    TArray<FVector> Points;
    Points.Reserve(PointsArray->Num());
    for (const TSharedPtr<FJsonValue>& Val : *PointsArray)
    {
        const TArray<TSharedPtr<FJsonValue>>* Coords = nullptr;
        if (Val->TryGetArray(Coords) && Coords && Coords->Num() >= 3)
        {
            Points.Add(FVector(
                (*Coords)[0]->AsNumber(),
                (*Coords)[1]->AsNumber(),
                (*Coords)[2]->AsNumber()));
            continue;
        }
        const TSharedPtr<FJsonObject>* Entry = nullptr;
        if (Val->TryGetObject(Entry) && Entry && (*Entry).IsValid())
        {
            Points.Add(ReadVector(*Entry, TEXT("location"), FVector::ZeroVector));
        }
    }

    SplineComp->ClearSplinePoints(false);
    SplineComp->SetSplinePoints(Points, CoordSpace, true);

    bool bClosedLoop = false;
    if (Params->TryGetBoolField(TEXT("closed_loop"), bClosedLoop))
    {
        SplineComp->SetClosedLoop(bClosedLoop);
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetNumberField(TEXT("num_points"), SplineComp->GetNumberOfSplinePoints());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleGetSplinePoints(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    FString ActorName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName) || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }

    AActor* Actor = nullptr;
    USplineComponent* SplineComp = FindSplineComponent(World, ActorName, Actor);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }
    if (!SplineComp)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Actor does not have a USplineComponent"));
    }

    FString Space;
    Params->TryGetStringField(TEXT("coordinate_space"), Space);
    const ESplineCoordinateSpace::Type CoordSpace = (Space.Equals(TEXT("local"), ESearchCase::IgnoreCase))
        ? ESplineCoordinateSpace::Local
        : ESplineCoordinateSpace::World;

    const int32 NumPoints = SplineComp->GetNumberOfSplinePoints();
    TArray<TSharedPtr<FJsonValue>> PointsArray;
    for (int32 i = 0; i < NumPoints; ++i)
    {
        TSharedPtr<FJsonObject> Obj = MakeShareable(new FJsonObject);
        Obj->SetNumberField(TEXT("index"), i);
        Obj->SetObjectField(TEXT("location"), VectorToJson(SplineComp->GetLocationAtSplinePoint(i, CoordSpace)));
        Obj->SetObjectField(TEXT("tangent"), VectorToJson(SplineComp->GetTangentAtSplinePoint(i, CoordSpace)));
        Obj->SetObjectField(TEXT("scale"), VectorToJson(SplineComp->GetScaleAtSplinePoint(i)));
        PointsArray.Add(MakeShareable(new FJsonValueObject(Obj)));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetBoolField(TEXT("closed_loop"), SplineComp->IsClosedLoop());
    ResultObj->SetArrayField(TEXT("points"), PointsArray);
    ResultObj->SetNumberField(TEXT("num_points"), NumPoints);
    return ResultObj;
}

// ---------------------------------------------------------------------------
// Data Layers
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleListDataLayers(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    TArray<TSharedPtr<FJsonValue>> LayersArray;

    UWorldPartition* WorldPartition = World->GetWorldPartition();
    if (WorldPartition)
    {
        if (UDataLayerManager* Manager = WorldPartition->GetDataLayerManager())
        {
            Manager->ForEachDataLayerInstance([&](UDataLayerInstance* Instance) -> bool
            {
                if (Instance)
                {
                    TSharedPtr<FJsonObject> Obj = MakeShareable(new FJsonObject);
                    Obj->SetStringField(TEXT("short_name"), Instance->GetDataLayerShortName());
                    Obj->SetStringField(TEXT("full_name"), Instance->GetDataLayerFullName());
                    Obj->SetStringField(TEXT("instance_name"), Instance->GetDataLayerFName().ToString());
                    Obj->SetBoolField(TEXT("is_runtime"), Instance->IsRuntime());
                    Obj->SetBoolField(TEXT("is_visible"), Instance->IsVisible());
                    if (const UDataLayerAsset* Asset = Instance->GetAsset())
                    {
                        Obj->SetStringField(TEXT("asset_path"), Asset->GetPathName());
                    }
                    LayersArray.Add(MakeShareable(new FJsonValueObject(Obj)));
                }
                return true; // continue iteration
            });
        }
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetBoolField(TEXT("is_world_partition"), WorldPartition != nullptr);
    ResultObj->SetArrayField(TEXT("data_layers"), LayersArray);
    ResultObj->SetNumberField(TEXT("count"), LayersArray.Num());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleCreateDataLayer(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    if (!World->GetWorldPartition())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Current world is not a World Partition world; data layers are unavailable"));
    }

    UDataLayerEditorSubsystem* Subsystem = GEditor ? GEditor->GetEditorSubsystem<UDataLayerEditorSubsystem>() : nullptr;
    if (!Subsystem)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("DataLayerEditorSubsystem unavailable"));
    }

    FString Name;
    if (!Params->TryGetStringField(TEXT("name"), Name) || Name.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("name is required"));
    }

    FString Folder = TEXT("/Game/DataLayers/");
    {
        FString CustomFolder;
        if (Params->TryGetStringField(TEXT("folder"), CustomFolder) && !CustomFolder.IsEmpty())
        {
            Folder = CustomFolder;
            if (!Folder.EndsWith(TEXT("/")))
            {
                Folder += TEXT("/");
            }
        }
    }

    // A DataLayerInstance needs a backing UDataLayerAsset. Create one as a saved asset.
    const FString PackageName = Folder + Name;
    UPackage* Package = CreatePackage(*PackageName);
    if (!Package)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create package for data layer asset"));
    }

    UDataLayerAsset* DataLayerAsset = NewObject<UDataLayerAsset>(Package, FName(*Name), RF_Public | RF_Standalone);
    if (!DataLayerAsset)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Failed to create UDataLayerAsset"));
    }

    bool bIsRuntime = false;
    Params->TryGetBoolField(TEXT("is_runtime"), bIsRuntime);
    DataLayerAsset->SetType(bIsRuntime ? EDataLayerType::Runtime : EDataLayerType::Editor);

    FAssetRegistryModule::AssetCreated(DataLayerAsset);
    DataLayerAsset->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(DataLayerAsset, false);

    FDataLayerCreationParameters CreationParams;
    CreationParams.DataLayerAsset = DataLayerAsset;
    CreationParams.bIsPrivate = false;

    UDataLayerInstance* Instance = Subsystem->CreateDataLayerInstance(CreationParams);
    if (!Instance)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("CreateDataLayerInstance failed"));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("short_name"), Instance->GetDataLayerShortName());
    ResultObj->SetStringField(TEXT("instance_name"), Instance->GetDataLayerFName().ToString());
    ResultObj->SetStringField(TEXT("asset_path"), DataLayerAsset->GetPathName());
    ResultObj->SetBoolField(TEXT("is_runtime"), Instance->IsRuntime());
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleAssignActorToDataLayer(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    UDataLayerEditorSubsystem* Subsystem = GEditor ? GEditor->GetEditorSubsystem<UDataLayerEditorSubsystem>() : nullptr;
    if (!Subsystem)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("DataLayerEditorSubsystem unavailable"));
    }

    FString ActorName, LayerName;
    if (!Params->TryGetStringField(TEXT("actor_name"), ActorName) || ActorName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("actor_name is required"));
    }
    if (!Params->TryGetStringField(TEXT("data_layer_name"), LayerName) || LayerName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("data_layer_name is required"));
    }

    AActor* Actor = FindActorByLabelOrName(World, ActorName);
    if (!Actor)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Actor '%s' not found"), *ActorName));
    }

    UWorldPartition* WorldPartition = World->GetWorldPartition();
    UDataLayerManager* Manager = WorldPartition ? WorldPartition->GetDataLayerManager() : nullptr;
    if (!Manager)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Data layers are unavailable in the current world"));
    }

    // Resolve the instance by short/instance name.
    UDataLayerInstance* TargetInstance = nullptr;
    Manager->ForEachDataLayerInstance([&](UDataLayerInstance* Instance) -> bool
    {
        if (Instance &&
            (Instance->GetDataLayerShortName() == LayerName ||
             Instance->GetDataLayerFName().ToString() == LayerName ||
             Instance->GetDataLayerFullName() == LayerName))
        {
            TargetInstance = Instance;
            return false; // stop
        }
        return true;
    });

    if (!TargetInstance)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Data layer '%s' not found"), *LayerName));
    }

    const bool bAdded = Subsystem->AddActorToDataLayer(Actor, TargetInstance);

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), bAdded);
    ResultObj->SetStringField(TEXT("actor"), ActorName);
    ResultObj->SetStringField(TEXT("data_layer"), TargetInstance->GetDataLayerShortName());
    if (!bAdded)
    {
        ResultObj->SetStringField(TEXT("error"), TEXT("AddActorToDataLayer returned false"));
    }
    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleSetDataLayerState(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    UDataLayerEditorSubsystem* Subsystem = GEditor ? GEditor->GetEditorSubsystem<UDataLayerEditorSubsystem>() : nullptr;
    if (!Subsystem)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("DataLayerEditorSubsystem unavailable"));
    }

    FString LayerName;
    if (!Params->TryGetStringField(TEXT("data_layer_name"), LayerName) || LayerName.IsEmpty())
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("data_layer_name is required"));
    }

    UWorldPartition* WorldPartition = World->GetWorldPartition();
    UDataLayerManager* Manager = WorldPartition ? WorldPartition->GetDataLayerManager() : nullptr;
    if (!Manager)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Data layers are unavailable in the current world"));
    }

    UDataLayerInstance* TargetInstance = nullptr;
    Manager->ForEachDataLayerInstance([&](UDataLayerInstance* Instance) -> bool
    {
        if (Instance &&
            (Instance->GetDataLayerShortName() == LayerName ||
             Instance->GetDataLayerFName().ToString() == LayerName ||
             Instance->GetDataLayerFullName() == LayerName))
        {
            TargetInstance = Instance;
            return false; // stop
        }
        return true;
    });

    if (!TargetInstance)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(FString::Printf(TEXT("Data layer '%s' not found"), *LayerName));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("data_layer"), TargetInstance->GetDataLayerShortName());

    // Editor visibility toggle.
    bool bVisible;
    if (Params->TryGetBoolField(TEXT("visible"), bVisible))
    {
        Subsystem->SetDataLayerVisibility(TargetInstance, bVisible);
        ResultObj->SetBoolField(TEXT("visible"), bVisible);
    }

    // Editor load state toggle.
    bool bLoaded;
    if (Params->TryGetBoolField(TEXT("loaded_in_editor"), bLoaded))
    {
        const bool bChanged = Subsystem->SetDataLayerIsLoadedInEditor(TargetInstance, bLoaded, true);
        ResultObj->SetBoolField(TEXT("loaded_in_editor"), bLoaded);
        ResultObj->SetBoolField(TEXT("load_state_changed"), bChanged);
    }

    return ResultObj;
}

// ---------------------------------------------------------------------------
// World Partition
// ---------------------------------------------------------------------------

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleGetWorldPartitionInfo(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetStringField(TEXT("world"), World->GetName());

    UWorldPartition* WorldPartition = World->GetWorldPartition();
    if (!WorldPartition)
    {
        ResultObj->SetBoolField(TEXT("is_world_partition"), false);
        ResultObj->SetStringField(TEXT("note"), TEXT("Current world is not a World Partition world"));
        return ResultObj;
    }

    ResultObj->SetBoolField(TEXT("is_world_partition"), true);
    ResultObj->SetBoolField(TEXT("is_initialized"), WorldPartition->IsInitialized());
    ResultObj->SetBoolField(TEXT("is_streaming_enabled"), WorldPartition->IsStreamingEnabled());

    const FBox EditorBounds = WorldPartition->GetEditorWorldBounds();
    if (EditorBounds.IsValid)
    {
        ResultObj->SetObjectField(TEXT("editor_bounds_min"), VectorToJson(EditorBounds.Min));
        ResultObj->SetObjectField(TEXT("editor_bounds_max"), VectorToJson(EditorBounds.Max));
    }

    const FBox RuntimeBounds = WorldPartition->GetRuntimeWorldBounds();
    if (RuntimeBounds.IsValid)
    {
        ResultObj->SetObjectField(TEXT("runtime_bounds_min"), VectorToJson(RuntimeBounds.Min));
        ResultObj->SetObjectField(TEXT("runtime_bounds_max"), VectorToJson(RuntimeBounds.Max));
    }

    return ResultObj;
}

TSharedPtr<FJsonObject> FUnrealMCPWorldCommands::HandleListWorldPartitionCells(const TSharedPtr<FJsonObject>& Params)
{
    UWorld* World = GetEditorWorld();
    if (!World)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("No editor world available"));
    }

    UWorldPartition* WorldPartition = World->GetWorldPartition();
    if (!WorldPartition)
    {
        return FUnrealMCPCommonUtils::CreateErrorResponse(TEXT("Current world is not a World Partition world"));
    }

    // Per-cell iteration relies on editor-internal hash/runtime structures whose
    // API is not stable for external modules. We report aggregate info instead.
    TSharedPtr<FJsonObject> ResultObj = MakeShareable(new FJsonObject);
    ResultObj->SetBoolField(TEXT("success"), true);
    ResultObj->SetBoolField(TEXT("is_world_partition"), true);
    ResultObj->SetBoolField(TEXT("is_streaming_enabled"), WorldPartition->IsStreamingEnabled());
    ResultObj->SetArrayField(TEXT("cells"), TArray<TSharedPtr<FJsonValue>>());
    ResultObj->SetNumberField(TEXT("count"), 0);
    ResultObj->SetStringField(TEXT("note"), TEXT("Per-cell enumeration is not exposed via a stable public API; only aggregate info is returned."));
    return ResultObj;
}
