<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ResourceSort) | [Up](Home) | [Next](EngineScene)

# Rumble

Source: `Include/Engine/rumble.h`, `Source/Engine/rumble.c`

## Data

### struct RumbleEffectNode

```c
struct RumbleEffectNode
```

No docblock yet.

### struct RumbleNodePoolView

```c
struct RumbleNodePoolView
```

No docblock yet.

### struct RumbleSpatialPoolView

```c
struct RumbleSpatialPoolView
```

No docblock yet.

### struct RumbleSpatialEffectNode

```c
struct RumbleSpatialEffectNode
```

No docblock yet.

## Functions

### distanceToNode

```c
static inline f32 distanceToNode(RumbleSpatialEffectNode *node, CVector3 from);
```

No docblock yet.

### Rumble_GetSpatialEffectLevel

```c
f32 Rumble_GetSpatialEffectLevel(RumbleSpatialPoolView *pool, CVector3 position);
```

No docblock yet.

### init

```c
static inline void init(RumbleEffectNode *node, Clip *key, CVector3 position, f32 value0, f32 value1, RumbleEffectNode **owner);
```

No docblock yet.

### active_list

```c
static inline IntrusiveList *active_list(RumbleNodePoolView *pool);
```

No docblock yet.

### Rumble_InitEffectNode

```c
void Rumble_InitEffectNode(RumbleEffectNode *effectNode, Clip *effectClip, CVector3 effectPosition, f32 valueStart, f32 valueEnd, void **ownerSlot);
```

No docblock yet.

### Rumble_ClearEffectOwnerSlot

```c
void Rumble_ClearEffectOwnerSlot(char *object);
```

Clear the target word when the pointer field is populated.

### Rumble_SetEffectOwnerSlot

```c
void Rumble_SetEffectOwnerSlot(struct ActorFlagsWordView *effectNode, int ownerSlotAddress);
```

Store the supplied word.

### Rumble_TestEffectHandleCompletion

```c
s32 Rumble_TestEffectHandleCompletion(RumbleEffectNode *effectNode);
```

No docblock yet.

### Rumble_EvaluateSpatialEffectNode

```c
f32 Rumble_EvaluateSpatialEffectNode(RumbleEffectNode *effectNode, u32 positionXBits, u32 positionYBits, u32 positionZBits);
```

No docblock yet.

### Rumble_InitPoolNodes

```c
void Rumble_InitPoolNodes(RumbleNodePoolView *effectPool, void *nodeStorage, s32 nodeCount);
```

No docblock yet.

### Rumble_AllocatePoolNode

```c
RumbleEffectNode *Rumble_AllocatePoolNode(RumbleNodePoolView *pool, Clip *key, CVector3 position, f32 value0, f32 value1, RumbleEffectNode **owner);
```

No docblock yet.

### Rumble_RecycleFinishedEffectNodes

```c
void Rumble_RecycleFinishedEffectNodes(void *pool);
```

No docblock yet.

### Rumble_FreeAllPoolNodes

```c
void Rumble_FreeAllPoolNodes(RumbleNodePoolView *effectPool);
```

No docblock yet.

---

## Related

- Uses: [AiNavPatrolPatrol](AiNavPatrolPatrol), [RuntimeDeclarations](RuntimeDeclarations), [Sharedplayer](Sharedplayer), [SnapshotActor](SnapshotActor), [Types](Types), [Vector](Vector)
- Used By: [Control](Control)
- Related Blobs: none
