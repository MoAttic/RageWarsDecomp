<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Enemies/turretai.md) | [Up](../../../Home.md) | [Next](attack.md)

# actor

Source: `Source/Ai/Nav/actor.c`

## Data

### struct ActorSpawnCallbacks

```c
struct ActorSpawnCallbacks
```

No docblock yet.

## Functions

### Actor_ApplyActorDefinition

```c
void Actor_ApplyActorDefinition(Dest *actor, void *def, CVector3 position, LevelActor *source);
```

No docblock yet.

### Actor_InitSpawnedActor

```c
void Actor_InitSpawnedActor(LevelActor *source, Dest *actor, ActorSpawnCallbacks *callbacks);
```

No docblock yet.

### Actor_ApplySupportingPlatformMotion

```c
void Actor_ApplySupportingPlatformMotion(LevelActor *player, void *motionContext);
```

No docblock yet.

### Actor_UpdateActorStateAnimation

```c
void Actor_UpdateActorStateAnimation(Source110 *src, Dest *dst);
```

No docblock yet.

### Actor_RequestActorState

```c
s32 Actor_RequestActorState(void *actor, void *stateController, s32 action);
```

No docblock yet.

---

## Related

- Uses: [source](../../../Include/Ai/source.md), [defs](../../Engine/defs.md), [gregion](../../Engine/gregion.md)
- Used By: none
- Related Blobs: none
