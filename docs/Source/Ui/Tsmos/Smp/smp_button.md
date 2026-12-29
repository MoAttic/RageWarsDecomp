<!-- cakeunbake:generated, do not edit by hand -->

[Prev](linked.md) | [Up](../../../../Home.md) | [Next](smp_fade.md)

# smp_button

Source: `Source/Ui/Tsmos/Smp/smp_button.c`

## Data

### struct SmpButtonWrapper

```c
struct SmpButtonWrapper
```

Button controller widget that wraps another widget of a screen.

Behavior:

- The button code allocates one of these, puts it in the wrapped widget's place in the tree and lets it handle the focus events.

Invariants:

- The block is 68 bytes: the widget head, the linked screen id and the event handler.

## Functions

### SmpButton_CreateListWidget

```c
MenuListWidget *SmpButton_CreateListWidget(s32 listWidgetId, s32 itemWidgetId);
```

Pointer hazard: The lookups and the allocation are not checked for null.

Wraps a widget of the current menu screen in a list controller that shows one of up to 10 text entries in a separate item widget.

Behavior:

- Allocates and zeroes a 280-byte kind 2916 widget, copies the header and instance words of the source widget into it, starts it with no entries and index 0, puts it in the source's place in the tree with the source as its child, sets the source's resource id to -1 and redirects tree links that pointed at the source.

Parameters:

- `listWidgetId`: Resource id of the widget to wrap; MUST exist on the current menu screen.
- `itemWidgetId`: Resource id of the widget that displays the selected entry; MUST exist on the same screen.

Returns: The new list widget.

### SmpButton_GetListSelection

```c
s32 SmpButton_GetListSelection(s32 *record);
```

Reads the selected entry index of a list widget.

Behavior:

- Reads only.

Parameters:

- `record`: List widget, a `MenuListWidget`.

Returns: The selected entry index, counted from 0.

### SmpButton_SelectListEntry

```c
void SmpButton_SelectListEntry(struct MenuListWidget *menu, s32 index);
```

Pointer hazard: The index is not range checked against the 10 entry slots.

Selects a list entry by index and shows its text in the item widget.

Behavior:

- Stores the index in the list and points the item widget's text at that entry.

Parameters:

- `menu`: List widget.
- `index`: Entry index; MUST be from 0 to the entry count minus 1.

### SmpButton_AppendListText

```c
void SmpButton_AppendListText(struct MenuListWidget *menu, u8 *text);
```

Pointer hazard: Neither the entry count nor the string length is checked.

Adds a copy of a text as the next entry of a list widget.

Behavior:

- Copies the string into the first unused entry and increments the entry count. The selection and the item widget are not changed.

Parameters:

- `menu`: List widget; MUST hold fewer than 10 entries.
- `text`: NUL-terminated string; MUST fit in one entry.

### SmpButton_DispatchListEvent

```c
s32 SmpButton_DispatchListEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the first handler in the list event table that matches its id and the widget's resource id.

Behavior:

- Scans `g_listButtonEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.

Parameters:

- `widget`: Widget that receives the event.
- `eventId`: Event id to match.
- `eventData0`: First event argument, passed to the handler.
- `eventData1`: Second event argument, passed to the handler.
- `eventData2`: Third event argument, passed to the handler.

Returns: The handler's result, or 0 when no entry matches.

### SmpButton_DrawListWidget

```c
void SmpButton_DrawListWidget(Shared_Item *widget, Args args);
```

Draws the wrapped contents of a list widget, clipped to the widget's rectangle when its clip flag is set.

Behavior:

- Does nothing when `Widget_ComputeWidgetBounds` reports the widget invisible. Otherwise it draws the visible widgets in the child list; with flag 0x200 it narrows the clip bounds to the widget's hit box for that draw and then restores them.

Parameters:

- `widget`: List widget to draw.
- `args`: Draw context passed by value: origin, scale, flags and alpha.

### SmpButton_DimListItems

```c
s32 SmpButton_DimListItems(struct Widget *menu);
```

Dims the contents of a list widget.

Behavior:

- Sets the alpha of each direct child whose kind is not 8 to 100.

Parameters:

- `menu`: List widget whose children are updated.

Returns: Always 0.

### SmpButton_HighlightListItems

```c
s32 SmpButton_HighlightListItems(struct Widget *menu);
```

Highlights the contents of a list widget.

Behavior:

- Sets the alpha of each direct child whose kind is not 8 to 200.

Parameters:

- `menu`: List widget whose children are updated.

Returns: Always 0.

### SmpButton_DimListItemsWithSound

```c
s32 SmpButton_DimListItemsWithSound(struct Widget *list);
```

Dims the contents of a list widget and plays a sound.

Behavior:

- Plays flat sound 3700. Sets the alpha of each direct child whose kind is not 8 to 100.

Parameters:

- `list`: List widget whose children are updated.

Returns: Always 0.

### SmpButton_SelectNextListEntry

```c
s32 SmpButton_SelectNextListEntry(struct MenuListWidget *menu, void *second, void *third, s32 active);
```

Moves a list selection one entry forward with wrap-around when the input is active.

Behavior:

- When `active` is 1, steps the index forward, wrapping from the last entry to the first, points the item widget's text at the selected entry and plays flat sound 3713. Otherwise it does nothing.

