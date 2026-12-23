<!-- cakeunbake:generated, do not edit by hand -->

[Prev](playermatrix.md) | [Up](../../../Home.md) | [Next](../Enemies/turretai.md)

# spawnai

Source: `Source/Ai/Devices/spawnai.c`

## Data

None.

## Functions

### spawnTable0

```c
static __inline__ SpawnChoice *spawnTable0(void);
```

Returns the first spawn choice table, the ammo pickup choices.

Returns: Pointer to the first spawn choice.

### spawnTable1

```c
static __inline__ SpawnChoice *spawnTable1(void);
```

Returns the spawn choice table that starts at the second entry of the shared spawn choices.

Returns: Pointer to the table.

### spawnTable2

```c
static __inline__ SpawnChoice *spawnTable2(void);
```

Returns the health spawn choice table.

Returns: Pointer to the table.

### spawnTable3

```c
static __inline__ SpawnChoice *spawnTable3(void);
```

Returns the health spawn choice table used when visibility is enabled.

Returns: Pointer to the table.

### spawnTable4

```c
static __inline__ SpawnChoice *spawnTable4(void);
```

Returns the spawn choice table that starts at entry 9 of the shared spawn choices.

Returns: Pointer to the table.

### spawnTable5

```c
static __inline__ SpawnChoice *spawnTable5(void);
```

Returns the spawn choice table that starts at entry 13 of the shared spawn choices.

Returns: Pointer to the table.

### spawnTable6

```c
static __inline__ SpawnChoice *spawnTable6(void);
```

Returns the spawn choice table that starts at entry 14 of the shared spawn choices.

Returns: Pointer to the table.

### spawnBlocked

```c
static __inline__ s32 spawnBlocked(void);
```

Returns the id of the player who holds the flag.

Returns: The capture the flag carrier value, nonzero when a flag is carried.

### available

```c
static __inline__ s32 available(s32 id);
```

Reports whether a spawn id may be used, where id 2127 needs no existing kind 4 actor and no local active player.

Parameters:

- `id`: Spawn id to test.

Returns: 1 when the id is available, otherwise 0.

### availableChoice

```c
static __inline__ s32 availableChoice(s32 id);
```

Reports whether a spawn choice id may be used, where id 2127 needs no existing kind 4 actor and no local active player.

Parameters:

- `id`: Spawn choice id to test.

Returns: 1 when the choice is available, otherwise 0.

### copySpawnId

```c
static __inline__ s32 copySpawnId(s32 id);
```

Returns the spawn id unchanged.

Parameters:

- `id`: Spawn id.

Returns: The same id.

### spawn

```c
static __inline__ void spawn(SpawnDispatchObject *object, s32 id, CVector3 position, SpawnDispatchOwner *owner, void *world);
```

Spawns a model effect for an id at a position, mapping id 5000 to the stage preset reward and skipping a blocked flag spawn.

Parameters:

- `object`: Spawn dispatch object with the rotation.
- `id`: Spawn id.
- `position`: Spawn position.
- `owner`: Spawn dispatch owner whose remaining count is lowered.
- `world`: World passed to the spawn.

### spawnSelected

```c
static __inline__ void spawnSelected(SpawnDispatchObject *object, SpawnDispatchOwner *owner, s32 id, void *world, CVector3 position);
```

Spawns the selected model effect at a position, mapping id 5000 to the stage preset reward and skipping a blocked flag spawn.

Parameters:

- `object`: Spawn dispatch object with the rotation.
- `owner`: Spawn dispatch owner whose remaining count is lowered.
- `id`: Spawn id.
- `world`: World passed to the spawn.
- `position`: Spawn position.

### spawnParticles

```c
static __inline__ void spawnParticles(SpawnDispatchObject *object, SpawnDispatchOwner *owner, CVector3 position, CVector3 velocity, s32 type, s32 *entry, void *world);
```

Spawns a scene effect of the given type and lowers the owner's remaining count on success.

Parameters:

- `object`: Spawn dispatch object with the scale and rotation.
- `owner`: Spawn dispatch owner whose remaining count is lowered.
- `position`: Spawn position.
- `velocity`: Spawn velocity.
- `type`: Effect type.
- `entry`: Actor definition entry.
- `world`: World passed to the spawn.

### spawnGroup

```c
static __inline__ void spawnGroup(SpawnDispatchObject *object, SpawnDispatchOwner *owner, CVector3 position, s32 count);
```

Spawns a particle effect group and lowers the owner's remaining count by the number spawned.

Parameters:

- `object`: Spawn dispatch object with the rotation and motion.
- `owner`: Spawn dispatch owner whose remaining count is lowered.
- `position`: Spawn position.
- `count`: Number of particles in the group.

### SpawnAI_DispatchSpawnChoice

```c
void SpawnAI_DispatchSpawnChoice(SpawnDispatchObject *object, SpawnDispatchOwner *owner);
```

Spawns what the definition selects: a model, a particle effect, a particle group or a weighted pickup choice by ammo, health and flag tables.

Behavior:

- A spawner makes what its definition selects, which is a model, a particle effect, a particle group or a weapon pickup.

Parameters:

- `object`: Spawn dispatch object with the definition, position and world.
- `owner`: Spawn dispatch owner that tracks the spawned count.

### SpawnAI_InitializeActorDispatch

```c
void SpawnAI_InitializeActorDispatch(void *levelActor, void *actorMotionState);
```

Installs the spawn dispatch table and update entry and clears flag 0x2000 for type 1604 or definition flag 8.

Behavior:

- A spawner actor gets its spawn handlers, and some types start non solid.

Parameters:

- `levelActor`: Level actor whose flags are changed.
- `actorMotionState`: Motion state that receives the table and update.

### SpawnAI_InitializeActionDelay

```c
void SpawnAI_InitializeActionDelay(ActorTriggerDescriptorView *actor, Action *action);
```

Starts an eligible actor action with a random delay and the descriptor duration and requests state 0, clearing the pending flag when required.

Behavior:

- An eligible spawner waits a random time before acting and then acts for the duration of its descriptor.

Parameters:

- `actor`: Actor trigger view with the descriptor and flags.
- `action`: Action record that receives the delay, timer and duration.

### SpawnAI_InvokeActiveActorCallback

```c
void SpawnAI_InvokeActiveActorCallback(void *actor, ActorLinkCallbackEvent *callbackRecord);
```

Calls the holder's callback when the actor's world state bit is set.

Behavior:

- An actor that is on tells its holder, and an actor that is off stays silent.

Parameters:

- `actor`: Actor to test.
- `callbackRecord`: Callback event with the holder.

---

## Related

- Uses: [playerai_findtransientplayer](../../../Include/Ai/Player/playerai_findtransientplayer.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [world](../../../Include/Common/world.md), [types](../../../Include/types.md), [gregion](../../Engine/gregion.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
