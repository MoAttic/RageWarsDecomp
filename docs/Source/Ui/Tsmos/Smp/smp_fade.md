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

Steps a running fade widget's two progress values toward their targets by phase and moves it to the next phase when they arrive.

Behavior:

- Advances a fade widget each frame and switches to its next phase once both progress values reach their targets.

Parameters:

- `object`: fade widget.

Returns: always zero.

### SmpFade_CreateFadeWidget

```c
MenuFadeWidget *SmpFade_CreateFadeWidget(s32 frameId, s32 itemId);
```

Creates a fade widget of kind 2912 over a frame widget, copies the item's colours and fade steps and starts its transition.

Behavior:

- Builds a fade widget over an existing frame widget that starts fading as soon as it exists.

Parameters:

- `frameId`: resource id of the frame widget.
- `itemId`: resource id of the item widget whose colours fade.

Returns: the new fade widget.

### SmpFade_RegisterFadeClass

```c
void SmpFade_RegisterFadeClass(void);
```

Registers the event and draw handlers of the fade class, 2912, with the screen manager.

Behavior:

- Makes the screen manager route kind 2912 widgets to the fade handlers.

---

## Related

- Uses: [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
