<!-- cakeunbake:generated, do not edit by hand -->

[Prev](BitArray.md) | [Up](../../../Home.md) | [Next](compressed_motion.md)

# GAState

Source: `Source/Engine/Anim/GAState.c`

## Data

None.

## Functions

### load

```c
static inline s32 load(Anim *anim, s32 table, s32 key, s32 id);
```

Requests a clip's animation resource and fills the track from it once it is resident.

Behavior:

- An id of -1 clears the resource pointer. Otherwise it locates the clip, requests it from the cache with the animation callback and stores the handle. When retained, it sets the track's frame count, current clip id and length from the resource sections.

Parameters:

- `anim`: Track that receives the resource.
- `table`: Pack table that holds the clip.
- `key`: Key of the clip set in the table.
- `id`: Clip id, or -1 to clear the track's resource.

Returns: 1 when the clip is resident and the track was filled, otherwise 0.

### unsignedDouble

```c
static __inline__ f64 unsignedDouble(u32 value,const f64 *bias);
```

Converts an unsigned word to a double through a signed conversion.

Behavior:

- Converts the word as signed and adds the pointed-to correction when its top bit is set.

Parameters:

- `value`: Word to convert.
- `bias`: Address of the 2 to the 32 correction, read only for values with the top bit set.

Returns: The unsigned value as a double.

### wrapAngle

```c
static __inline__ f32 wrapAngle(CGameAnimateState_t *anim,f32 time);
```

Gets the root angle at a fractional frame, holding the last key at the end of the clip.

Behavior:

- Reads the angle keys of resource section 0, scales the keys at the frame and the next one (clamped to the last frame) and interpolates between them with wrap-around.

Parameters:

- `anim`: Track whose resident resource holds the angle keys.
- `time`: Frame position, from 0 to the last frame.

Returns: The interpolated angle.

### Gastate_SwitchRequestedAnimation

```c
void Gastate_SwitchRequestedAnimation(Anim *anim, s32 table, s32 key, s32 blend, s32 *switched, Anim *previous);
```

Switches a track to its pending clip when allowed, otherwise refreshes the current clip.

Behavior:

- With blend set and next differing from current, it marks the track active and loads next. On success it optionally saves the outgoing state into previous, restarts the track on the new clip at time 0 and reports 1. If the load fails or no switch is wanted it reports 0 and reloads the current clip.

Parameters:

- `anim`: Animation track to update.
- `table`: Pack table to load from.
- `key`: Key of the animation set.
- `blend`: Nonzero to allow switching to the pending clip.
- `switched`: Optional out flag, 1 when the switch succeeded.
- `previous`: Optional out copy of the outgoing track, taken only on a successful switch.

### Gastate_AdvanceRootMotion

```c
void Gastate_AdvanceRootMotion(CGameAnimateState_t *animationChannel, CVector3 *translationDeltaOut, f32 *angleDeltaOut, RootActor *rootMotionActor);
```

Advances an animation by one game step and returns the root motion it produced.

Behavior:

- A forced-end actor flag (0x08000000) first jumps to the last frame, fires the events up to it and is cleared. The time then advances by elapsed time, clip rate and a scale, firing events. Past the last frame it banks the motion to the end, wraps to the loop start (0 if none), fires the wrapped events and adds the motion from there.

Parameters:

- `animationChannel`: Animation track with a resident resource; its time, active and blending are written.
- `translationDeltaOut`: Receives the root translation delta of the step.
- `angleDeltaOut`: Receives the wrapped root angle delta of the step.
- `rootMotionActor`: Actor whose flags are tested and which receives the frame events.

Note: A wrap that would still pass the last frame pins the time to the loop start. A loop start at or past the last frame clears blending when no clip change is pending and the clip has no events.

### Gastate_PrepareAnimationFrames

```c
void Gastate_PrepareAnimationFrames(AnimationFramePreparationState *state, AnimInfo *frames);
```

Selects the frames and blend weight used to pose a skeleton from an animation.

Behavior:

- Does nothing unless the resource is retained. It fills the bone pair, initial orientation and translation and rotation frame table pointers, the blend fraction and both frame index pairs, times four. Past the end, unlooped clips (loop start 0xFFFF) go to frame 0 and looped clips to the loop start.

Parameters:

