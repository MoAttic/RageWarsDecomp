<!-- cakeunbake:generated, do not edit by hand -->

[Prev](render_buffer_resources.md) | [Up](../../Home.md) | [Next](../Pakinterfacescreen/ovl1_j.md)

# scene_dispatchandrecyclequeuedtriggers

Source: `Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.h`

## Data

### struct Level

```c
struct Level
```

World record whose trigger tables are dispatched.

Behavior:

- Both record arrays MUST be walked by their matching counts.

### struct SceneFrameItemBank

```c
struct SceneFrameItemBank
```

Bank of frame item references.

Behavior:

- Indexes outside 0 to count minus 1 MUST resolve to null.

### struct Ent

```c
struct Ent
```

Actor definition record scaled after unpacking.

Behavior:

- Loading MUST scale the kind 1 and kind 11 dimensions exactly once. The two unnamed spans have no known reader.

### struct ParticleEffectRelocationFrame

```c
struct ParticleEffectRelocationFrame
```

Point set of a route whose frames carry item references.

Behavior:

- Loading MUST replace each item index with a bank pointer or null.

### struct PieceGroup

```c
struct PieceGroup
```

Group of particle effect pieces.

Behavior:

- Loading MUST relocate every piece up to the count.

### struct SceneTriggerQueueOwner

```c
struct SceneTriggerQueueOwner
```

World record that owns the trigger timer queues.

Behavior:

- A dispatched entry MUST move from the active to the free list.

## Functions

### Scene_DispatchAndRecycleQueuedTriggers

```c
void Scene_DispatchAndRecycleQueuedTriggers(struct SceneTriggerQueueOwner *owner);
```

Release every active entry of owner and move it onto the spare list.

Behavior:

- Every queued trigger of the owner is run, and its entries go back to the spare list for reuse.

---

## Related

- Uses: [actor_definition](../Common/actor_definition.md), [Include/Common/level](../Common/level.md), [note_state](../Common/note_state.md), [runtime_declarations](../Common/runtime_declarations.md), [trigger_and_float_value_operations](../Common/trigger_and_float_value_operations.md), [world](../Common/world.md), [types](../types.md)
- Used By: [Source/Engine/scene](../../Source/Engine/scene.md), [Source/Engine/session](../../Source/Engine/session.md), [Source/Menu/Items/character](../../Source/Menu/Items/character.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [prompt](../../Source/Menu/Pak/prompt.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md), [ovlgame](../../Source/ovlgame.md)
- Related Blobs: none
