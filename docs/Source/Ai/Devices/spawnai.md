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

No docblock yet.

### spawnTable1

```c
static __inline__ SpawnChoice *spawnTable1(void);
```

No docblock yet.

### spawnTable2

```c
static __inline__ SpawnChoice *spawnTable2(void);
```

No docblock yet.

### spawnTable3

```c
static __inline__ SpawnChoice *spawnTable3(void);
```

No docblock yet.

### spawnTable4

```c
static __inline__ SpawnChoice *spawnTable4(void);
```

No docblock yet.

### spawnTable5

```c
static __inline__ SpawnChoice *spawnTable5(void);
```

No docblock yet.

### spawnTable6

```c
static __inline__ SpawnChoice *spawnTable6(void);
```

No docblock yet.

### spawnBlocked

```c
static __inline__ s32 spawnBlocked(void);
```

No docblock yet.

### available

```c
static __inline__ s32 available(s32 id);
```

No docblock yet.

### availableChoice

```c
static __inline__ s32 availableChoice(s32 id);
```

No docblock yet.

### copySpawnId

```c
static __inline__ s32 copySpawnId(s32 id);
```

No docblock yet.

### spawn

```c
static __inline__ void spawn(SpawnDispatchObject *object, s32 id, CVector3 position, SpawnDispatchOwner *owner, void *world);
```

No docblock yet.

### spawnSelected

```c
static __inline__ void spawnSelected(SpawnDispatchObject *object, SpawnDispatchOwner *owner, s32 id, void *world, CVector3 position);
```

No docblock yet.

### spawnParticles

```c
static __inline__ void spawnParticles(SpawnDispatchObject *object, SpawnDispatchOwner *owner, CVector3 position, CVector3 velocity, s32 type, s32 *entry, void *world);
```

No docblock yet.

### spawnGroup

```c
static __inline__ void spawnGroup(SpawnDispatchObject *object, SpawnDispatchOwner *owner, CVector3 position, s32 count);
```

No docblock yet.

### SpawnAI_DispatchSpawnChoice

```c
void SpawnAI_DispatchSpawnChoice(SpawnDispatchObject *object, SpawnDispatchOwner *owner);
```

No docblock yet.

### SpawnAI_InitializeActorDispatch

```c
void SpawnAI_InitializeActorDispatch(void *levelActor, void *actorMotionState);
```

No docblock yet.

### SpawnAI_InitializeActionDelay

```c
void SpawnAI_InitializeActionDelay(ActorTriggerDescriptorView *actor, Action *action);
```

No docblock yet.

### SpawnAI_InvokeActiveActorCallback

```c
void SpawnAI_InvokeActiveActorCallback(void *actor, ActorLinkCallbackEvent *callbackRecord);
```

No docblock yet.

---

## Related

- Uses: [playerai_findtransientplayer](../../../Include/Ai/Player/playerai_findtransientplayer.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [gregion](../../Engine/gregion.md), [lists](../../Engine/lists.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
