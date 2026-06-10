#pragma once

#include "CoreMinimal.h"
#include "Json.h"

/**
 * Handler class for World tools MCP commands.
 *
 * Covers Landscape, Foliage, Spline, Data Layers and World Partition operations
 * against the current editor world.
 */
class UNREALMCP_API FUnrealMCPWorldCommands
{
public:
    FUnrealMCPWorldCommands();

    TSharedPtr<FJsonObject> HandleCommand(const FString& CommandType, const TSharedPtr<FJsonObject>& Params);

private:
    // Landscape
    TSharedPtr<FJsonObject> HandleCreateLandscape(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetLandscapeMaterial(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSculptLandscape(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandlePaintLandscapeLayer(const TSharedPtr<FJsonObject>& Params);

    // Foliage
    TSharedPtr<FJsonObject> HandleListFoliageTypes(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddFoliageInstances(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleRemoveFoliageInstances(const TSharedPtr<FJsonObject>& Params);

    // Spline
    TSharedPtr<FJsonObject> HandleCreateSplineActor(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAddSplinePoint(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetSplinePoints(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleGetSplinePoints(const TSharedPtr<FJsonObject>& Params);

    // Data Layers
    TSharedPtr<FJsonObject> HandleListDataLayers(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCreateDataLayer(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleAssignActorToDataLayer(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleSetDataLayerState(const TSharedPtr<FJsonObject>& Params);

    // World Partition
    TSharedPtr<FJsonObject> HandleGetWorldPartitionInfo(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListWorldPartitionCells(const TSharedPtr<FJsonObject>& Params);
};
