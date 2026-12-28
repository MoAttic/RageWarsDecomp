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

Takes a free scene effect for a new spawn and counts its owner's reference.

Behavior:

- Returns null while g_world.visibilityEnabled is 0 and three or more effects are used. Otherwise moves the first free node to the front of the used list, stores ref in it and increments ref.

Parameters:

- `scene`: Effect pool.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when none may be used.

### spawn_effect

```c
static inline SceneEffect *spawn_effect(struct CAnimPool *scene, s32 id, s32 variant, struct ActorDefinitionHeader *definition, struct Node75 *owner, CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

Spawns a scene effect from explicit values for the animation object path.

Behavior:

- Returns null when g_screenImageResourcesEnabled is 0, definition is null or the id cannot be resolved. A variant of -1 or 0 becomes the id's model id. Takes a pool node, initialises it as an actor and runs its type update.

Parameters:

- `scene`: Effect pool.
- `id`: Model index, or -1 to find it by the variant.
- `variant`: Model id.
- `definition`: Actor definition of the effect. Null spawns nothing.
- `owner`: Owner of the effect.
- `position`: World position.
- `scale`: Size of the effect.
- `direction`: Direction it faces.
- `color`: Color of the effect.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when it was not spawned.

### Animpool_SpawnAnimationObject

```c
SceneEffect *Animpool_SpawnAnimationObject(struct CAnimPool *scene, s32 variant, struct Node75 *owner,CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

Spawns the effect of an animation object variant.

Behavior:

- Resolves the variant's effect id and requests its pack directory entry and first record. Takes the actor definition from the record, scales the color vector by the record's packed float factor, and spawns the effect. Both requested resources are unlocked afterwards.

Parameters:

- `scene`: Animation pool.
- `variant`: Model variant of the animation object.
- `owner`: Owner of the effect.
- `position`: Spawn position.
- `scale`: Effect scale.
- `direction`: Effect direction.
- `color`: Color vector, scaled by the record's factor before use.
- `ref`: Counted reference attached to the effect, or 0.

Returns: The effect, or 0 when the variant or a resource is missing or the spawn fails.

### take_effect_animpool_spawndescribedsceneeffect

```c
static inline SceneEffect *take_effect_animpool_spawndescribedsceneeffect(struct CAnimPool *scene, s32 *ref);
```

Takes a free scene effect for a new spawn and counts its owner's reference.

Behavior:

- Returns null while g_world.visibilityEnabled is 0 and three or more effects are used. Otherwise moves the first free node to the front of the used list, stores ref in it and increments ref.

Parameters:

- `scene`: Effect pool.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when none may be used.

### spawn_effect_animpool_spawndescribedsceneeffect

```c
static inline SceneEffect *spawn_effect_animpool_spawndescribedsceneeffect(struct CAnimPool *scene, s32 id, s32 variant, struct ActorDefinitionHeader *definition, struct Node75 *owner,CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

Spawns a scene effect for a description record.

Behavior:

- Returns null when g_screenImageResourcesEnabled is 0, definition is null or the id cannot be resolved. A variant of -1 or 0 becomes the id's model id. Takes a pool node, initialises it as an actor and runs its type update.

Parameters:

- `scene`: Effect pool.
- `id`: Model index, or -1 to find it by the variant.
- `variant`: Model id.
- `definition`: Actor definition of the effect. Null spawns nothing.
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

- Spawns the effect as Animpool_SpawnSceneEffect does, taking the id, variant, definition, owner, position, scale, direction and color from the description and attaching no counted reference.

Parameters:

- `scene`: Animation pool.
- `desc`: Effect description record; only read.

Returns: The effect, or 0 when resources are off, the definition is null, the id is unresolved or no node is free.

### Animpool_ReleaseSceneEffect

```c
s32 Animpool_ReleaseSceneEffect(struct SceneEffect *node);
```

Pointer hazard: The ref pointer is not cleared; releasing a node twice corrupts both lists and the count.

Retires a spawned scene effect.

Behavior:

- Marks the effect inactive, decrements its counted reference when it has one, removes it from g_spawnedActorList (the used effects) and appends it to g_sceneEffectSpawnList (the free effects).

Parameters:

- `node`: Effect on the used list.

Returns: The new number of free effects.

### take_effect_animpool_spawnsceneeffect

```c
static inline SceneEffect *take_effect_animpool_spawnsceneeffect(struct CAnimPool *scene, s32 *ref);
```

Takes a free scene effect for a new spawn and counts its owner's reference.

Behavior:

- Returns null while g_world.visibilityEnabled is 0 and three or more effects are used. Otherwise moves the first free node to the front of the used list, stores ref in it and increments ref.

Parameters:

- `scene`: Effect pool.
- `ref`: Counter raised while the effect lives, or null.

Returns: The effect, or null when none may be used.

### overlaps

```c
static inline s32 overlaps(SceneEffect *effect, f32 *max);
```

Tests whether the bounds of an effect overlap a box.

Behavior:

- Returns 1 only when the bounds overlap the box strictly on all three axes. Changes nothing.

Parameters:

- `effect`: Effect whose actor bounds are read.
- `max`: Maximum corner of the box. The minimum corner lies in the three floats before it.

Returns: 1 when they overlap, otherwise 0.

### Animpool_SpawnSceneEffect

```c
SceneEffect *Animpool_SpawnSceneEffect(struct CAnimPool *scene, s32 id, s32 variant, struct ActorDefinitionHeader *definition, struct Node75 *owner,CVector3 position, f32 scale, CVector3 direction, CVector3 color, s32 *ref);
```

Spawns an effect in a scene.

Behavior:

- Returns 0 when screen image resources are off or the definition is null. A missing effect id is resolved from the variant, and a default variant from the id. It takes a node from the free list, always when visibility is on and otherwise while fewer than three effects are active, then initialises it as an actor with the given vectors and starts it.

Parameters:

- `scene`: Animation pool.
- `id`: Effect model index, or -1 to resolve it from the variant.
- `variant`: Model variant, or -1 or 0 to take the default of the id.
- `definition`: Actor definition of the effect, null spawns nothing.
- `owner`: Owner of the effect.
- `position`: Spawn position.
- `scale`: Effect scale.
- `direction`: Effect direction.
- `color`: Effect color vector.
- `ref`: Counted reference attached to the effect, or 0.

Returns: The effect, or 0.

### Animpool_UpdateSceneEffects

```c
void Animpool_UpdateSceneEffects(struct CAnimPool *scene, struct Shared_World *world);
```

Culls the active scene effects against the camera volume.

Behavior:

- An effect whose bounds overlap g_cameraVolumeBounds is registered in the scene lists, and drops and clears its counted reference once it is inactive. Any other effect is marked inactive, loses actor flag 0x200, releases its reference and moves from the used list to the free list.

Parameters:

- `scene`: Animation pool holding the used list.
- `world`: World that receives the registered effects.

Note: A culled effect keeps its ref pointer until the node is taken again.

### Animpool_AcquireSceneEffect

```c
void *Animpool_AcquireSceneEffect(struct CAnimPool *pool, s32 *referenceCount);
```

Takes a scene effect node from a pool without initialising it.

Behavior:

- Fails while visibility is off and three or more effects are in use. Otherwise it moves the first free effect to the front of the used list and attaches the counted reference, which it increments.

Parameters:

- `pool`: Animation pool.
- `referenceCount`: Counted reference to attach, or 0.

Returns: The effect, or 0 when none is available.

Note: The caller MUST initialise the node's actor before the next scene effect update.

### AnimPool_ReleasePooledEffect

```c
void AnimPool_ReleasePooledEffect(struct CAnimPool *animationPool, struct SceneEffect *effectNode);
```

Pointer hazard: The ref pointer is not cleared; releasing a node twice corrupts both lists and the count.

Returns a scene effect of an animation pool to its free list.

Behavior:

- Marks the effect inactive, drops its counted reference when it has one, and moves the effect from the used list to the free list.

Parameters:

- `animationPool`: Pool that owns the effect.
- `effectNode`: Effect on the pool's used list.

---

## Related

- Uses: [animation_pool](../../Include/Common/animation_pool.md), [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
