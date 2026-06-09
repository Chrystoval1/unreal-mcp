"""
World Tools for Unreal MCP.

Exposes Landscape, Foliage, Spline, Data Layer and World Partition operations
against the current editor world.
"""

import logging
from typing import Any, Dict, List, Optional

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, error, unwrap

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    from tools.unreal_connection import get_unreal_connection

    return get_unreal_connection()


def register_world_tools(mcp: FastMCP):
    """Register World (Landscape/Foliage/Spline/DataLayer/WorldPartition) tools."""

    # -----------------------------------------------------------------
    # Landscape
    # -----------------------------------------------------------------

    @mcp.tool()
    def create_landscape(
        ctx: Context,
        location: Optional[List[float]] = None,
        section_size: int = 63,
        num_subsections: int = 1,
        components_x: int = 1,
        components_y: int = 1,
        material_path: str = "",
    ) -> Dict[str, Any]:
        """Spawn a flat ALandscape in the current editor world.

        Creates the landscape via the engine Import path with a flat heightmap.
        Sculpt/paint operations are not supported through MCP.

        Args:
            location: World location as [X, Y, Z]. Defaults to origin.
            section_size: Quads per subsection. section_size + 1 must be a power
                of two (e.g. 63 -> 64). Defaults to 63.
            num_subsections: Subsections per component (1 or 2). Defaults to 1.
            components_x: Number of landscape components along X. Defaults to 1.
            components_y: Number of landscape components along Y. Defaults to 1.
            material_path: Optional content path to a landscape material.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "section_size": section_size,
                "num_subsections": num_subsections,
                "components_x": components_x,
                "components_y": components_y,
            }
            if location is not None:
                params["location"] = location
            if material_path:
                params["material_path"] = material_path

            response = unreal.send_command("create_landscape", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating landscape: {e}")

    @mcp.tool()
    def set_landscape_material(
        ctx: Context,
        actor_name: str,
        material_path: str,
    ) -> Dict[str, Any]:
        """Assign a material to a placed Landscape actor.

        Args:
            actor_name: Label or internal name of the Landscape actor.
            material_path: Content path of the material to assign.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "set_landscape_material",
                {"actor_name": actor_name, "material_path": material_path},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting landscape material: {e}")

    @mcp.tool()
    def sculpt_landscape(
        ctx: Context,
        actor_name: str,
        region: Dict[str, int],
        delta: Optional[int] = None,
        heights: Optional[List[int]] = None,
    ) -> Dict[str, Any]:
        """Modify the heightmap of a placed Landscape over a rectangular region.

        Edits the landscape vertices in the inclusive region [min_x, min_y] -
        [max_x, max_y] (landscape-local vertex coordinates). Region values are
        clamped to the landscape extent. Provide exactly one of ``delta`` or
        ``heights``.

        Heights use the uint16 encoding where 32768 == zero height. Roughly,
        one height unit equals (LandscapeScale.Z / 128) cm.

        Args:
            actor_name: Label or internal name of the Landscape actor.
            region: Dict with int keys min_x, min_y, max_x, max_y (inclusive).
            delta: Signed offset added to the existing height of every vertex in
                the region (positive raises, negative lowers). Mutually exclusive
                with ``heights``.
            heights: Row-major flat array of uint16 height values whose length
                must equal (max_x - min_x + 1) * (max_y - min_y + 1). Mutually
                exclusive with ``delta``.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            if (delta is None) == (heights is None):
                return error("Provide exactly one of 'delta' or 'heights'")

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "region": region,
            }
            if delta is not None:
                params["delta"] = delta
            if heights is not None:
                params["heights"] = heights

            response = unreal.send_command("sculpt_landscape", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error sculpting landscape: {e}")

    @mcp.tool()
    def paint_landscape_layer(
        ctx: Context,
        actor_name: str,
        region: Dict[str, int],
        value: int = 255,
        layer_name: str = "",
        layer_info_path: str = "",
    ) -> Dict[str, Any]:
        """Paint a weight (paint) layer over a rectangular region of a Landscape.

        Fills the weightmap of the given layer with a constant value across the
        inclusive region [min_x, min_y] - [max_x, max_y]. The layer must resolve
        to a ULandscapeLayerInfoObject, either via ``layer_info_path`` (an asset
        path) or via ``layer_name`` (an existing layer registered on the
        landscape with an assigned LayerInfo).

        Args:
            actor_name: Label or internal name of the Landscape actor.
            region: Dict with int keys min_x, min_y, max_x, max_y (inclusive).
            value: Weight value 0-255 (255 == fully painted). Defaults to 255.
            layer_name: Name of an existing paint layer on the landscape.
            layer_info_path: Content path to a LandscapeLayerInfoObject asset.
                Takes precedence over ``layer_name`` when both are provided.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            if not layer_name and not layer_info_path:
                return error("Provide either 'layer_name' or 'layer_info_path'")

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "region": region,
                "value": value,
            }
            if layer_info_path:
                params["layer_info_path"] = layer_info_path
            if layer_name:
                params["layer_name"] = layer_name

            response = unreal.send_command("paint_landscape_layer", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error painting landscape layer: {e}")

    # -----------------------------------------------------------------
    # Foliage
    # -----------------------------------------------------------------

    @mcp.tool()
    def list_foliage_types(
        ctx: Context,
        path: str = "",
    ) -> Dict[str, Any]:
        """List foliage types (UFoliageType assets + types placed in the world).

        Args:
            path: Optional substring filter applied to asset paths.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if path:
                params["path"] = path

            response = unreal.send_command("list_foliage_types", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing foliage types: {e}")

    @mcp.tool()
    def add_foliage_instances(
        ctx: Context,
        transforms: List[Dict[str, Any]],
        foliage_type_path: str = "",
        mesh_path: str = "",
    ) -> Dict[str, Any]:
        """Place foliage instances in the current editor world.

        Provide either foliage_type_path (an existing UFoliageType asset) or
        mesh_path (a UStaticMesh; a foliage type is created/reused for it).

        Args:
            transforms: List of placement entries. Each entry may contain
                'location' [X,Y,Z], 'rotation' [Pitch,Yaw,Roll] and 'scale'
                [X,Y,Z]. Missing fields default to identity.
            foliage_type_path: Content path to a UFoliageType asset.
            mesh_path: Content path to a UStaticMesh to use as foliage source.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"transforms": transforms}
            if foliage_type_path:
                params["foliage_type_path"] = foliage_type_path
            if mesh_path:
                params["mesh_path"] = mesh_path

            response = unreal.send_command("add_foliage_instances", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding foliage instances: {e}")

    @mcp.tool()
    def remove_foliage_instances(
        ctx: Context,
        center: List[float],
        radius: float,
        foliage_type_path: str = "",
    ) -> Dict[str, Any]:
        """Remove foliage instances within a sphere in the current editor world.

        Args:
            center: Sphere center as [X, Y, Z].
            radius: Sphere radius (must be > 0).
            foliage_type_path: Optional content path to restrict removal to a
                single UFoliageType. If empty, all types are affected.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"center": center, "radius": radius}
            if foliage_type_path:
                params["foliage_type_path"] = foliage_type_path

            response = unreal.send_command("remove_foliage_instances", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing foliage instances: {e}")

    # -----------------------------------------------------------------
    # Spline
    # -----------------------------------------------------------------

    @mcp.tool()
    def create_spline_actor(
        ctx: Context,
        actor_name: str = "",
        location: Optional[List[float]] = None,
        rotation: Optional[List[float]] = None,
        closed_loop: bool = False,
    ) -> Dict[str, Any]:
        """Spawn an actor with a USplineComponent as its root.

        Args:
            actor_name: Optional name/label for the new actor.
            location: World location as [X, Y, Z]. Defaults to origin.
            rotation: Rotation as [Pitch, Yaw, Roll]. Defaults to zero.
            closed_loop: Whether the spline forms a closed loop.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"closed_loop": closed_loop}
            if actor_name:
                params["actor_name"] = actor_name
            if location is not None:
                params["location"] = location
            if rotation is not None:
                params["rotation"] = rotation

            response = unreal.send_command("create_spline_actor", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating spline actor: {e}")

    @mcp.tool()
    def add_spline_point(
        ctx: Context,
        actor_name: str,
        location: List[float],
        coordinate_space: str = "world",
    ) -> Dict[str, Any]:
        """Append a point to a spline actor's USplineComponent.

        Args:
            actor_name: Label or internal name of the spline actor.
            location: Point position as [X, Y, Z].
            coordinate_space: 'world' (default) or 'local'.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "add_spline_point",
                {
                    "actor_name": actor_name,
                    "location": location,
                    "coordinate_space": coordinate_space,
                },
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding spline point: {e}")

    @mcp.tool()
    def set_spline_points(
        ctx: Context,
        actor_name: str,
        points: List[List[float]],
        coordinate_space: str = "world",
        closed_loop: Optional[bool] = None,
    ) -> Dict[str, Any]:
        """Replace all points of a spline actor's USplineComponent.

        Args:
            actor_name: Label or internal name of the spline actor.
            points: List of [X, Y, Z] positions.
            coordinate_space: 'world' (default) or 'local'.
            closed_loop: Optionally set the closed-loop flag.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "points": points,
                "coordinate_space": coordinate_space,
            }
            if closed_loop is not None:
                params["closed_loop"] = closed_loop

            response = unreal.send_command("set_spline_points", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting spline points: {e}")

    @mcp.tool()
    def get_spline_points(
        ctx: Context,
        actor_name: str,
        coordinate_space: str = "world",
    ) -> Dict[str, Any]:
        """Read the points of a spline actor's USplineComponent.

        Args:
            actor_name: Label or internal name of the spline actor.
            coordinate_space: 'world' (default) or 'local'.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "get_spline_points",
                {"actor_name": actor_name, "coordinate_space": coordinate_space},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting spline points: {e}")

    # -----------------------------------------------------------------
    # Data Layers
    # -----------------------------------------------------------------

    @mcp.tool()
    def list_data_layers(ctx: Context) -> Dict[str, Any]:
        """List data layer instances in the current World Partition world."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("list_data_layers", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing data layers: {e}")

    @mcp.tool()
    def create_data_layer(
        ctx: Context,
        name: str,
        is_runtime: bool = False,
        folder: str = "",
    ) -> Dict[str, Any]:
        """Create a data layer (UDataLayerAsset + instance) in a WP world.

        Args:
            name: Name for the data layer asset/instance.
            is_runtime: If True, creates a Runtime data layer; otherwise Editor.
            folder: Optional content folder for the asset (default /Game/DataLayers).
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"name": name, "is_runtime": is_runtime}
            if folder:
                params["folder"] = folder

            response = unreal.send_command("create_data_layer", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating data layer: {e}")

    @mcp.tool()
    def assign_actor_to_data_layer(
        ctx: Context,
        actor_name: str,
        data_layer_name: str,
    ) -> Dict[str, Any]:
        """Add a placed actor to a data layer.

        Args:
            actor_name: Label or internal name of the actor.
            data_layer_name: Short, instance or full name of the data layer.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "assign_actor_to_data_layer",
                {"actor_name": actor_name, "data_layer_name": data_layer_name},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error assigning actor to data layer: {e}")

    @mcp.tool()
    def set_data_layer_state(
        ctx: Context,
        data_layer_name: str,
        visible: Optional[bool] = None,
        loaded_in_editor: Optional[bool] = None,
    ) -> Dict[str, Any]:
        """Set editor visibility and/or load state of a data layer.

        Provide at least one of visible / loaded_in_editor.

        Args:
            data_layer_name: Short, instance or full name of the data layer.
            visible: Editor visibility toggle.
            loaded_in_editor: Editor load-state toggle.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"data_layer_name": data_layer_name}
            if visible is not None:
                params["visible"] = visible
            if loaded_in_editor is not None:
                params["loaded_in_editor"] = loaded_in_editor

            response = unreal.send_command("set_data_layer_state", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting data layer state: {e}")

    # -----------------------------------------------------------------
    # World Partition
    # -----------------------------------------------------------------

    @mcp.tool()
    def get_world_partition_info(ctx: Context) -> Dict[str, Any]:
        """Return World Partition status and bounds for the current world."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_world_partition_info", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting world partition info: {e}")

    @mcp.tool()
    def list_world_partition_cells(ctx: Context) -> Dict[str, Any]:
        """Return aggregate World Partition cell info (best-effort).

        Per-cell enumeration is not exposed via a stable public API, so this
        returns aggregate streaming info only.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("list_world_partition_cells", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing world partition cells: {e}")
