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

No docblock yet.

### unsignedDouble

```c
static __inline__ f64 unsignedDouble(u32 value,const f64 *bias);
```

No docblock yet.

### wrapAngle

```c
static __inline__ f32 wrapAngle(CGameAnimateState_t *anim,f32 time);
```

No docblock yet.

### Gastate_SwitchRequestedAnimation

```c
void Gastate_SwitchRequestedAnimation(Anim *anim, s32 table, s32 key, s32 blend, s32 *switched, Anim *previous);
```

Switches an animation to its requested next entry. With blending enabled and a new entry requested, loads it and optionally saves the old state into previous as a fading animation; otherwise reloads the current entry.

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

No docblock yet.

### Gastate_PrepareAnimationFrames

```c
void Gastate_PrepareAnimationFrames(AnimationFramePreparationState *state, AnimInfo *frames);
```

No docblock yet.

### Gastate_ResetAnimationReference

```c
void Gastate_ResetAnimationReference(void *record);
```

Initialize the compact record fields written by the pose builder leaf.

### Gastate_ReleaseAnimationResource

```c
void Gastate_ReleaseAnimationResource(struct AnimationResourceHandleView *animationState);
```

No docblock yet.

### Gastate_IsAnimationResourceRetained

```c
s32 Gastate_IsAnimationResourceRetained(void *animationState);
```

No docblock yet.

### Gastate_CopyAnimationSectionSix

```c
void Gastate_CopyAnimationSectionSix(void *animationState, Six *recordOut);
```

No docblock yet.

### Gastate_GetAnimationPoseSection

```c
char *Gastate_GetAnimationPoseSection(void *animationState);
```

No docblock yet.

### Gastate_GetAnimationEventEntries

```c
s32 Gastate_GetAnimationEventEntries(void *animationState);
```

No docblock yet.

### Gastate_GetAnimationEventCount

```c
s32 Gastate_GetAnimationEventCount(void *animationState);
```

No docblock yet.

### Gastate_InterpolateFrameAngles

```c
void Gastate_InterpolateFrameAngles(AnimRef *animationState, f32 framePosition);
```

No docblock yet.

### Gastate_RequestAnimationResource

```c
s32 Gastate_RequestAnimationResource(AnimRef *animationState, s32 resourceTable, s32 resourceGroup, s32 animationId);
```

No docblock yet.

---

## Related

- Uses: [animation_pool](../../../Include/Common/animation_pool.md), [Include/Game/soundinfo](../../../Include/Game/soundinfo.md), [compressed_motion](compressed_motion.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
