<!-- cakeunbake:generated, do not edit by hand -->

[Prev](render_buffer_resources.md) | [Up](../../Home.md) | [Next](../Pakinterfacescreen/ovl1_j.md)

# scene_dispatchandrecyclequeuedtriggers

Source: `Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.h`

## Data

### struct Level

```c
struct Level
```

No docblock yet.

### struct SceneFrameItemBank

```c
struct SceneFrameItemBank
```

No docblock yet.

### struct Ent

```c
struct Ent
```

No docblock yet.

### struct ParticleEffectRelocationFrame

```c
struct ParticleEffectRelocationFrame
```

No docblock yet.

### struct PieceGroup

```c
struct PieceGroup
```

No docblock yet.

### struct SceneTriggerQueueOwner

```c
struct SceneTriggerQueueOwner
```

No docblock yet.

## Functions

### Scene_DispatchAndRecycleQueuedTriggers

```c
void Scene_DispatchAndRecycleQueuedTriggers(struct SceneTriggerQueueOwner *owner);
```

Release every active entry of owner and move it onto the spare list.

---

## Related

- Uses: [Include/Common/level](../Common/level.md), [note_state](../Common/note_state.md), [runtime_declarations](../Common/runtime_declarations.md), [trigger_and_float_value_operations](../Common/trigger_and_float_value_operations.md), [types](../types.md)
- Used By: [Source/Engine/scene](../../Source/Engine/scene.md), [Source/Engine/session](../../Source/Engine/session.md), [Source/Menu/Items/character](../../Source/Menu/Items/character.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [prompt](../../Source/Menu/Pak/prompt.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md), [ovlgame](../../Source/ovlgame.md)
- Related Blobs: none
