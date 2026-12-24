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

Shuts the frontend down: destroys the screen manager, closes the resource archive, frees the frame heaps and graphics services and deactivates the controller state.

Behavior:

- Closes the frontend and releases its screens, archive and heaps, leaving the game free to start a match.

### Tsmos_ScaleWidgetTree

```c
void Tsmos_ScaleWidgetTree(Widget *widget, Widget *parent);
```

Scales the position and size of every unscaled widget in a tree by the frontend scale factors, or sets the text scale for text widgets.

Behavior:

- Resizes every widget of a tree once to the frontend scale, and scales text instead of size for text widgets.

Parameters:

- `widget`: first widget of the tree.
- `parent`: parent of the widget.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
