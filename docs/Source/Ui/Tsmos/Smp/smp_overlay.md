<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_list.md) | [Up](../../../../Home.md) | [Next](smp_slider.md)

# smp_overlay

Source: `Source/Ui/Tsmos/Smp/smp_overlay.c`

## Data

None.

## Functions

### SmpOverlay_RegisterOverlayClass

```c
void SmpOverlay_RegisterOverlayClass(void);
```

Registers the event and draw handlers of the overlay class, 2005, with the screen manager.

Behavior:

- Makes the screen manager route kind 2005 widgets to the overlay handlers.

### SmpOverlay_CreateOverlayNode

```c
NodeMenuCreateOverlayNode *SmpOverlay_CreateOverlayNode(MenuOverlayOwnerView *owner, s32 value);
```

Creates an overlay node of kind 2005 under an owner's root widget, copying the root's header, and stores it on the owner.

Behavior:

- Adds an overlay node under the owner's root widget and records it on the owner so slots can be shown through it.

Parameters:

- `owner`: overlay owner whose root receives the node.
- `value`: value stored in the node.

Returns: the new overlay node.

### SmpOverlay_ShowSlotById

```c
void SmpOverlay_ShowSlotById(MenuMultiUserOwnerView *owner, s32 index, s32 id);
```

Shows the widget with the given id in a slot, sending lose focus to the old one and gain focus to the new one, and clears the slot's lock.

Behavior:

- Puts the widget with the given id into a slot, moving focus from the previous widget to it and unlocking the slot.

Parameters:

- `owner`: multi user owner holding the slots.
- `index`: slot index.
- `id`: resource id of the widget to show.

### SmpOverlay_SetSlotValue

```c
void SmpOverlay_SetSlotValue(struct MenuSlotValueArrayView *object, s32 index, s32 value);
```

Stores a value in a slot array.

Behavior:

- Records a value for one slot of the overlay.

Parameters:

- `object`: slot value array.
- `index`: slot index.
- `value`: value to store.

### SmpOverlay_CountUsedSlots

```c
s32 SmpOverlay_CountUsedSlots(struct MenuCountedSlotValueArrayView *object);
```

Counts the slots whose value is not zero.

Behavior:

- Counts how many slots currently hold a nonzero value.

Parameters:

- `object`: counted slot value array.

Returns: the number of used slots.

### SmpOverlay_GetSlotValue

```c
struct WidgetNode *SmpOverlay_GetSlotValue(struct SmpOverlaySlotsView *object, s32 index);
```

Reads the value stored in a slot.

Behavior:

- Reports what a slot currently holds.

Parameters:

- `object`: slot array.
- `index`: slot index.

Returns: the slot's node.

### SmpOverlay_GetSlotNodeId

```c
s32 SmpOverlay_GetSlotNodeId(struct MenuObjectSlotArrayView *object, s32 index);
```

Reads the resource id of the node in a slot.

Behavior:

- Reports the resource id of the widget shown in a slot.

Parameters:

- `object`: slot array.
- `index`: slot index.

Returns: the node's resource id.

### SmpOverlay_ShowSlotNodeById

```c
void SmpOverlay_ShowSlotNodeById(sm_dlmultiuser *context, s32 index, s32 id);
```

Shows the widget with the given id in a slot, sending lose focus to the old one and gain focus to the new one, unless the slot is locked.

Behavior:

- Puts the widget with the given id into a slot with focus handover, but leaves a locked slot untouched.

Parameters:

- `context`: multi user context holding the slots.
- `index`: slot index.
- `id`: resource id of the widget to show.

### SmpOverlay_ShowSlotNode

```c
void SmpOverlay_ShowSlotNode(sm_dlmultiuser *context, s32 index, NodeMenuShowSlotById *node);
```

Shows a node in a slot by setting its highlight flag and clearing the old node's, unless the slot is locked.

Behavior:

- Highlights the given node in a slot in place of the previous one, but leaves a locked slot untouched.

Parameters:

- `context`: multi user context holding the slots.
- `index`: slot index.
- `node`: node to show.

### SmpOverlay_SetObjectValue

```c
void SmpOverlay_SetObjectValue(struct Object6C *object, s32 value);
```

Stores a value on an overlay object.

Behavior:

- Records a value on an overlay object for later reads.

Parameters:

- `object`: overlay object.
- `value`: value to store.

### SmpOverlay_DispatchSlotEvent

