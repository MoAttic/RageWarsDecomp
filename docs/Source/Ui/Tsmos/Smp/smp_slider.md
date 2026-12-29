<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_overlay.md) | [Up](../../../../Home.md) | [Next](../../XFiles/x_math.md)

# smp_slider

Source: `Source/Ui/Tsmos/Smp/smp_slider.c`

## Data

None.

## Functions

### SmpSlider_SetTransitionMode

```c
void SmpSlider_SetTransitionMode(struct MenuFadeWidget *object, s32 mode);
```

Sets the zoom phase of a fade controller and plays the sound of opening or closing.

Behavior:

- Stores the phase. Phase 1 plays flat sound 3703 and phase 2 flat sound 3702.

Parameters:

- `object`: Fade controller.
- `mode`: Phase: 1 opening, 2 closing, 3 open, 4 closed.

### SmpSlider_GetTransitionMode

```c
s32 SmpSlider_GetTransitionMode(s32 *record);
```

Reads the zoom phase of a fade controller.

Behavior:

- Reads only.

Parameters:

- `record`: Fade controller.

Returns: The phase: 1 opening, 2 closing, 3 open, 4 closed.

### SmpSlider_EnableTransition

```c
void SmpSlider_EnableTransition(struct Access_s32_5C *object);
```

Lets a fade controller animate on each tick.

Behavior:

- Sets the running word at offset 0x5C to 1.

Parameters:

- `object`: Fade controller.

### SmpSlider_DisableTransition

```c
void SmpSlider_DisableTransition(struct Access_s32_5C *object);
```

Freezes the zoom animation of a fade controller.

Behavior:

- Sets the running word at offset 0x5C to 0.

Parameters:

- `object`: Fade controller.

### SmpSlider_DispatchTransitionEvent

```c
s32 SmpSlider_DispatchTransitionEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the first handler in the fade event table that matches its id and the widget's resource id.

Behavior:

- Scans `g_sliderTransitionEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.

Parameters:

- `widget`: Widget that receives the event.
- `eventId`: Event id to match.
- `eventData0`: First event argument, passed to the handler.
- `eventData1`: Second event argument, passed to the handler.
- `eventData2`: Third event argument, passed to the handler.

Returns: The handler's result, or 0 when no entry matches.

### SmpSlider_IgnoreFormattedMessage

```c
void SmpSlider_IgnoreFormattedMessage(void *target, const char *format, ...);
```

Draws nothing: the empty draw handler of the fade controller widget kind.

Behavior:

- Has no effect.

Parameters:

- `target`: Not read.
- `format`: Not read.

### SmpSlider_DestroyController

```c
s32 SmpSlider_DestroyController(void *allocation);
```

Releases the memory of a fade controller widget.

Behavior:

- Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.

Parameters:

- `allocation`: Controller widget to free.

Returns: Always 0.

### SmpSlider_RegisterSliderClass

```c
void SmpSlider_RegisterSliderClass(void);
```

Registers the slider widget kind with the screen manager.

Behavior:

- Binds `SmpSlider_DispatchSliderEvent` as event handler and `SmpSlider_DrawSliderWidget` as draw handler of widget kind 2915, with handler flags 3.

### SmpSlider_CreateSliderWidget

```c
MenuSliderWidget *SmpSlider_CreateSliderWidget(s32 sliderWidgetId, s32 childWidgetId, s32 initialTransition);
```

Pointer hazard: The lookups and the allocation are not checked for null.

Wraps a widget in a slider controller whose value is shown by the width of a bar widget.

Behavior:

- Allocates and zeroes an 88-byte kind 2915 widget, copies the source's header and instance words, records the bar widget and its current width as the full length, sets value 0 and scroll mode 2, takes the source's place in the tree with the source as child, sets the source's resource id to -1 and redirects tree links. The bar width is not changed yet.

Parameters:

- `sliderWidgetId`: Resource id of the widget to wrap.
- `childWidgetId`: Resource id of the bar widget.
- `initialTransition`: Largest value of the slider; MUST NOT be 0.

Returns: The new slider controller.

### SmpSlider_GetSliderItem

```c
s32 SmpSlider_GetSliderItem(s32 *record);
```

Reads the value of a slider.

Behavior:

- Reads only.

Parameters:

- `record`: Slider controller.

Returns: The current value, normally from 0 to the slider's maximum.

### SmpSlider_SetSliderItem

```c
void SmpSlider_SetSliderItem(struct Scroll *scroll, s32 item);
```

Sets the value of a slider and resizes its bar to match.

Behavior:

- Stores the value and sets the bar widget's width to the value divided by the maximum, times the full length.

Parameters:

- `scroll`: Slider controller; its maximum MUST NOT be 0.
- `item`: New value, 0 to the maximum. It is not clamped.

### SmpSlider_DispatchSliderEvent

```c
s32 SmpSlider_DispatchSliderEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the first handler in the slider event table that matches its id and the widget's resource id.

Behavior:

- Scans `g_sliderWidgetEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.

Parameters:

- `widget`: Widget that receives the event.
- `eventId`: Event id to match.
- `eventData0`: First event argument, passed to the handler.
- `eventData1`: Second event argument, passed to the handler.
- `eventData2`: Third event argument, passed to the handler.

Returns: The handler's result, or 0 when no entry matches.

### SmpSlider_DrawSliderWidget

```c
void SmpSlider_DrawSliderWidget(void *widget, Args args);
```

Draws the wrapped contents of a slider widget, clipped to the widget's rectangle when its clip flag is set.

Behavior:

- Does nothing when `Widget_ComputeWidgetBounds` reports the widget invisible. Otherwise it draws the visible widgets in the child list; with flag 0x200 it narrows the clip bounds to the widget's hit box for that draw and then restores them.

Parameters:

- `widget`: Slider widget to draw.
- `args`: Draw context passed by value: origin, scale, flags and alpha.

### SmpSlider_DecrementSliderItem

```c
void SmpSlider_DecrementSliderItem(struct Scroll *scroll);
```

Steps a slider value down by one, stopping at 0.

Behavior:

- Unless the value is already at 0, stores the new value and resizes the bar widget.

Parameters:

- `scroll`: Slider controller.

### SmpSlider_IncrementSliderItem

```c
void SmpSlider_IncrementSliderItem(struct Scroll *scroll);
```

Steps a slider value up by one, stopping at the maximum.

Behavior:

- Unless the value is already at the maximum, stores the new value and resizes the bar widget.

Parameters:

- `scroll`: Slider controller.

### SmpSlider_DimSliderItems

```c
s32 SmpSlider_DimSliderItems(struct MenuSliderWidget *menu);
```

Stops held scrolling of a slider and dims its children.

Behavior:

- Sets the scroll mode to 2 (idle) and the alpha of each direct child whose kind is not 8 to 100.

Parameters:

- `menu`: Slider controller.

Returns: Always 0.

### SmpSlider_HighlightSliderItems

```c
s32 SmpSlider_HighlightSliderItems(struct MenuSliderWidget *menu);
```

Stops held scrolling of a slider and highlights its children.

Behavior:

- Sets the scroll mode to 2 (idle) and the alpha of each direct child whose kind is not 8 to 200.

Parameters:

- `menu`: Slider controller.

Returns: Always 0.

---

## Related

- Uses: [widget_tree](../../../../Include/Common/widget_tree.md), [text_render](../../../../Include/Frontend/text_render.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [N64_Eng](../../Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
