<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weapon_unlock_presets.md) | [Up](../../Home.md) | [Next](world.md)

# widget_tree

Source: `Include/Common/widget_tree.h`

## Data

### struct WidgetRect

```c
struct WidgetRect
```

No docblock yet.

Behavior:

- Screen rectangle in pixels with left, right, top and bottom edges, used for clip, widget and text batch bounds.

### struct WidgetTreeNode

```c
struct WidgetTreeNode
```

A widget seen as a node of the screen tree: links, id, type, bounds and transform.

Behavior:

- Tree edits MUST relink nodes through the parent, next and child pointers.

### struct NodeFrontendReplaceWidgetLinks

```c
struct NodeFrontendReplaceWidgetLinks
```

No docblock yet.

Behavior:

- Widget link triple holding the parent, next sibling and first child pointers.

### struct WidgetNode

```c
struct WidgetNode
```

A widget seen as a link of its parent chain, with its resource id, flags and position.

Behavior:

- Flag queries MUST walk from a widget to the root through the parent pointers.

### struct WidgetFrontendDrawImageWidget

```c
struct WidgetFrontendDrawImageWidget
```

An image widget: the common widget header followed by its image number.

Behavior:

- Drawing MUST show the image at the widget bounds.

### struct WidgetLayout

```c
struct WidgetLayout
```

A widget header followed by four corner colours, as bounds layout and gradient drawing read it.

Behavior:

- Layout MUST derive the draw and hit rectangles from the position, size, offset and scale.

### struct Tree

```c
struct Tree
```

A widget seen by the tree edit functions: links, id, type, flags and position.

Behavior:

- Tree edits MUST keep the parent, next and child links consistent.

### struct t_dldc

```c
struct t_dldc
```

A draw context: origin, flags, scale, alpha and clip region.

Behavior:

- Drawing MUST pass it down the tree by value.

### struct WidgetFrontendUpdateSliderGeometry

```c
struct WidgetFrontendUpdateSliderGeometry
```

A slider part widget, read and resized through its position and size.

Behavior:

- Slider updates MUST move and size the part with these fields.

### struct Slider

```c
struct Slider
```

A slider widget: the widget header and data words followed by its range, value, track bounds and parts.

Behavior:

- The value MUST stay between the minimum and maximum.

### struct BatchRec

```c
struct BatchRec
```

No docblock yet.

Behavior:

- Text batch record with its bounding area, a cursor into the text sprite list and a sprite count.

## Functions

None.

---

## Related

- Uses: [menu_screen_elements](menu_screen_elements.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [text_render](../Frontend/text_render.md), [Source/Frontend/game](../../Source/Frontend/game.md), [match_options](../../Source/Frontend/match_options.md), [menu_choice](../../Source/Frontend/menu_choice.md), [node](../../Source/Frontend/node.md), [Source/Frontend/player](../../Source/Frontend/player.md), [Source/Menu/Event/widget](../../Source/Menu/Event/widget.md), [N64_Eng](../../Source/Ui/Quag/N64_Eng.md), [Source/Ui/Smos/menu](../../Source/Ui/Smos/menu.md), [smp_button](../../Source/Ui/Tsmos/Smp/smp_button.md), [smp_overlay](../../Source/Ui/Tsmos/Smp/smp_overlay.md), [smp_slider](../../Source/Ui/Tsmos/Smp/smp_slider.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
