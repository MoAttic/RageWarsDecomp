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

Takes a free scene effect, moves it to the used list and counts its owner's reference. With the visibility mode off, at most three effects are in use.

Parameters:

- `scene`: Effect pool.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when none may be used.

### spawn_effect

```c
static inline SceneEffect *spawn_effect(struct CAnimPool *scene, s32 id, s32 variant, s32 count, s32 owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

Spawns a scene effect: resolves its model, takes a pool slot and starts its actor.

Parameters:

- `scene`: Effect pool.
- `id`: Model index, or -1 to find it by the variant.
- `variant`: Model id.
- `count`: Number of effects asked for. Zero spawns nothing.
- `owner`: Owner of the effect.
- `position`: World position.
- `scale`: Size of the effect.
- `direction`: Direction it faces.
- `color`: Color of the effect.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when it was not spawned.

### Animpool_SpawnAnimationObject

```c
SceneEffect *Animpool_SpawnAnimationObject(struct CAnimPool *scene, s32 variant, s32 owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

Spawns the effect of an animation object variant.

Behavior:

- Resolves the variant's effect id, loads its descriptor and first record, takes the effect count from the record, scales the color vector by the record's angle, and spawns the effect with the given owner, position, scale, direction and counted reference. Both loaded resources are unlocked afterwards.

Parameters:

- `scene`: Animation pool.
- `variant`: Model variant of the animation object.
- `owner`: Owner of the effect.
- `position`: Spawn position.
- `scale`: Effect scale.
- `direction`: Effect direction.
- `color`: Color vector, scaled by the record's angle.
- `ref`: Counted reference attached to the effect, or 0.

Returns: The effect, or 0 when the variant or a resource is missing.

### take_effect_animpool_spawndescribedsceneeffect

```c
static inline SceneEffect *take_effect_animpool_spawndescribedsceneeffect(struct CAnimPool *scene, s32 *ref);
```

Takes a free scene effect, moves it to the used list and counts its owner's reference. With the visibility mode off, at most three effects are in use.

Parameters:

- `scene`: Effect pool.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when none may be used.

### spawn_effect_animpool_spawndescribedsceneeffect

```c
static inline SceneEffect *spawn_effect_animpool_spawndescribedsceneeffect(struct CAnimPool *scene, s32 id, s32 variant, s32 count, s32 owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

Spawns a scene effect for a description: resolves its model, takes a pool slot and starts its actor.

Parameters:

- `scene`: Effect pool.
- `id`: Model index, or -1 to find it by the variant.
- `variant`: Model id.
- `count`: Number of effects asked for. Zero spawns nothing.
- `owner`: Owner of the effect.
- `position`: World position.
- `scale`: Size of the effect.
- `direction`: Direction it faces.
- `color`: Color of the effect.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when it was not spawned.

### Animpool_SpawnDescribedSceneEffect

```c
SceneEffect *Animpool_SpawnDescribedSceneEffect(struct CAnimPool *scene, EffectDesc *desc);
```

Spawns the effect a description record asks for.

Behavior:

- Spawns the effect as Animpool_SpawnSceneEffect does, taking the id, variant, count, owner, position, scale, direction and color from the description and attaching no counted reference.

Parameters:

- `scene`: Animation pool.
- `desc`: Effect description record.

Returns: The effect, or 0.

### Animpool_ReleaseSceneEffect

```c
s32 Animpool_ReleaseSceneEffect(struct SceneEffect *node);
```

Retires a spawned scene effect.

Behavior:

- Marks the effect inactive, drops its counted reference when it has one, removes it from the spawned actor list and appends it to the scene effect spawn list.

Parameters:

- `node`: Effect to retire.

Returns: Result of appending the effect to the spawn list.

### take_effect_animpool_spawnsceneeffect

```c
static inline SceneEffect *take_effect_animpool_spawnsceneeffect(struct CAnimPool *scene, s32 *ref);
```

Takes a free scene effect, moves it to the used list and counts its owner's reference. With the visibility mode off, at most three effects are in use.

Parameters:

- `scene`: Effect pool.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when none may be used.

### overlaps

```c
static inline s32 overlaps(SceneEffect *effect, f32 *max);
```

Tests whether the bounds of an effect overlap a box.

Parameters:

- `effect`: Effect whose actor bounds are read.
- `max`: Maximum corner of the box. The minimum corner lies in the three floats before it.

Returns: 1 when they overlap, otherwise 0.

### Animpool_SpawnSceneEffect

```c
SceneEffect *Animpool_SpawnSceneEffect(struct CAnimPool *scene, s32 id, s32 variant, s32 count, s32 owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

Spawns an effect in a scene.

Behavior:

- Returns 0 when screen image resources are off or the count is 0. A missing effect id is resolved from the variant, and a default variant from the id. It takes a node from the free list, always when visibility is on and otherwise while fewer than three effects are active, then initialises it as an actor with the given vectors and starts it.

Parameters:

- `scene`: Animation pool.
- `id`: Effect model index, or -1 to resolve it from the variant.
- `variant`: Model variant, or -1 or 0 to take the default of the id.
- `count`: Number of effect instances, 0 spawns nothing.
- `owner`: Owner of the effect.
- `position`: Spawn position.
- `scale`: Effect scale.
- `direction`: Effect direction.
- `color`: Effect color vector.
- `ref`: Counted reference attached to the effect, or 0.

Returns: The effect, or 0.

### Animpool_UpdateSceneEffects

```c
void Animpool_UpdateSceneEffects(struct CAnimPool *scene, s32 world);
```

Culls the active scene effects against the camera volume.

Behavior:

- An effect whose bounds overlap the camera volume is registered in the scene lists, and drops its counted reference once it is inactive. Any other effect is reset, releases its reference and moves from the used list to the free list.

Parameters:

- `scene`: Animation pool holding the used list.
- `world`: World that receives the registered effects.

### Animpool_AcquireSceneEffect

```c
void *Animpool_AcquireSceneEffect(s32 effectPool, s32 *referenceCount);
```

Takes a scene effect node from a pool without initialising it.

Behavior:

- Fails while visibility is off and three or more effects are in use. Otherwise it moves the first free effect to the used list and attaches the counted reference, which it increments.

Parameters:

- `effectPool`: Address of the animation pool.
- `referenceCount`: Counted reference to attach, or 0.

Returns: The effect, or 0 when none is available.

### AnimPool_ReleasePooledEffect

```c
void AnimPool_ReleasePooledEffect(struct CAnimPool *animationPool, struct SceneEffect *effectNode);
```

Returns a scene effect of an animation pool to its free list.

Behavior:

- Marks the effect inactive, drops its counted reference when it has one, and moves the effect from the used list to the free list.

Parameters:

- `animationPool`: Pool that owns the effect.
- `effectNode`: Effect to release.

---

## Related

- Uses: [animation_pool](../../Include/Common/animation_pool.md), [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
