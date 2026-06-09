"""
Editor Tools for Unreal MCP.

This module provides tools for controlling the Unreal Editor viewport,
managing actors, assets, and materials.
"""

import logging
from typing import Any, Dict, List, Optional

from mcp.server.fastmcp import Context, FastMCP

from tools.response import CONNECTION_ERROR, NO_RESPONSE_ERROR, error, success, unwrap, unwrap_list

logger = logging.getLogger("UnrealMCP")


def _get_connection():
    """Return the Unreal connection or None."""
    from tools.unreal_connection import get_unreal_connection

    return get_unreal_connection()


def register_editor_tools(mcp: FastMCP):
    """Register editor tools with the MCP server."""

    # ------------------------------------------------------------------
    # Actor queries
    # ------------------------------------------------------------------

    @mcp.tool()
    def get_actors_in_level(ctx: Context) -> List[Dict[str, Any]]:
        """Get a list of all actors in the current level."""
        try:
            unreal = _get_connection()
            if not unreal:
                return []

            response = unreal.send_command("get_actors_in_level", {})
            return unwrap_list(response, "actors")

        except Exception as e:
            logger.error(f"Error getting actors: {e}")
            return []

    @mcp.tool()
    def find_actors_by_name(ctx: Context, pattern: str) -> List[str]:
        """Find actors by name pattern."""
        try:
            unreal = _get_connection()
            if not unreal:
                return []

            response = unreal.send_command("find_actors_by_name", {"pattern": pattern})
            return unwrap_list(response, "actors")

        except Exception as e:
            logger.error(f"Error finding actors: {e}")
            return []

    # ------------------------------------------------------------------
    # Actor spawning
    # ------------------------------------------------------------------

    @mcp.tool()
    def spawn_actor(
        ctx: Context,
        name: str,
        type: str = "Actor",
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
        static_mesh: str = "",
        class_path: str = "",
    ) -> Dict[str, Any]:
        """Create a new actor in the current level.

        Args:
            ctx: The MCP context
            name: Unique name for the new actor
            type: Actor type alias. Built-in aliases:
                Actor, StaticMeshActor, PointLight, SpotLight,
                DirectionalLight, CameraActor, CineCameraActor,
                SkyLight, ExponentialHeightFog, SkyAtmosphere,
                DecalActor, PostProcessVolume.
                You can also pass any full class path (e.g. /Script/Engine.TriggerBox)
                or a class name for dynamic lookup.
            location: [X, Y, Z] world location (default [0,0,0])
            rotation: [Pitch, Yaw, Roll] in degrees (default [0,0,0])
            scale: [X, Y, Z] scale (default [1,1,1])
            static_mesh: Asset path for StaticMeshActor meshes
            class_path: Explicit actor class path (native or Blueprint generated class)

        Returns:
            Dict with the created actor's properties
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            location = location or [0.0, 0.0, 0.0]
            rotation = rotation or [0.0, 0.0, 0.0]
            scale = scale or [1.0, 1.0, 1.0]

            params: Dict[str, Any] = {
                "name": name,
                "type": type,
                "location": location,
                "rotation": rotation,
                "scale": scale,
            }
            if static_mesh:
                params["static_mesh"] = static_mesh
            if class_path:
                params["class_path"] = class_path

            for key in ("location", "rotation", "scale"):
                val = params[key]
                if not isinstance(val, list) or len(val) != 3:
                    return error(f"Invalid {key} format. Must be a list of 3 float values.")
                params[key] = [float(v) for v in val]

            response = unreal.send_command("spawn_actor", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating actor: {e}")

    @mcp.tool()
    def delete_actor(ctx: Context, name: str) -> Dict[str, Any]:
        """Delete an actor by name."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("delete_actor", {"name": name})
            return unwrap(response)

        except Exception as e:
            return error(f"Error deleting actor: {e}")

    # ------------------------------------------------------------------
    # Actor transforms and properties
    # ------------------------------------------------------------------

    @mcp.tool()
    def set_actor_transform(
        ctx: Context,
        name: str,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Set the transform of an actor."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"name": name}
            if location is not None:
                params["location"] = location
            if rotation is not None:
                params["rotation"] = rotation
            if scale is not None:
                params["scale"] = scale

            response = unreal.send_command("set_actor_transform", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting transform: {e}")

    @mcp.tool()
    def get_actor_properties(ctx: Context, name: str) -> Dict[str, Any]:
        """Get all properties of an actor."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_actor_properties", {"name": name})
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting properties: {e}")

    @mcp.tool()
    def set_actor_property(
        ctx: Context,
        name: str,
        property_name: str,
        property_value: Any,
    ) -> Dict[str, Any]:
        """Set a property on an actor.

        Args:
            name: Name of the actor
            property_name: Name of the property to set
            property_value: Value to set the property to
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "set_actor_property",
                {"name": name, "property_name": property_name, "property_value": property_value},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting actor property: {e}")

    # ------------------------------------------------------------------
    # Viewport and screenshots
    # ------------------------------------------------------------------

    @mcp.tool()
    def focus_viewport(
        ctx: Context,
        target: str = None,
        location: List[float] = None,
        distance: float = 1000.0,
        orientation: List[float] = None,
    ) -> Dict[str, Any]:
        """Focus the viewport on a specific actor or location.

        Args:
            target: Name of the actor to focus on (overrides location)
            location: [X, Y, Z] coordinates to focus on
            distance: Distance from the target/location
            orientation: Optional [Pitch, Yaw, Roll] for the viewport camera
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if target:
                params["target"] = target
            elif location:
                params["location"] = location
            if distance:
                params["distance"] = distance
            if orientation:
                params["orientation"] = orientation

            response = unreal.send_command("focus_viewport", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error focusing viewport: {e}")

    @mcp.tool()
    def take_screenshot(ctx: Context, filepath: str) -> Dict[str, Any]:
        """Capture the active Unreal viewport to a PNG file."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("take_screenshot", {"filepath": filepath})
            return unwrap(response)

        except Exception as e:
            return error(f"Error taking screenshot: {e}")

    # ------------------------------------------------------------------
    # Blueprint actor spawning
    # ------------------------------------------------------------------

    @mcp.tool()
    def spawn_blueprint_actor(
        ctx: Context,
        blueprint_name: str,
        actor_name: str,
        location: List[float] = None,
        rotation: List[float] = None,
    ) -> Dict[str, Any]:
        """Spawn an actor from a Blueprint.

        Args:
            blueprint_name: Name of the Blueprint to spawn from
            actor_name: Name to give the spawned actor
            location: [X, Y, Z] world location (default [0,0,0])
            rotation: [Pitch, Yaw, Roll] in degrees (default [0,0,0])
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            location = location or [0.0, 0.0, 0.0]
            rotation = rotation or [0.0, 0.0, 0.0]

            params = {
                "blueprint_name": blueprint_name,
                "actor_name": actor_name,
                "location": location,
                "rotation": rotation,
            }

            for key in ("location", "rotation"):
                val = params[key]
                if not isinstance(val, list) or len(val) != 3:
                    return error(f"Invalid {key} format. Must be a list of 3 float values.")
                params[key] = [float(v) for v in val]

            response = unreal.send_command("spawn_blueprint_actor", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error spawning blueprint actor: {e}")

    # ------------------------------------------------------------------
    # World settings
    # ------------------------------------------------------------------

    @mcp.tool()
    def set_world_settings(ctx: Context, game_mode_override: str) -> Dict[str, Any]:
        """Set world settings for the current level.

        Args:
            game_mode_override: Name of the Blueprint GameMode to set as default
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "set_world_settings", {"game_mode_override": game_mode_override}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting world settings: {e}")

    # ------------------------------------------------------------------
    # Asset import / Content Browser
    # ------------------------------------------------------------------

    @mcp.tool()
    def import_asset(
        ctx: Context,
        source_filename: str,
        destination_path: str = "/Game/Imported",
        destination_name: str = "",
        replace_existing: bool = True,
        import_type: str = "static_mesh",
        skeleton: str = "",
        create_physics_asset: bool = True,
        combine_meshes: bool = True,
        generate_collision: bool = False,
        import_materials: bool = True,
        import_textures: bool = True,
        import_lods: Optional[bool] = None,
        lod_number: Optional[int] = None,
        normal_import_method: str = "",
        import_animations: Optional[bool] = None,
        import_bone_tracks: Optional[bool] = None,
        import_custom_attribute: Optional[bool] = None,
        animation_length: str = "",
    ) -> Dict[str, Any]:
        """Import an external asset file into the Unreal Content Browser.

        For FBX, the optional LOD / normal / animation flags below extend the importer.

        Args:
            source_filename: Absolute path to the source file
            destination_path: /Game subpath for the imported asset
            destination_name: Optional override for the imported asset name
            replace_existing: Replace existing assets on name collision
            import_type: For FBX only — "static_mesh", "skeletal_mesh", or "animation"
            skeleton: Required for skeletal_mesh/animation imports (asset path to USkeleton)
            create_physics_asset: Create a physics asset alongside skeletal meshes
            combine_meshes: For static meshes, combine sub-meshes into one asset
            generate_collision: For static meshes, auto-generate simple collision
            import_materials: Import materials from the source file
            import_textures: Import textures from the source file
            import_lods: For FBX static/skeletal meshes, import LODs from FBX LOD groups
            lod_number: For FBX static meshes, number of LODs to import (0 = use file's count)
            normal_import_method: For FBX meshes, "compute_normals", "import_normals",
                or "import_normals_and_tangents"
            import_animations: For FBX skeletal_mesh, also import animations
            import_bone_tracks: For FBX animation, import bone tracks (default True)
            import_custom_attribute: For FBX animation, import custom attribute curves
            animation_length: For FBX animation, "exported_time" (default),
                "animated_time", or "set_range"
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "source_filename": source_filename,
                "destination_path": destination_path,
                "replace_existing": replace_existing,
                "import_type": import_type,
                "create_physics_asset": create_physics_asset,
                "combine_meshes": combine_meshes,
                "generate_collision": generate_collision,
                "import_materials": import_materials,
                "import_textures": import_textures,
            }
            if destination_name:
                params["destination_name"] = destination_name
            if skeleton:
                params["skeleton"] = skeleton
            if import_lods is not None:
                params["import_lods"] = bool(import_lods)
            if lod_number is not None:
                params["lod_number"] = int(lod_number)
            if normal_import_method:
                params["normal_import_method"] = normal_import_method
            if import_animations is not None:
                params["import_animations"] = bool(import_animations)
            if import_bone_tracks is not None:
                params["import_bone_tracks"] = bool(import_bone_tracks)
            if import_custom_attribute is not None:
                params["import_custom_attribute"] = bool(import_custom_attribute)
            if animation_length:
                params["animation_length"] = animation_length

            response = unreal.send_command("import_asset", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error importing asset: {e}")

    @mcp.tool()
    def import_gltf(
        ctx: Context,
        source_filename: str,
        destination_path: str = "/Game/Imported",
        destination_name: str = "",
        replace_existing: bool = True,
    ) -> Dict[str, Any]:
        """Import a glTF/GLB file via the Interchange pipeline (extension auto-detected).

        Requires the glTF Importer (Interchange) plugin to be enabled in the project.

        Args:
            source_filename: Absolute path to the .gltf or .glb file
            destination_path: /Game subpath for the imported asset
            destination_name: Optional override for the imported asset name
            replace_existing: Replace existing assets on name collision
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "source_filename": source_filename,
                "destination_path": destination_path,
                "replace_existing": replace_existing,
            }
            if destination_name:
                params["destination_name"] = destination_name

            response = unreal.send_command("import_gltf", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error importing glTF asset: {e}")

    @mcp.tool()
    def import_usd(
        ctx: Context,
        source_filename: str,
        destination_path: str = "/Game/Imported",
        destination_name: str = "",
        replace_existing: bool = True,
    ) -> Dict[str, Any]:
        """Import a USD file (.usd/.usda/.usdc/.usdz) by file extension auto-detection.

        Requires the USD Importer plugin to be enabled in the project.

        Args:
            source_filename: Absolute path to the .usd/.usda/.usdc/.usdz file
            destination_path: /Game subpath for the imported asset
            destination_name: Optional override for the imported asset name
            replace_existing: Replace existing assets on name collision
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "source_filename": source_filename,
                "destination_path": destination_path,
                "replace_existing": replace_existing,
            }
            if destination_name:
                params["destination_name"] = destination_name

            response = unreal.send_command("import_usd", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error importing USD asset: {e}")

    @mcp.tool()
    def export_static_mesh(
        ctx: Context,
        asset_path: str,
        output_filename: str,
    ) -> Dict[str, Any]:
        """Export a StaticMesh asset to a file (e.g. FBX or OBJ, by extension).

        Args:
            asset_path: Content path of the StaticMesh (e.g. /Game/Meshes/SM_Crate)
            output_filename: Absolute output path including extension (.fbx or .obj)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "export_static_mesh",
                {"asset_path": asset_path, "output_filename": output_filename},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error exporting static mesh: {e}")

    @mcp.tool()
    def export_skeletal_mesh(
        ctx: Context,
        asset_path: str,
        output_filename: str,
    ) -> Dict[str, Any]:
        """Export a SkeletalMesh asset to a file (e.g. FBX, by extension).

        Args:
            asset_path: Content path of the SkeletalMesh (e.g. /Game/Meshes/SK_Hero)
            output_filename: Absolute output path including extension (.fbx)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "export_skeletal_mesh",
                {"asset_path": asset_path, "output_filename": output_filename},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error exporting skeletal mesh: {e}")

    @mcp.tool()
    def export_selected_assets(
        ctx: Context,
        asset_paths: List[str],
        output_directory: str,
        extension: str = "fbx",
    ) -> Dict[str, Any]:
        """Export a set of assets to a directory, one file per asset.

        Each output file is named <AssetName>.<extension>. The exporter is auto-resolved
        from the file extension, so the chosen extension must be supported for each asset
        type (e.g. fbx/obj for meshes).

        Args:
            asset_paths: List of content paths to export
            output_directory: Absolute directory to write the files into
            extension: Output file extension (default "fbx")
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "export_selected_assets",
                {
                    "asset_paths": asset_paths,
                    "output_directory": output_directory,
                    "extension": extension,
                },
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error exporting selected assets: {e}")

    @mcp.tool()
    def export_level_manifest(
        ctx: Context,
        output_filename: str,
    ) -> Dict[str, Any]:
        """Export a JSON manifest of all actors in the current level.

        The manifest contains, for each actor: name, label, class, class_path, and the
        location/rotation/scale transform.

        Args:
            output_filename: Absolute path of the .json file to write
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "export_level_manifest", {"output_filename": output_filename}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error exporting level manifest: {e}")

    @mcp.tool()
    def list_assets(
        ctx: Context,
        search_path: str = "/Game",
        class_name: str = "",
        recursive: bool = True,
        include_engine_assets: bool = False,
    ) -> List[Dict[str, Any]]:
        """List assets in the Content Browser with optional class filtering.

        Args:
            search_path: Root path to search (default /Game)
            class_name: Filter by asset class (e.g. StaticMesh, Blueprint, Material)
            recursive: Search subdirectories
            include_engine_assets: Include engine built-in assets
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return []

            response = unreal.send_command(
                "list_assets",
                {
                    "search_path": search_path,
                    "class_name": class_name,
                    "recursive": recursive,
                    "include_engine_assets": include_engine_assets,
                },
            )
            return unwrap_list(response, "assets")

        except Exception as e:
            logger.error(f"Error listing assets: {e}")
            return []

    @mcp.tool()
    def list_static_meshes(
        ctx: Context,
        search_path: str = "/Game",
        recursive: bool = True,
    ) -> List[Dict[str, Any]]:
        """List all StaticMesh assets under a content path."""
        try:
            unreal = _get_connection()
            if not unreal:
                return []
            response = unreal.send_command("list_assets", {
                "search_path": search_path,
                "class_name": "StaticMesh",
                "recursive": recursive,
                "include_engine_assets": False,
            })
            return unwrap_list(response, "assets")
        except Exception as e:
            logger.error(f"Error listing static meshes: {e}")
            return []

    @mcp.tool()
    def list_textures(
        ctx: Context,
        search_path: str = "/Game",
        recursive: bool = True,
    ) -> List[Dict[str, Any]]:
        """List all Texture2D assets under a content path."""
        try:
            unreal = _get_connection()
            if not unreal:
                return []
            response = unreal.send_command("list_assets", {
                "search_path": search_path,
                "class_name": "Texture2D",
                "recursive": recursive,
                "include_engine_assets": False,
            })
            return unwrap_list(response, "assets")
        except Exception as e:
            logger.error(f"Error listing textures: {e}")
            return []

    @mcp.tool()
    def list_blueprints(
        ctx: Context,
        search_path: str = "/Game",
        recursive: bool = True,
    ) -> List[Dict[str, Any]]:
        """List all Blueprint assets under a content path."""
        try:
            unreal = _get_connection()
            if not unreal:
                return []
            response = unreal.send_command("list_assets", {
                "search_path": search_path,
                "class_name": "Blueprint",
                "recursive": recursive,
                "include_engine_assets": False,
            })
            return unwrap_list(response, "assets")
        except Exception as e:
            logger.error(f"Error listing blueprints: {e}")
            return []

    @mcp.tool()
    def inspect_asset(ctx: Context, asset_path: str) -> Dict[str, Any]:
        """Inspect a single asset and return metadata, tags, dependencies, and referencers."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("inspect_asset", {"asset_path": asset_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error inspecting asset: {e}")

    @mcp.tool()
    def list_mesh_sockets(ctx: Context, asset_path: str) -> Dict[str, Any]:
        """List sockets on a StaticMesh or SkeletalMesh asset.

        Args:
            asset_path: Full path of the mesh asset (e.g. /Game/Meshes/SK_Hero)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("list_mesh_sockets", {"asset_path": asset_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error listing mesh sockets: {e}")

    @mcp.tool()
    def set_asset_property(
        ctx: Context,
        asset_path: str,
        property_name: str,
        property_value: Any,
    ) -> Dict[str, Any]:
        """Set an arbitrary property on any asset and mark it dirty.

        Works for Textures (CompressionSettings, SRGB, LODGroup, VirtualTextureStreaming),
        StaticMesh build settings, Material params, DataAssets, etc.

        Args:
            asset_path: Full content path of the asset (e.g. /Game/Textures/T_Hero)
            property_name: Property name as declared on the asset UClass
            property_value: New value (bool/int/float/string or nested object)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "set_asset_property",
                {
                    "asset_path": asset_path,
                    "property_name": property_name,
                    "property_value": property_value,
                },
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting asset property: {e}")

    @mcp.tool()
    def create_asset(
        ctx: Context,
        asset_name: str,
        asset_class: str,
        package_path: str = "/Game/",
        factory_class: str = "",
    ) -> Dict[str, Any]:
        """Create a new asset of any class via its factory.

        Supports DataAsset, DataTable, CurveTable, CurveFloat, CurveVector, CurveLinearColor,
        UserDefinedStruct, UserDefinedEnum, Material, MaterialFunction, BlendSpace, and more.
        Factory class is auto-guessed for common types; pass factory_class to override.

        Args:
            asset_name: Name for the new asset (no path)
            asset_class: Short or full class name (e.g. "DataTable", "CurveFloat", "UserDefinedStruct")
            package_path: Content browser path (default /Game/)
            factory_class: Factory UClass name (optional; auto-resolved for common classes)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "asset_name": asset_name,
                "asset_class": asset_class,
                "package_path": package_path,
            }
            if factory_class:
                params["factory_class"] = factory_class

            response = unreal.send_command("create_asset", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating asset: {e}")

    @mcp.tool()
    def create_asset_of_class(
        ctx: Context,
        asset_class: str,
        name: str,
        package_path: str = "/Game",
        factory_class: str = "",
    ) -> Dict[str, Any]:
        """Create an asset of ANY UClass using ANY UFactory, fully by reflection.

        This is the generic escape hatch for asset types that have no dedicated
        command. The asset class is resolved by reflection, and a matching factory
        is auto-discovered (by scanning every UFactory subclass for one whose
        SupportedClass matches the asset class). If no factory exists, the asset is
        constructed directly via NewObject and registered with the asset registry
        (works for factory-less types such as plain DataAsset subclasses).

        Args:
            asset_class: A /Script path or class name for the asset's UClass
                (e.g. "/Script/Engine.DataAsset", "CurveFloat", "/Script/Engine.CurveLinearColor")
            name: Name for the new asset (no path)
            package_path: Content Browser path (default "/Game")
            factory_class: Optional /Script path or name of a UFactory subclass to use.
                If omitted, a factory is searched for whose SupportedClass matches asset_class.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            if not asset_class:
                return error("asset_class is required")
            if not name:
                return error("name is required")

            params: Dict[str, Any] = {
                "asset_class": asset_class,
                "name": name,
                "package_path": package_path or "/Game",
            }
            if factory_class:
                params["factory_class"] = factory_class

            response = unreal.send_command("create_asset_of_class", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating asset of class: {e}")

    # ------------------------------------------------------------------
    # Content Browser operations (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def rename_asset(
        ctx: Context,
        asset_path: str,
        new_name: str,
    ) -> Dict[str, Any]:
        """Rename an asset in the Content Browser.

        Args:
            asset_path: Full path of the asset to rename (e.g. /Game/Meshes/MyMesh)
            new_name: New name for the asset
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "rename_asset", {"asset_path": asset_path, "new_name": new_name}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error renaming asset: {e}")

    @mcp.tool()
    def delete_asset(ctx: Context, asset_path: str) -> Dict[str, Any]:
        """Delete an asset from the Content Browser.

        Args:
            asset_path: Full path of the asset to delete (e.g. /Game/Meshes/OldMesh)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("delete_asset", {"asset_path": asset_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error deleting asset: {e}")

    @mcp.tool()
    def save_asset(ctx: Context, asset_path: str) -> Dict[str, Any]:
        """Save a single asset.

        Args:
            asset_path: Full path of the asset to save (e.g. /Game/Blueprints/BP_Player)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("save_asset", {"asset_path": asset_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error saving asset: {e}")

    @mcp.tool()
    def save_all_dirty_assets(ctx: Context) -> Dict[str, Any]:
        """Save all modified (dirty) assets in the project."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("save_all_dirty_assets", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error saving assets: {e}")

    # ------------------------------------------------------------------
    # Materials
    # ------------------------------------------------------------------

    @mcp.tool()
    def get_available_materials(
        ctx: Context,
        search_path: str = "/Game",
        include_engine_materials: bool = False,
    ) -> List[Dict[str, Any]]:
        """Get a list of materials and material instances available in the project."""
        try:
            unreal = _get_connection()
            if not unreal:
                return []

            response = unreal.send_command(
                "get_available_materials",
                {"search_path": search_path, "include_engine_materials": include_engine_materials},
            )
            return unwrap_list(response, "materials")

        except Exception as e:
            logger.error(f"Error getting available materials: {e}")
            return []

    @mcp.tool()
    def duplicate_asset(
        ctx: Context,
        source_path: str,
        destination_path: str,
        destination_name: str,
    ) -> Dict[str, Any]:
        """Duplicate an asset to a new location in the Content Browser."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "duplicate_asset",
                {
                    "source_path": source_path,
                    "destination_path": destination_path,
                    "destination_name": destination_name,
                },
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error duplicating asset: {e}")

    @mcp.tool()
    def create_material_instance(
        ctx: Context,
        source_material_path: str,
        destination_path: str,
        destination_name: str,
    ) -> Dict[str, Any]:
        """Create a material instance asset from a parent material."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_material_instance",
                {
                    "source_material_path": source_material_path,
                    "destination_path": destination_path,
                    "destination_name": destination_name,
                },
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating material instance: {e}")

    @mcp.tool()
    def set_material_instance_parameter(
        ctx: Context,
        material_instance_path: str,
        parameter_name: str,
        parameter_type: str,
        value: Optional[Any] = None,
        texture_path: str = "",
    ) -> Dict[str, Any]:
        """Set a scalar, vector, or texture parameter on a material instance."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "material_instance_path": material_instance_path,
                "parameter_name": parameter_name,
                "parameter_type": parameter_type,
            }
            if parameter_type.lower() in {"scalar", "vector", "color"}:
                params["value"] = value
            if parameter_type.lower() == "texture" and texture_path:
                params["texture_path"] = texture_path

            response = unreal.send_command("set_material_instance_parameter", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting material instance parameter: {e}")

    @mcp.tool()
    def apply_material_to_actor(
        ctx: Context,
        actor_name: str,
        material_path: str,
        material_slot: int = 0,
        component_name: str = "",
    ) -> Dict[str, Any]:
        """Apply a material to an actor mesh component in the current level."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "material_path": material_path,
                "material_slot": int(material_slot),
            }
            if component_name:
                params["component_name"] = component_name

            response = unreal.send_command("apply_material_to_actor", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error applying material to actor: {e}")

    # ------------------------------------------------------------------
    # Level operations (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def open_level(ctx: Context, level_path: str) -> Dict[str, Any]:
        """Open a level by its asset path.

        Args:
            level_path: Content Browser path of the level (e.g. /Game/Maps/MainLevel)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("open_level", {"level_path": level_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error opening level: {e}")

    @mcp.tool()
    def save_current_level(ctx: Context) -> Dict[str, Any]:
        """Save the currently open level."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("save_current_level", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error saving level: {e}")

    @mcp.tool()
    def create_level(
        ctx: Context,
        level_path: str,
        template: str = "",
    ) -> Dict[str, Any]:
        """Create a new level.

        Args:
            level_path: Content Browser path for the new level (e.g. /Game/Maps/NewMap)
            template: Optional template level path to copy from
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"level_path": level_path}
            if template:
                params["template"] = template

            response = unreal.send_command("create_level", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating level: {e}")

    # ------------------------------------------------------------------
    # Editor / runtime control (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def start_pie(ctx: Context) -> Dict[str, Any]:
        """Start Play-In-Editor (PIE) session."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("start_pie", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error starting PIE: {e}")

    @mcp.tool()
    def stop_pie(ctx: Context) -> Dict[str, Any]:
        """Stop the current Play-In-Editor (PIE) session."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("stop_pie", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error stopping PIE: {e}")

    @mcp.tool()
    def execute_console_command(ctx: Context, command: str) -> Dict[str, Any]:
        """Execute an Unreal console command.

        Args:
            command: Console command string (e.g. 'stat fps', 'r.SetRes 1920x1080')
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("execute_console_command", {"command": command})
            return unwrap(response)

        except Exception as e:
            return error(f"Error executing console command: {e}")

    # ------------------------------------------------------------------
    # Actor labels, folders, tags (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def set_actor_label(ctx: Context, name: str, label: str) -> Dict[str, Any]:
        """Set the display label of an actor.

        Args:
            name: Current name of the actor
            label: New display label
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "set_actor_label", {"name": name, "label": label}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting actor label: {e}")

    @mcp.tool()
    def set_actor_folder(ctx: Context, name: str, folder_path: str) -> Dict[str, Any]:
        """Set the folder path for an actor in the World Outliner.

        Args:
            name: Name of the actor
            folder_path: Folder path (e.g. 'Lighting/Dynamic')
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "set_actor_folder", {"name": name, "folder_path": folder_path}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting actor folder: {e}")

    @mcp.tool()
    def set_actor_tags(ctx: Context, name: str, tags: List[str]) -> Dict[str, Any]:
        """Set tags on an actor (replaces existing tags).

        Args:
            name: Name of the actor
            tags: List of tag strings
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "set_actor_tags", {"name": name, "tags": tags}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting actor tags: {e}")

    # ------------------------------------------------------------------
    # Actor queries (new Phase 1)
    # ------------------------------------------------------------------

    @mcp.tool()
    def find_actors_by_class(ctx: Context, class_name: str) -> List[Dict[str, Any]]:
        """Find actors in the level by class name.

        Args:
            class_name: Class name to filter by (e.g. StaticMeshActor, PointLight)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return []

            response = unreal.send_command("find_actors_by_class", {"class_name": class_name})
            return unwrap_list(response, "actors")

        except Exception as e:
            logger.error(f"Error finding actors by class: {e}")
            return []

    @mcp.tool()
    def find_actors_by_tag(ctx: Context, tag: str) -> List[Dict[str, Any]]:
        """Find actors in the level that have a specific tag.

        Args:
            tag: Tag string to search for
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return []

            response = unreal.send_command("find_actors_by_tag", {"tag": tag})
            return unwrap_list(response, "actors")

        except Exception as e:
            logger.error(f"Error finding actors by tag: {e}")
            return []

    # ------------------------------------------------------------------
    # Content Browser operations (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def move_asset(
        ctx: Context,
        asset_path: str,
        destination_path: str,
    ) -> Dict[str, Any]:
        """Move an asset to a different folder in the Content Browser.

        Args:
            asset_path: Full path of the asset (e.g. /Game/Meshes/MyMesh)
            destination_path: Destination folder path (e.g. /Game/NewFolder)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "move_asset", {"asset_path": asset_path, "destination_path": destination_path}
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error moving asset: {e}")

    @mcp.tool()
    def create_folder(ctx: Context, folder_path: str) -> Dict[str, Any]:
        """Create a folder in the Content Browser.

        Args:
            folder_path: Full path for the new folder (e.g. /Game/NewFolder/Subfolder)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_folder", {"folder_path": folder_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating folder: {e}")

    @mcp.tool()
    def delete_folder(ctx: Context, folder_path: str) -> Dict[str, Any]:
        """Delete a folder from the Content Browser.

        Args:
            folder_path: Full path of the folder to delete (e.g. /Game/OldFolder)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("delete_folder", {"folder_path": folder_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error deleting folder: {e}")

    @mcp.tool()
    def reimport_asset(ctx: Context, asset_path: str) -> Dict[str, Any]:
        """Reimport an asset from its original source file.

        Args:
            asset_path: Full path of the asset to reimport (e.g. /Game/Meshes/MyMesh)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("reimport_asset", {"asset_path": asset_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error reimporting asset: {e}")

    # ------------------------------------------------------------------
    # Actor attachment (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def attach_actor(
        ctx: Context,
        child_name: str,
        parent_name: str,
        socket_name: str = "",
        attachment_rule: str = "KeepWorld",
    ) -> Dict[str, Any]:
        """Attach an actor to another actor.

        Args:
            child_name: Name of the actor to attach
            parent_name: Name of the parent actor
            socket_name: Optional socket name on the parent
            attachment_rule: KeepWorld, KeepRelative, or SnapToTarget
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "child_name": child_name,
                "parent_name": parent_name,
                "attachment_rule": attachment_rule,
            }
            if socket_name:
                params["socket_name"] = socket_name

            response = unreal.send_command("attach_actor", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error attaching actor: {e}")

    @mcp.tool()
    def detach_actor(ctx: Context, name: str) -> Dict[str, Any]:
        """Detach an actor from its parent.

        Args:
            name: Name of the actor to detach
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("detach_actor", {"name": name})
            return unwrap(response)

        except Exception as e:
            return error(f"Error detaching actor: {e}")

    # ------------------------------------------------------------------
    # Actor selection (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def select_actors(ctx: Context, names: List[str]) -> Dict[str, Any]:
        """Select actors in the editor viewport by name.

        Args:
            names: List of actor names to select
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("select_actors", {"names": names})
            return unwrap(response)

        except Exception as e:
            return error(f"Error selecting actors: {e}")

    @mcp.tool()
    def get_selected_actors(ctx: Context) -> Dict[str, Any]:
        """Get the currently selected actors in the editor."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_selected_actors", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting selected actors: {e}")

    # ------------------------------------------------------------------
    # Level operations (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def save_all_levels(ctx: Context) -> Dict[str, Any]:
        """Save all levels and dirty packages."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("save_all_levels", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error saving all levels: {e}")

    @mcp.tool()
    def add_sublevel(ctx: Context, level_path: str) -> Dict[str, Any]:
        """Add a sublevel to the current persistent level.

        Args:
            level_path: Content Browser path of the level to add (e.g. /Game/Maps/SubLevel)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("add_sublevel", {"level_path": level_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding sublevel: {e}")

    @mcp.tool()
    def remove_sublevel(ctx: Context, level_path: str) -> Dict[str, Any]:
        """Remove a sublevel from the current persistent level.

        Args:
            level_path: Path of the sublevel to remove
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("remove_sublevel", {"level_path": level_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing sublevel: {e}")

    @mcp.tool()
    def toggle_level_visibility(ctx: Context, level_path: str) -> Dict[str, Any]:
        """Toggle the editor visibility of a streaming sublevel.

        Args:
            level_path: Path of the sublevel to toggle
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("toggle_level_visibility", {"level_path": level_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error toggling level visibility: {e}")

    # ------------------------------------------------------------------
    # Material tools (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def create_material(
        ctx: Context,
        material_name: str,
        destination_path: str = "/Game/Materials",
    ) -> Dict[str, Any]:
        """Create a new base material asset.

        Args:
            material_name: Name for the new material
            destination_path: Content Browser path for the material (default /Game/Materials)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("create_material", {
                "material_name": material_name,
                "destination_path": destination_path,
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating material: {e}")

    @mcp.tool()
    def query_material_parameters(ctx: Context, material_path: str) -> Dict[str, Any]:
        """Query all parameters (scalar, vector, texture) defined on a material or material instance.

        Args:
            material_path: Content Browser path of the material
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("query_material_parameters", {"material_path": material_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error querying material parameters: {e}")

    @mcp.tool()
    def batch_apply_material(
        ctx: Context,
        material_path: str,
        actor_names: List[str],
        material_slot: int = 0,
    ) -> Dict[str, Any]:
        """Apply a material to multiple actors at once.

        Args:
            material_path: Content Browser path of the material to apply
            actor_names: List of actor names to apply the material to
            material_slot: Material slot index (default 0)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("batch_apply_material", {
                "material_path": material_path,
                "actor_names": actor_names,
                "material_slot": int(material_slot),
            })
            return unwrap(response)

        except Exception as e:
            return error(f"Error batch applying material: {e}")

    # ------------------------------------------------------------------
    # Project/runtime control (Phase 2)
    # ------------------------------------------------------------------

    @mcp.tool()
    def build_lighting(ctx: Context) -> Dict[str, Any]:
        """Build lighting for the current level."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("build_lighting", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error building lighting: {e}")

    @mcp.tool()
    def build_navigation(ctx: Context) -> Dict[str, Any]:
        """Build navigation mesh for the current level."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("build_navigation", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error building navigation: {e}")

    @mcp.tool()
    def open_asset_editor(ctx: Context, asset_path: str) -> Dict[str, Any]:
        """Open the asset editor for a specific asset (Blueprint editor, Material editor, etc.).

        Args:
            asset_path: Content Browser path of the asset to open
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("open_asset_editor", {"asset_path": asset_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error opening asset editor: {e}")

    @mcp.tool()
    def get_project_settings(ctx: Context) -> Dict[str, Any]:
        """Get project settings and information (project name, engine version, current level, etc.)."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("get_project_settings", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error getting project settings: {e}")

    # ------------------------------------------------------------------
    # Actor components (Phase 3)
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_component_to_actor(
        ctx: Context,
        actor_name: str,
        component_class: str,
        component_name: str = "",
    ) -> Dict[str, Any]:
        """Add a new component (by class) to a placed actor.

        Args:
            actor_name: Name of the target actor
            component_class: Component class (e.g. "StaticMeshComponent",
                "PointLightComponent", or a full class path)
            component_name: Optional name for the new component
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "component_class": component_class,
            }
            if component_name:
                params["component_name"] = component_name

            response = unreal.send_command("add_component_to_actor", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding component to actor: {e}")

    @mcp.tool()
    def remove_component_from_actor(
        ctx: Context,
        actor_name: str,
        component_name: str,
    ) -> Dict[str, Any]:
        """Remove a component from a placed actor by component name.

        Args:
            actor_name: Name of the target actor
            component_name: Name of the component to remove
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "remove_component_from_actor",
                {"actor_name": actor_name, "component_name": component_name},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error removing component from actor: {e}")

    @mcp.tool()
    def find_actor_components(ctx: Context, actor_name: str) -> Dict[str, Any]:
        """List all components on a placed actor (name + class).

        Args:
            actor_name: Name of the target actor
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("find_actor_components", {"actor_name": actor_name})
            return unwrap(response)

        except Exception as e:
            return error(f"Error finding actor components: {e}")

    @mcp.tool()
    def set_actor_component_transform(
        ctx: Context,
        actor_name: str,
        component_name: str,
        location: List[float] = None,
        rotation: List[float] = None,
        scale: List[float] = None,
    ) -> Dict[str, Any]:
        """Set the relative transform of a scene component on a placed actor.

        Args:
            actor_name: Name of the target actor
            component_name: Name of the scene component
            location: Optional [X, Y, Z] relative location
            rotation: Optional [Pitch, Yaw, Roll] relative rotation
            scale: Optional [X, Y, Z] relative scale
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "component_name": component_name,
            }
            if location is not None:
                params["location"] = location
            if rotation is not None:
                params["rotation"] = rotation
            if scale is not None:
                params["scale"] = scale

            response = unreal.send_command("set_actor_component_transform", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting actor component transform: {e}")

    # ------------------------------------------------------------------
    # Actor queries by folder / level (Phase 3)
    # ------------------------------------------------------------------

    @mcp.tool()
    def find_actors_by_folder(ctx: Context, folder_path: str) -> List[Dict[str, Any]]:
        """Find actors whose World Outliner folder matches a path.

        Args:
            folder_path: Folder path to match (e.g. "Lighting/Dynamic").
                Actors in the folder and its subfolders are returned.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return []

            response = unreal.send_command("find_actors_by_folder", {"folder_path": folder_path})
            return unwrap_list(response, "actors")

        except Exception as e:
            logger.error(f"Error finding actors by folder: {e}")
            return []

    @mcp.tool()
    def find_actors_by_level(ctx: Context, level_name: str) -> List[Dict[str, Any]]:
        """Find actors belonging to a named level or sublevel.

        Args:
            level_name: Level/sublevel name or package name fragment (e.g. "SubLevel")
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return []

            response = unreal.send_command("find_actors_by_level", {"level_name": level_name})
            return unwrap_list(response, "actors")

        except Exception as e:
            logger.error(f"Error finding actors by level: {e}")
            return []

    # ------------------------------------------------------------------
    # Viewport / details (Phase 3)
    # ------------------------------------------------------------------

    @mcp.tool()
    def frame_selected_viewport(ctx: Context) -> Dict[str, Any]:
        """Focus the active viewport camera on the current selection."""
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("frame_selected_viewport", {})
            return unwrap(response)

        except Exception as e:
            return error(f"Error framing selected viewport: {e}")

    @mcp.tool()
    def open_actor_details(ctx: Context, name: str) -> Dict[str, Any]:
        """Select an actor and update the editor Details panel.

        Args:
            name: Name of the actor to select
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("open_actor_details", {"name": name})
            return unwrap(response)

        except Exception as e:
            return error(f"Error opening actor details: {e}")

    # ------------------------------------------------------------------
    # Level operations (Phase 3)
    # ------------------------------------------------------------------

    @mcp.tool()
    def duplicate_level(
        ctx: Context,
        source_path: str,
        destination_path: str,
        destination_name: str,
    ) -> Dict[str, Any]:
        """Duplicate a level (.umap) asset to a new location.

        Args:
            source_path: Content path of the source level (e.g. /Game/Maps/Main)
            destination_path: Destination folder (e.g. /Game/Maps)
            destination_name: Name for the duplicated level
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "duplicate_level",
                {
                    "source_path": source_path,
                    "destination_path": destination_path,
                    "destination_name": destination_name,
                },
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error duplicating level: {e}")

    # ------------------------------------------------------------------
    # Material tools (Phase 3)
    # ------------------------------------------------------------------

    @mcp.tool()
    def create_decal_material(
        ctx: Context,
        material_name: str,
        destination_path: str = "/Game/Materials",
    ) -> Dict[str, Any]:
        """Create a deferred-decal material (MaterialDomain=DeferredDecal, Translucent).

        Args:
            material_name: Name for the new material
            destination_path: Content path (default /Game/Materials)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_decal_material",
                {"material_name": material_name, "destination_path": destination_path},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating decal material: {e}")

    @mcp.tool()
    def create_postprocess_material(
        ctx: Context,
        material_name: str,
        destination_path: str = "/Game/Materials",
    ) -> Dict[str, Any]:
        """Create a post-process material (MaterialDomain=PostProcess).

        Args:
            material_name: Name for the new material
            destination_path: Content path (default /Game/Materials)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_postprocess_material",
                {"material_name": material_name, "destination_path": destination_path},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating post-process material: {e}")

    @mcp.tool()
    def copy_material_instance_parameters(
        ctx: Context,
        source_path: str,
        destination_path: str,
    ) -> Dict[str, Any]:
        """Copy all scalar/vector/texture parameters from one material instance to another.

        Args:
            source_path: Content path of the source UMaterialInstanceConstant
            destination_path: Content path of the destination UMaterialInstanceConstant
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "copy_material_instance_parameters",
                {"source_path": source_path, "destination_path": destination_path},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error copying material instance parameters: {e}")

    # ------------------------------------------------------------------
    # Texture properties (Phase 3)
    # ------------------------------------------------------------------

    @mcp.tool()
    def set_texture_properties(
        ctx: Context,
        texture_path: str,
        lod_group: str = "",
        compression_settings: str = "",
        srgb: Optional[bool] = None,
        virtual_texture_streaming: Optional[bool] = None,
    ) -> Dict[str, Any]:
        """Set properties on a Texture2D asset and update its resource.

        Args:
            texture_path: Content path of the Texture2D
            lod_group: TextureGroup enum name (e.g. "TEXTUREGROUP_World" or "World")
            compression_settings: TextureCompressionSettings enum name
                (e.g. "TC_Normalmap" or "Normalmap")
            srgb: Optional sRGB flag
            virtual_texture_streaming: Optional virtual texture streaming flag
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"texture_path": texture_path}
            if lod_group:
                params["lod_group"] = lod_group
            if compression_settings:
                params["compression_settings"] = compression_settings
            if srgb is not None:
                params["srgb"] = bool(srgb)
            if virtual_texture_streaming is not None:
                params["virtual_texture_streaming"] = bool(virtual_texture_streaming)

            response = unreal.send_command("set_texture_properties", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting texture properties: {e}")

    # ------------------------------------------------------------------
    # Material graph authoring
    # ------------------------------------------------------------------

    @mcp.tool()
    def add_material_expression(
        ctx: Context,
        material_path: str,
        expression_class: str,
        node_pos_x: int = 0,
        node_pos_y: int = 0,
        parameter_name: str = "",
        scalar_value: Optional[float] = None,
        vector_value: Optional[List[float]] = None,
        texture_path: str = "",
        coordinate_index: Optional[int] = None,
        u_tiling: Optional[float] = None,
        v_tiling: Optional[float] = None,
    ) -> Dict[str, Any]:
        """Add a material expression node to a base material's graph.

        Args:
            material_path: Content path of the UMaterial (e.g. /Game/Materials/M_Base)
            expression_class: Expression class name (e.g. "MaterialExpressionConstant3Vector",
                "MaterialExpressionTextureSample", "MaterialExpressionScalarParameter",
                "MaterialExpressionMultiply", "MaterialExpressionTextureCoordinate").
                Short names, "U"-prefixed names, or full /Script paths are accepted.
            node_pos_x: X position of the node in the material graph
            node_pos_y: Y position of the node in the material graph
            parameter_name: For Scalar/Vector/Texture parameter expressions, the parameter name
            scalar_value: For Constant or ScalarParameter, the float value
            vector_value: For Constant3Vector/Constant4Vector/VectorParameter, an [R,G,B] or [R,G,B,A] list
            texture_path: For TextureSample expressions, the texture asset path to assign
            coordinate_index: For TextureCoordinate, the UV channel index
            u_tiling: For TextureCoordinate, the U tiling factor
            v_tiling: For TextureCoordinate, the V tiling factor

        Returns:
            Dict with the created expression's id (use it in connect_material_expressions)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "material_path": material_path,
                "expression_class": expression_class,
                "node_pos_x": int(node_pos_x),
                "node_pos_y": int(node_pos_y),
            }
            if parameter_name:
                params["parameter_name"] = parameter_name
            if scalar_value is not None:
                params["scalar_value"] = float(scalar_value)
            if vector_value is not None:
                params["vector_value"] = [float(v) for v in vector_value]
            if texture_path:
                params["texture_path"] = texture_path
            if coordinate_index is not None:
                params["coordinate_index"] = int(coordinate_index)
            if u_tiling is not None:
                params["u_tiling"] = float(u_tiling)
            if v_tiling is not None:
                params["v_tiling"] = float(v_tiling)

            response = unreal.send_command("add_material_expression", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding material expression: {e}")

    @mcp.tool()
    def connect_material_expressions(
        ctx: Context,
        material_path: str,
        from_expression: str,
        from_output: str = "",
        to_expression: str = "",
        to_input: str = "",
        to_property: str = "",
    ) -> Dict[str, Any]:
        """Connect a material expression output to another expression's input or a material property.

        Provide either to_property (to wire into a material output) OR to_expression (to wire
        into another node's input).

        Args:
            material_path: Content path of the UMaterial
            from_expression: Source expression id (returned by add_material_expression)
            from_output: Name of the source output pin (leave empty for the first output)
            to_expression: Target expression id (when connecting node-to-node)
            to_input: Name of the target input pin (leave empty for the first input)
            to_property: Material property name to connect to (e.g. "BaseColor", "Metallic",
                "Roughness", "Normal", "EmissiveColor", "Opacity", "AmbientOcclusion")
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            if not to_property and not to_expression:
                return error("Must provide either to_property or to_expression")

            params: Dict[str, Any] = {
                "material_path": material_path,
                "from_expression": from_expression,
            }
            if from_output:
                params["from_output"] = from_output
            if to_property:
                params["to_property"] = to_property
            if to_expression:
                params["to_expression"] = to_expression
            if to_input:
                params["to_input"] = to_input

            response = unreal.send_command("connect_material_expressions", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error connecting material expressions: {e}")

    @mcp.tool()
    def set_material_expression_parameter(
        ctx: Context,
        material_path: str,
        expression_id: str,
        parameter_name: str = "",
        scalar_value: Optional[float] = None,
        vector_value: Optional[List[float]] = None,
        texture_path: str = "",
        coordinate_index: Optional[int] = None,
        u_tiling: Optional[float] = None,
        v_tiling: Optional[float] = None,
    ) -> Dict[str, Any]:
        """Set the default value / parameter name on an existing material expression node.

        Args:
            material_path: Content path of the UMaterial
            expression_id: Expression id (returned by add_material_expression)
            parameter_name: New parameter name (for Scalar/Vector/Texture parameter nodes)
            scalar_value: New float value (Constant / ScalarParameter)
            vector_value: New [R,G,B] or [R,G,B,A] value (Constant3Vector/Constant4Vector/VectorParameter)
            texture_path: New texture asset path (TextureSample nodes)
            coordinate_index: TextureCoordinate UV channel index
            u_tiling: TextureCoordinate U tiling factor
            v_tiling: TextureCoordinate V tiling factor
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "material_path": material_path,
                "expression_id": expression_id,
            }
            if parameter_name:
                params["parameter_name"] = parameter_name
            if scalar_value is not None:
                params["scalar_value"] = float(scalar_value)
            if vector_value is not None:
                params["vector_value"] = [float(v) for v in vector_value]
            if texture_path:
                params["texture_path"] = texture_path
            if coordinate_index is not None:
                params["coordinate_index"] = int(coordinate_index)
            if u_tiling is not None:
                params["u_tiling"] = float(u_tiling)
            if v_tiling is not None:
                params["v_tiling"] = float(v_tiling)

            response = unreal.send_command("set_material_expression_parameter", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error setting material expression parameter: {e}")

    @mcp.tool()
    def recompile_material(ctx: Context, material_path: str) -> Dict[str, Any]:
        """Recompile a material to reflect graph changes, then save it.

        Args:
            material_path: Content path of the UMaterial to recompile
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command("recompile_material", {"material_path": material_path})
            return unwrap(response)

        except Exception as e:
            return error(f"Error recompiling material: {e}")

    @mcp.tool()
    def create_material_function(
        ctx: Context,
        function_name: str,
        destination_path: str = "/Game/Materials",
    ) -> Dict[str, Any]:
        """Create a new UMaterialFunction asset.

        Args:
            function_name: Name for the new material function
            destination_path: Content path (default /Game/Materials)
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            response = unreal.send_command(
                "create_material_function",
                {"function_name": function_name, "destination_path": destination_path},
            )
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating material function: {e}")

    @mcp.tool()
    def add_material_function_input(
        ctx: Context,
        function_path: str,
        input_name: str,
        input_type: str = "",
        node_pos_x: int = 0,
        node_pos_y: int = 0,
    ) -> Dict[str, Any]:
        """Add a FunctionInput node to a material function.

        Args:
            function_path: Content path of the UMaterialFunction
            input_name: Name of the input pin
            input_type: Optional input type ("Scalar", "Vector2", "Vector3", "Vector4",
                "Texture2D", "TextureCube", "StaticBool", "Bool", "MaterialAttributes")
            node_pos_x: X position of the node
            node_pos_y: Y position of the node
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "function_path": function_path,
                "input_name": input_name,
                "node_pos_x": int(node_pos_x),
                "node_pos_y": int(node_pos_y),
            }
            if input_type:
                params["input_type"] = input_type

            response = unreal.send_command("add_material_function_input", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding material function input: {e}")

    @mcp.tool()
    def add_material_function_output(
        ctx: Context,
        function_path: str,
        output_name: str,
        node_pos_x: int = 0,
        node_pos_y: int = 0,
    ) -> Dict[str, Any]:
        """Add a FunctionOutput node to a material function.

        Args:
            function_path: Content path of the UMaterialFunction
            output_name: Name of the output pin
            node_pos_x: X position of the node
            node_pos_y: Y position of the node
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "function_path": function_path,
                "output_name": output_name,
                "node_pos_x": int(node_pos_x),
                "node_pos_y": int(node_pos_y),
            }

            response = unreal.send_command("add_material_function_output", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error adding material function output: {e}")

    # ------------------------------------------------------------------
    # Asset / content quality-of-life (Phase: asset-qol)
    # ------------------------------------------------------------------

    @mcp.tool()
    def migrate_asset(
        ctx: Context,
        asset_path: str = "",
        asset_paths: Optional[List[str]] = None,
        destination_path: str = "",
    ) -> Dict[str, Any]:
        """Migrate an asset and its dependencies to another content root/folder.

        Resolves each asset path to its package and calls
        IAssetTools::MigratePackages. When a destination is supplied the headless
        overload is used (prompt suppressed); without one, an interactive editor
        session may show a destination picker.

        Args:
            asset_path: Single asset content path (e.g. /Game/Meshes/SM_Rock).
            asset_paths: Optional list of asset content paths to migrate.
            destination_path: Optional target content directory (filesystem
                Content path) for the migrated packages.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {}
            if asset_paths:
                params["asset_paths"] = asset_paths
            if asset_path:
                params["asset_path"] = asset_path
            if destination_path:
                params["destination_path"] = destination_path

            if "asset_paths" not in params and "asset_path" not in params:
                return error("Provide 'asset_path' or 'asset_paths'")

            response = unreal.send_command("migrate_asset", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error migrating asset: {e}")

    @mcp.tool()
    def fixup_redirectors(
        ctx: Context,
        path: str = "/Game",
    ) -> Dict[str, Any]:
        """Fix up all object redirectors under a content path.

        Gathers UObjectRedirector assets recursively under the path and calls
        IAssetTools::FixupReferencers to repoint references and delete the
        redirectors.

        Args:
            path: Content path to scan recursively. Defaults to /Game.
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"path": path or "/Game"}

            response = unreal.send_command("fixup_redirectors", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error fixing up redirectors: {e}")

    @mcp.tool()
    def generate_thumbnail(
        ctx: Context,
        asset_path: str,
    ) -> Dict[str, Any]:
        """(Re)generate and save the thumbnail for an asset.

        Renders a thumbnail via ThumbnailTools, caches it into the asset's
        package thumbnail map, and saves the package.

        Args:
            asset_path: Content path of the asset (e.g. /Game/Meshes/SM_Rock).
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {"asset_path": asset_path}

            response = unreal.send_command("generate_thumbnail", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error generating thumbnail: {e}")

    @mcp.tool()
    def create_material_instance_dynamic(
        ctx: Context,
        actor_name: str,
        component_name: str = "",
        material_slot: int = 0,
        parent_material_path: str = "",
        scalar_params: Optional[Dict[str, float]] = None,
        vector_params: Optional[Dict[str, List[float]]] = None,
    ) -> Dict[str, Any]:
        """Create a runtime UMaterialInstanceDynamic on a placed actor's mesh.

        Creates a dynamic material instance (MID) on the actor's mesh component
        and optionally sets scalar/vector parameters. MIDs are runtime-only and
        are not saved as assets; this is most useful for PIE/runtime tweaking.

        Args:
            actor_name: Name or label of the target actor.
            component_name: Optional mesh component name; defaults to the first
                mesh component found on the actor.
            material_slot: Material element index to apply the MID to.
            parent_material_path: Optional parent material content path. If
                omitted, the MID derives from the slot's current material.
            scalar_params: Optional mapping of parameter name -> float value.
            vector_params: Optional mapping of parameter name -> [r, g, b, a].
        """
        try:
            unreal = _get_connection()
            if not unreal:
                return CONNECTION_ERROR

            params: Dict[str, Any] = {
                "actor_name": actor_name,
                "material_slot": int(material_slot),
            }
            if component_name:
                params["component_name"] = component_name
            if parent_material_path:
                params["parent_material_path"] = parent_material_path
            if scalar_params:
                params["scalar_params"] = scalar_params
            if vector_params:
                params["vector_params"] = vector_params

            response = unreal.send_command("create_material_instance_dynamic", params)
            return unwrap(response)

        except Exception as e:
            return error(f"Error creating dynamic material instance: {e}")

    logger.info("Editor tools registered successfully")
