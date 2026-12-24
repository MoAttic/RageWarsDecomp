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

Requests a clip's animation resource and reads its frame count and length into the track once it is resident.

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

Converts an unsigned word to a double, adding the bias when its top bit is set.

Parameters:

- `value`: Word to convert.
- `bias`: Address of the 2 to the 32 bias.

Returns: The unsigned value as a double.

### wrapAngle

```c
static __inline__ f32 wrapAngle(CGameAnimateState_t *anim,f32 time);
```

Interpolates the root angle between two neighbouring key frames, holding the last frame at the end of the clip.

Parameters:

- `anim`: Track whose resident resource holds the angle keys.
- `time`: Frame position within the clip.

Returns: The interpolated wrapped angle.

### Gastate_SwitchRequestedAnimation

```c
void Gastate_SwitchRequestedAnimation(Anim *anim, s32 table, s32 key, s32 blend, s32 *switched, Anim *previous);
```

Switches an animation to its requested next entry. With blending enabled and a new entry requested, loads it and optionally saves the old state into previous as a fading animation; otherwise reloads the current entry.

Behavior:

- When blending is requested and the next clip differs from the current one, it loads the next clip. On success it optionally copies the old state into previous, restarts the channel on the new clip at time zero and reports the switch. If the load fails or no switch is wanted it reloads the current clip and reports no switch.

Parameters:

- `anim`: Animation channel to update.
- `table`: Animation table to load from.
- `key`: Key of the animation set.
- `blend`: Nonzero to allow switching to the requested entry.
- `switched`: Optional out flag, 1 when the switch succeeded.
- `previous`: Optional out copy of the outgoing animation.

### Gastate_AdvanceRootMotion

```c
void Gastate_AdvanceRootMotion(CGameAnimateState_t *animationChannel, CVector3 *translationDeltaOut, f32 *angleDeltaOut, RootActor *rootMotionActor);
```

Advances an animation by one frame step and returns the root motion it produced.

Behavior:

- Zeroes both outputs. A forced-end flag first jumps the time to the last frame and fires the events in between. Otherwise the time advances by the frame time, the clip rate and a scale and the events in the step fire. It samples the root position and angle at the start and end of the step. When the time passes the last frame it adds the motion up to the last frame, wraps to the loop start frame, fires the events for the wrapped part and then adds the motion from the loop start. The outputs are the end minus start translation and the wrapped angle difference.

Parameters:

- `animationChannel`: Animation channel to advance.
- `translationDeltaOut`: Receives the root translation delta.
- `angleDeltaOut`: Receives the root angle delta.
- `rootMotionActor`: Actor whose flags and events are used.

### Gastate_PrepareAnimationFrames

```c
void Gastate_PrepareAnimationFrames(AnimationFramePreparationState *state, AnimInfo *frames);
```

Computes the frame indices and blend weight used to sample an animation.

Behavior:

- Does nothing unless the animation resource is retained. It fills the table pointers for bone indices, initial orientations and the translation and rotation frames from the resource sections. The frame position gives a blend fraction. Looped clips wrap the current and next frame back to the loop start, scaled by the frame scale. Unlooped clips wrap to zero. The frame numbers are stored multiplied by four as byte offsets.

Parameters:

- `state`: Animation state with the handle, frame position, frame count and loop start.
- `frames`: Output frame selection record.

### Gastate_ResetAnimationReference

```c
void Gastate_ResetAnimationReference(void *record);
```

Initialize the compact record fields written by the pose builder leaf.

Behavior:

- Sets the current id to -1, clears the next id, time, frame count, blending and resource, and sets the active flag.

Parameters:

- `record`: Animation record to reset.

### Gastate_ReleaseAnimationResource

```c
void Gastate_ReleaseAnimationResource(struct Anim *animationState);
```

Unlocks an animation's cached resource.

Behavior:

- Unlocks the resource through the cache and clears the resource pointer.

Parameters:

- `animationState`: Animation record holding the resource.

### Gastate_IsAnimationResourceRetained

```c
s32 Gastate_IsAnimationResourceRetained(void *animationState);
```

Tells whether an animation still holds a retained resource.

Behavior:

- Returns zero for a null resource, otherwise whether the cache reports it retained.

Parameters:

- `animationState`: Animation record to test.

Returns: 1 when the resource is held, otherwise 0.

### Gastate_CopyAnimationSectionSix

```c
void Gastate_CopyAnimationSectionSix(void *animationState, Six *recordOut);
```

Copies the sixth section record of an animation resource.

Behavior:

- Finds section 6 of the resident resource and copies the record into the output.

Parameters:

- `animationState`: Animation whose resource is read.
- `recordOut`: Receives the copy.

### Gastate_GetAnimationPoseSection

```c
char *Gastate_GetAnimationPoseSection(void *animationState);
```

Returns the pose data section of an animation.

Behavior:

- Returns the first entry of section 3 of the resident resource.

Parameters:

- `animationState`: Animation whose resource is read.

Returns: Pointer to the pose section.

### Gastate_GetAnimationEventEntries

```c
s32 Gastate_GetAnimationEventEntries(void *animationState);
```

Returns the address of the animation event entries.

Behavior:

- Returns the start of section 4 plus eight bytes, which skips the event count header.

Parameters:

- `animationState`: Animation whose resource is read.

Returns: Address of the first event entry.

### Gastate_GetAnimationEventCount

```c
s32 Gastate_GetAnimationEventCount(void *animationState);
```

Returns how many events an animation has.

Behavior:

- Reads the count word at the start of section 4 of the resident resource.

Parameters:

- `animationState`: Animation whose resource is read.

Returns: The event count.

### Gastate_InterpolateFrameAngles

```c
void Gastate_InterpolateFrameAngles(AnimRef *animationState, f32 framePosition);
```

Interpolates the stored root angle keys at a fractional frame.

Behavior:

- Reads the 16-bit angle keys from section 0, scales the keys at the frame and the next frame (clamped to the last one) and interpolates between them with wrap-around handling.

Parameters:

- `animationState`: Animation holding the keys and frame count.
- `framePosition`: Fractional frame position.

### Gastate_RequestAnimationResource

```c
s32 Gastate_RequestAnimationResource(AnimRef *animationState, s32 resourceTable, s32 resourceGroup, s32 animationId);
```

Requests an animation clip from the resource cache and reads its header.

Behavior:

- An id of -1 clears the data pointer and fails. Otherwise it locates the clip, requests it from the cache with the animation callback and stores the handle. When the resource is retained it copies the id, frame count and span from its sections and succeeds.

Parameters:

- `animationState`: Animation reference to fill.
- `resourceTable`: Table that holds the pack sections.
- `resourceGroup`: Group within the table.
- `animationId`: Clip id to load.

Returns: 1 when the clip is ready, otherwise 0.

---

## Related

- Uses: [animation_pool](../../../Include/Common/animation_pool.md), [Include/Game/soundinfo](../../../Include/Game/soundinfo.md), [compressed_motion](compressed_motion.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
