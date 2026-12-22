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

No docblock yet.

### SmpSlider_GetTransitionMode

```c
s32 SmpSlider_GetTransitionMode(s32 *record);
```

No docblock yet.

### SmpSlider_EnableTransition

```c
void SmpSlider_EnableTransition(struct Access_s32_5C *object);
```

No docblock yet.

### SmpSlider_DisableTransition

```c
void SmpSlider_DisableTransition(struct Access_s32_5C *object);
```

No docblock yet.

### SmpSlider_DispatchTransitionEvent

```c
s32 SmpSlider_DispatchTransitionEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### SmpSlider_IgnoreFormattedMessage

```c
void SmpSlider_IgnoreFormattedMessage(void *target, const char *format, ...);
```

No docblock yet.

### SmpSlider_DestroyController

```c
s32 SmpSlider_DestroyController(void *allocation);
```

No docblock yet.

### SmpSlider_RegisterSliderClass

```c
void SmpSlider_RegisterSliderClass(void);
```

No docblock yet.

### SmpSlider_CreateSliderWidget

```c
MenuSliderWidget *SmpSlider_CreateSliderWidget(s32 sliderWidgetId, s32 childWidgetId, s32 initialTransition);
```

No docblock yet.

### SmpSlider_GetSliderItem

```c
s32 SmpSlider_GetSliderItem(s32 *record);
```

No docblock yet.

### SmpSlider_SetSliderItem

```c
void SmpSlider_SetSliderItem(struct Scroll *scroll, s32 item);
```

No docblock yet.

### SmpSlider_DispatchSliderEvent

```c
s32 SmpSlider_DispatchSliderEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### SmpSlider_DrawSliderWidget

```c
void SmpSlider_DrawSliderWidget(void *widget, Args args);
```

No docblock yet.

### SmpSlider_DecrementSliderItem

```c
void SmpSlider_DecrementSliderItem(struct Scroll *scroll);
```

No docblock yet.

### SmpSlider_IncrementSliderItem

```c
void SmpSlider_IncrementSliderItem(struct Scroll *scroll);
```

No docblock yet.

### SmpSlider_DimSliderItems

```c
s32 SmpSlider_DimSliderItems(struct SmpControlItemListView *menu);
```

No docblock yet.

### SmpSlider_HighlightSliderItems

```c
s32 SmpSlider_HighlightSliderItems(struct SmpControlItemListView *menu);
```

No docblock yet.

---

## Related

- Uses: [sequence_timing_records](../../../../Include/Audio/sequence_timing_records.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [N64_Eng](../../Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
