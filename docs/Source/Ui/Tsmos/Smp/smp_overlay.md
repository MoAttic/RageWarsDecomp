<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_list.md) | [Up](../../../../Home.md) | [Next](smp_slider.md)

# smp_overlay

Source: `Source/Ui/Tsmos/Smp/smp_overlay.c`

## Data

### struct Mixer

```c
struct Mixer
```

Widget record of a multi user overlay.

Behavior:

- Multi user overlay seen by the click forwarder: one widget and one muted flag for each of the four user slots.

### struct NodeMenuShowSlotById

```c
struct NodeMenuShowSlotById
```

Widget that a user slot of a multi user overlay shows.

Behavior:

- A slot keeps a pointer to the widget it shows, so focus events can be routed by the widget's resource id.

### struct sm_dlmultiuser_t

```c
struct sm_dlmultiuser_t
```

Overlay node of a multi user screen.

Behavior:

- Tracks the widget each of up to four user slots shows and whether the slot's input is locked.

Invariants:

- The node is 112 bytes, widget kind 2005, resource id 31313 and the first child of the screen root.

## Functions

### SmpOverlay_RegisterOverlayClass

```c
void SmpOverlay_RegisterOverlayClass(void);
```

Registers the multi-user overlay widget kind with the screen manager.

Behavior:

- Binds `SmpOverlay_DispatchSlotEvent` as event handler and `SmpOverlay_DrawOverlayWidget` as draw handler of widget kind 2005, with handler flags 3.

### SmpOverlay_CreateOverlayNode

```c
NodeMenuCreateOverlayNode *SmpOverlay_CreateOverlayNode(struct MenuWidget *owner, s32 value);
```

Pointer hazard: The allocation is not checked for null.

Adds the multi-user overlay node that tracks which widget each user slot shows under a screen's root.

Behavior:

- Allocates and zeroes a 112-byte kind 2005 widget, copies the header of the root's first child, sets it visible with resource id 31313, records the root and the user count, leaves shared mode off, inserts it as the root's first child and stores it on the root.

Invariants:

- `ShowSlotById` reads this node back as the root's first child.

Parameters:

- `owner`: Root widget; MUST have at least one child.
- `value`: Number of user slots, at most 4.

Returns: The new overlay node.

### SmpOverlay_ShowSlotById

```c
void SmpOverlay_ShowSlotById(MenuWidget *owner, s32 index, s32 id);
```

Pointer hazard: The lookup result is not checked for null.

Moves a user slot's focus to the widget with a resource id, then releases the slot's lock.

Behavior:

- For an unlocked slot it sends event 16 (focus lost) to the slot's current widget and event 15 (focus gained) to the new one, and stores it in the slot, or in all four in shared mode. It always clears the slot's lock, so a locked slot keeps its widget and becomes unlocked.

Parameters:

- `owner`: Root widget whose first child is the overlay node.
- `index`: Slot index, 0 to 3; not checked.
- `id`: Resource id of the widget to show; MUST exist under the root.

### SmpOverlay_SetSlotValue

```c
void SmpOverlay_SetSlotValue(struct sm_dlmultiuser_t *object, s32 index, s32 value);
```

Sets the lock word of a user slot.

Behavior:

- Writes the slot's lock word; a non-zero value keeps the slot's widget from being changed by the slot input handlers.

Parameters:

- `object`: Overlay node.
- `index`: Slot index, 0 to 3; not checked.
- `value`: 1 to lock, 0 to unlock.

### SmpOverlay_CountUsedSlots

```c
s32 SmpOverlay_CountUsedSlots(struct sm_dlmultiuser_t *object);
```

Counts the locked user slots of an overlay node.

Behavior:

- Reads only.

Parameters:

- `object`: Overlay node; its user count MUST be at most 4.

Returns: The number of slots below the user count whose lock word is non-zero.

### SmpOverlay_GetSlotValue

```c
struct WidgetNode *SmpOverlay_GetSlotValue(struct sm_dlmultiuser_t *object, s32 index);
```

Reads the widget shown in a user slot.

Behavior:

- Reads only.

Parameters:

- `object`: Overlay node.
- `index`: Slot index, 0 to 3; not checked.

Returns: The slot's widget, or null when none was shown.

### SmpOverlay_GetSlotNodeId

```c
s32 SmpOverlay_GetSlotNodeId(struct sm_dlmultiuser_t *object, s32 index);
```