Parameters:

- `menu`: List widget.
- `second`: Not read.
- `third`: Not read.
- `active`: Input value of the event; only 1 moves the selection.

Returns: Always 0.

### SmpButton_SelectPreviousListEntry

```c
s32 SmpButton_SelectPreviousListEntry(struct MenuListWidget *menu, void *second, void *third, s32 active);
```

Pointer hazard: With no entries the index becomes -1 and the item widget points before the entry array.

Moves a list selection one entry back with wrap-around when the input is active.

Behavior:

- When `active` is 1, steps the index back, wrapping from the first entry to the last, points the item widget's text at the selected entry and plays flat sound 3713. Otherwise it does nothing.

Parameters:

- `menu`: List widget.
- `second`: Not read.
- `third`: Not read.
- `active`: Input value of the event; only 1 moves the selection.

Returns: Always 0.

### SmpButton_DestroyListController

```c
s32 SmpButton_DestroyListController(void *allocation);
```

Releases the memory of a list controller widget.

Behavior:

- Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.

Parameters:

- `allocation`: Controller widget to free.

Returns: Always 0.

### SmpButton_RegisterButtonClass

```c
void SmpButton_RegisterButtonClass(void);
```

Registers the button wrapper widget kind with the screen manager.

Behavior:

- Binds `SmpButton_DispatchButtonEvent` and `SmpButton_DrawButtonWidget` to widget kind 2913 with handler flags 3.

### SmpButton_WrapButtonWidget

```c
void SmpButton_WrapButtonWidget(s32 widgetResourceId);
```

Pointer hazard: The lookup and the allocation are not checked for null.

Wraps a widget of the current menu screen in a button controller that handles its focus events.

Behavior:

- Allocates and zeroes a 68-byte kind 2913 widget, copies the header and instance words of the source into it, puts it in the source's place in the tree with the source as its child, sets the source's resource id to -1 and redirects tree links that pointed at the source.

Parameters:

- `widgetResourceId`: Resource id of the widget to wrap; MUST exist on the current menu screen.

### SmpButton_EnsureButtonWrapper

```c
void SmpButton_EnsureButtonWrapper(SmpButtonWrapper *source);
```

Pointer hazard: The allocation is not checked for null.

Wraps a widget in a button controller unless the widget is itself a button controller.

Behavior:

- Returns at once for a kind 2913 widget. Otherwise it wraps the widget as `SmpButton_WrapButtonWidget` does: allocates the controller, takes over the widget's place and resource id and redirects tree links.

Parameters:

- `source`: Widget on the current menu screen.

### SmpButton_DispatchButtonEvent

```c
s32 SmpButton_DispatchButtonEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the first handler in the button event table that matches its id and the widget's resource id.

Behavior:

- Scans `g_buttonWidgetEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.

Parameters:

- `widget`: Widget that receives the event.
- `eventId`: Event id to match.
- `eventData0`: First event argument, passed to the handler.
- `eventData1`: Second event argument, passed to the handler.
- `eventData2`: Third event argument, passed to the handler.

Returns: The handler's result, or 0 when no entry matches.

### SmpButton_DrawButtonWidget

```c
void SmpButton_DrawButtonWidget(Shared_Item *widget, Args args);
```

Draws the wrapped contents of a button widget, clipped to the widget's rectangle when its clip flag is set.

Behavior:

- Does nothing when `Widget_ComputeWidgetBounds` reports the widget invisible. Otherwise it draws the visible widgets in the child list; with flag 0x200 it narrows the clip bounds to the widget's hit box for that draw and then restores them.

Parameters:

- `widget`: Button widget to draw.
- `args`: Draw context passed by value: origin, scale, flags and alpha.

### SmpButton_DimButtonItems

```c
s32 SmpButton_DimButtonItems(struct Widget *menu);
```

Dims the contents of a button widget.

Behavior:

- Sets the alpha of each direct child whose kind is not 8 to 100.

Parameters:

- `menu`: Button widget whose children are updated.

Returns: Always 0.

### SmpButton_HighlightButtonItems

```c
s32 SmpButton_HighlightButtonItems(struct Widget *menu);
```

Highlights the contents of a button widget.

Behavior:

- Sets the alpha of each direct child whose kind is not 8 to 200.

Parameters:

- `menu`: Button widget whose children are updated.

Returns: Always 0.

### SmpButton_DimButtonItemsWithSound

```c
s32 SmpButton_DimButtonItemsWithSound(struct MenuWidget *button);
```

Dims the contents of a button widget and plays a sound.

Behavior:

- Plays flat sound 3700. Sets the alpha of each direct child whose kind is not 8 to 100.

Parameters:

- `button`: Button widget whose children are updated.

Returns: Always 0.

### SmpButton_DestroyButtonController

```c
int SmpButton_DestroyButtonController(void *object);
```

Releases the memory of a button controller widget.

Behavior:

- Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.

Parameters:

- `object`: Controller widget to free.

Returns: Always 0.

---

## Related

- Uses: [widget_tree](../../../../Include/Common/widget_tree.md), [text_render](../../../../Include/Frontend/text_render.md), [scroll](../../../../Include/Menu/scroll.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [N64_Eng](../../Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