```c
s32 SmpOverlay_DispatchSlotEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the overlay slot handler whose event matches and whose actor kind equals the widget's resource or any kind.

Behavior:

- Runs the overlay handler that accepts the event for this widget and returns its result, or zero when none does.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### SmpOverlay_DrawOverlayWidget

```c
void SmpOverlay_DrawOverlayWidget(Shared_Item *widget, Args args);
```

Draws the visible label children of an overlay widget inside its clip rectangle and restores the previous clip.

Behavior:

- Draws the visible labels of the overlay only inside its clip rectangle, then restores the earlier clip.

Parameters:

- `widget`: overlay widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### SmpOverlay_ReturnUnhandledEvent

```c
s32 SmpOverlay_ReturnUnhandledEvent(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Declines every event, so the event travels on to other handlers.

Returns: always zero.

### SmpOverlay_FollowChildSlotTarget

```c
s32 SmpOverlay_FollowChildSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

On a press, shows the target of the child shown in an unlocked slot when the child can be followed.

Behavior:

- Follows the link of the child shown in a slot when the player presses select, unless the slot is locked.

Parameters:

- `owner`: multi user owner holding the slots.
- `eventId`: unused event identifier.
- `slot`: slot index.
- `kind`: event value, only 1 acts.

Returns: always zero.

### SmpOverlay_FollowListSlotTarget

```c
s32 SmpOverlay_FollowListSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

On a press, shows the target of the list shown in an unlocked slot when it can be followed.

Behavior:

- Follows the link of the list shown in a slot when the player presses select, unless the slot is locked.

Parameters:

- `owner`: multi user owner holding the slots.
- `eventId`: unused event identifier.
- `slot`: slot index.
- `kind`: event value, only 1 acts.

Returns: always zero.

### SmpOverlay_FollowOverlaySlotTarget

```c
s32 SmpOverlay_FollowOverlaySlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

On a press, shows the target of the overlay shown in an unlocked slot when it can be followed.

Behavior:

- Follows the link of the overlay shown in a slot when the player presses select, unless the slot is locked.

Parameters:

- `owner`: multi user owner holding the slots.
- `eventId`: unused event identifier.
- `slot`: slot index.
- `kind`: event value, only 1 acts.

Returns: always zero.

### SmpOverlay_FollowTextSlotTarget

```c
s32 SmpOverlay_FollowTextSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

On a press, shows the target of the text widget shown in an unlocked slot when it can be followed.

Behavior:

- Follows the link of the text widget shown in a slot when the player presses select, unless the slot is locked.

Parameters:

- `owner`: multi user owner holding the slots.
- `eventId`: unused event identifier.
- `slot`: slot index.
- `kind`: event value, only 1 acts.

Returns: always zero.

### SmpOverlay_ForwardSlotEvent

```c
int SmpOverlay_ForwardSlotEvent(Mixer *mixer, int eventId, int channel, int value, int extra);
```

Marks the event handled and, unless the slot is muted, routes a click event to the widget shown in it.

Behavior:

- Consumes a click for a slot and passes it on to the widget shown there, unless the slot is muted.

Parameters:

- `mixer`: slot table holding the muted flags and widgets.
- `eventId`: unused event identifier.
- `channel`: slot index.
- `value`: event value passed on.
- `extra`: event argument passed on.

Returns: always zero.

### SmpOverlay_FreeEventObject

```c
s32 SmpOverlay_FreeEventObject(void *allocation);
```

Frees an overlay event object allocation.

Behavior:

- Returns the overlay event object's memory to the allocator and reports zero.

Parameters:

- `allocation`: memory to free.

Returns: always zero.

### SmpOverlay_SelectListWidgets

```c
int SmpOverlay_SelectListWidgets(OverlayWidgetListView *list);
```

Sets the highlight flag of every widget in a list.

Behavior:

- Highlights every widget of a list at once.

Parameters:

- `list`: widget list.

Returns: always zero.

### SmpOverlay_RefreshPakDialog

```c
void SmpOverlay_RefreshPakDialog(void);
```

Refreshes the pak dialog from the controller and pak status, showing the main, absent, unavailable or prompt widgets and focusing the matching button.

Behavior:

- Redraws the pak dialog to match the controller and pak in use, showing the right message and focusing its button.

---

## Related

- Uses: [game_session](../../../../Include/Common/game_session.md), [pak_preview_selection](../../../../Include/Common/pak_preview_selection.md), [pakqueuestate](../../../../Include/Common/pakqueuestate.md), [archivedata](../../../../Include/Frontend/archivedata.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [Include/Menu/menu](../../../../Include/Menu/menu.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [cteamselect](../../../Ai/cteamselect.md), [Source/Engine/session](../../../Engine/session.md), [N64_Eng](../../Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
