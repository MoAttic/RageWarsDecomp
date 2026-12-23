<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_fade.md) | [Up](../../../../Home.md) | [Next](smp_frameanim.md)

# smp_flicker

Source: `Source/Ui/Tsmos/Smp/smp_flicker.c`

## Data

None.

## Functions

### SmpFlicker_UpdateFlicker

```c
s32 SmpFlicker_UpdateFlicker(FlickerUpdateState *flicker);
```

Per-frame flicker step: an armed idle flicker counts its timer down and may start by chance, a running one holds each entry for its count and then restarts after the last.

Behavior:

- Advances a flicker one frame, starting it at random while idle and stepping through its brightness entries while running.

Parameters:

- `flicker`: flicker state.

Returns: always zero.

### SmpFlicker_InitFlicker

```c
void SmpFlicker_InitFlicker(FlickerUpdateState *flicker, s32 sampleCount);
```

Initializes a flicker effect with a random or given number of entries, each with a random hold count and intensity.

Behavior:

- Fills a flicker with random hold times and intensities so each run looks different.

Parameters:

- `flicker`: flicker state.
- `sampleCount`: number of entries, or a value below 1 for a random count.

### SmpFlicker_RegisterFlickerClass

```c
void SmpFlicker_RegisterFlickerClass(void);
```

Registers the event and draw handlers of the flicker class, 2914, with the screen manager.

Behavior:

- Makes the screen manager route kind 2914 widgets to the flicker handlers.

### SmpFlicker_CreateFlickerWidget

```c
MenuResourceWidget *SmpFlicker_CreateFlickerWidget(s32 widgetResourceId, s32 ownerValue);
```

Creates a flicker widget of kind 2914 over a resource widget, sets its restore value and enables it.

Behavior:

- Builds a flicker widget over a resource widget that is armed and ready to flicker.

Parameters:

- `widgetResourceId`: resource id of the widget that flickers.
- `ownerValue`: value whose low byte is the restore value.

Returns: the new flicker widget.

### SmpFlicker_EnableFlicker

```c
void SmpFlicker_EnableFlicker(struct StateBlock *object);
```

Arms a flicker so its update step may start it.

Behavior:

- Allows the flicker to begin on a later update.

Parameters:

- `object`: flicker state.

### SmpFlicker_RestoreFlickerValue

```c
void SmpFlicker_RestoreFlickerValue(struct FlickerRestoreView *source);
```

Puts the widget back to its restore value and clears the pending flag.

Behavior:

- Returns the widget to the value it had before flickering began.

Parameters:

- `source`: flicker state.

### SmpFlicker_IsFlickerIdle

```c
s32 SmpFlicker_IsFlickerIdle(struct FlickerUpdateState *object);
```

Tells whether a flicker has finished or is not pending.

Behavior:

- Answers whether the flicker is at rest, meaning it is finished or never started.

Parameters:

- `object`: flicker state.

Returns: 1 when idle, otherwise 0.

### SmpFlicker_StartFlicker

```c
void SmpFlicker_StartFlicker(struct FlickerUpdateState *object, s32 count);
```

Initializes a flicker with the given entry count, starts it and shows its first entry.

Behavior:

- Begins a flicker of the given length and shows its first brightness at once.

Parameters:

- `object`: flicker state.
- `count`: number of entries.

### SmpFlicker_DispatchEvent

```c
s32 SmpFlicker_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the flicker handler whose event matches and whose actor kind equals the widget's resource or any kind.

Behavior:

- Runs the flicker handler that accepts the event for this widget and returns its result, or zero when none does.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### SmpFlicker_IgnoreEvent

```c
void SmpFlicker_IgnoreEvent(s32 widget, struct Triple eventData);
```

Draw handler placeholder that does nothing.

Behavior:

- Accepts a draw call and does nothing, because a flicker widget draws through its child.

Parameters:

- `widget`: unused widget.
- `eventData`: unused event data.

### SmpFlicker_DestroyController

```c
s32 SmpFlicker_DestroyController(void *allocation);
```

Frees a flicker controller allocation.

Behavior:

- Returns the flicker controller's memory to the allocator and reports zero.

Parameters:

- `allocation`: memory to free.

Returns: always zero.

---

## Related

- Uses: [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
