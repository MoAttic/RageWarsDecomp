<!-- cakeunbake:generated, do not edit by hand -->

[Prev](widget_texture_retention.md) | [Up](../../Home.md) | [Next](world.md)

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

### struct WidgetPointHitView

```c
struct WidgetPointHitView
```

No docblock yet.

Behavior:

- Partial view of a widget used for point hit tests with next and child links, id, selector and bounding rectangle.

### struct WidgetTreePositionView

```c
struct WidgetTreePositionView
```

No docblock yet.

Behavior:

- Partial view of a widget tree node with parent, next and child links and a type code.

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

No docblock yet.

Behavior:

- Widget node with a next link, a selected resource id, flags and an x and y position.

### struct WidgetFrontendDrawImageWidget

```c
struct WidgetFrontendDrawImageWidget
```

No docblock yet.

Behavior:

- Partial view of an image widget exposing its flags at offset 0x12 and its image handle at 0x2C.

### struct WidgetLayout

```c
struct WidgetLayout
```

No docblock yet.

Behavior:

- Widget layout with alpha, flags, position, size, offset, scale and four corner colors.

### struct Tree

```c
struct Tree
```

No docblock yet.

Behavior:

- Tree node with parent, next and child links and an id.

### struct WidgetAncestorOffsetView

```c
struct WidgetAncestorOffsetView
```

No docblock yet.

Behavior:

- Partial view of a widget with a link to the next ancestor and its x and y offsets at offset 0x14.

### struct t_dldc

```c
struct t_dldc
```

No docblock yet.

Behavior:

- Draw context with a position, flags, x and y scale, alpha and a clip region rectangle.

### struct WidgetFrontendUpdateSliderGeometry

```c
struct WidgetFrontendUpdateSliderGeometry
```

No docblock yet.

Behavior:

- Partial view of a slider part widget exposing its x, y, width and height at offset 0x14.

### struct Slider

```c
struct Slider
```

No docblock yet.

Behavior:

- Slider widget with parent id, minimum, maximum, step and value, track bounds, and thumb and fill part widgets.

### struct WidgetReferenceNodeView

```c
struct WidgetReferenceNodeView
```

No docblock yet.

Behavior:

- Partial view of a widget with left and right links, kind, flags and a set of reference pointers at offset 0x2C.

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
- Used By: [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [text_render](../Frontend/text_render.md)
- Related Blobs: none
