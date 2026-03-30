# Unreal MCP Editor Tools

Tools for managing actors, viewport, assets, materials, levels, and editor runtime.

## Actor Queries

### get_actors_in_level

Get a list of all actors in the current level.

**Parameters:** None

**Returns:** List of actor objects with properties.

### find_actors_by_name

Find actors by name pattern.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `pattern` | string | yes | Name or partial name pattern to match |

### find_actors_by_class

Find actors by class name.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `class_name` | string | yes | Class name (e.g. `StaticMeshActor`, `PointLight`) |

### find_actors_by_tag

Find actors that have a specific tag.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `tag` | string | yes | Tag string to search for |

## Actor Spawning

### spawn_actor

Create a new actor in the current level.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `name` | string | yes | | Unique name for the new actor |
| `type` | string | no | `"Actor"` | Actor type alias or class path (see below) |
| `location` | [X, Y, Z] | no | [0,0,0] | World location |
| `rotation` | [P, Y, R] | no | [0,0,0] | Rotation in degrees |
| `scale` | [X, Y, Z] | no | [1,1,1] | Scale |
| `static_mesh` | string | no | `""` | Asset path for StaticMeshActor meshes |
| `class_path` | string | no | `""` | Explicit actor class path (native or Blueprint) |

**Built-in actor type aliases:**
Actor, StaticMeshActor, PointLight, SpotLight, DirectionalLight, CameraActor, CineCameraActor, SkyLight, ExponentialHeightFog, SkyAtmosphere, DecalActor, PostProcessVolume.

Any full class path (e.g. `/Script/Engine.TriggerBox`) or class name for dynamic lookup also works.

### delete_actor

Delete an actor by name.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `name` | string | yes | Name of the actor to delete |

### spawn_blueprint_actor

Spawn an actor from a Blueprint.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Name of the Blueprint to spawn from |
| `actor_name` | string | yes | | Name for the spawned actor |
| `location` | [X, Y, Z] | no | [0,0,0] | World location |
| `rotation` | [P, Y, R] | no | [0,0,0] | Rotation in degrees |

## Actor Transforms and Properties

### set_actor_transform

Set the transform of an actor.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `name` | string | yes | Name of the actor |
| `location` | [X, Y, Z] | no | World location |
| `rotation` | [P, Y, R] | no | Rotation in degrees |
| `scale` | [X, Y, Z] | no | Scale |

### get_actor_properties

Get all properties of an actor.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `name` | string | yes | Name of the actor |

### set_actor_property

Set a property on an actor.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `name` | string | yes | Name of the actor |
| `property_name` | string | yes | Property to set |
| `property_value` | any | yes | Value to set |

## Actor Labels, Folders, Tags

### set_actor_label

Set the display label of an actor in the World Outliner.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `name` | string | yes | Current name of the actor |
| `label` | string | yes | New display label |

### set_actor_folder

Set the folder path for an actor in the World Outliner.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `name` | string | yes | Name of the actor |
| `folder_path` | string | yes | Folder path (e.g. `Lighting/Dynamic`) |

### set_actor_tags

Set tags on an actor (replaces existing tags).

| Parameter | Type | Required | Description |
|---|---|---|---|
| `name` | string | yes | Name of the actor |
| `tags` | string[] | yes | List of tag strings |

## Viewport and Screenshots

### focus_viewport

Focus the viewport on a specific actor or location.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `target` | string | no | | Actor name to focus on (overrides location) |
| `location` | [X, Y, Z] | no | | Coordinates to focus on |
| `distance` | float | no | 1000.0 | Distance from target |
| `orientation` | [P, Y, R] | no | | Viewport camera orientation |

### take_screenshot

Capture the active Unreal viewport to a PNG file.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `filepath` | string | yes | File path to save the screenshot |

## World Settings

### set_world_settings

Set world settings for the current level.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `game_mode_override` | string | yes | Blueprint GameMode name |

## Asset Import and Content Browser

### import_asset

Import an external asset file into the Content Browser.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `source_filename` | string | yes | | Path to the file on disk |
| `destination_path` | string | no | `/Game/Imported` | Content Browser destination path |
| `destination_name` | string | no | `""` | Override asset name |
| `replace_existing` | bool | no | `true` | Replace if asset already exists |

### list_assets

List assets in the Content Browser with optional filtering.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `search_path` | string | no | `/Game` | Root path to search |
| `class_name` | string | no | `""` | Filter by class (e.g. `StaticMesh`, `Blueprint`, `Material`) |
| `recursive` | bool | no | `true` | Search subdirectories |
| `include_engine_assets` | bool | no | `false` | Include engine built-in assets |

**Returns:** List of asset objects.

### inspect_asset

Inspect a single asset and return metadata, tags, dependencies, and referencers.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `asset_path` | string | yes | Full Content Browser path of the asset |

### rename_asset

Rename an asset in the Content Browser.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `asset_path` | string | yes | Full path of the asset (e.g. `/Game/Meshes/MyMesh`) |
| `new_name` | string | yes | New name for the asset |

### delete_asset

Delete an asset from the Content Browser.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `asset_path` | string | yes | Full path of the asset to delete |

### duplicate_asset

Duplicate an asset to a new location.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `source_path` | string | yes | Source asset path |
| `destination_path` | string | yes | Destination folder path |
| `destination_name` | string | yes | Name for the duplicated asset |

### save_asset

Save a single asset.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `asset_path` | string | yes | Full path of the asset to save |

### save_all_dirty_assets

Save all modified (dirty) assets in the project.

**Parameters:** None

## Materials

### get_available_materials

List materials and material instances available in the project.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `search_path` | string | no | `/Game` | Root path to search |
| `include_engine_materials` | bool | no | `false` | Include engine built-in materials |

**Returns:** List of material objects.

### create_material_instance

Create a material instance asset from a parent material.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `source_material_path` | string | yes | Path to the parent material |
| `destination_path` | string | yes | Destination folder path |
| `destination_name` | string | yes | Name for the new material instance |

### set_material_instance_parameter

Set a scalar, vector, or texture parameter on a material instance.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `material_instance_path` | string | yes | Path to the material instance |
| `parameter_name` | string | yes | Name of the parameter |
| `parameter_type` | string | yes | `scalar`, `vector`, `color`, or `texture` |
| `value` | any | no | Value for scalar/vector/color params |
| `texture_path` | string | no | Texture asset path (for texture params) |

### apply_material_to_actor

Apply a material to an actor mesh component in the current level.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `actor_name` | string | yes | | Name of the actor |
| `material_path` | string | yes | | Path to the material asset |
| `material_slot` | int | no | 0 | Material slot index |
| `component_name` | string | no | `""` | Specific mesh component (auto-detected if empty) |

## Level Operations

### open_level

Open a level by its asset path.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `level_path` | string | yes | Content Browser path (e.g. `/Game/Maps/MainLevel`) |

### save_current_level

Save the currently open level.

**Parameters:** None

### create_level

Create a new level.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `level_path` | string | yes | | Content Browser path for the new level |
| `template` | string | no | `""` | Optional template level path to copy from |

## Editor / Runtime Control

### start_pie

Start a Play-In-Editor (PIE) session.

**Parameters:** None

### stop_pie

Stop the current Play-In-Editor (PIE) session.

**Parameters:** None

### execute_console_command

Execute an Unreal console command.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `command` | string | yes | Console command string (e.g. `stat fps`, `r.SetRes 1920x1080`) |
