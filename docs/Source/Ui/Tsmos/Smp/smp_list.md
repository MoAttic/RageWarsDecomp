<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_frameanim.md) | [Up](../../../../Home.md) | [Next](smp_overlay.md)

# smp_list

Source: `Source/Ui/Tsmos/Smp/smp_list.c`

## Data

None.

## Functions

### SmpList_ResetEntryCommands

```c
s32 SmpList_ResetEntryCommands(struct CommandListMenu *commandListMenu);
```

Stops held scrolling of a slider, plays a sound and dims the slider's children.

Behavior:

- Sets the slider's scroll mode to 2 (idle), plays flat sound 3700 and sets the alpha of each direct child whose kind is not 8 to 100.

Parameters:

- `commandListMenu`: Slider controller, seen through its child list and scroll mode.

Returns: Always 0.

### SmpList_HandleIncrementInput

```c
s32 SmpList_HandleIncrementInput(struct MenuSliderWidget *menu, void *second, void *third, s32 active, s32 fifth);
```

Handles the increase input of a slider: steps it once and keeps it scrolling up while the input is held.

Behavior:

- A `fifth` magnitude below the screen manager's repeat limit sets the scroll mode to 2 (idle). When `active` is 1 it then sets the mode to 1 and calls `SmpSlider_IncrementSliderItem`, which moves the value and resizes the bar widget.

Parameters:

- `menu`: Slider controller.
- `second`: Not read.
- `third`: Not read.
- `active`: Input value of the event; only 1 steps the slider.
- `fifth`: Signed analog amount of the event, compared by magnitude with `Smos_GetControlRepeatLimit`.

Returns: Always 0.

### SmpList_HandleDecrementInput

```c
s32 SmpList_HandleDecrementInput(struct MenuSliderWidget *menu, void *second, void *third, s32 active, s32 fifth);
```

Handles the decrease input of a slider: steps it once and keeps it scrolling down while the input is held.

Behavior:

- A `fifth` magnitude below the screen manager's repeat limit sets the scroll mode to 2 (idle). When `active` is 1 it then sets the mode to 0 and calls `SmpSlider_DecrementSliderItem`, which moves the value and resizes the bar widget.

Parameters:

- `menu`: Slider controller.
- `second`: Not read.
- `third`: Not read.
- `active`: Input value of the event; only 1 steps the slider.
- `fifth`: Signed analog amount of the event, compared by magnitude with `Smos_GetControlRepeatLimit`.

Returns: Always 0.

### SmpList_HandleStopEvent

```c
s32 SmpList_HandleStopEvent(struct MenuSliderWidget *object, void *eventKind, u32 event, s32 value);
```

Ends held scrolling of a slider when a type 3 event with code 6 or 7 arrives.

Behavior:

- Sets the scroll mode to 2 (idle) when the high 16 bits of `event` are 3 and `value` is 6 or 7. Otherwise it does nothing.

Parameters:

- `object`: Slider controller.
- `eventKind`: Not read.
- `event`: Event word whose high 16 bits give the event type.
- `value`: Event code.

Returns: Always 0.

### SmpList_UpdateSliderMotion

```c
s32 SmpList_UpdateSliderMotion(struct MenuSliderWidget *menu);
```

Applies one tick of held scrolling to a slider.

Behavior:

- In scroll mode 0 it steps the value down and in mode 1 up, resizing the bar widget; any other mode does nothing.

Parameters:

- `menu`: Slider controller.

Returns: Always 0.

### SmpList_DestroyController

```c
s32 SmpList_DestroyController(void *allocation);
```

Releases the memory of a slider controller widget.

Behavior:

- Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.

Parameters:

- `allocation`: Controller widget to free.

Returns: Always 0.

### SmpList_RegisterListClass

```c
void SmpList_RegisterListClass(void);
```

Registers the list widget kind with the screen manager.

Behavior:

- Binds `SmpButton_DispatchListEvent` as event handler and `SmpButton_DrawListWidget` as draw handler of widget kind 2916, with handler flags 3.

---

## Related

- Uses: [menu_screen_elements](../../../../Include/Common/menu_screen_elements.md), [statepair](../../../../Include/Common/statepair.md), [teammenu](../../../../Include/Menu/teammenu.md), [rangenode](../../../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
