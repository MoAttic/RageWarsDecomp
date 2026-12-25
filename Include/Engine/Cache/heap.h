#ifndef ENGINE_CACHE_HEAP_H
#define ENGINE_CACHE_HEAP_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/heap_arena.h"
#include "Engine/Cache/list.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/music_track_volume.h"

/**
 * A first-fit heap over a byte range, such as the game's main heap g_runtimeHeap.
 *
 * @behavior Allocations walk the free list; every block also sits on a chain in address order.
 */
struct Heap {
    /** First byte of the range (+0x0). */
    char *start;
    /** End of the range, not rounded (+0x4). */
    char *end;
    /** First block of the free list (+0x8). */
    struct HeapAllocationBlock *head;
    /** Last block of the free list (+0xC). */
    struct HeapAllocationBlock *tail;
    /** First block in address order (+0x10). */
    struct HeapAllocationBlock *first;
};

extern void Heap_CoalesceEmptyPhysicalBlocks(struct Heap *heap);
extern void Heap_GetFreeByteCounts(struct Heap *heap, s32 *totalBytesOut, u32 *largestBlockBytesOut);
void *Heap_AllocateFromBack(struct Heap *heap, s32 request);
void *Heap_AllocateFromFront(struct Heap *heap, s32 request);
void Heap_InitializeArena(struct Heap *heap, char *start, s32 size);
extern s32 Heap_FreeAllocation(struct Heap *heap, char *dataToFree);
#endif