Pointer hazard: An empty slot is dereferenced as null.

Reads the resource id of the widget shown in a user slot.

Behavior:

- Reads only.

Parameters:

- `object`: Overlay node.
- `index`: Slot index, 0 to 3; not checked.

Returns: The resource id of the slot's widget.

### SmpOverlay_ShowSlotNodeById

```c
void SmpOverlay_ShowSlotNodeById(sm_dlmultiuser *context, s32 index, s32 id);
```

Pointer hazard: The lookup result is not checked for null.

Moves an unlocked user slot's focus to the widget with a resource id.

Behavior:

- Does nothing for a locked slot. Otherwise it sends event 16 (focus lost) to the slot's current widget and event 15 (focus gained) to the new one, and stores it in the slot, or in all four in shared mode.

Parameters:

- `context`: Overlay node.
- `index`: Slot index, 0 to 3; not checked.
- `id`: Resource id of the widget to show; MUST exist under the overlay's root.

### SmpOverlay_ShowSlotNode

```c
void SmpOverlay_ShowSlotNode(sm_dlmultiuser *context, s32 index, NodeMenuShowSlotById *node);
```

Moves the highlight of an unlocked user slot to another widget.

Behavior:

- Does nothing for a locked slot. Otherwise it clears flag 0x40 on the slot's current widget, sets it on the new one and stores the new widget in the slot, or in all four in shared mode. No focus events are sent.

Parameters:

- `context`: Overlay node.
- `index`: Slot index, 0 to 3; not checked.
- `node`: Widget to show; MUST NOT be null.

### SmpOverlay_SetObjectValue

```c
void SmpOverlay_SetObjectValue(struct Object6C *object, s32 value);
```

Sets the shared mode of an overlay node.

Behavior:

- Writes the word at offset 0x6C. While it is non-zero, showing a widget in one slot stores it in all four.

Parameters:

- `object`: Overlay node.
- `value`: Non-zero for one selection shared by all slots, 0 for one per slot.

### SmpOverlay_DispatchSlotEvent

```c
s32 SmpOverlay_DispatchSlotEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the first handler in the overlay event table that matches its id and the widget's resource id.

Behavior:

- Walks the id, resource id and handler columns of `g_overlaySlotEventHandlers` row by row up to the first null handler and calls the first match, where `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.

Parameters:

- `widget`: Widget that receives the event.
- `eventId`: Event id to match.
- `eventData0`: First event argument, passed to the handler.
- `eventData1`: Second event argument, passed to the handler.
- `eventData2`: Third event argument, passed to the handler.

Returns: The handler's result, or 0 when no entry matches.

### SmpOverlay_DrawOverlayWidget

```c
void SmpOverlay_DrawOverlayWidget(Shared_Item *widget, Args args);
```

Draws the wrapped contents of an overlay widget, clipped to the widget's rectangle when its clip flag is set.

Behavior:

- Does nothing when `Widget_ComputeWidgetBounds` reports the widget invisible. Otherwise it draws the visible widgets in the child list; with flag 0x200 it narrows the clip bounds to the widget's hit box for that draw and then restores them.

Parameters:

- `widget`: Overlay widget to draw.
- `args`: Draw context passed by value: origin, scale, flags and alpha.

### SmpOverlay_ReturnUnhandledEvent

```c
s32 SmpOverlay_ReturnUnhandledEvent(void);
```

Accepts an overlay event without acting on it.

Behavior:

- Has no effect and does not mark the event handled.

Returns: Always 0.

### SmpOverlay_FollowChildSlotTarget

```c
s32 SmpOverlay_FollowChildSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

Moves a user's selection left along the current widget's navigation link.

Behavior:

- Marks the event handled. When `kind` is 1, the slot is unlocked and its widget has flag 0x10 and a non-null left link (the word at 0x34), it calls `SmpOverlay_ShowSlotNode` with the linked widget.

Parameters:

- `owner`: Overlay node.
- `eventId`: Not read.
- `slot`: Slot index; only its low 16 bits are used, and it is not range checked.
- `kind`: Input value of the event; only 1 moves the selection.

Returns: Always 0.

### SmpOverlay_FollowListSlotTarget

```c
s32 SmpOverlay_FollowListSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

Moves a user's selection up along the current widget's navigation link.

Behavior:

- Marks the event handled. When `kind` is 1, the slot is unlocked and its widget has flag 0x10 and a non-null up link (the word at 0x2C), it calls `SmpOverlay_ShowSlotNode` with the linked widget.