- `state`: Animation state with the resource handle, frame position, frame count and loop start.
- `frames`: Output frame selection record.

Note: For looped clips the rotation pair wraps at frame count minus one, the translation pair at frame count.

### Gastate_ResetAnimationReference

```c
void Gastate_ResetAnimationReference(void *record);
```

Puts an animation track into its empty state.

Behavior:

- Sets the current clip to -1, sets active, and clears the next clip, time, frame count, blending and resource pointer. It does not unlock a held resource.

Parameters:

- `record`: Animation track (Anim) to reset.

### Gastate_ReleaseAnimationResource

```c
void Gastate_ReleaseAnimationResource(struct Anim *animationState);
```

Gives up a track's hold on its cached animation resource.

Behavior:

- Unlocks the resource through the cache and clears the track's resource pointer.

Parameters:

- `animationState`: Animation track holding the resource.

### Gastate_IsAnimationResourceRetained

```c
s32 Gastate_IsAnimationResourceRetained(void *animationState);
```

Tells whether an animation's resource is resident and retained.

Behavior:

- Returns 0 for a null handle, otherwise asks the cache.

Parameters:

- `animationState`: Animation track (Anim) to test.

Returns: 1 when the resource is held, otherwise 0.

### Gastate_CopyAnimationSectionSix

```c
void Gastate_CopyAnimationSectionSix(void *animationState, Six *recordOut);
```

Copies out the record stored in section 6 of an animation resource.

Behavior:

- Finds section 6 of the resident resource and copies the record into the output.

Parameters:

- `animationState`: Animation whose resource is read. The resource MUST be resident.
- `recordOut`: Receives the copy.

### Gastate_GetAnimationPoseSection

```c
char *Gastate_GetAnimationPoseSection(void *animationState);
```

Pointer hazard: The pointer is valid only while the resource stays resident.

Gets the clip header record of an animation resource, which holds its rate and loop start.

Behavior:

- Returns entry 0 of section 3 of the resident resource. No state change of its own.

Parameters:

- `animationState`: Animation whose resource is read.

Returns: Pointer into the resource.

### Gastate_GetAnimationEventEntries

```c
s32 Gastate_GetAnimationEventEntries(void *animationState);
```

Pointer hazard: The address is valid only while the resource stays resident.

Gets the address of an animation's first event entry.

Behavior:

- Returns the start of resource section 4 plus eight bytes, past the event count header.

Parameters:

- `animationState`: Animation whose resource is read.

Returns: Address of the first event entry.

### Gastate_GetAnimationEventCount

```c
s32 Gastate_GetAnimationEventCount(void *animationState);
```

Gets how many frame events an animation carries.

Behavior:

- Reads the count word at the start of section 4 of the resident resource.

Parameters:

- `animationState`: Animation whose resource is read.

Returns: The event count.

### Gastate_InterpolateFrameAngles

```c
void Gastate_InterpolateFrameAngles(AnimRef *animationState, f32 framePosition);
```

Interpolates the root angle keys at a fractional frame and discards the result.

Behavior:

- Reads the 16-bit angle keys of section 0, scales the keys at the frame and the next one (clamped to the last) and calls Graphu64_InterpolateWrappedValue. Nothing is stored or returned by this C body.

Parameters:

- `animationState`: Animation holding the resource and frame count.
- `framePosition`: Fractional frame position, from 0 to the last frame.

### Gastate_RequestAnimationResource

```c
s32 Gastate_RequestAnimationResource(AnimRef *animationState, s32 resourceTable, s32 resourceGroup, s32 animationId);
```

Requests an animation clip from the resource cache and fills an animation reference from it.

Behavior:

- An id of -1 clears the data handle and fails. Otherwise it locates the clip, requests it from the cache with the animation callback and stores the handle. When retained it copies the id, frame count and span from the resource sections.

Parameters:

- `animationState`: Animation reference to fill.
- `resourceTable`: Table that holds the pack sections.
- `resourceGroup`: Group within the table.
- `animationId`: Clip id to load, or -1.

Returns: 1 when the clip is ready, otherwise 0.

---

## Related

- Uses: [animation_pool](../../../Include/Common/animation_pool.md), [Include/Game/soundinfo](../../../Include/Game/soundinfo.md), [compressed_motion](compressed_motion.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
