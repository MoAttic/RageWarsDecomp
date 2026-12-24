#ifndef ENGINE_CACHE_HEAP_H
#define ENGINE_CACHE_HEAP_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/heap_arena.h"
#include "Engine/Cache/list.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/music_track_volume.h"
typedef struct HeapFreeBlockList HeapFreeBlockList;
typedef struct HeapArena_Heap HeapArena_Heap;

struct HeapArena_Heap;
/**
 * A heap record as the coalesce and claim calls see it.
 * @behavior Holds the byte range, the free list ends and the first block in address order.
 */
struct HeapArena_Heap {
    /** First byte of the heap range. */
    char *start;
    /** End of the heap range. */
    char *end;
    /** First block of the free list. */
    struct HeapArenaBlock *head;
    /** Last block of the free list. */
    struct HeapArenaBlock *tail;
    /** First block in address order. */
    struct HeapArenaBlock *anchor;
};
/**
 * A first-fit heap over a byte range.
 * @behavior g_runtimeHeap is the game's main heap; allocations walk its free list.
 */
struct Heap {
    /** First byte of the range. */
    char *start;
    /** End of the range, not rounded. */
    char *end;
    /** First block of the free list. */
    struct HeapAllocationBlock *free;
    /** Last block of the free list. */
    struct HeapAllocationBlock *last;
    /** First block in address order. */
    struct HeapAllocationBlock *first;
};
/**
 * A heap record as the front and back allocators see it.
 * @behavior Holds the byte range and the free list ends that the allocators walk and update.
 */
struct HeapFreeBlockList {
    /** First byte of the heap range. */
    char *start;
    /** End of the heap range. */
    char *end;
    /** First block of the free list. */
    struct HeapAllocationBlock *head;
    /** Last block of the free list. */
    struct HeapAllocationBlock *tail;
};
extern void Heap_CoalesceEmptyPhysicalBlocks(struct HeapArena_Heap *arena);
extern void Heap_GetFreeByteCounts(struct HeapArenaBlockList *arena, s32 *totalBytesOut, u32 *largestBlockBytesOut);
struct HeapFreeBlockList;
void *Heap_AllocateFromBack(struct HeapFreeBlockList *heap, s32 request);
void *Heap_AllocateFromFront(struct HeapFreeBlockList *heap, s32 request);
struct Heap;
void Heap_InitializeArena(struct Heap *heap, char *start, s32 size);
extern s32 Heap_FreeAllocation(struct HeapArenaBlockList *arena, char *dataToFree);
#endif
