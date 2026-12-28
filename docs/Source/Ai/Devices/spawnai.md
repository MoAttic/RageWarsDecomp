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

Returns the ammo pickup choice table.

Behavior:

- Returns `g_spawnChoices`, the table filtered by ammo capacity when `g_gameSettings.local` is 0.

Returns: Pointer to the first entry of a table ended by id -1.

### spawnTable1

```c
static __inline__ SpawnChoice *spawnTable1(void);
```

Returns the unfiltered table for definition flag 0x20 when `g_gameSettings.local` is nonzero.

Behavior:

- Returns `g_spawnChoices + 1`.

Returns: Pointer into the shared spawn choices.

### spawnTable2

```c
static __inline__ SpawnChoice *spawnTable2(void);
```

Returns the default health pickup choice table.

Behavior:

- Returns `g_spawnHealthChoices`.

Returns: Pointer to the table.

### spawnTable3

```c
static __inline__ SpawnChoice *spawnTable3(void);
```

Returns the health pickup choice table used when `g_world.visibilityEnabled` is nonzero.

Behavior:

- Returns `g_spawnHealthChoicesVisible`.

Returns: Pointer to the table.

### spawnTable4

```c
static __inline__ SpawnChoice *spawnTable4(void);
```

Returns the unfiltered table for definition flag 0x40 when `g_gameSettings.local` is nonzero.

Behavior:

- Returns `g_spawnChoices + 9`.

Returns: Pointer into the shared spawn choices.

### spawnTable5

```c
static __inline__ SpawnChoice *spawnTable5(void);
```

Returns the table for definition flag 0x80 when `g_gameSettings.local` is 0.

Behavior:

- Returns `g_spawnChoices + 13`.

Returns: Pointer into the shared spawn choices.

### spawnTable6

```c
static __inline__ SpawnChoice *spawnTable6(void);
```

Returns the availability-filtered table for definition flag 0x80 when `g_gameSettings.local` is nonzero.

Behavior:

- Returns `g_spawnChoices + 14`.

Returns: Pointer into the shared spawn choices.

### spawnBlocked

```c
static __inline__ s32 spawnBlocked(void);
```

Returns the flag carrier value that blocks spawning another flag.

Behavior:

- Reads `g_gameSettings.counters.m_CTFPlayerWithFlag`.

Returns: Nonzero while a player carries the flag, otherwise 0.

### available

```c
static __inline__ s32 available(s32 id);
```

Gates the spawning of id 2127; every other id is always allowed.

Behavior:

- For 2127, refuses when any actor in `g_spawnedActorList` has definition kind 4, or when any human player holds ammo in slot 5.

Parameters:

- `id`: Spawn id to test.

Returns: 1 when the spawn is allowed, otherwise 0.

### availableChoice

```c
static __inline__ s32 availableChoice(s32 id);
```

Applies the id 2127 spawn restriction to a weighted choice entry.

Behavior:

- For 2127, refuses when any actor in `g_spawnedActorList` has definition kind 4, or when any human player holds ammo in slot 5. Other ids pass.

Parameters:

- `id`: Choice id to test.

Returns: 1 when the choice is allowed, otherwise 0.

### copySpawnId

```c
static __inline__ s32 copySpawnId(s32 id);
```

Identity copy of a spawn id.

Behavior:

- Returns `id` on both sides of a sign test; it has no other effect.

Parameters:

- `id`: Spawn id.

Returns: `id` unchanged.

### spawn

```c
static __inline__ void spawn(LevelActor *object, s32 id, CVector3 position, SpawnDispatchOwner *owner, struct Node75 *world);
```

Spawns one model effect for a spawner and charges it against the spawner's budget.

Behavior:

- Skips id 3031 while CTF is on and a player carries the flag. In controller mode 1, id 5000 becomes `g_currentStagePreset->recorded + 5000`, and nothing spawns if that is 5000. On a successful SetN64_SpawnModelEffect (with `owner->motion.animation` as the live counter) it zeroes the effect's state, decrements `owner->motion.remainingCount` and spawns effect group 285 on it.

Parameters:

- `object`: Spawning actor, which supplies the rotation.
- `id`: Model id.
- `position`: Spawn position.
- `owner`: The spawner's state record.
- `world`: Ground polygon that owns the effect.

### spawnSelected

```c
static __inline__ void spawnSelected(LevelActor *object, SpawnDispatchOwner *owner, s32 id, struct Node75 *world, CVector3 position);
```

Spawns the pickup chosen by the weighted draw and charges it against the spawner's budget.

Behavior:

- Skips id 3031 while CTF is on and a player carries the flag. In controller mode 1, id 5000 becomes `g_currentStagePreset->recorded + 5000`, and nothing spawns if that is 5000. On a successful spawn it zeroes the effect's state, decrements `owner->motion.remainingCount` and spawns effect group 285 on it.

