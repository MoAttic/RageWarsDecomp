<!-- cakeunbake:generated, do not edit by hand -->

[Prev](hashtable.md) | [Up](../../../Home.md) | [Next](list.md)

# heap

Source: `Include/Engine/Cache/heap.h`, `Source/Engine/Cache/heap.c`

## Data

### struct HeapArena_Heap

```c
struct HeapArena_Heap
```

View of a heap arena header used by the coalesce and free calls.

Behavior:

- Carries the head, tail and anchor block pointers of the arena's block list after two reserved words.

### struct Heap

```c
struct Heap
```

A first-fit heap over a byte range.

Behavior:

- Holds the start and end of the range, the free-block list tail and head, and the address-ordered list of every block. g_runtimeHeap is the game's main heap.

### struct HeapFreeBlockList

```c
struct HeapFreeBlockList
```

View of a heap that exposes only its free-block list ends.

Behavior:

- Skips eight bytes of header and then holds the head and tail free-block pointers that the front and back allocators walk.

## Functions

### Heap_AllocateAtAddress

```c
s32 Heap_AllocateAtAddress(s8 *arena, void *requestedAddress, s32 requestedBytes);
```

Claims an allocation at a requested address.

Behavior:

- Finds the free block whose free space holds the requested address and splits it: the bytes before the allocation stay with that block, the allocation gets its own header with the rest of the free space after it, and the physical chain is relinked. A block left with no free space leaves the free list. Fails when the free space is too small or none contains the address.

Parameters:

- `arena`: Arena that holds the free list.
- `requestedAddress`: Data address wanted.
- `requestedBytes`: Number of data bytes wanted.

Returns: The requested address, or 0 when it cannot be claimed.

### Heap_CoalesceEmptyPhysicalBlocks

```c
void Heap_CoalesceEmptyPhysicalBlocks(HeapArena_Heap *arena);
```

Merges every block that physically follows an arena's anchor block into its predecessor.

Behavior:

- Works like Heap_FreeAllocation, which absorbs one block. For each following block it first puts an empty predecessor on the free list, then grows the predecessor by the block's header and size, unlinks the block from the physical chain and, when it was free, from the free list.

Parameters:

- `arena`: Arena whose anchor block is followed by the blocks to merge.

### Heap_InitializeArena

```c
void Heap_InitializeArena(struct Heap *heap, char *start, s32 size);
```

Initialises a heap over a memory range.

Behavior:

- Records the start and the unrounded end of the range, places one free block at the first 16-byte boundary covering the rest rounded down to 16 bytes less a 0x20-byte header, and points the free list at that block when it has room.

Parameters:

- `heap`: Heap record to fill.
- `start`: First byte of the range.
- `size`: Size of the range in bytes.

### Heap_BlockAfter

```c
static inline HeapAllocationBlock *Heap_BlockAfter(HeapAllocationBlock *block, s32 skipBytes);
```

Finds the block that starts a number of bytes after another block.

Parameters:

- `block`: Block to start from.
- `skipBytes`: Distance in bytes.

Returns: The later block.

### Heap_AllocateFromFront

```c
void *Heap_AllocateFromFront(HeapFreeBlockList *heap, s32 request);
```

Allocates from the bottom of a heap's free space.

Behavior:

- Searches the free list from its head for the first block with enough free space. The request plus the header is rounded up to 16 bytes, and a new block placed after the found block's used part takes that size and inherits the remaining free space in the free list, replacing the found block. The found block leaves the free list and the new block is linked after it in address order.

Parameters:

- `heap`: Heap with a free list.
- `request`: Number of data bytes wanted.

Returns: The data pointer, or 0 when nothing fits.

### Heap_AllocateFromBack

```c
void *Heap_AllocateFromBack(HeapFreeBlockList *heap, s32 request);
```

Allocates from the top of a heap's free space.

Behavior:

- Searches the free list from its tail for the first block with enough free space. The request plus the header is rounded up to 16 bytes and carved from the end of that block's free space. The found block leaves the free list once its free space is used up, and the new block is linked after it in address order.

Parameters:

- `heap`: Heap with a free list.
- `request`: Number of data bytes wanted.

Returns: The data pointer, or 0 when nothing fits.

### Heap_FreeAllocation

```c
s32 Heap_FreeAllocation(HeapArenaBlockList *arena, char *dataToFree);
```

Frees an allocation of an arena.

Behavior:

- Joins the allocation's block to its physical predecessor. A predecessor with no free space is first put on the free list, after the nearest earlier block that has free space or at the head. The predecessor grows by the block's header and size, the block leaves the physical chain, and a block that had free space leaves the free list too.

Parameters:

- `arena`: Arena that holds the allocation.
- `dataToFree`: Data pointer returned by an allocation.

Returns: The data size of the merged block.

### Heap_GetFreeByteCounts

```c
void Heap_GetFreeByteCounts(HeapArenaBlockList *arena, s32 *totalBytesOut, u32 *largestBlockBytesOut);
```

Totals the free list of an arena.

Behavior:

- Walks the free list from its head, adds up the size of every block and keeps the largest one.

Parameters:

- `arena`: Arena that holds the free list.
- `totalBytesOut`: Receives the sum of the block sizes.
- `largestBlockBytesOut`: Receives the largest block size.

---

## Related

- Uses: [heap_arena](../../../Include/Common/heap_arena.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [vector4f](../../../Include/Common/vector4f.md), [types](../../../Include/types.md)
- Used By: [AUDIOMGR](../Audio/AUDIOMGR.md), [Source/Engine/Cache/cache](cache.md), [hashtable](hashtable.md)
- Related Blobs: none
