<!-- cakeunbake:generated, do not edit by hand -->

[Prev](tsmos_initializeeuropeanfrontend.md) | [Up](../../../Home.md) | [Next](tsmos_setidletimer.md)

# tsmos_scalewidgettree

Source: `Source/Ui/Tsmos/tsmos_scalewidgettree.c`

## Data

None.

## Functions

### Tsmos_ShutdownFrontend

```c
void Tsmos_ShutdownFrontend(void);
```

Shuts the frontend down and releases its resources.

Behavior:

- Destroys the screen manager, closes the resource archive, frees the frame heaps, stops the frontend graphics services, marks the frontend inactive, turns controller handling off and clears the shutdown request.

### Tsmos_ScaleWidgetTree

```c
void Tsmos_ScaleWidgetTree(Widget *widget, Widget *parent);
```

Applies the frontend scale factors once to every widget of a tree.

Behavior:

- Recurses into siblings, children and, for kind 8, the three linked trees. An unscaled kind 4 widget gets its scaleX and scaleY set; any other has x, y, width and height multiplied and truncated to integers. Each is then marked scaled and skipped later.

Parameters:

- `widget`: First widget of the tree; may be null.
- `parent`: Parent of the widget; only passed on to the recursion for siblings.

---

## Related

- Uses: [archive_chunk_images](../../../Include/Common/archive_chunk_images.md), [record](../../../Include/Common/record.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
