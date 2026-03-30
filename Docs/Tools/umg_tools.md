# Unreal MCP UMG Tools

Tools for creating and manipulating UMG Widget Blueprints.

## Widget Creation

### create_umg_widget_blueprint

Create a new UMG Widget Blueprint.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `widget_name` | string | yes | | Name of the widget blueprint |
| `parent_class` | string | no | `"UserWidget"` | Parent class |
| `path` | string | no | `"/Game/UI"` | Content Browser path |

## Widget Components

### add_text_block_to_widget

Add a Text Block widget to a UMG Widget Blueprint.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `widget_name` | string | yes | | Target Widget Blueprint |
| `text_block_name` | string | yes | | Name for the Text Block |
| `text` | string | no | `""` | Initial text content |
| `position` | [X, Y] | no | [0, 0] | Position in the canvas panel |
| `size` | [W, H] | no | [200, 50] | Size of the text block |
| `font_size` | int | no | 12 | Font size in points |
| `color` | [R, G, B, A] | no | [1,1,1,1] | Text color (0.0 to 1.0) |

### add_button_to_widget

Add a Button widget to a UMG Widget Blueprint.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `widget_name` | string | yes | | Target Widget Blueprint |
| `button_name` | string | yes | | Name for the Button |
| `text` | string | no | `""` | Button label text |
| `position` | [X, Y] | no | [0, 0] | Position in the canvas panel |
| `size` | [W, H] | no | [200, 50] | Size of the button |
| `font_size` | int | no | 12 | Font size for button text |
| `color` | [R, G, B, A] | no | [1,1,1,1] | Text color (0.0 to 1.0) |
| `background_color` | [R, G, B, A] | no | [0.1,0.1,0.1,1] | Button background color |

## Events and Bindings

### bind_widget_event

Bind an event on a widget component to a function.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `widget_name` | string | yes | | Target Widget Blueprint |
| `widget_component_name` | string | yes | | Widget component (button, etc.) |
| `event_name` | string | yes | | Event to bind (`OnClicked`, etc.) |
| `function_name` | string | no | `ComponentName_EventName` | Function to bind to |

### set_text_block_binding

Set up a property binding for a Text Block widget.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `widget_name` | string | yes | | Target Widget Blueprint |
| `text_block_name` | string | yes | | Name of the Text Block |
| `binding_property` | string | yes | | Property to bind to |
| `binding_type` | string | no | `"Text"` | Binding type (`Text`, `Visibility`, etc.) |

## Viewport

### add_widget_to_viewport

Add a Widget Blueprint instance to the viewport.

| Parameter | Type | Required | Default | Description |
|---|---|---|---|---|
| `widget_name` | string | yes | | Widget Blueprint name |
| `z_order` | int | no | 0 | Z-order (higher = on top) |
