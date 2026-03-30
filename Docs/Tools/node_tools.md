# Unreal MCP Node Tools

Tools for manipulating Blueprint graph nodes, connections, and pins.

## Event Nodes

### add_blueprint_event_node

Add an event node to a Blueprint's event graph.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `event_name` | string | yes | | Event name (e.g. `ReceiveBeginPlay`, `ReceiveTick`) |
| `node_position` | [X, Y] | no | [0, 0] | Position in the graph |

### add_blueprint_input_action_node

Add an input action event node to a Blueprint's event graph.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `action_name` | string | yes | | Input action name (e.g. `Jump`) |
| `node_position` | [X, Y] | no | [0, 0] | Position in the graph |

## Function Nodes

### add_blueprint_function_node

Add a function call node to a Blueprint's event graph.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `target` | string | yes | | Target object (component name or `self`) |
| `function_name` | string | yes | | Function to call |
| `params` | object | no | `{}` | Parameters to set on the function node |
| `node_position` | [X, Y] | no | [0, 0] | Position in the graph |

## Reference Nodes

### add_blueprint_get_self_component_reference

Add a node that gets a reference to a component owned by the current Blueprint.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `component_name` | string | yes | | Component to get a reference to |
| `node_position` | [X, Y] | no | [0, 0] | Position in the graph |

### add_blueprint_get_component_node

Add a component getter node to a Blueprint graph.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `component_name` | string | yes | | Component to get |
| `node_position` | [X, Y] | no | [0, 0] | Position in the graph |

### add_blueprint_self_reference

Add a "Get Self" node to a Blueprint's event graph.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `node_position` | [X, Y] | no | [0, 0] | Position in the graph |

## Variables

### add_blueprint_variable

Add a variable to a Blueprint.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `blueprint_name` | string | yes | | Target Blueprint |
| `variable_name` | string | yes | | Variable name |
| `variable_type` | string | yes | | Type (`Boolean`, `Integer`, `Float`, `Vector`, `String`, etc.) |
| `is_exposed` | bool | no | `false` | Expose to the editor |

## Connections

### connect_blueprint_nodes

Connect two nodes in a Blueprint's event graph.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `source_node_id` | string | yes | ID of the source node |
| `source_pin` | string | yes | Output pin name on the source node |
| `target_node_id` | string | yes | ID of the target node |
| `target_pin` | string | yes | Input pin name on the target node |

### disconnect_blueprint_node_pin

Disconnect all links from a specific pin on a node.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `node_id` | string | yes | ID of the node |
| `pin_name` | string | yes | Pin to disconnect |

## Node Queries

### find_blueprint_nodes

Find nodes in a Blueprint's event graph.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `node_type` | string | no | Node type (`Event`, `Function`, `Variable`, etc.) |
| `event_type` | string | no | Specific event type (`BeginPlay`, `Tick`, etc.) |

## Node Maintenance

### delete_blueprint_node

Delete a node from a Blueprint graph.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `node_id` | string | yes | ID of the node to delete |

### set_node_pin_value

Set a default/literal value on a node pin.

| Parameter | Type | Required | Description |
|---|---|---|---|
| `blueprint_name` | string | yes | Target Blueprint |
| `node_id` | string | yes | ID of the node |
| `pin_name` | string | yes | Pin to set the value on |
| `value` | string | yes | Default value as a string |
