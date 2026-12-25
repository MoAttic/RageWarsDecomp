<!-- cakeunbake:generated, do not edit by hand -->

[Prev](animation.md) | [Up](../../Home.md) | [Next](animationtriggerdefinition.md)

# animation_pool

Source: `Include/Common/animation_pool.h`

## Data

### struct EffectDesc

```c
struct EffectDesc
```

Description of a scene effect to spawn, laid out as a level actor.

Behavior:

- A spawn reads the model index from kind, the model id from type, the definition, the owner from region, position0, the heading from yaw, the offset from position1 and the extent from scale.

### struct CROMObjectInfo

```c
struct CROMObjectInfo
```

Object information record of an animation object.

Behavior:

- Spawning from the animation pool takes the definition index from variation and the packed size factor from unitScale.

### struct Six

```c
struct Six
```

No docblock yet.

Behavior:

- Record of six consecutive 32 bit integers.

### struct ResourceEntry

```c
struct ResourceEntry
```

No docblock yet.

Behavior:

- Resource table entry holding a span value and an element count as 16 bit fields.

### struct AnimationBlendEntry

```c
struct AnimationBlendEntry
```

Blend parameters of a transition into an animation.

Behavior:

- A nonzero frame count starts a blend that eases between the start and end values.

## Functions

None.

---

## Related

- Uses: [level_actor](level_actor.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [world](world.md), [types](../types.md)
- Used By: [rangenode](../Render/rangenode.md), [GAState](../../Source/Engine/Anim/GAState.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [animpool](../../Source/Engine/animpool.md), [contpad](../../Source/Engine/contpad.md)
- Related Blobs: none
