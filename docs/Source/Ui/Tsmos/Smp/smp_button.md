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

Replaces a list widget with a list controller of kind 2916 that holds its entries and the item widget it selects.

Behavior:

- Turns a widget into a scrollable list that keeps its entries and a separate item widget that shows the selection.

Parameters:

- `listWidgetId`: resource id of the list widget.
- `itemWidgetId`: resource id of the item widget shown.

Returns: the new list widget.

### SmpButton_GetListSelection

```c
s32 SmpButton_GetListSelection(s32 *record);
```

Reads the selected entry index of a menu list.

Behavior:

- Reports which entry of the list is selected.

Parameters:

- `record`: list widget.

Returns: the selected index.

### SmpButton_SelectListEntry

```c
void SmpButton_SelectListEntry(struct MenuListWidget *menu, s32 index);
```

Selects an entry of a list and points the item widget at it.

Behavior:

- Chooses a list entry and makes the item widget show it.

Parameters:

- `menu`: list widget.
- `index`: entry index to select.

### SmpButton_AppendListText

```c
void SmpButton_AppendListText(struct MenuListWidget *menu, u8 *text);
```

Copies a text into the next entry of a list.

Behavior:

- Adds a line of text as the next entry of the list.

Parameters:

- `menu`: list widget.
- `text`: text to append.

### SmpButton_DispatchListEvent

```c
s32 SmpButton_DispatchListEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the list handler whose event matches and whose actor kind equals the widget's resource or any kind.

Behavior:

- Runs the list handler that accepts the event for this widget and returns its result, or zero when none does.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### SmpButton_DrawListWidget

```c
void SmpButton_DrawListWidget(Shared_Item *widget, Args args);
```

Draws the visible label children of a list widget inside its clip rectangle and restores the previous clip.

Behavior:

- Draws the visible entries of the list only inside its clip rectangle, then restores the earlier clip.

Parameters:

- `widget`: list widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### SmpButton_DimListItems

```c
s32 SmpButton_DimListItems(struct SmpControlItemListView *menu);
```

Sets the alpha of every list item not of kind 8 to 100.

Behavior:

- Fades every list item except kind 8 items to the dim level.

Parameters:

- `menu`: list whose items are dimmed.

Returns: always zero.

### SmpButton_HighlightListItems

```c
s32 SmpButton_HighlightListItems(struct SmpControlItemListView *menu);
```

Sets the alpha of every list item not of kind 8 to 200.

Behavior:

- Brightens every list item except kind 8 items to the highlight level.

Parameters:

- `menu`: list whose items are highlighted.

Returns: always zero.

### SmpButton_DimListItemsWithSound

```c
s32 SmpButton_DimListItemsWithSound(struct SmpControlItemListView *list);
```

Plays a sound and sets the alpha of every list item not of kind 8 to 100.

Behavior:

- Fades the list items like the plain dim and plays the interface sound with it.

Parameters:

- `list`: list whose items are dimmed.

Returns: always zero.

### SmpButton_SelectNextListEntry

```c
s32 SmpButton_SelectNextListEntry(struct MenuKeyListView *menu, void *second, void *third, s32 active);
```

On a press, steps the list selection forward with wrap, points the item widget at it and plays a sound.

Behavior:

- Moves the selection to the next list entry on a press, wrapping from the last to the first, with a sound.

Parameters:

- `menu`: list widget.
- `second`: unused.
- `third`: unused.
- `active`: event value, only 1 acts.

Returns: always zero.

### SmpButton_SelectPreviousListEntry

```c
s32 SmpButton_SelectPreviousListEntry(struct MenuKeyListView *menu, void *second, void *third, s32 active);
```

On a press, steps the list selection back with wrap, points the item widget at it and plays a sound.

Behavior:

- Moves the selection to the previous list entry on a press, wrapping from the first to the last, with a sound.

Parameters:

- `menu`: list widget.
- `second`: unused.
- `third`: unused.
- `active`: event value, only 1 acts.

Returns: always zero.

### SmpButton_DestroyListController

```c
s32 SmpButton_DestroyListController(void *allocation);
```

Frees a list controller allocation.

Behavior:

- Returns the list controller's memory to the allocator and reports zero.

Parameters:

- `allocation`: memory to free.

Returns: always zero.

### SmpButton_RegisterButtonClass

```c
void SmpButton_RegisterButtonClass(void);
```

Registers the event and draw handlers of the button class, 2913, with the screen manager.

Behavior:

- Makes the screen manager route kind 2913 widgets to the button handlers.

### SmpButton_WrapButtonWidget

```c
void SmpButton_WrapButtonWidget(s32 widgetResourceId);
```

Replaces a widget with a button wrapper of kind 2913 that takes over its place in the tree.

Behavior:

- Puts a button wrapper around a widget, in the widget's place in the tree, so the widget reacts as a button.

Parameters:

- `widgetResourceId`: resource id of the widget to wrap.

### SmpButton_EnsureButtonWrapper

```c
void SmpButton_EnsureButtonWrapper(RecordSmpButtonEnsureButtonWrapper *source);
```

Wraps a widget in a button wrapper unless it already is one.

Behavior:

- Guarantees a widget has a button wrapper, adding one only when it is missing.

Parameters:

- `source`: widget to wrap.

### SmpButton_DispatchButtonEvent

```c
s32 SmpButton_DispatchButtonEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the button handler whose event matches and whose actor kind equals the widget's resource or any kind.

Behavior:

- Runs the button handler that accepts the event for this widget and returns its result, or zero when none does.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### SmpButton_DrawButtonWidget

```c
void SmpButton_DrawButtonWidget(Shared_Item *widget, Args args);
```

Draws the visible label children of a button widget inside its clip rectangle and restores the previous clip.

Behavior:

- Draws the visible labels of the button only inside its clip rectangle, then restores the earlier clip.

Parameters:

- `widget`: button widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### SmpButton_DimButtonItems

```c
s32 SmpButton_DimButtonItems(struct SmpControlItemListView *menu);
```

Sets the alpha of every button item not of kind 8 to 100.

Behavior:

- Fades every button item except kind 8 items to the dim level.

Parameters:

- `menu`: button whose items are dimmed.

Returns: always zero.

### SmpButton_HighlightButtonItems

```c
s32 SmpButton_HighlightButtonItems(struct SmpControlItemListView *menu);
```

Sets the alpha of every button item not of kind 8 to 200.

Behavior:

- Brightens every button item except kind 8 items to the highlight level.

Parameters:

- `menu`: button whose items are highlighted.

Returns: always zero.

### SmpButton_DimButtonItemsWithSound

```c
s32 SmpButton_DimButtonItemsWithSound(MenuOverlayOwnerView *button);
```

Plays a sound and sets the alpha of every button item not of kind 8 to 100.

Behavior:

- Fades the button items like the plain dim and plays the interface sound with it.

Parameters:

- `button`: button whose items are dimmed.

Returns: always zero.

### SmpButton_DestroyButtonController

```c
int SmpButton_DestroyButtonController(void *object);
```

Frees a button controller allocation.

Behavior:

- Returns the button controller's memory to the allocator and reports zero.

Parameters:

- `object`: memory to free.

Returns: always zero.

---

## Related

- Uses: [scroll](../../../../Include/Menu/scroll.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [N64_Eng](../../Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
