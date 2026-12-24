<!-- cakeunbake:generated, do not edit by hand -->

[Prev](group.md) | [Up](../../Home.md) | [Next](hud_effects.md)

# heap_arena

Source: `Include/Common/heap_arena.h`

## Data

### struct CacheEvictionEntry

```c
struct CacheEvictionEntry
```

A cache node as the eviction search reads it.

Behavior:

- A node with none of flags 0x702 that was unused for five frames MAY be evicted.

### struct HeapArenaBlock

```c
struct HeapArenaBlock
```

Block header in a heap arena.

Behavior:

- Precedes each allocation; it holds the free list links, the address order links and the two sizes.

### struct HeapArenaBlockList

```c
struct HeapArenaBlockList
```

A heap record as the free and query calls see it.

Behavior:

- Holds the byte range of the heap and the two ends of its free list.

### struct CacheHashEntry

```c
struct CacheHashEntry
```

Hash chain entry of the resource cache.

Behavior:

- Maps a resource key to its load request.

### struct HeapAllocationBlock

```c
struct HeapAllocationBlock
```

Block header of the first-fit heap followed by its payload.

Behavior:

- Links the block into the free list and the address order list; the data starts 16 byte aligned.

## Functions

None.

---

## Related

- Uses: [manager](manager.md), [types](../types.md)
- Used By: [sequencer](../../Source/Engine/Audio/sequencer.md), [decmprsr](../../Source/Engine/Cache/decmprsr.md), [heap](../../Source/Engine/Cache/heap.md)
- Related Blobs: none
