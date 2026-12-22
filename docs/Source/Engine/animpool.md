<!-- cakeunbake:generated, do not edit by hand -->

[Prev](actor_state_bits.md) | [Up](../../Home.md) | [Next](bit_reader.md)

# animpool

Source: `Source/Engine/animpool.c`

## Data

None.

## Functions

### take_effect

```c
static inline SceneEffect *take_effect(struct CAnimPool *scene, s32 *ref);
```

No docblock yet.

### spawn_effect

```c
static inline SceneEffect *spawn_effect(struct CAnimPool *scene, s32 id, s32 variant, s32 count, s32 owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

No docblock yet.

### Animpool_SpawnAnimationObject

```c
SceneEffect *Animpool_SpawnAnimationObject(struct CAnimPool *scene, s32 variant, s32 owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

No docblock yet.

### take_effect_animpool_spawndescribedsceneeffect

```c
static inline SceneEffect *take_effect_animpool_spawndescribedsceneeffect(struct CAnimPool *scene, s32 *ref);
```

No docblock yet.

### spawn_effect_animpool_spawndescribedsceneeffect

```c
static inline SceneEffect *spawn_effect_animpool_spawndescribedsceneeffect(struct CAnimPool *scene, s32 id, s32 variant, s32 count, s32 owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

No docblock yet.

### Animpool_SpawnDescribedSceneEffect

```c
SceneEffect *Animpool_SpawnDescribedSceneEffect(struct CAnimPool *scene, EffectDesc *desc);
```

No docblock yet.

### Animpool_ReleaseSceneEffect

```c
s32 Animpool_ReleaseSceneEffect(struct SceneEffect *node);
```

No docblock yet.

### take_effect_animpool_spawnsceneeffect

```c
static inline SceneEffect *take_effect_animpool_spawnsceneeffect(struct CAnimPool *scene, s32 *ref);
```

No docblock yet.

### overlaps

```c
static inline s32 overlaps(SceneEffect *effect, f32 *max);
```

No docblock yet.

### Animpool_SpawnSceneEffect

```c
SceneEffect *Animpool_SpawnSceneEffect(struct CAnimPool *scene, s32 id, s32 variant, s32 count, s32 owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

No docblock yet.

### Animpool_UpdateSceneEffects

```c
void Animpool_UpdateSceneEffects(struct CAnimPool *scene, s32 world);
```

No docblock yet.

### Animpool_AcquireSceneEffect

```c
void *Animpool_AcquireSceneEffect(s32 effectPool, s32 *referenceCount);
```

No docblock yet.

### AnimPool_ReleasePooledEffect

```c
void AnimPool_ReleasePooledEffect(struct CAnimPool *animationPool, struct SceneEffect *effectNode);
```

No docblock yet.

---

## Related

- Uses: [animation_pool](../../Include/Common/animation_pool.md), [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