Parameters:

- `owner`: Overlay node.
- `eventId`: Not read.
- `slot`: Slot index; only its low 16 bits are used, and it is not range checked.
- `kind`: Input value of the event; only 1 moves the selection.

Returns: Always 0.

### SmpOverlay_FollowOverlaySlotTarget

```c
s32 SmpOverlay_FollowOverlaySlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

Moves a user's selection right along the current widget's navigation link.

Behavior:

- Marks the event handled. When `kind` is 1, the slot is unlocked and its widget has flag 0x10 and a non-null right link (the word at 0x38), it calls `SmpOverlay_ShowSlotNode` with the linked widget.

Parameters:

- `owner`: Overlay node.
- `eventId`: Not read.
- `slot`: Slot index; only its low 16 bits are used, and it is not range checked.
- `kind`: Input value of the event; only 1 moves the selection.

Returns: Always 0.

### SmpOverlay_FollowTextSlotTarget

```c
s32 SmpOverlay_FollowTextSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

Moves a user's selection down along the current widget's navigation link.

Behavior:

- Marks the event handled. When `kind` is 1, the slot is unlocked and its widget has flag 0x10 and a non-null down link (the word at 0x30), it calls `SmpOverlay_ShowSlotNode` with the linked widget.

Parameters:

- `owner`: Overlay node.
- `eventId`: Not read.
- `slot`: Slot index; only its low 16 bits are used, and it is not range checked.
- `kind`: Input value of the event; only 1 moves the selection.

Returns: Always 0.

### SmpOverlay_ForwardSlotEvent

```c
int SmpOverlay_ForwardSlotEvent(Mixer *mixer, int eventId, int channel, int value, int extra);
```

Passes a user's press on to the widget selected in that user's slot.

Behavior:

- Marks the event handled. Unless the slot is locked or empty, it routes event 1 to the element with the slot widget's resource id, with the slot index, `value` and `extra` as arguments.

Parameters:

- `mixer`: Overlay node, seen as its slot widgets and lock words.
- `eventId`: Not read.
- `channel`: Slot index; only its low 16 bits index the slot, and it is not range checked.
- `value`: Second event argument, passed on.
- `extra`: Third event argument, passed on.

Returns: Always 0.

### SmpOverlay_FreeEventObject

```c
s32 SmpOverlay_FreeEventObject(void *allocation);
```

Releases the memory of an overlay node.

Behavior:

- Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.

Parameters:

- `allocation`: Overlay node to free.

Returns: Always 0.

### SmpOverlay_SelectListWidgets

```c
int SmpOverlay_SelectListWidgets(struct sm_dlmultiuser_t *list);
```

Pointer hazard: Every counted slot MUST hold a widget and the count MUST be at most 4.

Keeps the widget of every user slot highlighted.

Behavior:

- Sets flag 0x40 on the widget of each slot below the user count.

Parameters:

- `list`: Overlay node.

Returns: Always 0.

### SmpOverlay_RefreshPakDialog

```c
void SmpOverlay_RefreshPakDialog(void);
```

Re-evaluates the Controller Pak state and either shows the matching pak dialog panel, tries the next port or leaves for the pak screen.

Behavior:

- Focuses the default button and hides the side panels. With no controller in port 0 it shows the unavailable panel (state 1); with no pak in any port, the absent panel (state 2). On a pak error or held START it latches a pak request, stores phase 2 or 0 and switches to screen 19. A current port that can hold the records, or already has the note, advances to the next port. Otherwise it shows the no-room prompt with the port number (state 3).

Invariants:

- `g_pakDialog` MUST be built.

Note: Each path that shows a panel restarts the tick counter and activates controller input.

### SmpOverlay_FinishPakDialog

```c
s32 SmpOverlay_FinishPakDialog(void);
```

Leaves the pak dialog for screen 2 and asks for the paks to be checked again.

Behavior:

- Deactivates controller input, marks the event handled, switches to screen 2 and sets `g_pakRecheckRequested` to 1.

Returns: Always 1.

### SmpOverlay_ProbePakDialogPorts

```c
void SmpOverlay_ProbePakDialogPorts(void);
```

Records whether any controller port holds a Controller Pak worth handling.

Behavior:

- Probes ports 0 to 3 in turn and sets the dialog's `ready` flag to 1 at the first whose status is 0, -1, -3 or -4; otherwise the flag stays 0.

