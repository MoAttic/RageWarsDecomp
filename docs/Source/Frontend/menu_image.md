<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_choice.md) | [Up](../../Home.md) | [Next](menuimage.md)

# menu_image

Source: `Source/Frontend/menu_image.c`

## Data

None.

## Functions

### Frontend_ResetEquipmentFromCharacter

```c
void Frontend_ResetEquipmentFromCharacter(void);
```

No docblock yet.

### Frontend_CountActiveEquipmentPanels

```c
s32 Frontend_CountActiveEquipmentPanels(void);
```

No docblock yet.

### Frontend_SelectEquipmentColumn

```c
void Frontend_SelectEquipmentColumn(s32 player, s32 column);
```

No docblock yet.

### Frontend_FreeEquipmentScreen

```c
s32 Frontend_FreeEquipmentScreen(void);
```

No docblock yet.

### Frontend_RestoreEquipmentSelections

```c
s32 Frontend_RestoreEquipmentSelections(void *first, void *second, u32 event, s32 held);
```

No docblock yet.

### Frontend_SelectPreviousEquipmentColumn

```c
s32 Frontend_SelectPreviousEquipmentColumn(void *first, void *second, s32 slot, s32 active);
```

No docblock yet.

### Frontend_SelectNextEquipmentColumn

```c
s32 Frontend_SelectNextEquipmentColumn(void *first, void *second, s32 slot, s32 active);
```

No docblock yet.

### Frontend_SelectPreviousEquipmentChoice

```c
s32 Frontend_SelectPreviousEquipmentChoice(void *first, void *second, s32 slot, s32 active);
```

No docblock yet.

### Frontend_SelectNextEquipmentChoice

```c
s32 Frontend_SelectNextEquipmentChoice(void *first, void *second, s32 slot, s32 active);
```

No docblock yet.

### Frontend_CancelEquipmentSelection

```c
int Frontend_CancelEquipmentSelection(int a,int b,unsigned int player);
```

No docblock yet.

### Frontend_DispatchEquipmentEvent

```c
s32 Frontend_DispatchEquipmentEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

No docblock yet.

### Frontend_DrawMenuImage

```c
void Frontend_DrawMenuImage(MenuImageState *menu);
```

No docblock yet.

---

## Related

- Uses: [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [archivedata](../../Include/Frontend/archivedata.md), [rangenode](../../Include/Render/rangenode.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
