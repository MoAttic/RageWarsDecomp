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

Loads an actor record's health and damage related levels from its definition.

Behavior:

- Sets handle and channel to -1, pending to 0, copies the send, first and second bytes to the source's renderPass, team and spawnSecond, takes health by definition kind 1, 4 or 7 (with sceneMask 8 and 32 adjustments for kinds 1 and 4), and stores health and maxHealth shifted left 8.

Parameters:

- `actor`: Actor record to fill.
- `def`: Actor definition; null keeps the defaults from g_actorDefaultLevelPair.
- `position`: Unused.
- `source`: Level actor that receives the three definition bytes.

### Actor_InitSpawnedActor

```c
void Actor_InitSpawnedActor(LevelActor *source, Dest *actor, ActorSpawnCallbacks *callbacks);
```

Pointer hazard: source->definition is dereferenced without a null check.

Builds a fresh actor record for a level actor that is spawning.

Behavior:

- Zeroes the record except animation, applies the definition, installs ACTOR_TABLE_A and ACTOR_TABLE_B, seeds positions, heights, surface, scales and -1 indices, runs onSpawn, and sets count to 1 when source flag 0x8000000 is set. A definition gate bit 4 snaps positionB0.y to the surface.

Parameters:

- `source`: Level actor the record is built from.
- `actor`: Record to initialize.
- `callbacks`: Optional table; may be null, as may its onSpawn.

### Actor_ApplySupportingPlatformMotion

```c
void Actor_ApplySupportingPlatformMotion(LevelActor *player, void *motionContext);
```

Carries an actor along with the moving and turning object it stands on.

Behavior:

- For a supporting object of definition kind 2, adds its displacement (skipping non upward motion under motionState 0x1000), rotates the actor about it, adds to yaw, moves with collision while position1 is zeroed, and calls Triggered_PathMotionNoOp when the object's first byte is 1.

Parameters:

- `player`: Level actor to carry.
- `motionContext`: Unused.

### Actor_UpdateActorStateAnimation

```c
void Actor_UpdateActorStateAnimation(Source110 *src, Dest *dst);
```

Keeps an actor's animation in step with its state entry and counts completed cycles.

Behavior:

- On a state change applies the entry's scale and flags and resolves its animation callback. Otherwise advances count and flag bit 0. Multiplies the global g_frameElapsedTime by the entry scale and requests the animation. Does nothing without an entry.

Parameters:

- `src`: Animated instance to read and drive.
- `dst`: Actor state record with the entry and counters.

Note: The scaled g_frameElapsedTime is not restored here.

### Actor_RequestActorState

```c
s32 Actor_RequestActorState(void *actor, void *stateController, s32 action);
```

Moves an actor into a new state from its state tables.

Behavior:

- Ignored in world mode 2 (mode 4 sets flag 0x100). Marks the change; for a new state resets stateTimer, finds the entry, clears animation bits, counters and looping sound, runs its enter callback and zeroes velocity for entry flag 4.

Parameters:

- `actor`: Animated instance of the actor.
- `stateController`: Actor state record.
- `action`: State id to enter.

Returns: 1 when the record ends in that state (or world mode is 2), 0 when no entry matches or enter changed it.

Note: When no entry matches, state already holds action while entry keeps the previous one.

---

## Related

- Uses: [gregion](../../Engine/gregion.md)
- Used By: none
- Related Blobs: none