Invariants:

- `g_pakDialog` MUST be built.

### SmpOverlay_AdvancePakDialogPort

```c
void SmpOverlay_AdvancePakDialogPort(void);
```

Moves the pak dialog on to the next controller port, leaving the dialog after port 3.

Behavior:

- Increments `g_pakProfileControllerPort`. At 4 or more it deactivates controller input, marks the event handled, switches to screen 2 and sets `g_pakRecheckRequested`; otherwise it calls `SmpOverlay_RefreshPakDialog`, which can call back here.

Invariants:

- The port MUST be -1 before the first call of a check.

### SmpOverlay_CreatePakDialog

```c
s32 SmpOverlay_CreatePakDialog(void *parent);
```

Pointer hazard: The allocation is not checked, and leaves only 12 bytes for the `text` buffer.

Builds the pak dialog state on its screen and prepares an empty game session behind it.

Behavior:

- Allocates 44 bytes for `g_pakDialog`, shows the main panel and hides the absent, unavailable and prompt panels, resets the counters, requests screen mode 0, deactivates controller input, clears the intro pak selection, resets the session player pools and loads level 0.

Parameters:

- `parent`: Widget tree of the dialog; MUST contain the four panel ids of this version.

Returns: Always 0.

### SmpOverlay_DestroyPakDialog

```c
s32 SmpOverlay_DestroyPakDialog(void);
```

Releases the pak dialog state.

Behavior:

- Frees `g_pakDialog` and sets it to null.

Returns: Always 0.

### SmpOverlay_TickPakDialog

```c
int SmpOverlay_TickPakDialog(void);
```

Starts the first port check of the pak dialog a few ticks after it opens.

Behavior:

- While `g_selectionMessageStage` is below 2 it counts `elapsed` up. In state 0, from the sixth tick, it activates controller input and calls `SmpOverlay_AdvancePakDialogPort`.

Invariants:

- `g_pakDialog` MUST be built.

Returns: Always 0.

### SmpOverlay_ReturnUnhandledPakDialogEvent

```c
s32 SmpOverlay_ReturnUnhandledPakDialogEvent(void);
```

Accepts a pak dialog event without acting on it.

Behavior:

- Has no effect and does not mark the event handled.

Returns: Always 0.

### SmpOverlay_ConsumePakDialogEvent

```c
s32 SmpOverlay_ConsumePakDialogEvent(void);
```

Swallows a pak dialog event.

Behavior:

- Marks the event handled and does nothing else.

Returns: Always 0.

### SmpOverlay_HandlePakDialogChoice

```c
s32 SmpOverlay_HandlePakDialogChoice(void);
```

Runs the action of the focused pak dialog button.

Behavior:

- Marks the event handled. Retry hides the absent panel and refreshes; cancel calls `SmpOverlay_FinishPakDialog`; next port calls `SmpOverlay_AdvancePakDialogPort`; continue latches a pak request, stores phase 1 and switches to screen 19. Other ids do nothing.

Returns: Always 0.

Note: Element ids of retry, cancel, next port and continue are 971, 970, 967, 966; on EU-X 975, 974, 970, 969; on DE 964, 965, 962, 961.

### SmpOverlay_DispatchPakDialogEvent

```c
s32 SmpOverlay_DispatchPakDialogEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the first handler in the pak dialog event table that matches its id and the widget's resource id.

Behavior:

- Walks the id, resource id and handler columns of `g_pakDialogEventHandlers` row by row up to the first null handler and calls the first match, where `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.

Parameters:

- `widget`: Widget that receives the event.
- `eventId`: Event id to match.
- `eventData0`: First event argument, passed to the handler.
- `eventData1`: Second event argument, passed to the handler.
- `eventData2`: Third event argument, passed to the handler.

Returns: The handler's result, or 0 when no entry matches.

---

## Related

- Uses: [game_session](../../../../Include/Common/game_session.md), [pakqueuestate](../../../../Include/Common/pakqueuestate.md), [widget_tree](../../../../Include/Common/widget_tree.md), [archivedata](../../../../Include/Frontend/archivedata.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [text_render](../../../../Include/Frontend/text_render.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [cteamselect](../../../Ai/cteamselect.md), [Source/Engine/session](../../../Engine/session.md), [N64_Eng](../../Quag/N64_Eng.md), [Source/menu](../../../menu.md)
- Used By: none
- Related Blobs: none
