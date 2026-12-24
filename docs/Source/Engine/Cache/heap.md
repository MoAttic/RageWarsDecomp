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

Pointer hazard: The address alignment is not checked, so a misaligned address yields a misaligned block chain.

Claims an allocation whose data starts at a caller-chosen address inside the arena's free space.

Behavior:

- Walks the address-ordered free list to the block whose free span should hold the address. When the 0x20-byte header and rounded data fit that span, writes a new block there, gives it the trailing space, leaves the leading space with the old block, removes the old block from the free list if it keeps none, and links the new block into the physical chain.

Parameters:

- `arena`: Heap record holding the free-list head at 0x8 and tail at 0xC.
- `requestedAddress`: Wanted data address; SHOULD be 16-byte aligned.
- `requestedBytes`: Wanted data size in bytes; with the header it is rounded up to 16.

Returns: requestedAddress, or 0 when the list is empty or the span cannot hold the block.

Note: The search stops at the first free block whose successor is at or above the address, so it relies on the free list being in address order.

### Heap_CoalesceEmptyPhysicalBlocks

```c
void Heap_CoalesceEmptyPhysicalBlocks(HeapArena_Heap *arena);
```

Pointer hazard: Every pointer into an absorbed block becomes invalid.

Releases every block above an arena's anchor block, merging all their space into the anchor.

Behavior:

- Until the anchor has no physical successor, absorbs that successor whether or not it is allocated. An anchor with no free space is first put on the free list; its free size then grows by the successor's used and free bytes, the successor leaves the physical chain, and a successor that had free space leaves the free list.

Parameters:

- `arena`: Heap record whose anchor (first physical block) MUST be valid.

### Heap_InitializeArena

```c
void Heap_InitializeArena(struct Heap *heap, char *start, s32 size);
```

Pointer hazard: A smaller range underflows the unsigned free size and writes a header past the range.

Initializes a first-fit heap over a memory range.

Behavior:

- Records the start and the unrounded end of the range. It writes one block at the first 16-byte boundary, marked as using only its 0x20-byte header, with the rest of the range rounded down to 16 bytes as free space, and makes it the first block and, if it has free space, the whole free list.

Parameters:

- `heap`: Heap record to fill.
- `start`: First byte of the range.
- `size`: Size of the range in bytes; MUST leave at least 0x20 bytes after alignment.

### Heap_BlockAfter

```c
static inline HeapAllocationBlock *Heap_BlockAfter(HeapAllocationBlock *block, s32 skipBytes);
```

Gets the block header at a byte offset from another block header.

Behavior:

- Computes the address only; it neither reads nor writes memory.

Parameters:

- `block`: Block to measure from.
- `skipBytes`: Distance in bytes.

Returns: The header pointer at block plus skipBytes.

### Heap_AllocateFromFront

```c
void *Heap_AllocateFromFront(HeapFreeBlockList *heap, s32 request);
```

Allocates from the first free block that fits, placing the data at the bottom of its free space.

Behavior:

- Walks the free list from its head. In the first block with enough free bytes it writes a new block right after the used part, gives it the remaining free space and the old block's place in the free list, removes the old block from that list and links the new block after it in address order.

Parameters:

- `heap`: Heap whose free-list head and tail are walked and updated.
- `request`: Data bytes wanted; with the 0x20-byte header it is rounded up to 16.

Returns: The new block's data pointer, or 0 when no free span is large enough.

### Heap_AllocateFromBack

```c
void *Heap_AllocateFromBack(HeapFreeBlockList *heap, s32 request);
```

Allocates from the last free block that fits, placing the data at the top of its free space.

Behavior:

- Walks the free list from its tail. In the first block with enough free bytes it carves the new block off the end of the free span, shrinks that span, removes the old block from the free list when the span is used up, and links the new block after it in address order.

Parameters:

- `heap`: Heap whose free-list head and tail are walked and updated.
- `request`: Data bytes wanted; with the 0x20-byte header it is rounded up to 16.

Returns: The new block's data pointer, or 0 when no free span is large enough.

### Heap_FreeAllocation

```c
s32 Heap_FreeAllocation(HeapArenaBlockList *arena, char *dataToFree);
```

Pointer hazard: The pointer is not validated; a stale or foreign pointer corrupts both block lists.

Frees a heap allocation by merging its block into the physical predecessor.

Behavior:

- A predecessor with no free space is first put on the free list: after the freed block's free-list predecessor, else after the nearest earlier block with free space, else at the head. Its free size grows by the freed block's used and free bytes, the freed block leaves the physical chain, and a freed block that had free space leaves the free list.

Parameters:

- `arena`: Heap record holding the free-list head and tail.
- `dataToFree`: Data pointer returned by an allocation from this heap; MUST NOT be null or already freed.

Returns: The predecessor's free bytes after the merge, less 0x20: the largest data size it can now hold.

### Heap_GetFreeByteCounts

```c
void Heap_GetFreeByteCounts(HeapArenaBlockList *arena, s32 *totalBytesOut, u32 *largestBlockBytesOut);
```

Reports the total and the largest free space of a heap.

Behavior:

- Zeroes both outputs, then walks the free list from its head, adding each block's free bytes to the total and keeping the maximum.

Parameters:

- `arena`: Heap record holding the free-list head.
- `totalBytesOut`: Receives the sum of the free spans in bytes.
- `largestBlockBytesOut`: Receives the largest free span in bytes.

Note: Each span still has to hold the 0x20-byte header of an allocation.

---

## Related

- Uses: [heap_arena](../../../Include/Common/heap_arena.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [vector4f](../../../Include/Common/vector4f.md), [types](../../../Include/types.md)
- Used By: [AUDIOMGR](../Audio/AUDIOMGR.md), [Source/Engine/Cache/cache](cache.md), [hashtable](hashtable.md)
- Related Blobs: none
