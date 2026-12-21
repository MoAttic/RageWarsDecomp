<!-- cakeunbake:generated, do not edit by hand -->

[Prev](OvlgameScene) | [Up](Home) | [Next](Ovl1J)

# SceneDispatchandrecyclequeuedtriggers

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

- Uses: [CommonLevel](CommonLevel), [NoteState](NoteState), [RuntimeDeclarations](RuntimeDeclarations), [TriggerAndFloatValueOperations](TriggerAndFloatValueOperations), [Types](Types)
- Used By: [EngineScene](EngineScene), [OvlgameScene](OvlgameScene)
- Related Blobs: none
