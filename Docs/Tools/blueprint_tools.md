# Unreal MCP Blueprint Tools

Tools for creating and manipulating Blueprint assets, components, properties, functions, and variables.

## Blueprint Creation and Compilation

### create_blueprint

Create a new Blueprint class.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `name` | string | yes | Name for the new Blueprint |
| `parent_class` | string | yes | Parent class (e.g. `Actor`, `Character`, `Pawn`) |

### compile_blueprint

Compile a Blueprint.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Name of the Blueprint to compile |

## Component Management

### add_component_to_blueprint

Add a component to a Blueprint.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Name of the target Blueprint |
| `component_type` | string | yes | | Component class name without U prefix (e.g. `StaticMeshComponent`) |
| `component_name` | string | yes | | Name for the new component |
| `location` | [X, Y, Z] | no | [0,0,0] | Position |
| `rotation` | [P, Y, R] | no | [0,0,0] | Rotation |
| `scale` | [X, Y, Z] | no | [1,1,1] | Scale |
| `component_properties` | object | no | | Additional properties to set |

### set_static_mesh_properties

Set static mesh properties on a StaticMeshComponent.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `component_name` | string | yes | | Name of the StaticMeshComponent |
| `static_mesh` | string | no | `/Engine/BasicShapes/Cube.Cube` | Asset path to the static mesh |

### attach_blueprint_component

Attach a component to a parent in the Blueprint component hierarchy.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `component_name` | string | yes | Child component to attach |
| `parent_component_name` | string | yes | Parent component to attach to |

## Property Editing

### set_component_property

Set a property on a component in a Blueprint.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `component_name` | string | yes | Name of the component |
| `property_name` | string | yes | Property to set |
| `property_value` | any | yes | Value to set |

### set_physics_properties

Set physics properties on a component.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `component_name` | string | yes | | Component name |
| `simulate_physics` | bool | no | `true` | Enable physics simulation |
| `gravity_enabled` | bool | no | `true` | Enable gravity |
| `mass` | float | no | 1.0 | Mass |
| `linear_damping` | float | no | 0.01 | Linear damping |
| `angular_damping` | float | no | 0.0 | Angular damping |

### set_blueprint_property

Set a property on a Blueprint class default object (CDO).

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `property_name` | string | yes | Property to set (e.g. `bCanBeDamaged`) |
| `property_value` | any | yes | Value to set |

### set_blueprint_class_property

Set a class reference property (TSubclassOf) on a Blueprint's CDO.

Use for properties like `DefaultPawnClass`, `PlayerControllerClass`, etc.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `property_name` | string | yes | Class property name |
| `class_path` | string | yes | Path or name of the class to set |

### set_blueprint_variable_properties

Set metadata properties on a Blueprint variable.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `variable_name` | string | yes | | Name of the variable |
| `category` | string | no | `""` | Category for grouping in the details panel |
| `tooltip` | string | no | `""` | Tooltip description |
| `is_instance_editable` | bool | no | | Allow editing per instance |
| `is_blueprint_read_only` | bool | no | | Make read-only in Blueprint graph |
| `expose_on_spawn` | bool | no | | Expose as pin when spawning |
| `replicated` | bool | no | | Enable replication |

## Materials

### apply_material_to_blueprint

Apply a material to a mesh component in a Blueprint.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `component_name` | string | yes | | Mesh component name |
| `material_path` | string | yes | | Path to the material asset |
| `material_slot` | int | no | 0 | Material slot index |

## Blueprint Inspection

### read_blueprint_content

Read the complete content of a Blueprint asset.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_path` | string | yes | | Path to the Blueprint |
| `include_event_graph` | bool | no | `true` | Include event graph data |
| `include_functions` | bool | no | `true` | Include function list |
| `include_variables` | bool | no | `true` | Include variable list |
| `include_components` | bool | no | `true` | Include component tree |
| `include_interfaces` | bool | no | `true` | Include interfaces |

### analyze_blueprint_graph

Analyze a Blueprint graph and return node and connection information.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_path` | string | yes | | Path to the Blueprint |
| `graph_name` | string | no | `"EventGraph"` | Name of the graph to analyze |
| `include_node_details` | bool | no | `true` | Include detailed node info |
| `include_pin_connections` | bool | no | `true` | Include pin connections |
| `trace_execution_flow` | bool | no | `true` | Trace execution flow |

### get_blueprint_variable_details

Get detailed information about Blueprint variables.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_path` | string | yes | Path to the Blueprint |
| `variable_name` | string | no | Specific variable (empty = all variables) |

### get_blueprint_function_details

Get detailed information about Blueprint functions.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_path` | string | yes | | Path to the Blueprint |
| `function_name` | string | no | | Specific function (empty = all functions) |
| `include_graph` | bool | no | `true` | Include graph data |

## Function Lifecycle

### create_blueprint_function

Create a new function in a Blueprint.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `function_name` | string | yes | Name for the new function |
| `inputs` | list | no | Input parameters as `[{"name": "...", "type": "..."}]` |
| `outputs` | list | no | Output parameters as `[{"name": "...", "type": "..."}]` |

### delete_blueprint_function

Delete a function from a Blueprint.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `function_name` | string | yes | Function to delete |

### rename_blueprint_function

Rename a function in a Blueprint.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `old_name` | string | yes | Current function name |
| `new_name` | string | yes | New function name |
