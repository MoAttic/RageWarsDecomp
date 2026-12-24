<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_flicker.md) | [Up](../../../../Home.md) | [Next](smp_list.md)

# smp_frameanim

Source: `Source/Ui/Tsmos/Smp/smp_frameanim.c`

## Data

### struct FrameSequence

```c
struct FrameSequence
```

A frame animation widget of kind 2911.

Behavior:

- Plays a -1 terminated frame list on a target widget, advancing one frame whenever the elapsed time passes the duration.

## Functions

### SmpFrameAnim_UpdateFrameSequence

```c
s32 SmpFrameAnim_UpdateFrameSequence(struct FrameSequence *sequence, s32 eventId, s32 elapsed);
```

Pointer hazard: Ping-pong on a one-frame sequence sets an index outside the frames, -1 or 1.

Plays a frame animation for one tick: shows the current frame and advances the index once the frame duration is exceeded.

Behavior:

- Does nothing while flag 4 is set. Otherwise it adds `elapsed`, stores the current frame handle in the target widget and, past `duration`, resets the timer and steps forward (flag 1) or backward. At an end, flag 16 reverses direction; else flag 32 restarts while `loops` is positive, decrementing it; else flag 8 restarts; else the frame holds.

Parameters:

- `sequence`: Frame animation controller.
- `eventId`: Not read.
- `elapsed`: Time passed since the last tick, in the units of `duration`.

Returns: Always 0.

Note: The widget shows a new index from the following tick.

### SmpFrameAnim_RegisterFrameAnimClass

```c
void SmpFrameAnim_RegisterFrameAnimClass(void);
```

Registers the frame animation widget kind with the screen manager.

Behavior:

- Binds `SmpFrameAnim_DispatchEvent` as event handler and `SmpFrameAnim_IgnoreEvent` as draw handler of widget kind 2911, with handler flags 3.

### SmpFrameAnim_CreateFrameSequence

```c
Animation *SmpFrameAnim_CreateFrameSequence(s32 id, s32 *frames);
```

Pointer hazard: The lookup and the allocation are not checked for null.

Creates a controller that animates a widget through a list of frame handles, playing forward once from frame 0.

Behavior:

- Allocates and zeroes a 100-byte kind 2911 widget, counts the frames up to the -1 terminator, sets flag 1, frame 0, duration 0 and loop count 0, and inserts the controller before the target widget.

Parameters:

- `id`: Resource id of the animated widget on the current menu screen.
- `frames`: Frame handles ending with -1. The pointer is kept, so the array MUST outlive the controller.

Returns: The new controller.

### SmpFrameAnim_SetSequenceFrame

```c
void SmpFrameAnim_SetSequenceFrame(struct FrameSequence *sequence, s32 frame);
```

Sets the frame index of an animation.

Behavior:

- Stores the index; the widget shows it at the next unpaused tick. The frame timer is not reset.

Parameters:

- `sequence`: Frame animation controller.
- `frame`: Frame index; MUST be from 0 to the frame count minus 1. It is not checked.

### SmpFrameAnim_SetSequenceDuration

```c
void SmpFrameAnim_SetSequenceDuration(struct FrameSequence *sequence, s32 duration);
```

Sets how long each frame of an animation is shown.

Behavior:

- Stores the duration; the index advances on the first tick whose accumulated time exceeds it.

Parameters:

- `sequence`: Frame animation controller.
- `duration`: Time per frame, in the units of the tick time.

### SmpFrameAnim_GetSequenceFrame

```c
s32 SmpFrameAnim_GetSequenceFrame(struct FrameSequence *sequence);
```

Reads the frame index of an animation.

Behavior:

- Reads only.

Parameters:

- `sequence`: Frame animation controller.

Returns: The current frame index, counted from 0.

### SmpFrameAnim_GetFrameCount

```c
s32 SmpFrameAnim_GetFrameCount(struct FrameSequence *sequence);
```

Reads the number of frames of an animation.

Behavior:

- Reads only.

Parameters:

- `sequence`: Frame animation controller.

Returns: The number of handles before the -1 terminator, counted at creation.

### SmpFrameAnim_SetLoopCount

```c
void SmpFrameAnim_SetLoopCount(struct FrameSequence *sequence, s32 loops);
```

Sets how many counted restarts an animation has left.

Behavior:

- Stores the count, which only takes effect with flag 32.

Parameters:

- `sequence`: Frame animation controller.
- `loops`: Number of restarts; 0 or less holds the end frame.

### SmpFrameAnim_GetLoopCount

```c
s32 SmpFrameAnim_GetLoopCount(struct FrameSequence *sequence);
```

Reads how many counted restarts an animation has left.

Behavior:

- Reads only.

Parameters:

- `sequence`: Frame animation controller.

Returns: The remaining restart count.

### SmpFrameAnim_AddSequenceFlags

```c
void SmpFrameAnim_AddSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

Turns on playback flags of an animation.

Behavior:

- Sets the given bits and keeps the others.

Parameters:

- `sequence`: Frame animation controller.
- `bits`: Flags: 1 forward, 2 backward, 4 paused, 8 loop, 16 ping-pong, 32 counted loop.

### SmpFrameAnim_ClearSequenceFlags

```c
void SmpFrameAnim_ClearSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

Turns off playback flags of an animation.

Behavior:

- Clears the given bits and keeps the others.

Parameters:

- `sequence`: Frame animation controller.
- `bits`: Flag bits to clear.

### SmpFrameAnim_HasSequenceFlags

```c
s32 SmpFrameAnim_HasSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

Tests whether an animation has any of the given playback flags.

Behavior:

- Reads only.

Parameters:

- `sequence`: Frame animation controller.
- `bits`: Flag bits to test.

Returns: 1 when at least one of the bits is set, otherwise 0.

### SmpFrameAnim_DispatchEvent

```c
s32 SmpFrameAnim_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the first handler in the frame animation event table that matches its id and the widget's resource id.

Behavior:

- Scans `g_smpEventHandlerTables`, walking the handler column by row offset from `g_frameAnimationEventHandlers`, up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.

Parameters:

- `widget`: Widget that receives the event.
- `eventId`: Event id to match.
- `eventData0`: First event argument, passed to the handler.
- `eventData1`: Second event argument, passed to the handler.
- `eventData2`: Third event argument, passed to the handler.

Returns: The handler's result, or 0 when no entry matches.

### SmpFrameAnim_IgnoreEvent

```c
void SmpFrameAnim_IgnoreEvent(s32 widget, struct Triple eventData);
```

Draws nothing for a frame animation controller widget, which has no picture of its own.

Behavior:

- Has no effect. It is the draw handler of the frame animation widget kind.

Parameters:

- `widget`: Not read.
- `eventData`: Not read.

### SmpFrameAnim_DestroyController

```c
s32 SmpFrameAnim_DestroyController(void *allocation);
```

Releases the memory of a frame animation controller widget.

Behavior:

- Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.

Parameters:

- `allocation`: Controller widget to free.

Returns: Always 0.

---

## Related

- Uses: [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
