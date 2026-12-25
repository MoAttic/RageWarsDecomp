<!-- cakeunbake:generated, do not edit by hand -->

[Prev](response.md) | [Up](../../Home.md) | [Next](results_text.md)

# results

Source: `Include/Common/results.h`

## Data

### struct SceneEffect

```c
struct SceneEffect
```

No docblock yet.

Behavior:

- Pool entry that wraps a full level actor with previous and next list links and a counted owner reference.

### struct CAnimPool

```c
struct CAnimPool
```

No docblock yet.

Behavior:

- Pool of 32 SceneEffect actors with an intrusive free list and used list, as shared by the effect pool consumers.

### struct ResidentDataChunk

```c
struct ResidentDataChunk
```

No docblock yet.

Behavior:

- Resident resource chunk that begins with a width word and a count word and is followed by the byte payload.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [effect_slot_pool](effect_slot_pool.md), [level_actor](level_actor.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [world](world.md), [rangenode](../Render/rangenode.md), [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [spawnai](../../Source/Ai/Devices/spawnai.md), [Source/Engine/session](../../Source/Engine/session.md), [ovlgame](../../Source/ovlgame.md)
- Related Blobs: none
