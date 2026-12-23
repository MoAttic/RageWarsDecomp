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

Sets the menu state to 2, plays a sound and gives every entry not of kind 8 the command 100.

Behavior:

- Puts a list menu back to its idle state with a click and tells every selectable entry to run command 100.

Parameters:

- `commandListMenu`: command list menu.

Returns: always zero.

### SmpList_HandleIncrementInput

```c
s32 SmpList_HandleIncrementInput(struct SliderStepRecord *menu, void *second, void *third, s32 active, s32 fifth);
```

Handles an increment event: resets the active state on a small repeat value and, on a press, steps the slider up.

Behavior:

- Scrolls the list slider up one step on a press and restarts the hold repeat for a small repeat count.

Parameters:

- `menu`: slider step record.
- `second`: unused.
- `third`: unused.
- `active`: event value, only 1 acts.
- `fifth`: repeat amount compared with the control repeat limit.

Returns: always zero.

### SmpList_HandleDecrementInput

```c
s32 SmpList_HandleDecrementInput(struct SliderStepRecord *menu, void *second, void *third, s32 active, s32 fifth);
```

Handles a decrement event: resets the active state on a small repeat value and, on a press, steps the slider down.

Behavior:

- Scrolls the list slider down one step on a press and restarts the hold repeat for a small repeat count.

Parameters:

- `menu`: slider step record.
- `second`: unused.
- `third`: unused.
- `active`: event value, only 1 acts.
- `fifth`: repeat amount compared with the control repeat limit.

Returns: always zero.

### SmpList_HandleStopEvent

```c
s32 SmpList_HandleStopEvent(struct SliderStepRecord *object, void *eventKind, u32 event, s32 value);
```

For an event of kind 3 with a value of 6 or 7, sets the active state to 2 and stops the stepping.

Behavior:

- Stops the held scrolling of the list when the control is released or cancelled.

Parameters:

- `object`: slider step record.
- `eventKind`: unused event identifier.
- `event`: event word whose high 16 bits give the event kind.
- `value`: event value.

Returns: always zero.

### SmpList_UpdateSliderMotion

```c
s32 SmpList_UpdateSliderMotion(struct SliderStepRecord *menu);
```

Steps the slider down or up each frame while its active state is 0 or 1.

Behavior:

- Keeps the list scrolling each frame in the held direction until the control is released.

Parameters:

- `menu`: slider step record.

Returns: always zero.

### SmpList_DestroyController

```c
s32 SmpList_DestroyController(void *allocation);
```

Frees a list controller allocation.

Behavior:

- Returns the list controller's memory to the allocator and reports zero.

Parameters:

- `allocation`: memory to free.

Returns: always zero.

### SmpList_RegisterListClass

```c
void SmpList_RegisterListClass(void);
```

Registers the event and draw handlers of the list class, 2916, with the screen manager.

Behavior:

- Makes the screen manager route kind 2916 widgets to the list handlers.

---

## Related

- Uses: [menu_screen_elements](../../../../Include/Common/menu_screen_elements.md), [statepair](../../../../Include/Common/statepair.md), [teammenu](../../../../Include/Menu/teammenu.md), [rangenode](../../../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
