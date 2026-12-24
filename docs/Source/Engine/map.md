<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lists.md) | [Up](../../Home.md) | [Next](mattable.md)

# map

Source: `Include/Engine/map.h`, `Source/Engine/map.c`

## Data

### struct MapBlockAllocator

```c
struct MapBlockAllocator
```

View of a block allocator for matrices.

Behavior:

- Holds the entry array, the number of blocks per frame, the remaining blocks and the address of the next block.

## Functions

### Map_ResetFramePool

```c
void Map_ResetFramePool(void *batch);
```

Rewinds the block allocator for the current lighting buffer.

Behavior:

- Restores the remaining block count to the total and points the next block at the base plus the total times the lighting buffer index, 64 bytes per block.

Invariants:

- The base holds one run of total blocks per value of g_lightingBufferIndex.

Parameters:

- `batch`: Allocator words: base address, total blocks, remaining blocks, next block address.

### Map_ReserveEntries

```c
s32 Map_ReserveEntries(struct MapBlockAllocator *map, s32 entryCount);
```

Reserves consecutive 64-byte blocks from the block allocator.

Behavior:

- Returns 0 when fewer than entryCount blocks remain. Otherwise it returns the address of the next block, advances the next block address by entryCount blocks and lowers the remaining count by entryCount.

Parameters:

- `map`: Block allocator.
- `entryCount`: Number of blocks to reserve; positive.

Returns: Address of the first reserved block, or 0.

Note: Callers MUST check for 0; blocks are released only all at once by Map_ResetFramePool.

---

## Related

- Uses: [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [types](../../Include/types.md)
- Used By: [world](../../Include/Common/world.md), [Source/Engine/scene](scene.md)
- Related Blobs: none
