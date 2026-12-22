<!-- cakeunbake:generated, do not edit by hand -->

[Prev](linked.md) | [Up](../../../../Home.md) | [Next](smp_fade.md)

# smp_button

Source: `Source/Ui/Tsmos/Smp/smp_button.c`

## Data

None.

## Functions

### SmpButton_CreateListWidget

```c
MenuListWidget *SmpButton_CreateListWidget(s32 listWidgetId, s32 itemWidgetId);
```

No docblock yet.

### SmpButton_GetListSelection

```c
s32 SmpButton_GetListSelection(s32 *record);
```

No docblock yet.

### SmpButton_SelectListEntry

```c
void SmpButton_SelectListEntry(struct MenuListWidget *menu, s32 index);
```

No docblock yet.

### SmpButton_AppendListText

```c
void SmpButton_AppendListText(struct MenuListWidget *menu, u8 *text);
```

No docblock yet.

### SmpButton_DispatchListEvent

```c
s32 SmpButton_DispatchListEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### SmpButton_DrawListWidget

```c
void SmpButton_DrawListWidget(Shared_Item *widget, Args args);
```

No docblock yet.

### SmpButton_DimListItems

```c
s32 SmpButton_DimListItems(struct SmpControlItemListView *menu);
```

No docblock yet.

### SmpButton_HighlightListItems

```c
s32 SmpButton_HighlightListItems(struct SmpControlItemListView *menu);
```

No docblock yet.

### SmpButton_DimListItemsWithSound

```c
s32 SmpButton_DimListItemsWithSound(struct SmpControlItemListView *list);
```

No docblock yet.

### SmpButton_SelectNextListEntry

```c
s32 SmpButton_SelectNextListEntry(struct MenuKeyListView *menu, void *second, void *third, s32 active);
```

No docblock yet.

### SmpButton_SelectPreviousListEntry

```c
s32 SmpButton_SelectPreviousListEntry(struct MenuKeyListView *menu, void *second, void *third, s32 active);
```

No docblock yet.

### SmpButton_DestroyListController

```c
s32 SmpButton_DestroyListController(void *allocation);
```

No docblock yet.

### SmpButton_RegisterButtonClass

```c
void SmpButton_RegisterButtonClass(void);
```

No docblock yet.

### SmpButton_WrapButtonWidget

```c
void SmpButton_WrapButtonWidget(s32 widgetResourceId);
```

No docblock yet.

### SmpButton_EnsureButtonWrapper

```c
void SmpButton_EnsureButtonWrapper(RecordSmpButtonEnsureButtonWrapper *source);
```

No docblock yet.

### SmpButton_DispatchButtonEvent

```c
s32 SmpButton_DispatchButtonEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### SmpButton_DrawButtonWidget

```c
void SmpButton_DrawButtonWidget(Shared_Item *widget, Args args);
```

No docblock yet.

### SmpButton_DimButtonItems

```c
s32 SmpButton_DimButtonItems(struct SmpControlItemListView *menu);
```

No docblock yet.

### SmpButton_HighlightButtonItems

```c
s32 SmpButton_HighlightButtonItems(struct SmpControlItemListView *menu);
```

No docblock yet.

### SmpButton_DimButtonItemsWithSound

```c
s32 SmpButton_DimButtonItemsWithSound(MenuOverlayOwnerView *button);
```

No docblock yet.

### SmpButton_DestroyButtonController

```c
int SmpButton_DestroyButtonController(void *object);
```

No docblock yet.

---

## Related

- Uses: [scroll](../../../../Include/Menu/scroll.md), [rangenode](../../../../Include/Render/rangenode.md), [N64_Eng](../../Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
