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

Seeds an actor record from its definition: clears its handles, copies the definition bytes into the source actor and sets the health scaled by the scene mask.

Behavior:

- A new actor takes its look and values from its definition and starts without any handles.

Parameters:

- `actor`: Actor record whose handles, health and levels are set.
- `def`: Actor definition, null for defaults.
- `position`: Spawn position, unused.
- `source`: Level actor that receives the render pass, team and spawn byte.

### Actor_InitSpawnedActor

```c
void Actor_InitSpawnedActor(LevelActor *source, Dest *actor, ActorSpawnCallbacks *callbacks);
```

Builds an actor record from its source level actor: clears it, applies the definition, installs the behaviour tables and seeds positions, scales and indices.

Behavior:

- A spawned actor is built from its level entry, clean and ready with its definition and handlers.

Parameters:

- `source`: Level actor the record is built from.
- `actor`: Actor record to initialize.
- `callbacks`: Optional callbacks, its spawn hook runs after the record is built.

### Actor_ApplySupportingPlatformMotion

```c
void Actor_ApplySupportingPlatformMotion(LevelActor *player, void *motionContext);
```

Moves an actor with the platform it stands on by rotating its offset around the platform and applying the move with collision.

Behavior:

- An actor standing on a moving platform is carried along with it, turning around the platform when it turns.

Parameters:

- `player`: Level actor standing on the platform.
- `motionContext`: Motion context, unused.

### Actor_UpdateActorStateAnimation

```c
void Actor_UpdateActorStateAnimation(Source110 *src, Dest *dst);
```

Advances an actor's state entry: runs the state callback on a change, picks the animation, scales the frame time and counts finished cycles.

Behavior:

- An actor's state change runs its start routine and picks the animation, and the animation speed follows the frame time.

Parameters:

- `src`: Source actor whose animation state is read and set.
- `dst`: Actor state record with the current entry and counters.

### Actor_RequestActorState

```c
s32 Actor_RequestActorState(void *actor, void *stateController, s32 action);
```

Switches an actor to a state by looking up its entry in the state tables and running the entry's enter callback.

Behavior:

- An actor enters the requested state through its tables and runs that state's start routine.

Parameters:

- `actor`: Source actor whose flags and velocity are updated.
- `stateController`: Actor state record that stores the state and entry.
- `action`: State id to switch to.

Returns: 1 when the state is now set, otherwise 0 when no entry matches.

---

## Related

- Uses: [source](../../../Include/Ai/source.md), [defs](../../Engine/defs.md), [gregion](../../Engine/gregion.md)
- Used By: none
- Related Blobs: none
