<!-- cakeunbake:generated, do not edit by hand -->

[Prev](resource_sort.md) | [Up](../../Home.md) | [Next](scene.md)

# rumble

Source: `Include/Engine/rumble.h`, `Source/Engine/rumble.c`

## Data

### struct RumbleEffectNode

```c
struct RumbleEffectNode
```

One playing rumble effect.

Behavior:

- Holds the list links, the clip that names it, the effect position, radius and strength, the handles of its amplitude and lifetime curves, and the slot that points back at the node.

### struct RumbleNodePool

```c
struct RumbleNodePool
```

Pool of rumble effect nodes.

Behavior:

- Holds the free list, the active list and the base level that Rumble_InitPoolNodes initialises.

### struct RumbleSpatialEffectNode

```c
struct RumbleSpatialEffectNode
```

One spatial rumble effect.

Behavior:

- Holds the link to the next node, the clip, the position, radius and strength, the amplitude and lifetime curve states, and the owner slot.

## Functions

### distanceToNode

```c
static inline f32 distanceToNode(RumbleSpatialEffectNode *node, CVector3 from);
```

Measures the distance from a point to a rumble effect.

Parameters:

- `node`: Rumble effect with a position.
- `from`: Point to measure from.

Returns: The distance.

### Rumble_GetSpatialEffectLevel

```c
f32 Rumble_GetSpatialEffectLevel(RumbleNodePool *pool, CVector3 position);
```

Sums the rumble strength of a pool at a position.

Behavior:

- With interrupts disabled, it adds the base level and, for every active node, a linear distance falloff scaled by the node's strength and its two curves. The level is 0 during a transition or a cinema sequence, and the result is clamped to 0 through 1.

Parameters:

- `pool`: Rumble effect pool.
- `position`: Position to measure.

Returns: Rumble strength from 0 to 1.

### init

```c
static inline void init(RumbleEffectNode *node, Clip *key, CVector3 position, f32 radius, f32 strength, RumbleEffectNode **owner);
```

Fills a rumble effect node and starts its amplitude and lifetime curves.

Parameters:

- `node`: Node to fill.
- `key`: Clip that names both curves.
- `position`: World position.
- `radius`: Reach of the effect.
- `strength`: Strength of the effect.
- `owner`: Receives the node address, or null.

### active_list

```c
static inline IntrusiveList *active_list(RumbleNodePool *pool);
```

Returns the list of active nodes of a rumble pool.

Behavior:

- The active nodes of a pool are reached through this list.

Parameters:

- `pool`: Rumble node pool.

Returns: The active node list of the pool.

### Rumble_InitEffectNode

```c
void Rumble_InitEffectNode(RumbleEffectNode *effectNode, Clip *effectClip, CVector3 effectPosition, f32 valueStart, f32 valueEnd, void **ownerSlot);
```

Initialises a rumble effect node.

Behavior:

- Stores the clip, position, radius, strength and owner slot, writes the node into the owner slot when one is given, and binds the amplitude and lifetime curves to the records the clip names.

Parameters:

- `effectNode`: Rumble effect node.
- `effectClip`: Clip that names the amplitude and lifetime curves.
- `effectPosition`: Effect position.
- `valueStart`: Effect radius.
- `valueEnd`: Effect strength.
- `ownerSlot`: Slot that receives the node, or 0.

### Rumble_ClearEffectOwnerSlot

```c
void Rumble_ClearEffectOwnerSlot(char *object);
```

Clears the owner slot that points at a rumble effect node.

Behavior:

- Writes 0 to the slot the node's owner field points at, when the field is set.

Parameters:

- `object`: Rumble effect node.

### Rumble_SetEffectOwnerSlot

```c
void Rumble_SetEffectOwnerSlot(RumbleEffectNode *effectNode, int ownerSlotAddress);
```

Sets the owner slot of a rumble effect node.

Behavior:

- Stores the slot address in the node's owner field.

Parameters:

- `effectNode`: Rumble effect node.
- `ownerSlotAddress`: Address of the owner slot.

### Rumble_TestEffectHandleCompletion

```c
s32 Rumble_TestEffectHandleCompletion(RumbleEffectNode *effectNode);
```

Tells whether a rumble effect node has finished.

Behavior:

- Advances the amplitude curve and, when it has not ended, the lifetime curve.

Parameters:

- `effectNode`: Rumble effect node.

Returns: 1 when either curve reports done, otherwise 0.

### Rumble_EvaluateSpatialEffectNode

```c
f32 Rumble_EvaluateSpatialEffectNode(RumbleEffectNode *effectNode, u32 positionXBits, u32 positionYBits, u32 positionZBits);
```

Measures the strength of one rumble node at a position.

Behavior:

- The strength is full at the node's centre and falls off linearly to 0 at the node's radius, scaled by the node's strength and by the current samples of its amplitude and lifetime curves.

Parameters:

- `effectNode`: Rumble effect node.
- `positionXBits`: Bits of the x position as a float.
- `positionYBits`: Bits of the y position as a float.
- `positionZBits`: Bits of the z position as a float.

Returns: The strength at the position.

### Rumble_InitPoolNodes

```c
void Rumble_InitPoolNodes(RumbleNodePool *effectPool, void *nodeStorage, s32 nodeCount);
```

Builds a rumble effect pool from node storage.

Behavior:

- With interrupts disabled, it prepares the free and active lists, puts every node on the free list and sets the pool's base level to 0.

Parameters:

- `effectPool`: Rumble effect pool.
- `nodeStorage`: First node of the storage.
- `nodeCount`: Number of nodes.

### Rumble_AllocatePoolNode

```c
RumbleEffectNode *Rumble_AllocatePoolNode(RumbleNodePool *pool, Clip *key, CVector3 position, f32 radius, f32 strength, RumbleEffectNode **owner);
```

Starts a rumble effect from the pool's free list.

Behavior:

- With interrupts disabled, it takes the first free node, moves it to the active list and initialises it with the clip key, position, two values and owner slot, and binds its two curves to the records the clip names.

Parameters:

- `pool`: Rumble effect pool.
- `key`: Clip that names the amplitude and lifetime curves.
- `position`: Effect position.
- `radius`: Effect radius.
- `strength`: Effect strength.
- `owner`: Slot that receives the node, or 0.

Returns: The node, or 0 when none is free.

### Rumble_RecycleFinishedEffectNodes

```c
void Rumble_RecycleFinishedEffectNodes(void *pool);
```

Retires the effect nodes whose curves have ended.

Behavior:

- With interrupts disabled, it advances the amplitude and lifetime curves of each active node. A node with a curve that reports done clears its owner slot, leaves the active list and goes back to the free list.

Parameters:

- `pool`: Rumble effect pool.

### Rumble_FreeAllPoolNodes

```c
void Rumble_FreeAllPoolNodes(RumbleNodePool *effectPool);
```

Returns every active effect node of a pool to its free list.

Behavior:

- With interrupts disabled, it moves each node of the active list to the free list and resets the pool's base level to 0. The nodes' owner slots are not cleared.

Parameters:

- `effectPool`: Rumble effect pool.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [snapshot_actor](../../Include/Common/snapshot_actor.md), [vector](../../Include/Common/vector.md), [types](../../Include/types.md)
- Used By: [control](control.md)
- Related Blobs: none