Parameters:

- `object`: Spawning actor, which supplies the rotation.
- `owner`: The spawner's state record.
- `id`: Chosen model id.
- `world`: Ground polygon that owns the effect.
- `position`: Spawn position.

### spawnParticles

```c
static __inline__ void spawnParticles(LevelActor *object, SpawnDispatchOwner *owner, CVector3 position, CVector3 velocity, s32 type, s32 *entry, struct Node75 *world);
```

Spawns one scene effect for a spawner and charges it against the spawner's budget.

Behavior:

- Calls Animpool_SpawnSceneEffect with the object's scale and rotation and `owner->motion.animation` as the live counter; decrements `owner->motion.remainingCount` when an effect results.

Parameters:

- `object`: Spawning actor.
- `owner`: The spawner's state record.
- `position`: Spawn position.
- `velocity`: Passed as the effect's color vector.
- `type`: Effect model id.
- `entry`: Actor definition pointer, passed as the count argument.
- `world`: Passed as the effect owner word.

### spawnGroup

```c
static __inline__ void spawnGroup(LevelActor *object, SpawnDispatchOwner *owner, CVector3 position, s32 count);
```

Spawns a particle group for a spawner and charges each particle against the spawner's budget.

Behavior:

- Calls Particle_SpawnEffectGroup with the object as source and owner and `owner->motion.animation` as the live counter, then subtracts the returned number from `owner->motion.remainingCount`.

Parameters:

- `object`: Spawning actor.
- `owner`: The spawner's state record.
- `position`: Spawn position.
- `count`: Effect group id, passed as the `kind` argument.

### SpawnAI_DispatchSpawnChoice

```c
void SpawnAI_DispatchSpawnChoice(LevelActor *object, SpawnDispatchOwner *owner);
```

Pointer hazard: `Lists_ChooseWeightedEntry` takes a modulus by the table's total weight without a zero check.

Spawns what a spawner's definition selects: a model, a scene effect, a particle group or a weighted pickup.

Behavior:

- Raises the spawn height to the floor when the actor stands in a region. Kind 0 reads the definition named by `selector`: type 8 spawns its model if id 2127 rules allow; types 1 to 7, 9 and 10 spawn a scene effect. Kind 1 spawns a particle group. Kind 2 draws up to three candidates for definition flags 0x20, 0x40 and 0x80: from fixed tables when `g_gameSettings.local` is nonzero, else filtered by the first player's ammo room and health below 25600. It then draws one with equal weight and spawns it. It does nothing with no candidate, no player, or another kind.

Parameters:

- `object`: Spawner actor.
- `owner`: The spawner's state record.

### SpawnAI_InitializeActorDispatch

```c
void SpawnAI_InitializeActorDispatch(void *levelActor, void *actorMotionState);
```

Installs the handlers of a spawner actor.

Behavior:

- Stores the spawn state table and update entry, and clears actor flag 0x2000 when the actor type is 1604 or definition flag 8 is set.

Parameters:

- `levelActor`: Actor being initialized.
- `actorMotionState`: The actor's state record.

### SpawnAI_InitializeActionDelay

```c
void SpawnAI_InitializeActionDelay(LevelActor *actor, Action *action);
```

Arms a spawner with its first random delay and its spawn budget.

Behavior:

- When definition flag 0x10 is set and `g_gameSettings.local` is 0 or `maxPlayers` is not 1, only clears actor flag 0x100. Otherwise sets the delay to a random value between `k_spawnActionMinimumDelay` and `k_spawnActionMaximumDelay`, zeroes the live count (`ai.modeTime`), sets the remaining spawn count (`finiteTotal`) from the definition, clears actor flag 0x2000 for type 1604 or definition flag 8, and requests state 0.

Parameters:

- `actor`: Spawner actor.
- `action`: The actor's state record.

Note: The final clear of flag 0x100 after the state request cannot be reached with unchanged settings, because every flag 0x10 spawner that gets that far has `maxPlayers` equal to 1.

### SpawnAI_InvokeActiveActorCallback

```c
void SpawnAI_InvokeActiveActorCallback(void *actor, ActorLinkCallbackEvent *callbackRecord);
```

Runs the current state's update callback only while the actor's state bit is set.

Behavior:

- When the bit is set, calls `holder->hooks.update(actor, callbackRecord)` if both pointers are set.

Parameters:

- `actor`: Spawner actor.
- `callbackRecord`: The actor's state record; `holder` is its current state entry.

---

## Related

- Uses: [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [Include/Common/results](../../../Include/Common/results.md), [session_state](../../../Include/Common/session_state.md), [world](../../../Include/Common/world.md), [types](../../../Include/types.md), [gregion](../../Engine/gregion.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
