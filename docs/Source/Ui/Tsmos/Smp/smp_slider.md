<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_overlay.md) | [Up](../../../../Home.md) | [Next](../../XFiles/x_math.md)

# smp_slider

Source: `Source/Ui/Tsmos/Smp/smp_slider.c`

## Data

None.

## Functions

### SmpSlider_SetTransitionMode

```c
void SmpSlider_SetTransitionMode(struct SliderTransitionView *object, s32 mode);
```

Sets the transition mode of a widget and plays the sound for mode 1 or 2.

Behavior:

- Selects how a widget transitions in or out, and plays the matching sound for the two audible modes.

Parameters:

- `object`: widget with a transition mode.
- `mode`: transition mode.

### SmpSlider_GetTransitionMode

```c
s32 SmpSlider_GetTransitionMode(s32 *record);
```

Reads the transition mode of a widget.

Behavior:

- Reports the transition mode a widget is using.

Parameters:

- `record`: widget with a transition mode.

Returns: the mode.

### SmpSlider_EnableTransition

```c
void SmpSlider_EnableTransition(struct Access_s32_5C *object);
```

Turns on the transition flag of a widget.

Behavior:

- Lets the widget run its transition.

Parameters:

- `object`: widget to change.

### SmpSlider_DisableTransition

```c
void SmpSlider_DisableTransition(struct Access_s32_5C *object);
```

Turns off the transition flag of a widget.

Behavior:

- Stops the widget from running its transition.

Parameters:

- `object`: widget to change.

### SmpSlider_DispatchTransitionEvent

```c
s32 SmpSlider_DispatchTransitionEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the transition handler whose event matches and whose actor kind equals the widget's resource or any kind.

Behavior:

- Runs the transition handler that accepts the event for this widget and returns its result, or zero when none does.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### SmpSlider_IgnoreFormattedMessage

```c
void SmpSlider_IgnoreFormattedMessage(void *target, const char *format, ...);
```

Disabled debug print that takes a target and a format and does nothing.

Behavior:

- Accepts a debug message and discards it, because debug printing is disabled in the shipped game.

Parameters:

- `target`: unused target.
- `format`: unused format string.

### SmpSlider_DestroyController

```c
s32 SmpSlider_DestroyController(void *allocation);
```

Frees a slider controller allocation.

Behavior:

- Returns the slider controller's memory to the allocator and reports zero.

Parameters:

- `allocation`: memory to free.

Returns: always zero.

### SmpSlider_RegisterSliderClass

```c
void SmpSlider_RegisterSliderClass(void);
```

Registers the event and draw handlers of the slider class, 2915, with the screen manager.

Behavior:

- Makes the screen manager route kind 2915 widgets to the slider handlers.

### SmpSlider_CreateSliderWidget

```c
MenuSliderWidget *SmpSlider_CreateSliderWidget(s32 sliderWidgetId, s32 childWidgetId, s32 initialTransition);
```

Replaces a widget with a slider controller of kind 2915 that tracks the bar widget, its length and its step count.

Behavior:

- Turns a widget into a scroll slider that moves a bar widget along its track in discrete steps.

Parameters:

- `sliderWidgetId`: resource id of the widget replaced.
- `childWidgetId`: resource id of the bar widget.
- `initialTransition`: number of slider steps.

Returns: the new slider widget.

### SmpSlider_GetSliderItem

```c
s32 SmpSlider_GetSliderItem(s32 *record);
```

Reads the item the scroll bar currently shows.

Behavior:

- Reports which item the scroll bar is on.

Parameters:

- `record`: scroll bar.

Returns: the item index.

### SmpSlider_SetSliderItem

```c
void SmpSlider_SetSliderItem(struct Scroll *scroll, s32 item);
```

Sets the scroll bar's item and moves the bar to the matching position.

Behavior:

- Moves the scroll bar to the given item and slides the bar to its position.

Parameters:

- `scroll`: scroll bar.
- `item`: item index.

### SmpSlider_DispatchSliderEvent

```c
s32 SmpSlider_DispatchSliderEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the slider handler whose event matches and whose actor kind equals the widget's resource or any kind.

Behavior:

- Runs the slider handler that accepts the event for this widget and returns its result, or zero when none does.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### SmpSlider_DrawSliderWidget

```c
void SmpSlider_DrawSliderWidget(void *widget, Args args);
```

Draws the visible children of a slider widget inside its clip rectangle and restores the previous clip.

Behavior:

- Draws the visible children of the slider only inside its clip rectangle, then restores the earlier clip.

Parameters:

- `widget`: slider widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### SmpSlider_DecrementSliderItem

```c
void SmpSlider_DecrementSliderItem(struct Scroll *scroll);
```

Steps the scroll bar's item down by one unless it is at zero.

Behavior:

- Moves the scroll bar back one item and stops at the first.

Parameters:

- `scroll`: scroll bar.

### SmpSlider_IncrementSliderItem

```c
void SmpSlider_IncrementSliderItem(struct Scroll *scroll);
```

Steps the scroll bar's item up by one unless it is at its maximum.

Behavior:

- Moves the scroll bar forward one item and stops at the last.

Parameters:

- `scroll`: scroll bar.

### SmpSlider_DimSliderItems

```c
s32 SmpSlider_DimSliderItems(struct SmpControlItemListView *menu);
```

Sets the state to 2 and the alpha of every item not of kind 8 to 100.

Behavior:

- Puts the slider into its idle state and fades every item except kind 8 items to the dim level.

Parameters:

- `menu`: slider whose items are dimmed.

Returns: always zero.

### SmpSlider_HighlightSliderItems

```c
s32 SmpSlider_HighlightSliderItems(struct SmpControlItemListView *menu);
```

Sets the state to 2 and the alpha of every item not of kind 8 to 200.

Behavior:

- Puts the slider into its idle state and brightens every item except kind 8 items to the highlight level.

Parameters:

- `menu`: slider whose items are highlighted.

Returns: always zero.

---

## Related

- Uses: [sequence_timing_records](../../../../Include/Audio/sequence_timing_records.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [N64_Eng](../../Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
