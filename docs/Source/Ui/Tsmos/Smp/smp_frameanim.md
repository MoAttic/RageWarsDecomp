<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_flicker.md) | [Up](../../../../Home.md) | [Next](smp_list.md)

# smp_frameanim

Source: `Source/Ui/Tsmos/Smp/smp_frameanim.c`

## Data

None.

## Functions

### SmpFrameAnim_UpdateFrameSequence

```c
s32 SmpFrameAnim_UpdateFrameSequence(struct FrameSequence *sequence, s32 eventId, s32 elapsed);
```

Advances a frame sequence by the elapsed time and, when a frame's duration passes, steps forward or backward and applies the ping pong, loop or repeat flags at the ends.

Behavior:

- Plays a frame animation forward in time. Frames change when their duration passes, and the loop, ping pong and repeat flags decide what happens at either end.

Parameters:

- `sequence`: frame sequence to update.
- `eventId`: unused event identifier.
- `elapsed`: time added to the sequence.

Returns: always zero.

### SmpFrameAnim_RegisterFrameAnimClass

```c
void SmpFrameAnim_RegisterFrameAnimClass(void);
```

Registers the event and draw handlers of the frame animation class, 2911, with the screen manager.

Behavior:

- Makes the screen manager route kind 2911 widgets to the frame animation handlers.

### SmpFrameAnim_CreateFrameSequence

```c
Animation *SmpFrameAnim_CreateFrameSequence(s32 id, s32 *frames);
```

Creates a frame animation widget of kind 2911 over a resource widget, counts the frames up to the -1 terminator and starts it forward at frame 0.

Behavior:

- Builds a frame animation from a list of frame ids ending in minus one, positioned at the first frame and playing forward.

Parameters:

- `id`: resource id of the widget that is animated.
- `frames`: frame handles ending with -1.

Returns: the new animation.

### SmpFrameAnim_SetSequenceFrame

```c
void SmpFrameAnim_SetSequenceFrame(struct FrameSequence *sequence, s32 frame);
```

Sets the current frame of a sequence.

Behavior:

- Jumps the animation to the given frame.

Parameters:

- `sequence`: frame sequence.
- `frame`: frame index.

### SmpFrameAnim_SetSequenceDuration

```c
void SmpFrameAnim_SetSequenceDuration(struct FrameSequence *sequence, s32 duration);
```

Sets how long each frame of a sequence is shown.

Behavior:

- Sets how long each frame stays on screen, which changes the playback speed.

Parameters:

- `sequence`: frame sequence.
- `duration`: frame duration.

### SmpFrameAnim_GetSequenceFrame

```c
s32 SmpFrameAnim_GetSequenceFrame(struct FrameSequence *sequence);
```

Reads the current frame of a sequence.

Behavior:

- Reports the frame the animation is showing.

Parameters:

- `sequence`: frame sequence.

Returns: the frame index.

### SmpFrameAnim_GetFrameCount

```c
s32 SmpFrameAnim_GetFrameCount(struct FrameSequence *sequence);
```

Reads the number of frames of a sequence.

Behavior:

- Reports how many frames the animation holds.

Parameters:

- `sequence`: frame sequence.

Returns: the frame count.

### SmpFrameAnim_SetLoopCount

```c
void SmpFrameAnim_SetLoopCount(struct FrameSequence *sequence, s32 loops);
```

Sets the number of loops left in a sequence.

Behavior:

- Sets how many more loops the animation plays.

Parameters:

- `sequence`: frame sequence.
- `loops`: loop count.

### SmpFrameAnim_GetLoopCount

```c
s32 SmpFrameAnim_GetLoopCount(struct FrameSequence *sequence);
```

Reads the number of loops left in a sequence.

Behavior:

- Reports how many more loops the animation plays.

Parameters:

- `sequence`: frame sequence.

Returns: the loop count.

### SmpFrameAnim_AddSequenceFlags

```c
void SmpFrameAnim_AddSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

Sets flag bits on a sequence.

Behavior:

- Turns on the given playback flags and leaves the other flags as they were.

Parameters:

- `sequence`: frame sequence.
- `bits`: flag bits to set.

### SmpFrameAnim_ClearSequenceFlags

```c
void SmpFrameAnim_ClearSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

Clears flag bits on a sequence.

Behavior:

- Turns off the given playback flags and leaves the other flags as they were.

Parameters:

- `sequence`: frame sequence.
- `bits`: flag bits to clear.

### SmpFrameAnim_HasSequenceFlags

```c
s32 SmpFrameAnim_HasSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

Tests whether any of the given flag bits is set on a sequence.

Behavior:

- Answers whether at least one of the given playback flags is on.

Parameters:

- `sequence`: frame sequence.
- `bits`: flag bits to test.

Returns: 1 when one is set, otherwise 0.

### SmpFrameAnim_DispatchEvent

```c
s32 SmpFrameAnim_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the frame animation handler whose event matches and whose actor kind equals the widget's resource or any kind, walking the handler column by row offset.

Behavior:

- Runs the frame animation handler that accepts the event for this widget and returns its result, or zero when none does.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### SmpFrameAnim_IgnoreEvent

```c
void SmpFrameAnim_IgnoreEvent(s32 widget, struct Triple eventData);
```

Draw handler placeholder that does nothing.

Behavior:

- Accepts a draw call and does nothing, because a frame animation widget draws through its child.

Parameters:

- `widget`: unused widget.
- `eventData`: unused event data.

### SmpFrameAnim_DestroyController

```c
s32 SmpFrameAnim_DestroyController(void *allocation);
```

Frees a frame animation controller allocation.

Behavior:

- Returns the frame animation controller's memory to the allocator and reports zero.

Parameters:

- `allocation`: memory to free.

Returns: always zero.

---

## Related

- Uses: [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
