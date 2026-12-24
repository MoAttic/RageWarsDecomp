<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gsky.md) | [Up](../../Home.md) | [Next](../Data/common.md)

# sky

Source: `Source/Camera/sky.c`

## Data

None.

## Functions

### Sky_DrawClippedEffectFan

```c
void Sky_DrawClippedEffectFan(SkyLayerRuntime *object, GameplayCamera *view);
```

Clips a five point fan against the view plane and draws it as a textured translucent fan at the effect object's depth.

Behavior:

- A sky effect appears as a see through fan of one texture, cut off at the view plane so nothing draws behind the camera.

Parameters:

- `object`: Sky effect object with the texture, descriptor and vertex buffers.
- `view`: Clip view giving the fan points and the clip plane.

### allocateSceneEffect

```c
static inline SkyLayerRuntime *allocateSceneEffect(Scene *scene);
```

Takes the first free effect object of the scene and moves it to the active list.

Parameters:

- `scene`: Scene that owns the free and active effect lists.

Returns: The allocated effect object, or null when none is free.

### updateSceneEffect

```c
static inline s32 updateSceneEffect(SkyLayerRuntime *object, GameplayCamera *host, u16 mask, s32 below, f32 hostDepth, f32 limit);
```

Fades one effect object up or down by its mask, advances its phase and scroll and sets its depth from the host.

Parameters:

- `object`: Effect object to update.
- `host`: Camera the effect follows.
- `mask`: Active effect mask of the current floor.
- `below`: Nonzero when the host is below the effect height.
- `hostDepth`: Depth offset used when the host is below the effect height.
- `limit`: Floor height used by effects with flag 2.

Returns: 1 once the effect has faded out, otherwise 0.

### Sky_UpdateSceneEffects

```c
void Sky_UpdateSceneEffects(Scene *scene, GameplayCamera *host);
```

Spawns an effect object for every enabled effect bit that has none, updates the active ones and frees those that faded out.

Behavior:

- Each enabled sky effect gets its own effect object, active ones advance, and objects that faded away are given back.

Parameters:

- `scene`: Scene that owns the effect lists and the active effect mask.
- `host`: Camera whose floor polygon selects the enabled effects.

### Sky_DrawDepthSortedSceneEffects

```c
void Sky_DrawDepthSortedSceneEffects(Scene *scene, GameplayCamera *view);
```

Sets the display list state for sky effects, then draws the active effects sorted into a near and a far group around the view depth.

Behavior:

- Sky effects are drawn from the far group to the near group around the view, so nearer ones cover farther ones.

Parameters:

- `scene`: Scene that owns the active effect objects.
- `view`: Clip view giving the depth and the hidden flag.

### Sky_InitializeEffect

```c
void Sky_InitializeEffect(Effect *effect, s16 *definition, s16 mask, f32 scale, f32 offset0, f32 offset1, f32 offset2);
```

Initializes a sky layer record from its definition.

Behavior:

- MUST locate the texture named by the definition and MUST clear the scroll offsets, throttle and phase.

Parameters:

- `effect`: layer record to fill
- `definition`: layer definition; its first halfword is the texture id
- `mask`: effect mask bit of the layer
- `scale`: phase scale
- `offset0`: texture scale
- `offset1`: depth trim
- `offset2`: opacity

### Sky_UpdateRotor

```c
s32 Sky_UpdateRotor(Rotor *rotor, s32 mask, f32 fallback, s32 boosting, f32 boost, Host *host);
```

Advances one sky rotor.

Behavior:

- MUST raise the throttle while the mask bit is held and lower it otherwise, then advance phase and scroll offsets, wrapping the offsets. MUST set the depth from the base depth plus boost, host height or fallback.

Parameters:

- `rotor`: rotor to update
- `mask`: active effect mask
- `fallback`: depth added for descriptors with flag 2
- `boosting`: nonzero to add the boost while bob is not suppressed
- `boost`: depth added when boosting
- `host`: camera that hosts the rotor

Returns: 1 once an inactive rotor has no throttle, otherwise 0.

### Sky_AllocateEffectNode

```c
void *Sky_AllocateEffectNode(struct Scene *sceneOwner);
```

Takes the head of the scene's free effect list and appends it to the active list.

Behavior:

- The scene hands out a free effect slot and counts it as active.

Parameters:

- `sceneOwner`: Scene that owns the free and active lists.

Returns: The allocated node, or null when none is free.

### Sky_ReleaseEffectNode

```c
void Sky_ReleaseEffectNode(s32 sceneAddress, s32 effectNode);
```

Moves an effect node from the active list back to the front of the free list.

Behavior:

- An effect slot stops being active and is free for the next effect.

Parameters:

- `sceneAddress`: Address of the scene that owns the lists.
- `effectNode`: Effect node to release.

### Sky_SwapEntries

```c
void Sky_SwapEntries(int *leftEntry, int *rightEntry);
```

Swaps the two words pointed to by the entries.

Behavior:

- The two entries trade places, which a sort uses to reorder effects.

Parameters:

- `leftEntry`: First word.
- `rightEntry`: Second word.

### Sky_CompareRotorSpeedsDescending

```c
s32 Sky_CompareRotorSpeedsDescending(void **leftEntry, void **rightEntry);
```

Compares two effect entries by their depth for a descending sort.

Behavior:

- A sort that uses this puts the effect with the greatest sort value first.

Parameters:

- `leftEntry`: Pointer to the first entry pointer.
- `rightEntry`: Pointer to the second entry pointer.

Returns: -1 when the right value is lower than the left, otherwise 1.

### Sky_CompareRotorSpeeds

```c
int Sky_CompareRotorSpeeds(void *first, void *second);
```

Compares two rotor pointers by their depth for an ascending sort.

Behavior:

- A sort that uses this puts the rotor with the lowest depth first.

Parameters:

- `first`: Pointer to the first rotor pointer.
- `second`: Pointer to the second rotor pointer.

Returns: -1 when the first depth is lower, otherwise 1.

---

## Related

- Uses: [animation_frame](../../Include/Anim/animation_frame.md), [residentstate](../../Include/Common/residentstate.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [gregion](../Engine/gregion.md)
- Used By: none
- Related Blobs: none
