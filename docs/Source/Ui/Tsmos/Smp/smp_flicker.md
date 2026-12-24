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

Plays one tick of a widget's alpha flicker: an armed controller starts a burst at random and steps through its entries.

Behavior:

- Does nothing unless `armed` is 1. While idle it counts `timer` down, then with 2 chances in 100 starts a burst, shows the first entry's alpha and plays flat sound 3701. While flickering it restores the alpha, counts the entry's hold down and then shows the next entry with the sound. After the last entry it draws a new set of entries, restores the alpha and sets the timer to 50.

Parameters:

- `flicker`: Flicker controller; its target widget MUST be set.

Returns: Always 0.

Note: Each entry alpha is visible for one tick. The last entry ends the burst on the next tick, whatever its hold count.

### SmpFlicker_InitFlicker

```c
void SmpFlicker_InitFlicker(FlickerUpdateState *flicker, s32 sampleCount);
```

Original bug: The limit test and the stored alpha use separate random draws, so with a `restoreValue` below 69 an entry can be negative.

Pointer hazard: A count above 5 writes past both entry arrays.

Draws a new random set of flicker entries and leaves the controller idle.

Behavior:

- Clears `flickering` and the entry index, sets the entry count and gives each entry a hold of 1 to 3 ticks and an alpha 30 to 69 below `restoreValue`, limited to 0..255. Advances the random generator.

Parameters:

- `flicker`: Flicker controller with `restoreValue` set.
- `sampleCount`: Number of entries, at most 5; a value below 1 picks 1 to 5 at random.

### SmpFlicker_RegisterFlickerClass

```c
void SmpFlicker_RegisterFlickerClass(void);
```

Registers the flicker widget kind with the screen manager.

Behavior:

- Binds `SmpFlicker_DispatchEvent` as event handler and `SmpFlicker_IgnoreEvent` as draw handler of widget kind 2914, with handler flags 3.

### SmpFlicker_CreateFlickerWidget

```c
FlickerUpdateState *SmpFlicker_CreateFlickerWidget(s32 widgetResourceId, s32 ownerValue);
```

Pointer hazard: The lookup and the allocation are not checked for null.

Creates an armed controller that makes a widget's alpha flicker around a resting value.

Behavior:

- Allocates and zeroes a 136-byte kind 2914 widget, targets the given widget, sets the target's alpha to the low byte of the value, draws random entries, arms the controller and inserts it before the target.

Parameters:

- `widgetResourceId`: Resource id of the target widget on the current menu screen.
- `ownerValue`: Resting alpha, 0 to 255.

Returns: The new flicker controller.

### SmpFlicker_EnableFlicker

```c
void SmpFlicker_EnableFlicker(struct StateBlock *object);
```

Arms a flicker controller so that its tick update runs.

Behavior:

- Sets the armed word to 1 and changes nothing else.

Parameters:

- `object`: Flicker controller.

### SmpFlicker_RestoreFlickerValue

```c
void SmpFlicker_RestoreFlickerValue(struct FlickerUpdateState *source);
```

Disarms a flicker controller and returns the target widget to its resting alpha.

Behavior:

- Clears `armed` and writes the low byte of `restoreValue` to the target's alpha. The entries and `flickering` are left as they are.

Parameters:

- `source`: Flicker controller.

### SmpFlicker_IsFlickerIdle

```c
s32 SmpFlicker_IsFlickerIdle(struct FlickerUpdateState *object);
```

Tells whether a flicker controller is at rest.

Behavior:

- Reads only.

Parameters:

- `object`: Flicker controller.

Returns: 1 when the controller is disarmed or no burst is running, otherwise 0.

### SmpFlicker_StartFlicker

```c
void SmpFlicker_StartFlicker(struct FlickerUpdateState *object, s32 count);
```

Starts a flicker burst of a given length at once.

Behavior:

- Draws new random entries, sets `flickering` and writes the first entry's alpha to the target. It plays no sound and does not arm the controller, so the burst advances only if the controller is armed.

Parameters:

- `object`: Flicker controller.
- `count`: Number of entries, at most 5; a value below 1 picks a random number.

### SmpFlicker_DispatchEvent

```c
s32 SmpFlicker_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the first handler in the flicker event table that matches its id and the widget's resource id.

Behavior:

- Scans `g_flickerWidgetEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.

Parameters:

- `widget`: Widget that receives the event.
- `eventId`: Event id to match.
- `eventData0`: First event argument, passed to the handler.
- `eventData1`: Second event argument, passed to the handler.
- `eventData2`: Third event argument, passed to the handler.

Returns: The handler's result, or 0 when no entry matches.

### SmpFlicker_IgnoreEvent

```c
void SmpFlicker_IgnoreEvent(s32 widget, struct Triple eventData);
```

Draws nothing for a flicker controller widget, which has no picture of its own.

Behavior:

- Has no effect. It is the draw handler of the flicker widget kind.

Parameters:

- `widget`: Not read.
- `eventData`: Not read.

### SmpFlicker_DestroyController

```c
s32 SmpFlicker_DestroyController(void *allocation);
```

Releases the memory of a flicker controller widget.

Behavior:

- Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.

Parameters:

- `allocation`: Controller widget to free.

Returns: Always 0.

---

## Related

- Uses: [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [rangenode](../../../../Include/Render/rangenode.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
