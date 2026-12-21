<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Hashtable) | [Up](Home) | [Next](List)

# Heap

Source: `Include/Engine/Cache/heap.h`, `Source/Engine/Cache/heap.c`

## Data

### struct HeapArena_Heap

```c
struct HeapArena_Heap
```

No docblock yet.

### struct Heap

```c
struct Heap
```

No docblock yet.

### struct HeapFreeBlockList

```c
struct HeapFreeBlockList
```

No docblock yet.

## Functions

### Heap_AllocateAtAddress

```c
s32 Heap_AllocateAtAddress(s8 *arena, void *requestedAddress, s32 requestedBytes);
```

No docblock yet.

### Heap_CoalesceEmptyPhysicalBlocks

```c
void Heap_CoalesceEmptyPhysicalBlocks(HeapArena_Heap *arena);
```

No docblock yet.

### Heap_InitializeArena

```c
void Heap_InitializeArena(struct Heap *heap, char *start, s32 size);
```

No docblock yet.

### Heap_BlockAfter

```c
static inline HeapAllocationBlock *Heap_BlockAfter(HeapAllocationBlock *block, s32 skipBytes);
```

No docblock yet.

### Heap_AllocateFromFront

```c
void *Heap_AllocateFromFront(HeapFreeBlockList *heap, s32 request);
```

No docblock yet.

### Heap_AllocateFromBack

```c
void *Heap_AllocateFromBack(HeapFreeBlockList *heap, s32 request);
```

No docblock yet.

### Heap_FreeAllocation

```c
s32 Heap_FreeAllocation(HeapArenaBlockList *arena, char *dataToFree);
```

No docblock yet.

### Heap_GetFreeByteCounts

```c
void Heap_GetFreeByteCounts(HeapArenaBlockList *arena, s32 *totalBytesOut, u32 *largestBlockBytesOut);
```

No docblock yet.

---

## Related

- Uses: [HeapArena](HeapArena), [MeasuredStorage](MeasuredStorage), [MusicTrackVolume](MusicTrackVolume), [RuntimeDeclarations](RuntimeDeclarations), [Sharedplayer](Sharedplayer), [Types](Types), [Vector4F](Vector4F)
- Used By: [Audiomgr](Audiomgr), [EngineCacheCache](EngineCacheCache), [Hashtable](Hashtable)
- Related Blobs: none
