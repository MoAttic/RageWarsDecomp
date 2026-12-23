<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smos.md) | [Up](../../Home.md) | [Next](smp.md)

# smos_screen_events

Source: `Source/Ui/smos_screen_events.c`

## Data

None.

## Functions

### Smos_DispatchDescendantScreenEvent

```c
void Smos_DispatchDescendantScreenEvent(ScreenEventTreeNode *node, s32 event, s32 source, s32 control, s32 extra, s32 depth);
```

Sends an event to the descendants of a screen tree node, left then right, and then to the node itself when it is a valid element, restoring the handled flag.

Behavior:

- Delivers one event to every element below a screen tree node and then to the node itself. A handler that consumes the event leaves the handled flag as the caller found it.

Parameters:

- `node`: tree node to start from.
- `event`: event code.
- `source`: first event argument.
- `control`: second event argument.
- `extra`: third event argument.
- `depth`: depth of the node in the tree.

### Smos_GetScreenManager

```c
void *Smos_GetScreenManager(void);
```

Returns the screen manager.

Behavior:

- Reports the single screen manager that owns the screen stack and the widget handler table.

Returns: the screen manager.

---

## Related

- Uses: [menu_screen_elements](../../Include/Common/menu_screen_elements.md), [Include/Menu/menu](../../Include/Menu/menu.md)
- Used By: none
- Related Blobs: none
