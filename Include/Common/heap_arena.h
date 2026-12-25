#ifndef COMMON_HEAP_ARENA_H
#define COMMON_HEAP_ARENA_H
#include "types.h"
#include "Common/manager.h"

struct CacheEvictionEntry;
/**
 * A cache node as the eviction search reads it.
 * @behavior A node with none of flags 0x702 that was unused for five frames MAY be evicted.
 */
struct CacheEvictionEntry {
    /** Heap data of the resource. */
    void *data;
    /** Size of the data in bytes. */
    s32 dataSize;
    /** Number of references held. */
    s32 count;
    /** Node state bits. */
    s32 flags;
    /** Frame of the last use. */
    s32 stamp;
    /** Load request registered for the node, or NULL. */
    struct ResourceLoadRequest *owner;
    /** Next node toward the head of the recency list. */
    struct CacheEvictionEntry *next;
};

struct EntryList;
struct CacheEvictionEntry;

struct HeapArena_Heap;

struct EntryList;


struct CacheHashEntry;
typedef struct CacheHashEntry CacheHashEntry;

struct CacheHashEntry;
/**
 * Hash chain entry of the resource cache.
 * @behavior Maps a resource key to its load request.
 */
struct CacheHashEntry {
    /** Resource key. */
    u32 key;
    /** Load request registered under the key. */
    struct ResourceLoadRequest *value;
    /** Index of the entry. */
    s32 index;
    /** Next entry of the collision chain, or NULL. */
    struct CacheHashEntry *next;
};




struct HeapFreeBlockList;


struct HeapAllocationBlock;
/**
 * Block header of the first-fit heap followed by its payload.
 * @behavior Links the block into the free list and the address order list; the data starts 16 byte aligned.
 */
struct HeapAllocationBlock {
    /** Previous block of the free list. */
    struct HeapAllocationBlock *prevFree;
    /** Next block of the free list. */
    struct HeapAllocationBlock *nextFree;
    /** Block below this one in memory. */
    struct HeapAllocationBlock *prev;
    /** Block above this one in memory. */
    struct HeapAllocationBlock *next;
    /** Used bytes counted from the header. */
    u32 size;
    /** Free bytes after the used part. */
    u32 free;
    /** Allocation payload at offset 0x20. */
    u8 data[0] __attribute__((aligned(16)));
};

struct CacheEvictionEntry;
typedef struct CacheEvictionEntry CacheEvictionEntry;


struct HeapArena_Heap;





struct Heap;


struct HeapAllocationBlock;
struct HeapFreeBlockList;





struct HeapAllocationBlock;
typedef struct HeapAllocationBlock HeapAllocationBlock;








extern s32 g_resourceLoadIdlePriority;
extern s32 g_resourceLoadPriorityBoost;

extern s32 g_resourceHashIndexMask;
extern struct CacheHashEntry *g_resourceHashBuckets;
extern s32 g_resourceHashInitialized;
#endif
