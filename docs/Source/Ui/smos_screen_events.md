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

Original bug: The filter for events 3592 and 3593 tests (flags | 2) and (flags | 4) against 0, which is never true, so no node is filtered out.

Delivers an event to a screen tree node's left and right subtrees and then to the node itself.

Behavior:

- Recurses left then right. Then, when depth is above 0, node->value is not -1 and node->type is at least 9, routes the event to node->value. Saves the screen manager's handled flag, clears it while working and restores it.

Parameters:

- `node`: Subtree root; may be null.
- `event`: Event code.
- `source`: First event argument.
- `control`: Second event argument.
- `extra`: Third event argument.
- `depth`: Depth of node below the starting element; 0 never receives the event itself.

Note: Each recursive call restores the handled flag before returning, so consumption in a subtree does not stop the remaining delivery.

### Smos_GetScreenManager

```c
void *Smos_GetScreenManager(void);
```

Gives access to the screen manager.

Behavior:

- Reads g_screenManager.

Returns: The screen manager pointer.

---

## Related

- Uses: [menu_screen_elements](../../Include/Common/menu_screen_elements.md), [Source/menu](../menu.md)
- Used By: none
- Related Blobs: none
