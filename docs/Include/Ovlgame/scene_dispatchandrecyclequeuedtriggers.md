<!-- cakeunbake:generated, do not edit by hand -->

[Prev](render_buffer_resources.md) | [Up](../../Home.md) | [Next](../Pakinterfacescreen/ovl1_j.md)

# scene_dispatchandrecyclequeuedtriggers

Source: `Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.h`

## Data

### struct Level

```c
struct Level
```

Level fields used to dispatch triggers.

Behavior:

- Trigger dispatch reads the two item counts and item tables through this layout.

### struct SceneFrameItemBank

```c
struct SceneFrameItemBank
```

Bank of frame items.

Behavior:

- Scene loading reads the count and the item references of the bank through this layout.

### struct Ent

```c
struct Ent
```

Definition entry with scaled values.

Behavior:

- Scene loading scales the value fields of kind 1 and kind 11 entries through this layout.

### struct ParticleEffectRelocationFrame

```c
struct ParticleEffectRelocationFrame
```

Frame of the particle effect relocation.

Behavior:

- Scene loading walks the slots of the frame through this layout.

### struct PieceGroup

```c
struct PieceGroup
```

Group of particle effect pieces.

Behavior:

- Scene loading walks the pieces of the group through this layout.

### struct SceneTriggerQueueOwner

```c
struct SceneTriggerQueueOwner
```

Owner of the queued triggers.

Behavior:

- Trigger code reads the model bank, the frame resources and the active and spare queues through this layout.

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
