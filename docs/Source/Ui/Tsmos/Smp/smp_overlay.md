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

No docblock yet.

### SmpOverlay_CreateOverlayNode

```c
NodeMenuCreateOverlayNode *SmpOverlay_CreateOverlayNode(MenuOverlayOwnerView *owner, s32 value);
```

No docblock yet.

### SmpOverlay_ShowSlotById

```c
void SmpOverlay_ShowSlotById(MenuMultiUserOwnerView *owner, s32 index, s32 id);
```

No docblock yet.

### SmpOverlay_SetSlotValue

```c
void SmpOverlay_SetSlotValue(struct MenuSlotValueArrayView *object, s32 index, s32 value);
```

No docblock yet.

### SmpOverlay_CountUsedSlots

```c
s32 SmpOverlay_CountUsedSlots(struct MenuCountedSlotValueArrayView *object);
```

No docblock yet.

### SmpOverlay_GetSlotValue

```c
struct WidgetNode *SmpOverlay_GetSlotValue(struct SmpOverlaySlotsView *object, s32 index);
```

No docblock yet.

### SmpOverlay_GetSlotNodeId

```c
s32 SmpOverlay_GetSlotNodeId(struct MenuObjectSlotArrayView *object, s32 index);
```

No docblock yet.

### SmpOverlay_ShowSlotNodeById

```c
void SmpOverlay_ShowSlotNodeById(sm_dlmultiuser *context, s32 index, s32 id);
```

No docblock yet.

### SmpOverlay_ShowSlotNode

```c
void SmpOverlay_ShowSlotNode(sm_dlmultiuser *context, s32 index, NodeMenuShowSlotById *node);
```

No docblock yet.

### SmpOverlay_SetObjectValue

```c
void SmpOverlay_SetObjectValue(struct Object6C *object, s32 value);
```

No docblock yet.

### SmpOverlay_DispatchSlotEvent

```c
s32 SmpOverlay_DispatchSlotEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### SmpOverlay_DrawOverlayWidget

```c
void SmpOverlay_DrawOverlayWidget(Shared_Item *widget, Args args);
```

No docblock yet.

### SmpOverlay_ReturnUnhandledEvent

```c
s32 SmpOverlay_ReturnUnhandledEvent(void);
```

No docblock yet.

### SmpOverlay_FollowChildSlotTarget

```c
s32 SmpOverlay_FollowChildSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

No docblock yet.

### SmpOverlay_FollowListSlotTarget

```c
s32 SmpOverlay_FollowListSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

No docblock yet.

### SmpOverlay_FollowOverlaySlotTarget

```c
s32 SmpOverlay_FollowOverlaySlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

No docblock yet.

### SmpOverlay_FollowTextSlotTarget

```c
s32 SmpOverlay_FollowTextSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind);
```

No docblock yet.

### SmpOverlay_ForwardSlotEvent

```c
int SmpOverlay_ForwardSlotEvent(Mixer *mixer, int eventId, int channel, int value, int extra);
```

No docblock yet.

### SmpOverlay_FreeEventObject

```c
s32 SmpOverlay_FreeEventObject(void *allocation);
```

No docblock yet.

### SmpOverlay_SelectListWidgets

```c
int SmpOverlay_SelectListWidgets(OverlayWidgetListView *list);
```

No docblock yet.

### SmpOverlay_RefreshPakDialog

```c
void SmpOverlay_RefreshPakDialog(void);
```

No docblock yet.

---

## Related

- Uses: [game_session](../../../../Include/Common/game_session.md), [pak_preview_selection](../../../../Include/Common/pak_preview_selection.md), [pakqueuestate](../../../../Include/Common/pakqueuestate.md), [archivedata](../../../../Include/Frontend/archivedata.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [Include/Menu/menu](../../../../Include/Menu/menu.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [cteamselect](../../../Ai/cteamselect.md), [N64_Eng](../../Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
