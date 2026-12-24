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

Measures the straight-line distance from a point to a rumble effect.

Behavior:

- Returns the Euclidean length of the offset from the node position. No side effects.

Parameters:

- `node`: Rumble effect with a position.
- `from`: Point to measure from, in world units.

Returns: The distance in world units.

### Rumble_GetSpatialEffectLevel

```c
f32 Rumble_GetSpatialEffectLevel(RumbleNodePool *pool, CVector3 position);
```

Totals the rumble strength a pool produces at a world position.

Behavior:

- With interrupts disabled it starts from the pool's base level and adds, per active node, a linear distance falloff (full at the centre or for a zero radius) times the node strength and both curve samples. During a transition or an in-window cinema sequence the total is 0 instead.

Parameters:

- `pool`: Rumble effect pool.
- `position`: Position to measure.

Returns: Rumble strength clamped to 0 through 1.

### init

```c
static inline void init(RumbleEffectNode *node, Clip *key, CVector3 position, f32 radius, f32 strength, RumbleEffectNode **owner);
```

Fills a rumble effect node and starts its amplitude and lifetime curve players.

Behavior:

- Stores the clip, position, radius, strength and owner slot, writes the node address into the owner slot when one is given, and initializes both curve players from the records the clip names.

Parameters:

- `node`: Node to fill.
- `key`: Clip whose mode and frames fields index the amplitude and lifetime curve records.
- `position`: World position.
- `radius`: Reach of the effect in world units.
- `strength`: Strength multiplier of the effect.
- `owner`: Slot that receives the node address, or null.

### active_list

```c
static inline IntrusiveList *active_list(RumbleNodePool *pool);
```

Gets the list that holds the running effects of a rumble pool.

Behavior:

- Returns the address of the pool's active list. No side effects.

Parameters:

- `pool`: Rumble node pool.

Returns: The active node list of the pool.

### Rumble_InitEffectNode

```c
void Rumble_InitEffectNode(RumbleEffectNode *effectNode, Clip *effectClip, CVector3 effectPosition, f32 valueStart, f32 valueEnd, void **ownerSlot);
```

Sets up a rumble effect node with its placement, strength and curves.

Behavior:

- Stores the clip, position, radius, strength and owner slot, writes the node into the owner slot when one is given, and initializes the amplitude and lifetime curve players from the records the clip names.

Parameters:

- `effectNode`: Rumble effect node.
- `effectClip`: Clip whose mode and frames fields index the amplitude and lifetime curve records.
- `effectPosition`: Effect world position.
- `valueStart`: Effect radius in world units.
- `valueEnd`: Effect strength multiplier.
- `ownerSlot`: Slot that receives the node, or 0.

### Rumble_ClearEffectOwnerSlot

```c
void Rumble_ClearEffectOwnerSlot(char *object);
```

Nulls the external reference that tracks a rumble effect node.

Behavior:

- Writes 0 to the slot named by the node's owner field, when the field is set. The field itself is left unchanged.

Parameters:

- `object`: Rumble effect node.

### Rumble_SetEffectOwnerSlot

```c
void Rumble_SetEffectOwnerSlot(RumbleEffectNode *effectNode, int ownerSlotAddress);
```

Changes which external slot is cleared when a rumble effect node ends.

Behavior:

- Stores the slot address in the node's owner field. It does not write the slot itself.

Parameters:

- `effectNode`: Rumble effect node, MUST NOT be null.
- `ownerSlotAddress`: Address of the owner slot, or 0 to detach.

### Rumble_TestEffectHandleCompletion

```c
s32 Rumble_TestEffectHandleCompletion(RumbleEffectNode *effectNode);
```

Steps a rumble effect one frame and reports whether it has finished.

Behavior:

- Advances the amplitude curve player and, only when it has not ended, the lifetime curve player.

Parameters:

- `effectNode`: Rumble effect node.

Returns: 1 when either curve reports done, otherwise 0.

### Rumble_EvaluateSpatialEffectNode

```c
f32 Rumble_EvaluateSpatialEffectNode(RumbleEffectNode *effectNode, u32 positionXBits, u32 positionYBits, u32 positionZBits);
```

Measures the strength one rumble node produces at a position.

Behavior:

- Strength is full at the node centre or for a zero radius and falls linearly to 0 at the radius, scaled by the node strength and the current amplitude and lifetime curve samples. It is not clamped.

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

Builds a rumble effect pool over caller-provided node storage.

Behavior:

- With interrupts disabled, it initializes the free and active lists, appends every node to the free list and sets the pool's base level to 0.

Parameters:

- `effectPool`: Rumble effect pool.
- `nodeStorage`: Array of at least nodeCount RumbleEffectNode records that outlives the pool.
- `nodeCount`: Number of nodes.

### Rumble_AllocatePoolNode

```c
RumbleEffectNode *Rumble_AllocatePoolNode(RumbleNodePool *pool, Clip *key, CVector3 position, f32 radius, f32 strength, RumbleEffectNode **owner);
```

Starts a rumble effect using a node from the pool's free list.

Behavior:

- With interrupts disabled, it moves the first free node to the active list, fills it with the clip, position, radius, strength and owner slot, writes the node into the slot and starts its two curves. Does nothing when no node is free; the owner slot is then left untouched.

Parameters:

- `pool`: Rumble effect pool.
- `key`: Clip that names the amplitude and lifetime curves.
- `position`: Effect world position.
- `radius`: Effect radius in world units.
- `strength`: Effect strength multiplier.
- `owner`: Slot that receives the node, or 0.

Returns: The node, or 0 when none is free.

### Rumble_RecycleFinishedEffectNodes

```c
void Rumble_RecycleFinishedEffectNodes(void *pool);
```

Advances every running rumble effect one frame and retires the finished ones.

Behavior:

- With interrupts disabled, it advances each active node's amplitude curve and, if that has not ended, its lifetime curve. A finished node has its owner slot cleared and moves from the active to the free list.

Parameters:

- `pool`: Rumble effect pool (RumbleNodePool).

### Rumble_FreeAllPoolNodes

```c
void Rumble_FreeAllPoolNodes(RumbleNodePool *effectPool);
```

Pointer hazard: Owner slots are not cleared, so they keep pointing at nodes that are free for reuse.

Cancels every running rumble effect of a pool.

Behavior:

- With interrupts disabled, it moves each active node to the free list and resets the pool's base level to 0.

Parameters:

- `effectPool`: Rumble effect pool.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [snapshot_actor](../../Include/Common/snapshot_actor.md), [vector](../../Include/Common/vector.md), [types](../../Include/types.md)
- Used By: [control](control.md)
- Related Blobs: none
