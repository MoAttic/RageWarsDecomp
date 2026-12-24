<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_button.md) | [Up](../../../../Home.md) | [Next](smp_flicker.md)

# smp_fade

Source: `Source/Ui/Tsmos/Smp/smp_fade.c`

## Data

None.

## Functions

### Smp_UpdateFadeProgress

```c
s32 Smp_UpdateFadeProgress(MenuFadeWidget *object);
```

Animates the zoom of a fade controller's frame widget for one tick, opening it horizontally then vertically or closing it in the reverse order.

Behavior:

- Does nothing unless `running` is 1. In phase 1 it grows the frame's X scale by `scaleX` to `g_fadeProgressTarget`, then its Y scale by `scaleY`; passing the target sets `g_fadeProgressMinimum` as an overshoot, and the next tick snaps to the target and enters phase 3. In phase 2 it shrinks Y to near `g_fadeProgressAlternateTarget`, then X to 0, and enters phase 4. Other phases change nothing.

Parameters:

- `object`: Fade controller; its `frame` widget MUST be set.

Returns: Always 0.

### SmpFade_CreateFadeWidget

```c
MenuFadeWidget *SmpFade_CreateFadeWidget(s32 frameId, s32 itemId);
```

Pointer hazard: The lookups and the allocation are not checked for null.

Creates a controller that zooms a frame widget open from zero width and starts it with the opening sound.

Behavior:

- Allocates and zeroes a 124-byte kind 2912 widget linked to the frame and the colour widget, sets both scale steps to `g_fadeWidgetInitialScale`, sets the frame's scale to (0, `g_fadeWidgetInitialProgress`), copies the four colours and derives two colour steps over 75 ticks. Sets `active` and `running`, enters phase 1, which plays flat sound 3703, and inserts the controller before the frame.

Parameters:

- `frameId`: Resource id of the frame widget on the current menu screen.
- `itemId`: Resource id of the widget whose colours are copied.

Returns: The new fade controller.

Note: The colour steps are unsigned, so a negative channel difference wraps to a large value. This file does not read them back.

### SmpFade_RegisterFadeClass

```c
void SmpFade_RegisterFadeClass(void);
```

Registers the fade widget kind with the screen manager.

Behavior:

- Binds `SmpSlider_DispatchTransitionEvent` as event handler and `SmpSlider_IgnoreFormattedMessage` as draw handler of widget kind 2912, with handler flags 3.

---

## Related

- Uses: [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
