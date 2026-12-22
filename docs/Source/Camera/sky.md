<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gsky.md) | [Up](../../Home.md) | [Next](../Data/common.md)

# sky

Source: `Source/Camera/sky.c`

## Data

None.

## Functions

### Sky_DrawClippedEffectFan

```c
void Sky_DrawClippedEffectFan(SkyLayerRuntimeView *object, ClipView *view);
```

No docblock yet.

### allocateSceneEffect

```c
static inline SkyLayerRuntimeView *allocateSceneEffect(Scene *scene);
```

No docblock yet.

### updateSceneEffect

```c
static inline s32 updateSceneEffect(SkyLayerRuntimeView *object, GameplayCamera *host, u16 mask, s32 below, f32 hostDepth, f32 limit);
```

No docblock yet.

### Sky_UpdateSceneEffects

```c
void Sky_UpdateSceneEffects(Scene *scene, GameplayCamera *host);
```

No docblock yet.

### Sky_DrawDepthSortedSceneEffects

```c
void Sky_DrawDepthSortedSceneEffects(Scene *scene, ClipView *view);
```

No docblock yet.

### Sky_InitializeEffect

```c
void Sky_InitializeEffect(Effect *effect, s16 *definition, s16 mask, f32 scale, f32 offset0, f32 offset1, f32 offset2);
```

No docblock yet.

### Sky_UpdateRotor

```c
s32 Sky_UpdateRotor(Rotor *rotor, s32 mask, f32 fallback, s32 boosting, f32 boost, Host *host);
```

No docblock yet.

### Sky_AllocateEffectNode

```c
void *Sky_AllocateEffectNode(struct Scene *sceneOwner);
```

No docblock yet.

### Sky_ReleaseEffectNode

```c
void Sky_ReleaseEffectNode(s32 sceneAddress, s32 effectNode);
```

No docblock yet.

### Sky_SwapEntries

```c
void Sky_SwapEntries(int *leftEntry, int *rightEntry);
```

Swap the two words pointed to by leftEntry and rightEntry.

### Sky_CompareRotorSpeedsDescending

```c
s32 Sky_CompareRotorSpeedsDescending(void **leftEntry, void **rightEntry);
```

No docblock yet.

### Sky_CompareRotorSpeeds

```c
int Sky_CompareRotorSpeeds(void *first, void *second);
```

Compares two rotor pointers by their speed, ordering ascending.

---

## Related

- Uses: [residentstate](../../Include/Common/residentstate.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [gregion](../Engine/gregion.md)
- Used By: none
- Related Blobs: none
