#include "Engine/cache.h"
#include "Engine/defs.h"
#include "Engine/Cache/cache_requestresource.h"
#include "Engine/Cache/cache_requestpairedresource.h"
#include "Engine/Cache/cache_initializeresourcecache.h"
#include "Engine/Cache/cache.h"
#include "Common/manager.h"
#include "Common/packed_callback_symbols.h"
#include "Common/vector4f.h"
#include "Common/runtime_declarations.h"
#include "types.h"
#include "Common/resourcelockstate.h"
#include "Engine/Cache/list.h"
#include "Engine/Cache/heap.h"
#include "Common/weapon_marker_and_profile_views.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/session.h"
#include "Scene/cache_allocatememory.h"

/* CACHE_INITIALIZERESOURCECACHE.CPP */


/* The resource manager record at g_resourceCacheManager: node array, free-slot stack, link records, lists and its lock queue.
 * count and stamp are the Pool fields used by Cache_AcquirePendingResourceEntry. */

/**
 * Builds the resource cache manager and starts its completion worker thread.
 *
 * @behavior Under the heap lock sizes the pool at 1024 nodes (2048 above 4 MiB), carves the node, slot and link arrays from the front of the runtime heap, resets the lists, frees every node and request and sets up the hash table and request queue. Then creates and starts the completion worker. The activity flag starts clear on US and set elsewhere.
 * @param cacheContext Unused.
 * @param count Thread id of the completion worker, also the stack fill value.
 */
void Cache_InitializeResourceCache(s32 cacheContext, s32 count) {
    u32 mask;
    u32 unlockMask;
    u32 i;
    void *thread;
    Mutex_InitializeQueueLock(&g_resourceHeapLockQueue);
    mask = __osDisableInt();
    g_resourceHeapLockUsers += 1;
    if (g_resourceHeapLockUsers != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    g_resourceCacheNodeCapacity = 1024;
    if (Defs_GetMemorySize() > 0x400000) {
        g_resourceCacheNodeCapacity *= 2;
    }
    g_resourceCacheManager.nodes = (struct CMemEntry *)Heap_AllocateFromFront(&g_runtimeHeap, g_resourceCacheNodeCapacity * sizeof(struct CMemEntry));
    g_resourceCacheManager.slots = (struct CMemEntry **)Heap_AllocateFromFront(&g_runtimeHeap, g_resourceCacheNodeCapacity * sizeof(void *));
    g_resourceCacheManager.compaction.requestRecords = (struct ResourceLoadRequest *)Heap_AllocateFromFront(&g_runtimeHeap, g_resourceCacheNodeCapacity * sizeof(struct ResourceLoadRequest));
    osCreateMesgQueue(&g_resourceCacheManager.frameSlot.queues.completionWakeQueue, g_resourceCacheManager.frameSlot.queues.completionWakeMessage, 1);
    g_resourceCacheManager.slotWaiting[1] = 0;
    g_resourceCacheManager.slotWaiting[0] = 0;
    List_InitializeIntrusive(&g_resourceCacheManager.compaction.entries, 24, 28);
    List_InitializeIntrusive(&g_resourceCacheManager.compaction.recent, 32, 36);
    g_resourceCacheManager.frameSlot.queues.freeNodeCount = 0;
    for (i = 0; i < g_resourceCacheNodeCapacity; i++) {
        struct CMemEntry *node = &g_resourceCacheManager.nodes[i];
        node->flags = 0;
        g_resourceCacheManager.slots[i] = node;
        g_resourceCacheManager.frameSlot.queues.freeNodeCount += 1;
    }
    g_resourceCacheManager.slotProtected[0] = g_resourceCacheManager.slotProtected[1] = 1;
    g_resourceCacheManager.frameSlot.slot = -1;
    g_resourceCacheManager.frameSlot.queues.slotActivity[0] = 0;
    g_resourceCacheManager.frameSlot.queues.slotActivity[1] = 0;
    g_resourceCacheManager.compaction.cursor = 0;
#if defined(VERSION_US)
    g_resourceCacheManager.frameSlot.queues.activity.active = 0;
#else
    g_resourceCacheManager.frameSlot.queues.activity.active = 1;
#endif
    g_resourceCacheManager.frameSlot.queues.activity.count = 0;
    List_InitializeIntrusive(&g_resourceCacheManager.frameSlot.queues.available, 40, 36);
    List_InitializeIntrusive(&g_resourceCacheManager.frameSlot.queues.pending, 40, 36);
    List_InitializeIntrusive(&g_resourceCacheManager.frameSlot.queues.active, 40, 36);
    for (i = 0; i < g_resourceCacheNodeCapacity; i++) {
        struct ResourceLoadRequest *link = &g_resourceCacheManager.compaction.requestRecords[i];
        link->flags = 0;
        List_AppendIntrusive(&g_resourceCacheManager.frameSlot.queues.available, link);
    }
    HashTable_InitializeResourceTable(g_resourceCacheNodeCapacity);
    osCreateMesgQueue(&g_resourceRequestManager.requests, g_resourceRequestManager.requestMessages, 64);
    unlockMask = __osDisableInt();
    g_resourceHeapLockUsers -= 1;
    if (g_resourceHeapLockUsers != 0) {
        __osRestoreInt(unlockMask);
        osSendMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(unlockMask);
    }
/* The completion worker thread record and its stack are members of the resource manager. */
    XPlus_FillMemory(g_resourceCacheManager.frameSlot.queues.completionWorkerStack, count, sizeof(g_resourceCacheManager.frameSlot.queues.completionWorkerStack));
    thread = &g_resourceCacheManager.frameSlot.completionWorker;
    osCreateThread(thread, count, &addrLow_Cache_RunResourceCompletionWorker, 0, g_resourceCacheManager.frameSlot.queues.completionWorkerStack + sizeof(g_resourceCacheManager.frameSlot.queues.completionWorkerStack), g_resourceCompletionWorkerPriority);
    osStartThread(thread);
}

/**
 * Finds the first unlocked node last used five or more frames ago, walking from the least recently used end.
 *
 * @behavior Walks from g_resourceCompactionEntries, the tail of the recency list, skipping nodes with any of flags 0x702. Writes only recent.
 * @param recent Receives the first unlocked node when that one is too recent; otherwise untouched.
 * @return The stale node, or NULL when there is none.
 */
static inline CMemEntry *find_stale(CMemEntry **recent) {
    CMemEntry *node;

    for (node = g_resourceCompactionEntries; node != 0; node = node->next) {
        if (!(node->flags & 0x702)) {
            if ((u32)(g_resourceCacheManager.frameSlot.queues.activity.count - node->lastUsed) >= 5) {
                return node;
            }
            *recent = node;
            break;
        }
    }
    for (; node != 0; node = node->next) {
        if (!(node->flags & 0x702) && (u32)(g_resourceCacheManager.frameSlot.queues.activity.count - node->lastUsed) >= 5) {
            return node;
        }
    }
    return 0;
}

/**
 * Takes a free resource node and puts it at the head of the recency list.
 *
 * @behavior Pops the free node stack, clears the node, sets flags 0x800 plus the caller bits 0xC and stamps the current frame.
 * @param byteCount Allocation flags; only bits 2 and 3 are kept.
 * @return The node, or NULL when the pool is empty.
 * @note The caller MUST hold the heap lock.
 */
static inline void *pool_alloc(s32 byteCount) {
    struct CMemEntry *cacheEntry;

    if (g_resourceCacheManager.frameSlot.queues.freeNodeCount == 0) {
        return 0;
    }
    g_resourceCacheManager.frameSlot.queues.freeNodeCount -= 1;
    cacheEntry = g_resourceCacheManager.slots[g_resourceCacheManager.frameSlot.queues.freeNodeCount];
    cacheEntry->flags = 0x800;
    cacheEntry->references = 0;
    cacheEntry->resource = 0;
    cacheEntry->callback = 0;
    cacheEntry->pending = 0;
    cacheEntry->owner = 0;
    cacheEntry->lastUsed = g_resourceCacheManager.frameSlot.queues.activity.count;
    List_PrependIntrusive(&g_resourceCacheManager.compaction.entries, cacheEntry);
    cacheEntry->flags |= (byteCount & 0xC);
    return cacheEntry;
}

/**
 * Waits until no resource stays protected by either frame slot.
 *
 * @behavior For the selected slot, clears its protected flag and node bits at once. Every other slot with marked resources is flagged as waited on; the heap lock is then dropped while one wake message per such slot is received, and taken again.
 * @param slot Unused.
 * @note The caller MUST hold the heap lock.
 */
void Cache_WaitForResourceSlotRelease(s32 slot) {
    s32 lockReleaseCount;
    s32 lockClaimCount;
    s32 slotCursor;
    s32 i;
    s32 pendingReleaseCount;
    u32 reacquireInterruptMask;
    u32 mask;

    pendingReleaseCount = 0;
    slotCursor = 0;
    do {
        if (g_resourceSlotActivity[slotCursor] != 0) {
            if (g_resourceSlotLockState.slot != slotCursor) {
                pendingReleaseCount += 1;
                g_resourceSlotOwners[slotCursor] = 1;
                goto block_7;
            }
            g_resourceSlotProtected[slotCursor] = 0;
            Cache_ClearResourceSlotProtection(0, slotCursor);
            slotCursor += 1;
        } else {
            block_7:
            slotCursor += 1;
        }
    } while (slotCursor < 2);
    if (pendingReleaseCount != 0) {
        mask = __osDisableInt();
        lockReleaseCount = g_resourceHeapLockUsers - 1;
        g_resourceHeapLockUsers = lockReleaseCount;
        if (lockReleaseCount != 0) {
            __osRestoreInt(mask);
            osSendMesg(&g_resourceHeapLockQueue, 0, 1);
            i = 0;
        } else {
            __osRestoreInt(mask);
            i = 0;
        }
        if (pendingReleaseCount > 0) {
            do {
                osRecvMesg(&g_resourceCompletionWakeQueue, 0, 1);
                i += 1;
            } while (i < pendingReleaseCount);
        }
        reacquireInterruptMask = __osDisableInt();
        lockClaimCount = g_resourceHeapLockUsers + 1;
        g_resourceHeapLockUsers = lockClaimCount;
        if (lockClaimCount != 1) {
            __osRestoreInt(reacquireInterruptMask);
            osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
            return;
        }
        __osRestoreInt(reacquireInterruptMask);
    }
}

/**
 * Frees one reclaimable resource, preferring the least recently used stale one.
 *
 * @behavior Picks the first unlocked node unused for five or more frames, else, when keep_recent is zero, the first unlocked node. Detaches its request, frees its heap block, unlinks it, clears the compaction cursor if it points there and pushes it on the free node stack.
 * @param cacheContext Unused.
 * @param evictionMode Unused.
 * @param keep_recent Nonzero to spare nodes used in the last five frames.
 * @return Heap_FreeAllocation result, the largest data size the freed region can now hold; 0 when nothing was evicted.
 * @note The caller MUST hold the heap lock.
 */
s32 Cache_EvictResource(s32 cacheContext, s32 evictionMode, s32 keep_recent) {

    CMemEntry *recent;
    CMemEntry *node;
    s32 result;

    recent = 0;
    node = find_stale(&recent);
    if (node == 0) {
        if (keep_recent == 0) {
            node = recent;
        }
    }
    if (node != 0) {
        Cache_DetachResourceRequest(0, node);
        result = Heap_FreeAllocation(&g_runtimeHeap, node->resource);
        List_RemoveIntrusive(&g_resourceRecencyList, node);
        if (node->flags & 0x1000) {
            List_RemoveIntrusive(&g_resourcesByAddress, node);
        }
        if (g_resourceAllocationCandidate == node) {
            g_resourceAllocationCandidate = 0;
            node->flags = 0;
        } else {
            node->flags = 0;
        }
        /* The byte-offset store makes the count reload below, as the ROM does. */
        *(CMemEntry **)(g_resourceFreeNodeCount * 4 + (char *)g_resourceFreeNodeStack) = node;
        g_resourceFreeNodeCount++;
        return result;
    }
    return 0;
}

/**
 * Takes a free resource node, evicting one resource when the pool is empty.
 *
 * @behavior Tries the pool; if empty evicts one resource, allowing recently used victims only with flag 0x10, and retries when that freed something.
 * @param cacheContext Unused.
 * @param flags Allocation flags; bits 0xC are stored on the node and 0x10 permits recent victims.
 * @return The node, or NULL when none could be made available.
 * @note The caller MUST hold the heap lock.
 */
void *Cache_AcquireResourceNodeWithEviction(s32 cacheContext, s32 flags) {
    void *node;

    node = pool_alloc(flags);
    if (node == 0) {
        s32 keep = flags & 0x10;

        if (Cache_EvictResource(0, 2, keep == 0) != 0) {
            node = pool_alloc(flags);
        }
    }
    return node;
}

/**
 * Slides movable resource blocks toward the start of the heap to close gaps.
 *
 * @behavior Walks a persistent cursor over the address list, restarting when compactAll is set or it is empty. A node without flags 0x701 that lies above the first free block is freed, reallocated from the front and, if lower, moved and reinserted in address order. Without compactAll it stops after the first such node.
 * @param cacheContext Unused.
 * @param compactAll Nonzero to process the whole list in one call.
 * @note The caller MUST hold the heap lock.
 */
void Cache_CompactResourceHeap(s32 cacheContext, s32 compactAll) {
    IntrusiveList queue;
    CacheEvictionNode *node;
    CacheEvictionNode *next;
    CacheEvictionNode *scan;
    u32 split;
    struct HeapAllocationBlock **freeListHead;
    struct Heap *heap;
    ResourceCompaction *pool;

    List_InitializeIntrusive(&queue, 32, 36);
    if (compactAll != 0 || ((ResourceCompaction *)&g_resourceAllocationCandidate)->cursor == 0) {
        ((ResourceCompaction *)&g_resourceAllocationCandidate)->cursor = (CacheEvictionNode *)((ResourceCompaction *)&g_resourceAllocationCandidate)->recent.head;
        if (((ResourceCompaction *)&g_resourceAllocationCandidate)->recent.head == 0) {
            goto drain;
        }
    }

    pool = (ResourceCompaction *)&g_resourceAllocationCandidate;
    /* The free list head has its own register, and the heap record is derived back from it. */
    freeListHead = &((struct Heap *)&g_runtimeHeap)->head;
    heap = (struct Heap *)((char *)freeListHead - offsetof(struct Heap, head));
    do {
        node = pool->cursor;
        pool->cursor = node->next;
        if (!(node->flags & 0x701) && (u32)*freeListHead + 32 < node->start) {
            Heap_FreeAllocation(heap, (char *)node->start);
            split = (u32)Heap_AllocateFromFront(heap, node->end);
            if (split < node->start) {
                Defs_MoveMemory(split, node->start, node->end);
                node->start = split;
                List_RemoveIntrusive(&pool->recent, node);
                List_AppendIntrusive(&queue, node);
            }
            if (compactAll == 0) {
                break;
            }
        }
    } while (((ResourceCompaction *)&g_resourceAllocationCandidate)->cursor != 0);

    drain:
    node = queue.head;
    while (node != 0) {
        next = node->next;
        List_DropIntrusiveHead(&queue);
        scan = g_resourcesByAddress.head;
        while (scan != 0) {
            if (scan->start > node->start) {
                List_InsertBeforeIntrusive(&g_resourcesByAddress, (s32)scan, (s32)node);
                break;
            }
            scan = scan->next;
        }
        if (scan == 0) {
            List_AppendIntrusive(&g_resourcesByAddress, node);
        }
        node->flags |= 0x1000;
        node = next;
    }
}

/**
 * Looks a resource up by key and takes a reference on it.
 *
 * @behavior Under the heap lock walks the hash chain; a hit raises the reference count, sets flag 0x100, stamps the frame and moves the node to the head of the recency list.
 * @param unusedCache Unused.
 * @param resourceKey Resource key.
 * @return The resource node, or NULL when the key is not registered.
 */
void *Cache_RetainResourceByKey(s32 unusedCache, s32 resourceKey) {
    s32 lockClaimCount;
    s32 lockReleaseCount;
    u32 mask;
    u32 releaseInterruptMask;
    HashNode *node;
    void *value;
    void **out;
    struct IntrusiveList *object;

    mask = __osDisableInt();
    lockClaimCount = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }

    out = &value;
    node = (HashNode *)((s32)g_resourceHashBuckets +
        ((((resourceKey << 5) ^ ((u32)resourceKey >> 1) ^ ((u32)resourceKey >> 9) ^
        ((u32)resourceKey >> 17)) & g_resourceHashEvenIndexMask) * 16));
    if (node->key != resourceKey) {
        goto not_initial;
    }
    value = node->value;
    goto found;
    loop_found:
    *out = node->value;
    goto found;
    not_initial:
    value = 0;
    if (node == 0) {
        goto found;
    }
    loop:
    if (node->key == resourceKey) {
        goto loop_found;
    }
    node = node->next;
    if (node != 0) {
        goto loop;
    }
    found:

    object = 0;
    if (value != 0) {
        object = *(void **)value;
        object->prevOffset += 1;
        object->nextOffset |= 0x100;
        object->count = ((struct MemoryUsageStats *)&g_resourceCacheFrameStamp)->value;
        List_MoveIntrusiveToHead(&g_resourceRecencyList, object);
    }

    releaseInterruptMask = __osDisableInt();
    lockReleaseCount = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = lockReleaseCount;
    if (lockReleaseCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(releaseInterruptMask);
    }
    return object;
}

/* CACHE_REQUESTRESOURCE.CPP */

/**
 * Takes the heap lock.
 *
 * @behavior Raises g_resourceHeapLockUsers with interrupts masked and, unless it became 1, blocks on the request manager lock queue.
 */
static inline void Cache_LockHeap(void) {
    u32 token = __osDisableInt();
    s32 count = g_resourceHeapLockUsers + 1;

    g_resourceHeapLockUsers = count;
    if (count != 1) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
}

/**
 * Releases the heap lock.
 *
 * @behavior Lowers g_resourceHeapLockUsers with interrupts masked and, unless it reached 0, posts to the request manager lock queue.
 */
static inline void Cache_UnlockHeap(void) {
    u32 token = __osDisableInt();
    s32 count = g_resourceHeapLockUsers - 1;

    g_resourceHeapLockUsers = count;
    if (count != 0) {
        __osRestoreInt(token);
        osSendMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
}

/**
 * Looks up the load request registered under a key.
 *
 * @behavior Checks the home hash bucket, then its collision chain. Writes only out.
 * @param key Resource key.
 * @param out Receives the request, or NULL when the key is not registered.
 * @note The caller MUST hold the heap lock.
 */
static inline void Cache_FindRequestByKey(u32 key, ResourceLoadRequest **out) {
    ResourceHashEntry *node = g_resourceHashBuckets + (((key << 5) ^ (key >> 1) ^ (key >> 9) ^ (key >> 17)) & g_resourceHashEvenIndexMask);

    if (node->key == key) {
        *out = node->value;
        return;
    }
    *out = 0;
    for (; node != 0; node = node->next) {
        if (node->key == key) {
            *out = node->value;
            return;
        }
    }
}

/**
 * Adds one reference to a cached resource.
 *
 * @behavior Raises count and sets flag 0x100.
 * @param node Resource to hold.
 */
static inline void Cache_AddResourceReference(CachedResource *node) {
    node->count++;
    node->flags |= 0x100;
}

/**
 * Marks a resource as used this frame.
 *
 * @behavior Stores the frame stamp and moves the node to the head of the recency list.
 * @param node Resource that was used.
 */
static inline void Cache_StampResource(CachedResource *node) {
    node->stamp = g_resourceCacheManager.frameSlot.queues.activity.count;
    List_MoveIntrusiveToHead(&g_resourceCacheManager.compaction.entries, (s32)node);
}

/**
 * Allocates a referenced resource node with a heap block.
 *
 * @behavior Takes a node with eviction, adds a reference, allocates size bytes (from the back with flag 0x20) and inserts the node in the address list. On heap failure it drops the reference and returns the node to the pool.
 * @param size Block size in bytes.
 * @param flags Allocation flags kept on the node.
 * @return The node, or NULL when no node or block was available.
 * @note The caller MUST hold the heap lock.
 */
static inline CachedResource *Cache_AllocateResourceNode(u32 size, u32 flags) {
    CachedResource *node = Cache_AcquireResourceNodeWithEviction(0, flags);

    if (node != 0) {
        Cache_AddResourceReference(node);
        node->data = Cache_AllocateHeapWithEviction(0, size, (flags >> 5) & 1, flags);
        if (node->data != 0) {
            node->dataSize = size;
            node->flags |= flags;
            Cache_InsertResourceByAddress(0, node);
        } else {
            if (--node->count == 0) {
                node->flags &= ~0x100;
            }
            Cache_ReleasePendingResourceEntry(0, (s32)node);
            node = 0;
        }
    }
    return node;
}

/**
 * Returns a cached resource by key, loading it from the cartridge when needed.
 *
 * @behavior A registered request of no more than size bytes is a hit: its node gains a reference and is returned. Otherwise a request, node and block are allocated. A direct load reads, post-processes and registers before returning. A queued load is handed to the cartridge worker and returns NULL; one already in flight also returns NULL.
 * @param cacheContext Unused.
 * @param key Resource key.
 * @param source Cartridge address.
 * @param size Bytes to load, rounded up to even for the request.
 * @param mode Allocation flags; replaced by (mode & 0x1C) | 0x22 when tag is set.
 * @param owner Word stored on the request.
 * @param tag Post-load step, or NULL.
 * @param spare Unused; callers pass a name string.
 * @param direct Nonzero to load synchronously; also forced by the activity flag.
 * @return The resource node, or NULL when it is still loading or cannot be allocated.
 * @note A returned node carries a reference the caller MUST release; a queued load drops its own reference once it completes.
 */
void *Cache_RequestResource(s32 cacheContext, u32 key, u32 source, u32 size,
    u32 mode, s32 owner, void *tag, const char *spare, u32 direct) {
    ResourceLoadRequest *request;
    ResourceLoadRequest *activeRequest;
    ResourceLoadRequest *resolved;
    CachedResource *node;
    u32 flags;
    u32 requestFlags;
    s32 alreadyRequested;
    ResourceLoadRequest *allocated;

    Cache_LockHeap();
    Cache_FindRequestByKey(key, &request);
    if (request != 0 && (u32)request->priority <= size) {
        Cache_AddResourceReference(request->node);
        Cache_StampResource(request->node);
        Cache_UnlockHeap();
        return request->node;
    }
    direct |= g_resourceRequestManager.activity.active;
    alreadyRequested = 0;
    if (direct != 0) {
        allocated = Cache_AcquireLoadRequestWithEviction(0, mode);
    } else {
        activeRequest = g_resourceRequestManager.active.head;
        while (activeRequest != 0) {
            if (activeRequest->key == key && size <= (u32)activeRequest->priority) {
                alreadyRequested = 1;
                break;
            }
            activeRequest = activeRequest->next;
        }
        if (direct == 0 && alreadyRequested) {
            goto alreadyLoading;
        }
        allocated = Cache_AcquireLoadRequestWithEviction(0, mode);
    }
    request = allocated;
    if (request != 0) {
        if (tag != 0) {
            flags = (mode & 0x1C) | 0x22;
        } else {
            flags = mode;
        }
        request->extra = 0;
        node = Cache_AllocateResourceNode(size, flags);
        request->node = node;
        if (request->node != 0) {
            if (size & 1) {
                size++;
            }
            request->key = key;
            request->priority = size;
            request->owner = owner;
            request->tag = tag;
            request->mode = mode;
            List_RemoveIntrusive(&g_resourceRequestManager.pending, request);
            List_AppendIntrusive(&g_resourceRequestManager.active, request);
            if (direct != 0) {
                if (tag != 0) {
                    request->flags |= 4;
                }
                Cache_UnlockHeap();
                Cartridge_ReadChunksAndWait(&g_cartridgeReadWorker, source, size, request->node->data);
                if (tag != 0) {
                    Cache_SubmitResourceLoadAndWait(&g_resourceCacheWorker, request);
                }
                Cache_LockHeap();
                if (tag != 0) {
                    request->flags &= ~4;
                }
                resolved = Cache_FinalizeResourceLoad(0, request, 0);
                if (resolved != 0 && resolved != request) {
                    Cache_AddResourceReference(resolved->node);
                }
                Cache_UnlockHeap();
                if (resolved != 0) {
                    return resolved->node;
                }
                return 0;
            }
            requestFlags = request->flags;
            request->flags = requestFlags | 2;
            if (tag != 0) {
                request->flags = requestFlags | 0xE;
            }
            Cache_UnlockHeap();
            Cartridge_SubmitReadChunks(&g_cartridgeReadWorker, source, size, request->node->data, &g_resourceRequestManager, (s32)request, 0);
            return 0;
        }
        Cache_RecycleLoadRequest(0, request);
    }
alreadyLoading:
    Cache_UnlockHeap();
    return 0;
}

/* CACHE_REQUESTPAIREDRESOURCE.CPP */

/**
 * Adds one reference to a cached resource.
 *
 * @behavior Raises count and sets flag 0x100.
 * @param node Resource to hold.
 */
static inline void addref(CachedResource *node) {
    node->count += 1;
    node->flags |= 0x100;
}

/**
 * Marks a resource as used this frame.
 *
 * @behavior Stores the frame stamp and moves the node to the head of the recency list.
 * @param node Resource that was used.
 */
static inline void stamp(CachedResource *node) {
    node->stamp = g_resourceCacheManager.frameSlot.queues.activity.count;
    List_MoveIntrusiveToHead(&g_resourceCacheManager.compaction.entries, node);
}

/**
 * Drops one reference to a cached resource.
 *
 * @behavior Lowers count and clears flag 0x100 at zero.
 * @param node Resource to let go.
 */
static inline void unref(CachedResource *node) {
    if (--node->count == 0) {
        node->flags &= ~0x100;
    }
}

/**
 * Takes the heap lock for a paired request.
 *
 * @behavior Raises g_resourceHeapLockUsers with interrupts masked and, unless it became 1, blocks on the heap lock queue.
 */
static inline void acquire(void) {
    u32 token = __osDisableInt();
    s32 counter = g_resourceHeapLockUsers + 1;

    g_resourceHeapLockUsers = counter;
    if (counter != 1) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
}

/**
 * Releases the heap lock of a paired request.
 *
 * @behavior Lowers g_resourceHeapLockUsers with interrupts masked and, unless it reached 0, posts to the heap lock queue.
 */
static inline void release(void) {
    u32 token = __osDisableInt();
    s32 counter = g_resourceHeapLockUsers - 1;

    g_resourceHeapLockUsers = counter;
    if (counter != 0) {
        __osRestoreInt(token);
        osSendMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
}

/**
 * Takes the heap lock for the completion worker.
 *
 * @behavior Raises g_resourceHeapLockUsers with interrupts masked and, unless it became 1, blocks on the heap lock queue.
 */
static inline void lock(void) {
    u32 token = __osDisableInt();
    s32 counter = g_resourceHeapLockUsers + 1;

    g_resourceHeapLockUsers = counter;
    if (counter != 1) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
}

/**
 * Releases the heap lock of the completion worker.
 *
 * @behavior Lowers g_resourceHeapLockUsers with interrupts masked and, unless it reached 0, posts to the heap lock queue.
 */
static inline void unlock(void) {
    u32 token = __osDisableInt();
    s32 counter = g_resourceHeapLockUsers - 1;

    g_resourceHeapLockUsers = counter;
    if (counter != 0) {
        __osRestoreInt(token);
        osSendMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
}

/**
 * Returns a resource built from two input resources, building it when not cached.
 *
 * @behavior A registered key returns its node with a new reference. Unless the key is in flight, a request holding both inputs, each referenced, is filled and queued. It is then built by the resource worker, waiting when async is nonzero, else submitted without waiting; a failed submit drops both references and recycles the request.
 * @param cacheContext Unused.
 * @param key Resource key.
 * @param first First input node, or NULL.
 * @param second Second input node, or NULL.
 * @param mode Allocation flags stored on the request.
 * @param owner Word stored on the request.
 * @param tag Build step run by the resource worker.
 * @param spare Unused.
 * @param async Despite the name, nonzero builds before returning; also forced by the activity flag.
 * @return The resource node when available now, otherwise NULL.
 * @note The manager MUST stay one object so the compiler can reach its lock queue from any member already in a base
 *    register. g_resourceHeapLockUsers MUST stay a separate symbol: each reference materialises its own address.
 */
CachedResource *Cache_RequestPairedResource(s32 cacheContext, s32 key, CachedResource *first, CachedResource *second, s32 mode, void *owner,
    void *tag, void *spare, s32 async) {
    ResourceHashEntry *node;
    ResourceLoadRequest *found;
    ResourceLoadRequest **out;
    ResourceLoadRequest *scan;
    s32 busy;

    acquire();

    out = &found;
    node = (ResourceHashEntry *)((s32)g_resourceHashBuckets +
        ((((key << 5) ^ ((u32)key >> 1) ^ ((u32)key >> 9) ^
        ((u32)key >> 17)) & g_resourceHashEvenIndexMask) * 16));
    if (node->key != key) {
        goto not_initial;
    }
    found = node->value;
    goto done;
    loop_found:
    *out = node->value;
    goto done;
    not_initial:
    found = 0;
    if (node == 0) {
        goto done;
    }
    loop:
    if (node->key == key) {
        goto loop_found;
    }
    node = node->next;
    if (node != 0) {
        goto loop;
    }
    done:

    busy = 0;
    if (found != 0) {
        addref(found->node);
        stamp(found->node);
        release();
        return found->node;
    }

    async |= g_resourceRequestManager.activity.active;
    scan = g_resourceRequestManager.active.head;
    while (scan != 0) {
        if (scan->key == key) {
            busy = 1;
            break;
        }
        scan = scan->next;
    }
    if (busy == 0) {
        found = Cache_AcquireLoadRequestWithEviction(0, mode);
        if (found != 0) {
            found->key = key;
            found->priority = 0;
            found->owner = (s32)owner;
            found->tag = tag;
            found->mode = mode;
            found->node = first;
            found->extra = second;

            if (first != 0) {
                addref(first);
            }
            if (second != 0) {
                addref(second);
            }

            List_RemoveIntrusive(&g_resourceRequestManager.pending, found);
            List_AppendIntrusive(&g_resourceRequestManager.active, found);
            release();

            if (async != 0) {
                found->flags &= ~0xE;
                Cache_SubmitResourceLoadAndWait(&g_resourceCacheWorker, found);
                acquire();
                found = Cache_FinalizeResourceLoad(0, found, 0);
                release();
                if (found != 0) {
                    return found->node;
                }
                return 0;
            }

            if (Cache_TrySubmitResourceLoad(&g_resourceCacheWorker, found, &g_resourceRequestManager) == 0) {
                acquire();
                if (first != 0) {
                    unref(first);
                }
                if (second != 0) {
                    unref(second);
                }
                List_RemoveIntrusive(&g_resourceRequestManager.active, found);
                List_PrependIntrusive(&g_resourceRequestManager.pending, found);
                Cache_RecycleLoadRequest(0, found);
                release();
            }
            return 0;
        }
    }
    release();
    return 0;
}

/**
 * Thread body that finishes resource loads and frame slot releases.
 *
 * @behavior Loops on the request manager queue. A message below 2 acknowledges that frame slot. Otherwise it clears request flag 2; with flag 8 it submits the post-load step and, on failure, drops all node references, frees the node unless locked and recycles the request. Without flag 8 it registers the load and drops one reference.
 * @param arg Unused.
 */
void Cache_RunResourceCompletionWorker(void *arg) {
    RequestCacheRunResourceCompletionWorker *request;
    NodeCacheRunResourceCompletionWorker *node;
    s32 flags;

    for (;;) {
        osRecvMesg(&g_resourceRequestManager, &request, 1);
        if ((u32)request < 2) {
            lock();
            Cache_AcknowledgeResourceSlotRelease(0, request);
            unlock();
        } else {
            request->flags &= ~2;
            flags = request->flags;
            if (flags & 8) {
                request->flags = flags & ~8;
                if (Cache_TrySubmitResourceLoad(&g_resourceCacheWorker, request, &g_resourceRequestManager) == 0) {
                    lock();
                    List_RemoveIntrusive(&g_resourceRequestManager.active, request);
                    List_PrependIntrusive(&g_resourceRequestManager.pending, request);
                    node = request->node;
                    node->flags &= ~2;
                    while (node->count != 0) {
                        do {
                        } while (--node->count != 0);
                        node->flags &= ~0x100;
                    }
                    if (!(node->flags & 0x702)) {
                        Cache_DetachResourceRequest(0, node);
                        Heap_FreeAllocation(&g_runtimeHeap, node->data);
                        Cache_ReleasePendingResourceEntry(0, node);
                    }
                    Cache_RecycleLoadRequest(0, request);
                    unlock();
                }
            } else {
                request->flags = flags & ~4;
                lock();
                Cache_FinalizeResourceLoad(0, request, 1);
                unlock();
            }
        }
    }
}

/* CACHE_DRAWMEMORYUSAGE.CPP */

/**
 * Looks up the load request registered under a key.
 *
 * @behavior Checks the home hash bucket, then its collision chain. Writes only out.
 * @param key Resource key.
 * @param out Receives the request, or NULL when the key is not registered.
 * @note The caller MUST hold the heap lock.
 */
static inline void find(s32 key, ResourceLoadRequest **out) {
    CacheHashEntry *node = g_resourceHashBuckets + (((key << 5) ^ ((u32)key >> 1) ^ ((u32)key >> 9) ^ ((u32)key >> 17)) & g_resourceHashEvenIndexMask);

    if (node->key == key) {
        *out = node->value;
        return;
    }
    *out = 0;
    while (node != 0) {
        if (node->key == key) {
            *out = node->value;
            return;
        }
        node = node->next;
    }
}

/**
 * Returns a resource node to the free node stack.
 *
 * @behavior Unlinks it from the recency and address lists, clears the compaction cursor if it points there, zeroes its flags and pushes it. The heap block is not freed.
 * @param node Address of the node.
 * @note The caller MUST hold the heap lock.
 */
static inline void release_cache_drawmemoryusage(s32 node) {
    List_RemoveIntrusive(&g_resourceCacheManager.compaction.entries, (void *)node);
    if (((CachedResource *)node)->flags & 0x1000) {
        List_RemoveIntrusive(&g_resourceCacheManager.compaction.recent, (void *)node);
    }
    if (g_resourceCacheManager.compaction.cursor == (CacheEvictionNode *)node) {
        g_resourceCacheManager.compaction.cursor = 0;
    }
    ((CachedResource *)node)->flags = 0;
    g_resourceCacheManager.slots[g_resourceCacheManager.frameSlot.queues.freeNodeCount] = (void *)node;
    g_resourceCacheManager.frameSlot.queues.freeNodeCount += 1;
}

/**
 * Registers a loaded request under its key, resolving duplicates.
 *
 * @behavior Moves the request off the in-flight list. Against an existing entry for the key the larger byte count wins (the existing one on a tie); the loser is recycled and its block freed, unless a replaced node is locked. The winner is hashed and owns its node. A request without a node is recycled.
 * @param cacheContext Unused.
 * @param request Request that finished loading.
 * @param dropReference Nonzero to drop one reference of the newly registered node.
 * @return The request now registered for the key, or NULL when the request had no node.
 * @note The caller MUST hold the heap lock.
 */
ResourceLoadRequest *Cache_FinalizeResourceLoad(s32 cacheContext, ResourceLoadRequest *request, s32 dropReference) {
    ResourceLoadRequest *existing;
    CachedResource *node;

    List_RemoveIntrusive(&g_resourceCacheManager.frameSlot.queues.active, request);
    List_PrependIntrusive(&g_resourceCacheManager.frameSlot.queues.pending, request);
    if (request->node != 0) {
        find(request->key, &existing);
        if (existing != 0) {
            if (existing->priority < request->priority) {
                HashTable_RemoveResourceByKey(existing->key);
                existing->node->owner = 0;
                if (!(existing->node->flags & 0x702)) {
                    Heap_FreeAllocation(&g_runtimeHeap, existing->node->data);
                    release_cache_drawmemoryusage((s32)existing->node);
                }
                Cache_RecycleLoadRequest(0, existing);
            } else {
                Heap_FreeAllocation(&g_runtimeHeap, request->node->data);
                release_cache_drawmemoryusage((s32)request->node);
                Cache_RecycleLoadRequest(0, request);
                return existing;
            }
        }
        HashTable_SetResourceByKey(request->key, request);
        request->node->owner = request;
        if (dropReference != 0) {
            node = request->node;
            if (--node->count == 0) {
                node->flags &= ~0x100;
            }
        }
        return request;
    }
    Cache_RecycleLoadRequest(0, request);
    return 0;
}


/**
 * Views the main heap through its heap record.
 *
 * @behavior Casts g_runtimeHeap, which other units declare as a plain byte.
 * @return The main heap.
 */
static inline struct Heap *mainHeap(void) {
    return (struct Heap *)&g_runtimeHeap;
}

/* Band edge shades: half (darker) and one and a half (brighter) of a colour channel, clamped to 255. */
#define DARKEN(c) ((s32)((u32)(c) >> 1) < 0x100 ? (s32)((u32)(c) >> 1) : 0xFF)
#define BRIGHTEN(c) ((((c) * 3) >> 1) > 0xFF ? 0xFF : (((c) * 3) >> 1))

/**
 * Takes the heap lock for the memory display.
 *
 * @behavior Raises g_resourceHeapLockUsers with interrupts masked and, unless it became 1, blocks on the heap lock queue.
 */
static inline void lock_cache_drawmemoryusage(void) {
    u32 token = __osDisableInt();
    s32 counter = g_resourceHeapLockUsers + 1;

    g_resourceHeapLockUsers = counter;
    if (counter != 1) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
}

/**
 * Releases the heap lock of the memory display.
 *
 * @behavior Lowers g_resourceHeapLockUsers with interrupts masked and, unless it reached 0, posts to the heap lock queue.
 */
static inline void unlock_cache_drawmemoryusage(void) {
    u32 token = __osDisableInt();
    s32 counter = g_resourceHeapLockUsers - 1;

    g_resourceHeapLockUsers = counter;
    if (counter != 0) {
        __osRestoreInt(token);
        osSendMesg(&g_resourceRequestManager.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
}

/**
 * Draws a debug bar of runtime heap usage into a rectangle.
 *
 * @behavior Appends display list commands: a grey frame, the region below the first block in olive, then each resource by address (flag 1 yellow, referenced red, slot-protected blue, else green), referenced non-fixed ones last. Unlocked nodes five or more frames stale get a white inset. Holds the heap lock while walking.
 * @param cacheContext Unused.
 * @param left Left edge in pixels.
 * @param top Top edge in pixels.
 * @param right Right edge in pixels.
 * @param bottom Bottom edge in pixels.
 */
void Cache_DrawMemoryUsage(s32 cacheContext, s32 left, s32 top, s32 right, s32 bottom) {
    struct HeapAllocationBlock *span;
    CacheEvictionNode *node;
    u32 total;
    s32 pass;
    s32 select;
    s32 lo;
    s32 hi;
    s32 r;
    s32 g;
    s32 b;
    u32 base;

    gDPPipeSync(g_displayListCursor++);
    gDPSetCycleType(g_displayListCursor++, G_CYC_1CYCLE);
    Geometry_SetCombineMode(25);
    Geometry_SetModePreset(21);
    gDPSetPrimColor(g_displayListCursor++, 0, 0, 0xA0, 0xA0, 0xA0, 0x00);
    gDPFillRectangle(g_displayListCursor++, left - 1, top - 1, right + 1, bottom + 1);
    Geometry_SetModePreset(27);
    gDPSetPrimColor(g_displayListCursor++, 0, 0, 0xA0, 0xA0, 0xA0, 0xFF);
    gDPFillRectangle(g_displayListCursor++, left, top, right, bottom);

    lock_cache_drawmemoryusage();

    base = K0BASE;
    span = mainHeap()->first;
    total = (u32)span - base;
    for (; span != 0; span = span->next) {
        total += span->size + span->free;
    }

    gDPSetPrimColor(g_displayListCursor++, 0, 0, 0x64, 0x64, 0x00, 0xFF);
    hi = bottom - ((u32)(((u32)mainHeap()->first - base) * (bottom - top)) / total) - 1;
    gDPFillRectangle(g_displayListCursor++, left, hi, right, bottom + 1);

    for (pass = 0; pass < 2; pass++) {
        for (node = g_resourcesByAddress.head; node != 0; node = node->next) {
            if (pass != 0) {
                select = (node->flags & 0x101) == 0x100;
            } else {
                select = (node->flags & 0x101) != 0x100;
            }
            if (select == 0) {
                continue;
            }

            if (node->flags & 1) { r = 255; g = 255; b = 0; }
            else if (node->flags & 0x100) { r = 255; g = 0; b = 0; }
            else if (node->flags & 0x600) { r = 0; g = 0; b = 255; }
            else { r = 0; g = 255; b = 0; }

            gDPSetPrimColor(g_displayListCursor++, 0, 0, r, g, b, 0xFF);
            hi = bottom - ((u32)(((node->start + node->end) - base) * (bottom - top)) / total) - 1;
            lo = bottom - ((u32)(((node->start - base) - 32) * (bottom - top)) / total) - 1;
            if (hi < lo) {
                gDPFillRectangle(g_displayListCursor++, left, hi, right, lo);
            }
            gDPSetPrimColor(g_displayListCursor++, 0, 0, DARKEN(r), DARKEN(g), DARKEN(b), 0xFF);
            gDPFillRectangle(g_displayListCursor++, left, lo - 1, right, lo);

            if (!(node->flags & 0x702)) {
                r = g = b = 0xFF;
                if ((u32)(g_resourceCacheManager.frameSlot.queues.activity.count - node->stamp) >= 5U) {
                    gDPSetPrimColor(g_displayListCursor++, 0, 0, r, g, b, 255);
                    if (hi < lo) {
                        gDPFillRectangle(g_displayListCursor++, left + 8, hi, right, lo);
                    }
                    gDPSetPrimColor(g_displayListCursor++, 0, 0, BRIGHTEN(r), BRIGHTEN(g), BRIGHTEN(b), 255);
                    gDPFillRectangle(g_displayListCursor++, left + 8, lo - 1, right, lo);
                }
            }
        }
    }

    unlock_cache_drawmemoryusage();
}

/* Keep this source unit's macros local to its body. */
#undef BRIGHTEN
#undef DARKEN

/* CACHE_ALLOCATEMEMORY.CPP */

/**
 * Allocates a fixed block from the resource heap, evicting and compacting if needed.
 *
 * @behavior Allocates size + 16 bytes as a node with flags 0x33. On failure it waits for frame slots, evicts every unlocked resource, compacts and retries once. Stores the node pointer at the start of the block.
 * @param size Payload size in bytes.
 * @return The address 16 bytes into the block, or NULL when both attempts fail.
 * @note Release it with Cache_FreeMemory.
 */
struct Record *Cache_AllocateMemory(s32 size) {
    struct FrontendVideoModeParameters *node;
    struct FrontendVideoModeParameters *current;
    s32 allocation_size;
    s32 counter;
    s32 counter2;
    s32 counter3;
    s32 counter4;
    s32 payload;
    struct Record *result;
    u32 token;
    u32 token2;
    u32 token3;
    u32 token4;

    allocation_size = size + 16;
    token = __osDisableInt();
    counter = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = counter;
    if (counter != 1) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
    node = Cache_AllocateResourceNodeStorage(0, allocation_size, 51U, (void *)s_allocText);
    token2 = __osDisableInt();
    counter2 = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = counter2;
    if (counter2 != 0) {
        __osRestoreInt(token2);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        current = node;
    } else {
        __osRestoreInt(token2);
        current = node;
    }
    if (current == 0) {
        token3 = __osDisableInt();
        counter3 = g_resourceHeapLockUsers + 1;
        g_resourceHeapLockUsers = counter3;
        if (counter3 != 1) {
            __osRestoreInt(token3);
            osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
        } else {
            __osRestoreInt(token3);
        }
        Cache_WaitForResourceSlotRelease(0);
        do {
        } while (Cache_SelectAllocationCandidate(0, 0, 0) != 0);
        Cache_CompactResourceHeap(0, 1);
        token4 = __osDisableInt();
        counter4 = g_resourceHeapLockUsers - 1;
        g_resourceHeapLockUsers = counter4;
        if (counter4 != 0) {
            __osRestoreInt(token4);
            osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        } else {
            __osRestoreInt(token4);
        }
        token3 = __osDisableInt();
        counter3 = g_resourceHeapLockUsers + 1;
        g_resourceHeapLockUsers = counter3;
        if (counter3 != 1) {
            __osRestoreInt(token3);
            osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
        } else {
            __osRestoreInt(token3);
        }
        node = Cache_AllocateResourceNodeStorage(0, allocation_size, 51U, (void *)s_allocText);
        token2 = __osDisableInt();
        counter2 = g_resourceHeapLockUsers - 1;
        g_resourceHeapLockUsers = counter2;
        if (counter2 != 0) {
            __osRestoreInt(token2);
            osSendMesg(&g_resourceHeapLockQueue, 0, 1);
            current = node;
        } else {
            __osRestoreInt(token2);
            current = node;
        }
    }
    if (current != 0) {
        payload = current->width;
        result = (struct Record *)(payload + 16);
        *(struct FrontendVideoModeParameters **)payload = current;
        return result;
    }
    return 0;
}

/**
 * Tests whether a cached resource is referenced.
 *
 * @behavior Reads flag 0x100; writes nothing.
 * @param resource Resource node.
 * @return 0x100 when referenced, otherwise 0.
 */
int Cache_IsResourceRetained(void *resource) {
    return ((CacheResourceNode *)resource)->flags & 0x100;
}

/**
 * Adds one reference to a cached resource without locking.
 *
 * @behavior Raises the reference count and sets flag 0x100.
 * @param resource Resource node.
 */
void Cache_RetainResource(CacheResourceNode *resource) {
    resource->references = resource->references + 1;
    resource->flags = resource->flags | 0x100;
}

/**
 * Drops one reference from a cached resource without locking.
 *
 * @behavior Lowers the reference count and clears flag 0x100 at zero.
 * @param resource Resource node with at least one reference.
 */
void Cache_ReleaseResourceReference(CacheResourceNode *resource) {
    s32 remainingReferences;
    remainingReferences = resource->references - 1;
    resource->references = remainingReferences;
    if (remainingReferences == 0) {
        resource->flags = (s32) (resource->flags & ~0x100);
    }
}

/* CACHE_RUNCOMPACTIONPASSES.CPP */

/**
 * Runs the per-frame cache upkeep and incremental heap compaction.
 *
 * @behavior Advances the frame stamp; US decrements a nonzero activity flag while other builds set it to 1. Then, under the heap lock, runs ten single-node compaction passes.
 * @param cacheContext Unused.
 */
void Cache_RunCompactionPasses(s32 cacheContext) {
    s32 pendingPasses;
    s32 remainingPasses;
    u32 mask;
    u32 interruptMask;
    s32 passIndex;
    ResourceManagerState *resourceManager;
    void *queueAddress;
    OSMesgQueue *receive;
    OSMesgQueue *send;

    resourceManager = &g_resourceCacheManager.frameSlot.queues.activity;
#if defined(VERSION_US)
    if (resourceManager->active != 0) {
        resourceManager->active--;
    }
    resourceManager->count++;
    mask = __osDisableInt();
    pendingPasses = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = pendingPasses;
    if (pendingPasses != 1) {
        __osRestoreInt(mask);
        queueAddress = &g_resourceCacheManager.frameSlot.queues.heapLockQueue;
        receive = queueAddress;
        osRecvMesg(receive, 0, 1);
#else
        passIndex = 1;
        resourceManager->active = passIndex;
        resourceManager->count += passIndex;
        mask = __osDisableInt();
        pendingPasses = g_resourceHeapLockUsers + passIndex;
        g_resourceHeapLockUsers = pendingPasses;
        if (pendingPasses != passIndex) {
            __osRestoreInt(mask);
            queueAddress = &g_resourceCacheManager.frameSlot.queues.heapLockQueue;
            receive = queueAddress;
            osRecvMesg(receive, 0, passIndex);
#endif
            passIndex = 0;
        } else {
            __osRestoreInt(mask);
            passIndex = 0;
        }
        do {
            Cache_CompactResourceHeap(0, 0);
            passIndex++;
        } while (passIndex < 10);
        interruptMask = __osDisableInt();
        remainingPasses = g_resourceHeapLockUsers - 1;
        g_resourceHeapLockUsers = remainingPasses;
        if (remainingPasses != 0) {
            __osRestoreInt(interruptMask);
            queueAddress = &g_resourceHeapLockQueue;
            send = queueAddress;
            osSendMesg(send, 0, 1);
        } else {
            __osRestoreInt(interruptMask);
        }
    }

/* CACHE_ALLOCATERESOURCEAT.CPP */

/**
 * Allocates an uncached resource node with a heap block under the heap lock.
 *
 * @behavior Calls Cache_AllocateResourceNodeStorage while holding the lock.
 * @param unusedCache Unused.
 * @param byteCount Block size in bytes.
 * @param allocationFlags Node flags; 0x20 allocates from the back.
 * @param context Forwarded to the storage helper, which ignores it.
 * @return A node holding one reference whose data field is the payload, or NULL.
 */
struct CacheResourceNode *Cache_AllocateResource(s32 unusedCache, s32 byteCount, u32 allocationFlags, const void *context) {
    struct CacheResourceNode *resource;
    s32 lockUsers;
    s32 remainingLockUsers;
    u32 mask;
    u32 unlockInterruptMask;
    s32 requestedBytes;
    u32 requestedFlags;
    const void *evictedResource;

    requestedBytes = byteCount;
    requestedFlags = allocationFlags;
    evictedResource = context;
    mask = __osDisableInt();
    lockUsers = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockUsers;
    if (lockUsers != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    resource = Cache_AllocateResourceNodeStorage(0, requestedBytes, requestedFlags, evictedResource);
    unlockInterruptMask = __osDisableInt();
    remainingLockUsers = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = remainingLockUsers;
    if (remainingLockUsers != 0) {
        __osRestoreInt(unlockInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(unlockInterruptMask);
    }
    return resource;
}

/**
 * Allocates a fixed resource block at a requested heap address.
 *
 * @behavior Under the heap lock takes a node, allocates at the address, marks it with flags 3 and inserts it in the address list; on heap failure the node is returned to the pool.
 * @param address Unused.
 * @param requestedAddress Heap address to allocate at.
 * @param byteCount Block size in bytes.
 * @param name Unused.
 * @return The node, without a reference, or NULL.
 */
struct CacheResourceNode *Cache_AllocateResourceAt(void *address, void *requestedAddress, s32 byteCount, char *name) {
    struct CacheResourceNode *allocatedResource;
    s32 allocatedAddress;
    s32 lockClaimCount;
    s32 lockReleaseCount;
    u32 mask;
    u32 releaseInterruptMask;

    mask = __osDisableInt();
    lockClaimCount = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    allocatedResource = Cache_AcquireResourceNodeWithEviction(0, 0U);
    if (allocatedResource != 0) {
        allocatedAddress = Heap_AllocateAtAddress(&g_runtimeHeap, requestedAddress, byteCount);
        allocatedResource->data = allocatedAddress;
        if (allocatedAddress != 0) {
            allocatedResource->size = byteCount;
            allocatedResource->flags |= 3;
            Cache_InsertResourceByAddress(0, allocatedResource);
        } else {
            Cache_ReleasePendingResourceEntry(0, allocatedResource);
            allocatedResource = 0;
        }
    }
    releaseInterruptMask = __osDisableInt();
    lockReleaseCount = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = lockReleaseCount;
    if (lockReleaseCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(releaseInterruptMask);
    }
    return allocatedResource;
}

/**
 * Takes a reference on a resource and marks it used, under the heap lock.
 *
 * @behavior Stamps the node, moves it to the head of the recency list, raises its references and sets flag 0x100.
 * @param cacheContext Unused.
 * @param resource Resource node.
 */
void Cache_LockResource(void *cacheContext, CacheResourceNode *resource) {
    s32 lockUsers;
    s32 remainingLockUsers;
    u32 mask;
    u32 unlockInterruptMask;
    CacheResourceNode *resourceNode;

    resourceNode = resource;
    mask = __osDisableInt();
    lockUsers = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockUsers;
    if (lockUsers != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    Cache_TouchResource(0, resourceNode);
    resourceNode->references += 1;
    resourceNode->flags |= 0x100;
    unlockInterruptMask = __osDisableInt();
    remainingLockUsers = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = remainingLockUsers;
    if (remainingLockUsers != 0) {
        __osRestoreInt(unlockInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(unlockInterruptMask);
}

/**
 * Drops a reference on a resource under the heap lock.
 *
 * @behavior Lowers the references and clears flag 0x100 at zero.
 * @param cacheContext Unused.
 * @param resource Resource node with at least one reference.
 */
void Cache_UnlockResource(void *cacheContext, CacheResourceNode *resource) {
    s32 lockUsers;
    s32 remainingLockUsers;
    u32 mask;
    u32 unlockInterruptMask;
    CacheResourceNode *resourceNode;

    resourceNode = resource;
    mask = __osDisableInt();
    lockUsers = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockUsers;
    if (lockUsers != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    resourceNode->references -= 1;
    if (resourceNode->references == 0) {
        resourceNode->flags &= ~0x100;
    }
    unlockInterruptMask = __osDisableInt();
    remainingLockUsers = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = remainingLockUsers;
    if (remainingLockUsers != 0) {
        __osRestoreInt(unlockInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(unlockInterruptMask);
}

/**
 * Releases a resource completely under the heap lock.
 *
 * @behavior Calls Cache_ReleaseResourceCompletely.
 * @param cacheContext Unused.
 * @param resource Resource node.
 */
void Cache_ReleaseResource(void *cacheContext, void *resource) {
    s32 lockUsers;
    s32 remainingLockUsers;
    u32 mask;
    u32 unlockInterruptMask;

    mask = __osDisableInt();
    lockUsers = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockUsers;
    if (lockUsers != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    Cache_ReleaseResourceCompletely(0, resource);
    unlockInterruptMask = __osDisableInt();
    remainingLockUsers = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = remainingLockUsers;
    if (remainingLockUsers != 0) {
        __osRestoreInt(unlockInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(unlockInterruptMask);
}

/**
 * Evicts every unlocked resource and compacts the heap.
 *
 * @behavior Under the heap lock waits for the frame slots, evicts until nothing more frees, including recently used nodes, and compacts the whole heap.
 * @param unusedHeap Unused.
 */
void Cache_DrainAndCompactResources(s32 unusedHeap) {
    s32 lockUsers;
    s32 remainingLockUsers;
    u32 mask;
    u32 unlockInterruptMask;

    mask = __osDisableInt();
    lockUsers = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockUsers;
    if (lockUsers != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    Cache_WaitForResourceSlotRelease(0);
    while (Cache_SelectAllocationCandidate(0, 0, 0) != 0) {
    }
    Cache_CompactResourceHeap(0, 1);
    unlockInterruptMask = __osDisableInt();
    remainingLockUsers = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = remainingLockUsers;
    if (remainingLockUsers != 0) {
        __osRestoreInt(unlockInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(unlockInterruptMask);
}

/**
 * Starts protecting resources for a frame slot.
 *
 * @behavior Under the heap lock stores the selected slot and sets its protected flag.
 * @param cacheContext Unused.
 * @param resourceSlot Frame resource slot, 0 or 1.
 */
void Cache_SelectResourceSlot(s32 cacheContext, s32 resourceSlot) {
    s32 lockClaimCount;
    s32 lockReleaseCount;
    ResourceLockState *base;
    u32 mask;
    u32 releaseInterruptMask;

    mask = __osDisableInt();
    lockClaimCount = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceSlotLockState.queues.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    base = &g_resourceSlotLockState;
    base->slot = resourceSlot;
    g_resourceSlotProtected[resourceSlot] = 1;
    releaseInterruptMask = __osDisableInt();
    lockReleaseCount = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = lockReleaseCount;
    if (lockReleaseCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(&base->queues.heapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(releaseInterruptMask);
}

/**
 * Ends marking for the selected frame slot.
 *
 * @behavior Under the heap lock reads the selected slot's protected flag and sets the selection to -1.
 * @return The protected flag, 0 when a slot wait cleared it.
 * @note A slot MUST be selected. Frame submission calls it through an old-style declaration that passes a zero.
 */
s32 Cache_FinishResourceSlot(void) {
    s32 lockClaimCount;
    s32 lockReleaseCount;
    ResourceLockState *base;
    u32 mask;
    u32 releaseInterruptMask;
    s32 result;
    int *slot;

    mask = __osDisableInt();
    lockClaimCount = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg((&g_resourceSlotLockState.queues.heapLockQueue), 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    base = &g_resourceSlotLockState;
    slot = &g_resourceSlotProtected[base->slot];
    result = *slot;
    base->slot = -1;
    releaseInterruptMask = __osDisableInt();
    lockReleaseCount = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = lockReleaseCount;
    if (lockReleaseCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(&base->queues.heapLockQueue, 0, 1);
    } else {
        __osRestoreInt(releaseInterruptMask);
    }
    return result;
}

/**
 * Protects a resource until the selected frame slot is released.
 *
 * @behavior Under the heap lock, when the selected slot is protected and the node lacks its bit (0x200 slot 0, 0x400 slot 1), sets it and counts it in the slot activity.
 * @param cacheContext Unused.
 * @param resource Resource node.
 * @hazard With no slot selected (-1) it reads g_resourceSlotProtected out of bounds.
 */
void Cache_MarkResourceInUse(s32 cacheContext, CacheResourceNode *resource) {
    s32 index;
    s32 mask;
    s32 flags;
    s32 counter;
    s32 counter2;
    ResourceLockState *base;
    u32 token;
    u32 token2;

    base = &g_resourceSlotLockState;
    index = base->slot;
    token = __osDisableInt();
    counter = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = counter;
    if (counter != 1) {
        __osRestoreInt(token);
        osRecvMesg((&base->queues.heapLockQueue), 0, 1);
    } else {
        __osRestoreInt(token);
    }

    if (g_resourceSlotProtected[index] != 0) {
        mask = 0x200;
        if (index != 0) {
            mask = 0x400;
        }
        flags = resource->flags;
        if (!(flags & mask)) {
            resource->flags = flags | mask;
            g_resourceSlotActivity[index]++;
        }
    }

    token2 = __osDisableInt();
    counter2 = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = counter2;
    if (counter2 != 0) {
        __osRestoreInt(token2);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(token2);
}

/* CACHE.CPP */

/**
 * Tells the completion worker that a frame slot finished.
 *
 * @behavior Posts the value to the request manager queue, waiting if full.
 * @param unusedCache Unused.
 * @param message Frame resource slot, 0 or 1.
 */
void Cache_SendCompletionMessage(s32 unusedCache, s32 message)
{
    osSendMesg(&g_resourceRequestManager.requests, message, 1);
}

/**
 * Releases the resource a handle holds and stores a replacement.
 *
 * @behavior Under the heap lock clears flag 2, drops all references, frees and recycles the node unless flags 0x702 remain, then writes replacement through handle.
 * @param cacheContext Unused.
 * @param handle Slot holding a non-null node, such as a load request's node field.
 * @param replacement New node, or NULL.
 */
void Cache_ReplaceResourceBlock(s32 cacheContext, struct CacheResourceNode **handle, struct CacheResourceNode *replacement) {
    s32 counter;
    s32 counter2;
    s32 count;
    struct CacheResourceNode *node;
    u32 token;
    u32 token2;

    token = __osDisableInt();
    counter = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = counter;
    if (counter != 1) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }

    node = *handle;
    node->flags &= ~2;
    if (node->references != 0) {
        loop_1:
        do {
            count = node->references - 1;
            node->references = count;
            if (count != 0) {
                goto loop_1;
            }
            node->flags &= ~0x100;
        } while (node->references != 0);
    }
    if (!(node->flags & 0x702)) {
        Cache_DetachResourceRequest(0, node);
        Heap_FreeAllocation(&g_runtimeHeap, node->data);
        Cache_ReleasePendingResourceEntry(0, node);
    }
    *handle = replacement;

    token2 = __osDisableInt();
    counter2 = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = counter2;
    if (counter2 != 0) {
        __osRestoreInt(token2);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(token2);
}

/**
 * Releases both inputs of a paired request and installs its result.
 *
 * @behavior Under the heap lock drops one reference from each non-null node of the pair, then stores the replacement as first. second keeps its old pointer.
 * @param unusedCache Unused.
 * @param resourcePair Pair of nodes, the node and extra fields of a paired request.
 * @param replacementResource Built resource node.
 */
void Cache_ReplaceResourcePairFirst(s32 unusedCache, ResourceNodePair *resourcePair, CacheResourceNode *replacementResource) {
    s32 lockClaimCount;
    s32 lockReleaseCount;
    u32 mask;
    u32 releaseInterruptMask;
    ResourceNodePair *pairToUpdate;
    CacheResourceNode *newFirstResource;
    CacheResourceNode *node;

    pairToUpdate = resourcePair;
    newFirstResource = replacementResource;
    mask = __osDisableInt();
    lockClaimCount = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }

    node = pairToUpdate->first;
    if (node != 0) {
        node->references -= 1;
        if (node->references == 0) {
            node->flags &= ~0x100;
        }
    }
    node = pairToUpdate->second;
    if (node != 0) {
        node->references -= 1;
        if (node->references == 0) {
            node->flags &= ~0x100;
        }
    }
    pairToUpdate->first = newFirstResource;

    releaseInterruptMask = __osDisableInt();
    lockReleaseCount = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = lockReleaseCount;
    if (lockReleaseCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(releaseInterruptMask);
}

/**
 * Marks a registered resource as used without referencing it.
 *
 * @behavior Under the heap lock looks the key up and, on a hit, stamps the node and moves it to the head of the recency list.
 * @param unusedCache Unused.
 * @param resourceKey Resource key.
 */
void Cache_TouchResourceByKey(s32 unusedCache, s32 resourceKey) {
    s32 lockClaimCount;
    s32 lockReleaseCount;
    u32 mask;
    u32 releaseInterruptMask;
    HashNode *node;
    void *value;
    void **out;

    mask = __osDisableInt();
    lockClaimCount = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }

    out = &value;
    node = (HashNode *)((s32)g_resourceHashBuckets +
        ((((resourceKey << 5) ^ ((u32)resourceKey >> 1) ^ ((u32)resourceKey >> 9) ^
        ((u32)resourceKey >> 17)) & g_resourceHashEvenIndexMask) * 16));
    if (node->key != resourceKey) {
        goto not_initial;
    }
    value = node->value;
    goto found;
    loop_found:
    *out = node->value;
    goto found;
    not_initial:
    value = 0;
    if (node == 0) {
        goto found;
    }
    loop:
    if (node->key == resourceKey) {
        goto loop_found;
    }
    node = node->next;
    if (node != 0) {
        goto loop;
    }
    found:

    if (value != 0) {
        void *object = *(void **)value;
        ((CachedResource *)object)->stamp = g_resourceCacheFrameStamp;
        List_MoveIntrusiveToHead(&g_resourceRecencyList, object);
    }

    releaseInterruptMask = __osDisableInt();
    lockReleaseCount = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = lockReleaseCount;
    if (lockReleaseCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(releaseInterruptMask);
}

/**
 * Loads a resource whose first word gives its length in words.
 *
 * @behavior Requests 4 bytes at the key address, reads the count, releases that node and requests count * 4 + 15 rounded down to 8 bytes with loadTag.
 * @param unusedCache Unused.
 * @param resourceHandle Receives the data address on success.
 * @param resourceKey Cartridge address, also the key.
 * @param loadTag Post-load step of the full load, or NULL.
 * @param direct Nonzero to load synchronously.
 * @return The resource node, or NULL when either request is not available.
 */
void **Cache_RequestWordCountedResource(s32 unusedCache, void **resourceHandle, s32 resourceKey, void *loadTag, s32 direct) {
    void **resource;
    s32 size;
    s32 counter;
    s32 counter2;
    u32 token;
    u32 token2;

    resource = Cache_RequestResource(0, resourceKey, resourceKey, 4, 0, 0, 0, &s_headerText, direct);
    if (resource != 0) {
        size = **(s32 **)resource;
        token = __osDisableInt();
        counter = g_resourceHeapLockUsers + 1;
        g_resourceHeapLockUsers = counter;
        if (counter != 1) {
            __osRestoreInt(token);
            osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
        } else {
            __osRestoreInt(token);
        }
        Cache_ReleaseResourceCompletely(0, resource);
        token2 = __osDisableInt();
        counter2 = g_resourceHeapLockUsers - 1;
        g_resourceHeapLockUsers = counter2;
        if (counter2 != 0) {
            __osRestoreInt(token2);
            osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        } else {
            __osRestoreInt(token2);
        }
        resource = Cache_RequestResource(0, resourceKey, resourceKey, ((size * 4) + 15) & ~7,
            0, 0, 0, loadTag, direct);
        if (resource != 0) {
            *resourceHandle = *resource;
            return resource;
        }
    }
    return 0;
}

/**
 * Synchronously loads a word-counted resource with fixed, locked flags.
 *
 * @behavior Like Cache_RequestWordCountedResource with mode 27 and direct loads for both requests.
 * @param unusedCache Unused.
 * @param handle Receives the data address.
 * @param resourceKey Cartridge address, also the key.
 * @param loadTag Post-load step, or NULL.
 * @return The resource node address.
 * @hazard Neither request is checked; a failed load dereferences NULL.
 */
s32 Cache_RequestWordCountedResourcePinned(s32 unusedCache, void **handle, s32 resourceKey, void *loadTag) {
    void **resource;
    s32 size;
    s32 counter;
    s32 counter2;
    u32 token;
    u32 token2;
    s32 one = 1;

    resource = Cache_RequestResource(0, resourceKey, resourceKey, 4, 27, 0, 0, &s_headerText, one);
    size = **(s32 **)resource;
    token = __osDisableInt();
    counter = g_resourceHeapLockUsers + one;
    g_resourceHeapLockUsers = counter;
    if (counter != one) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceHeapLockQueue, 0, one);
    } else {
        __osRestoreInt(token);
    }
    Cache_ReleaseResourceCompletely(0, resource);
    token2 = __osDisableInt();
    counter2 = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = counter2;
    if (counter2 != 0) {
        __osRestoreInt(token2);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token2);
    }
    resource = Cache_RequestResource(0, resourceKey, resourceKey, ((size * 4) + 15) & ~7, 27, 0, 0, loadTag, 1);
    *handle = *resource;
    return (s32)resource;
}

/**
 * Synchronously loads one section of a cartridge pack.
 *
 * @behavior Locates the section and requests it with mode 27, keyed by its cartridge address.
 * @param unusedCache Unused.
 * @param handle Pack handle for SetN64_LocatePackSection.
 * @param sectionSelector Section selector passed to the locator.
 * @param resourceKey Pack address passed to the locator.
 * @param world Owner word of the request.
 * @param resourceTag Post-load step, or NULL.
 * @param loadTag Passed as the unused name argument.
 * @return The resource node, or NULL.
 */
void **Cache_RequestPackSection(s32 unusedCache, void *handle, s32 sectionSelector, s32 resourceKey, void *world, void *resourceTag, void *loadTag) {
    s32 sectionByteCount;
    s32 sectionSource;

    sectionSource = SetN64_LocatePackSection(handle, resourceKey, sectionSelector, &sectionByteCount);
    return (void **)Cache_RequestResource(0, sectionSource, sectionSource, sectionByteCount, 27, world, resourceTag, loadTag, 1);
}

/* CACHE_ALLOCRESOURCEBLOCK.CPP */

/**
 * Allocates the output block of a resource build under the heap lock.
 *
 * @behavior Takes a node using the request's mode flags, adds a reference, allocates the block (from the back with flag 0x20) and inserts it by address; on heap failure the node returns to the pool.
 * @param unusedCache Unused.
 * @param handle Load request whose mode supplies the flags.
 * @param total Block size in bytes.
 * @return The node, or NULL.
 */
struct CacheResourceNode *Cache_AllocResourceBlock(s32 unusedCache, void *handle, s32 total) {
    struct CacheResourceNode *node;
    s32 result;
    s32 counter;
    s32 counter2;
    u32 token;
    u32 token2;
    u32 flags;

    token = __osDisableInt();
    counter = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = counter;
    if (counter != 1) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
    flags = ((ResourceLoadRequest *)handle)->mode;
    node = Cache_AcquireResourceNodeWithEviction(0, flags);
    if (node != 0) {
        node->references++;
        node->flags |= 0x100;
        result = ((s32 (*)(s32, s32, s32, u32))Cache_AllocateHeapWithEviction)(0, total, (flags >> 5) & 1, flags);
        node->data = result;
        if (result != 0) {
            node->size = total;
            node->flags |= flags;
            Cache_InsertResourceByAddress(0, node);
        } else {
            node->references--;
            if (node->references == 0) {
                node->flags &= ~0x100;
            }
            Cache_ReleasePendingResourceEntry(0, node);
            node = 0;
        }
    }
    token2 = __osDisableInt();
    counter2 = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = counter2;
    if (counter2 != 0) {
        __osRestoreInt(token2);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token2);
    }
    return node;
}

/**
 * Allocates a locked block from the back of the heap under the heap lock.
 *
 * @behavior Takes a node, adds a reference, allocates from the back, marks flags 0x22 and inserts it by address; on heap failure the node returns to the pool.
 * @param cacheContext Unused.
 * @param handle Unused.
 * @param byteCount Block size in bytes.
 * @return The node, or NULL.
 */
struct CacheResourceNode *Cache_AllocatePinnedResourceBlock(s32 cacheContext, s32 handle, s32 byteCount) {
    struct CacheResourceNode *node;
    s32 result;
    s32 counter;
    s32 counter2;
    u32 token;
    u32 token2;

    token = __osDisableInt();
    counter = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = counter;
    if (counter != 1) {
        __osRestoreInt(token);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token);
    }
    node = Cache_AcquireResourceNodeWithEviction(0, 34U);
    if (node != 0) {
        node->references++;
        node->flags |= 0x100;
        result = ((s32 (*)(s32, s32, s32, u32))Cache_AllocateHeapWithEviction)(0, byteCount, 1, 34U);
        node->data = result;
        if (result != 0) {
            node->size = byteCount;
            node->flags |= 0x22;
            Cache_InsertResourceByAddress(0, node);
        } else {
            node->references--;
            if (node->references == 0) {
                node->flags &= ~0x100;
            }
            Cache_ReleasePendingResourceEntry(0, node);
            node = 0;
        }
    }
    token2 = __osDisableInt();
    counter2 = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = counter2;
    if (counter2 != 0) {
        __osRestoreInt(token2);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(token2);
    }
    return node;
}

/**
 * Sets the cache activity flag.
 *
 * @behavior Writes g_resourceCacheManager.frameSlot.queues.activity.active.
 * @param value New flag value.
 */
void Cache_SetResourceActivityState(unsigned int value) {
    g_resourceCacheManager.frameSlot.queues.activity.active = value;
}

/**
 * Reads the cache activity flag.
 *
 * @behavior Reads g_resourceCacheManager.frameSlot.queues.activity.active.
 * @return The flag value.
 */
int Cache_GetResourceActivityState(void) {
    return g_resourceCacheManager.frameSlot.queues.activity.active;
}

/**
 * Returns the number of free load requests, despite its name.
 *
 * @behavior Reads g_resourcePendingRequestCount, the count of the free request list.
 * @return Number of unused request records.
 */
int Cache_GetPendingRequestCount(void) {
    return g_resourcePendingRequestCount;
}

/**
 * Returns the number of free resource nodes.
 *
 * @behavior Reads the free node stack depth.
 * @return Number of free nodes.
 */
int Cache_GetFreeResourceNodeCount(void) {
    return g_resourceCacheManager.frameSlot.queues.freeNodeCount;
}

/**
 * Returns the number of resource nodes in use.
 *
 * @behavior Reads g_resourceEntryCount, the count of the recency list.
 * @return Number of nodes in the list.
 */
int Cache_GetResourceEntryCount(void) {
    return g_resourceEntryCount;
}

/**
 * Returns the number of resource nodes in use.
 *
 * @behavior Reads g_resourceEntryCount, the count of the recency list.
 * @return Number of nodes in the list.
 */
int Cache_ReadResourceEntryCount(void) {
    return g_resourceEntryCount;
}

/**
 * Returns the number of resource nodes in use.
 *
 * @behavior Reads g_resourceEntryCount, the count of the recency list.
 * @return Number of nodes in the list.
 */
int Cache_QueryResourceEntryCount(void) {
    return g_resourceEntryCount;
}

/**
 * Constant zero query.
 *
 * @behavior Touches no state.
 * @return Always 0.
 */
int Cache_ReturnZero(void) {
    return 0;
}

/**
 * Frees a block obtained from Cache_AllocateMemory.
 *
 * @behavior Reads the node pointer 16 bytes before the payload and releases that resource completely under the heap lock.
 * @param allocation Payload pointer from Cache_AllocateMemory; MUST NOT be NULL.
 */
void Cache_FreeMemory(void *allocation) {
    s32 lockUsers;
    s32 remainingLockUsers;
    u32 mask;
    u32 unlockInterruptMask;
    void *resource;

    resource = ((void **)allocation)[-4];
    mask = __osDisableInt();
    lockUsers = g_resourceHeapLockUsers + 1;
    g_resourceHeapLockUsers = lockUsers;
    if (lockUsers != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&g_resourceHeapLockQueue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    Cache_ReleaseResourceCompletely(0, resource);
    unlockInterruptMask = __osDisableInt();
    remainingLockUsers = g_resourceHeapLockUsers - 1;
    g_resourceHeapLockUsers = remainingLockUsers;
    if (remainingLockUsers != 0) {
        __osRestoreInt(unlockInterruptMask);
        osSendMesg(&g_resourceHeapLockQueue, 0, 1);
        return;
    }
    __osRestoreInt(unlockInterruptMask);
}

/**
 * Allocates a referenced node and its heap block.
 *
 * @behavior Takes a node with eviction, adds a reference, allocates the block (from the back with flag 0x20) and inserts it by address; on heap failure the node returns to the pool.
 * @param pool Unused.
 * @param byteCount Block size in bytes.
 * @param allocationFlags Node flags.
 * @param evicted Unused.
 * @return The node, or NULL.
 * @note The caller MUST hold the heap lock.
 */
struct CacheResourceNode *Cache_AllocateResourceNodeStorage(s32 pool, s32 byteCount, u32 allocationFlags, const void *evicted) {
    struct CacheResourceNode *node;
    s32 result;

    node = Cache_AcquireResourceNodeWithEviction(0, allocationFlags);
    if (node != 0) {
        node->references++;
        node->flags |= 0x100;
        result = ((s32 (*)(s32, s32, s32, u32))Cache_AllocateHeapWithEviction)(0, byteCount, (allocationFlags >> 5) & 1, allocationFlags);
        node->data = result;
        if (result != 0) {
            node->size = byteCount;
            node->flags |= allocationFlags;
            Cache_InsertResourceByAddress(0, node);
            return node;
        }
        node->references--;
        if (node->references == 0) {
            node->flags &= ~0x100;
        }
        Cache_ReleasePendingResourceEntry(0, node);
        node = 0;
    }
    return node;
}

/* CACHE_ALLOCATEHEAPWITHEVICTION.CPP */

/**
 * Drops every reference of a resource and frees it unless locked.
 *
 * @behavior Clears flag 2 and all references. With none of flags 0x702 left it detaches the request, frees the block and recycles the node; a slot-protected node stays cached.
 * @param cacheContext Unused.
 * @param resource Resource node.
 * @note The caller MUST hold the heap lock.
 */
void Cache_ReleaseResourceCompletely(void *cacheContext, struct IntrusiveList *resource) {
    s32 remainingReferences;

    resource->nextOffset = resource->nextOffset & ~2;
    if (resource->prevOffset != 0) {
        loop_1:
        do {
            remainingReferences = resource->prevOffset - 1;
            resource->prevOffset = remainingReferences;
            if (remainingReferences != 0) {
                goto loop_1;
            }
            resource->nextOffset = resource->nextOffset & ~0x100;
        } while (resource->prevOffset != 0);
    }
    if (!(resource->nextOffset & 0x702)) {
        Cache_DetachResourceRequest(0, resource);
        Heap_FreeAllocation(&g_runtimeHeap, *(s32 *) resource);
        Cache_ReleasePendingResourceEntry(0, resource);
    }
}

/**
 * Takes a free resource node and puts it at the head of the recency list.
 *
 * @behavior Pops the free node stack, clears the node, sets flags 0x800 plus bits 0xC and stamps the current frame.
 * @param cacheContext Unused.
 * @param requestFlags Flags; only bits 2 and 3 are kept.
 * @return The node, or NULL when the pool is empty.
 * @note The caller MUST hold the heap lock.
 */
void *Cache_AcquirePendingResourceEntry(s32 cacheContext, s32 requestFlags) {
    struct CMemEntry *cacheEntry;

    if (g_resourceCacheManager.frameSlot.queues.freeNodeCount == 0) {
        return 0;
    }
    g_resourceCacheManager.frameSlot.queues.freeNodeCount -= 1;
    cacheEntry = g_resourceCacheManager.slots[g_resourceCacheManager.frameSlot.queues.freeNodeCount];
    cacheEntry->flags = 0x800;
    cacheEntry->references = 0;
    cacheEntry->resource = 0;
    cacheEntry->callback = 0;
    cacheEntry->pending = 0;
    cacheEntry->owner = 0;
    cacheEntry->lastUsed = g_resourceCacheManager.frameSlot.queues.activity.count;
    List_PrependIntrusive(&g_resourceCacheManager.compaction.entries, cacheEntry);
    cacheEntry->flags |= (requestFlags & 0xC);
    return cacheEntry;
}

/**
 * Returns a resource node to the free node stack.
 *
 * @behavior Unlinks it from the recency list and, with flag 0x1000, the address list, clears the compaction cursor if it points there, zeroes its flags and pushes it. The heap block is not freed.
 * @param cacheContext Unused.
 * @param entryAddress Address of the node.
 * @note The caller MUST hold the heap lock.
 */
void Cache_ReleasePendingResourceEntry(s32 cacheContext, s32 entryAddress) {
    List_RemoveIntrusive(&g_resourceCacheManager.compaction.entries, entryAddress);
    if (((CachedResource *)entryAddress)->flags & 0x1000) {
        List_RemoveIntrusive(&g_resourceCacheManager.compaction.recent, entryAddress);
    }
    if (g_resourceCacheManager.compaction.cursor == (CacheEvictionNode *)entryAddress) {
        g_resourceCacheManager.compaction.cursor = 0;
    }
    ((CachedResource *)entryAddress)->flags = 0;
    g_resourceCacheManager.slots[g_resourceCacheManager.frameSlot.queues.freeNodeCount] = (void *)entryAddress;
    g_resourceCacheManager.frameSlot.queues.freeNodeCount += 1;
}

/**
 * Evicts one resource with a choice about recently used nodes.
 *
 * @behavior Calls Cache_EvictResource, sparing recent nodes only when keepRecent is nonzero and flag 0x10 is clear.
 * @param cacheContext Unused.
 * @param keepRecent Nonzero to spare recently used nodes.
 * @param allocationFlags Bit 0x10 overrides keepRecent.
 * @return The eviction result; 0 when nothing was evicted.
 * @note The caller MUST hold the heap lock.
 */
int Cache_SelectAllocationCandidate(int cacheContext, int keepRecent, int allocationFlags) {
    int effectiveKeepRecent = keepRecent;
    if (allocationFlags & 0x10) {
        effectiveKeepRecent = 0;
    }
    return Cache_EvictResource(0, 2, effectiveKeepRecent);
}

/**
 * Allocates a runtime heap block, evicting resources until it fits.
 *
 * @behavior Allocates from the chosen end. On failure it evicts until a freed region can hold byteCount or nothing is left, then retries once.
 * @param unusedCache Unused.
 * @param byteCount Block size in bytes.
 * @param allocatorSelection Nonzero allocates from the back.
 * @param evictionFlags Bit 0x10 permits evicting recently used nodes.
 * @return The block, or NULL.
 * @note The caller MUST hold the heap lock.
 * @note An uninitialized local selects between two identical front allocations; it has no effect.
 */
void *Cache_AllocateHeapWithEviction(s32 unusedCache, u32 byteCount, s32 allocatorSelection, u32 evictionFlags)
{
    void *result;
    s32 value;
    if (allocatorSelection != 0)
    {
        result = Heap_AllocateFromBack(&g_runtimeHeap, byteCount);
    }
    else
    if (value)
    {
        result = Heap_AllocateFromFront(&g_runtimeHeap, byteCount);
    }
    else
    {
        result = Heap_AllocateFromFront(&g_runtimeHeap, byteCount);
    }
    if (result == 0)
    {
        evictionFlags &= 0x10;
        do
        {
            value = Cache_EvictResource(0, 2, evictionFlags == 0);
        }
        while ((value != 0) && (value < byteCount));
        if (value >= byteCount)
        {
            if (allocatorSelection != 0)
            {
                result = Heap_AllocateFromBack(&g_runtimeHeap, byteCount);
            }
            else
            {
                result = Heap_AllocateFromFront(&g_runtimeHeap, byteCount);
            }
        }
    }
    return result;
}

/**
 * Inserts a node into the address-ordered resource list.
 *
 * @behavior Places it before the first node with a higher data address, else at the end, and sets flag 0x1000.
 * @param cacheContext Unused.
 * @param object Node that is not yet in the list.
 * @note The caller MUST hold the heap lock.
 */
void Cache_InsertResourceByAddress(s32 cacheContext, void *object) {
    CacheEvictionNode *node = object;
    CacheEvictionNode *scan;

    scan = g_resourcesByAddress.head;
    while (scan != 0) {
        if (scan->start > node->start) {
            List_InsertBeforeIntrusive(&g_resourcesByAddress, (s32)scan, (s32)node);
            break;
        }
        scan = scan->next;
    }
    if (scan == 0) {
        List_AppendIntrusive(&g_resourcesByAddress, node);
    }
    node->flags |= 0x1000;
}

/**
 * Drops all protection of the selected frame slot.
 *
 * @behavior Clears the slot's node bits, activity and protected flag without locking. A slot MUST be selected.
 */
void Cache_ClearCurrentResourceSlot(void) {
    s32 *p = &g_resourceSlotLockState.slot;
    Cache_ClearResourceSlotProtection(0, *p);
    g_resourceSlotProtected[*p] = 0;
}

/* CACHE_ACQUIRELOADREQUESTWITHEVICTION.CPP */

/**
 * Takes a free load request.
 *
 * @behavior Moves the head of the free list to the allocated list and stores active as its flags.
 * @param active Flags value for the request.
 * @return The request, or NULL when none is free.
 * @note The caller MUST hold the heap lock.
 */
static inline ResourceLoadRequest *take(s32 active) {
 ResourceLoadRequest *node=g_resourceAvailableRequests.head;
 if(node) {List_RemoveIntrusive(&g_resourceAvailableRequests,node); node->flags=active;List_PrependIntrusive(&g_resourcePendingRequests,node);}
 return node;
}


/**
 * Removes a frame slot's protection from every resource node.
 *
 * @behavior Clears bit 0x200 (slot 0) or 0x400 (slot 1) on all nodes and zeroes the slot activity.
 * @param unusedCache Unused.
 * @param resourceSlot Frame resource slot, 0 or 1.
 */
void Cache_ClearResourceSlotProtection(s32 unusedCache, s32 resourceSlot)
{
    s32 mask;
    u32 count;
    u32 nodeLimit;

    mask = -0x201;
    if (resourceSlot != 0) {
        mask = -0x401;
    }
    nodeLimit = g_resourceCacheNodeCapacity;
    for (count = 0; count < nodeLimit; count++) {
        ((CacheEvictionNode *)g_resourceCacheManager.nodes)[count].flags &= mask;
    }
    g_resourceSlotActivity[resourceSlot] = 0;
}

/**
 * Marks a resource as used this frame.
 *
 * @behavior Stores the frame stamp and moves the node to the head of the recency list.
 * @param cacheContext Unused.
 * @param resource Resource node.
 * @note The caller MUST hold the heap lock.
 */
void Cache_TouchResource(void *cacheContext, void *resource) {
    CMemEntry *animationResource = resource;
    s32 *p = &g_resourceCacheFrameStamp;
    animationResource->lastUsed = *p;
    List_MoveIntrusiveToHead((char *)p - (offsetof(struct ResMgr, frameSlot.queues.activity.count) - offsetof(struct ResMgr, compaction.entries)), (s32)resource);
}

/**
 * Releases the load request that owns a resource node.
 *
 * @behavior When the node has an owner, removes its key from the hash table and returns the request to the free list with flags 0. The node's owner pointer is not cleared.
 * @param cacheContext Unused.
 * @param resourceCacheEntry Resource node.
 * @note The caller MUST hold the heap lock.
 * @note One pointer walks from the node to its owner request, so the node's register is reused for the request.
 */
void Cache_DetachResourceRequest(void *cacheContext, void *resourceCacheEntry) {
    void *link = resourceCacheEntry;

    if (((CMemEntry *)link)->owner != 0) {
        HashTable_RemoveResourceByKey(((ResourceLoadRequest *)((CMemEntry *)link)->owner)->key);
        link = ((CMemEntry *)link)->owner;
        List_RemoveIntrusive(&g_resourcePendingRequests, link);
        ((ResourceLoadRequest *)link)->flags = 0;
        List_PrependIntrusive(&g_resourceAvailableRequests, link);
    }
}

/**
 * Takes a free load request without evicting.
 *
 * @behavior Moves the head of the free list to the allocated list with flags 1.
 * @return The request, or NULL.
 * @note The caller MUST hold the heap lock.
 */
void *Cache_AcquireLoadRequest(void) {
    IntrusiveList *p = &g_resourceCacheManager.frameSlot.queues.available;
    void *head = p->head;
    if (head != 0) {
        List_RemoveIntrusive(p, head);
        ((ResourceLoadRequest *)head)->flags = 1;
        List_PrependIntrusive(&g_resourceCacheManager.frameSlot.queues.pending, head);
    }
    return head;
}

/**
 * Returns a load request to the free list.
 *
 * @behavior Unlinks it from the allocated list, zeroes its flags and prepends it to the free list.
 * @param cacheContext Unused.
 * @param request Request on the allocated list.
 * @note The caller MUST hold the heap lock.
 */
void Cache_RecycleLoadRequest(s32 cacheContext, void *request) {
    List_RemoveIntrusive(&g_resourceCacheManager.frameSlot.queues.pending, request);
    ((RequestCacheRunResourceCompletionWorker *)request)->flags = 0;
    List_PrependIntrusive(&g_resourceCacheManager.frameSlot.queues.available, request);
}

/**
 * Takes a free load request, evicting resources until one is released.
 *
 * @behavior Takes a request; when none is free it evicts one resource at a time until a request comes free or nothing is evicted.
 * @param cacheContext Unused.
 * @param flags Bit 0x10 permits evicting recently used nodes.
 * @return The request with flags 1, or NULL.
 * @note The caller MUST hold the heap lock.
 */
void *Cache_AcquireLoadRequestWithEviction(s32 cacheContext,s32 flags) {
 ResourceLoadRequest *node=take(1);
 if (!node) {
  s32 active=1;
  flags &= 0x10;
  while(Cache_EvictResource(0,2,flags==0)) {node=take(active);if(node)break;}
 }
 return node;
}

/**
 * Releases a frame slot's resources on behalf of the completion worker.
 *
 * @behavior If a waiter is flagged, clears the flag and posts the wake queue; then clears the slot's node bits and activity.
 * @param cacheContext Unused.
 * @param request Frame resource slot, 0 or 1.
 * @note The caller MUST hold the heap lock.
 */
void Cache_AcknowledgeResourceSlotRelease(s32 cacheContext, s32 request) {
    s32 mask;
    u32 count;
    u32 nodeLimit;

    if (g_resourceSlotOwners[request] != 0) {
        g_resourceSlotOwners[request] = 0;
        osSendMesg(&g_resourceCompletionWakeQueue, 0, 1);
    }
    mask = -0x201;
    if (request != 0) {
        mask = -0x401;
    }
    nodeLimit = g_resourceCacheNodeCapacity;
    for (count = 0; count < nodeLimit; count++) {
        ((CacheEvictionNode *)g_resourceCacheManager.nodes)[count].flags &= mask;
    }
    do { g_resourceSlotActivity[request] = 0; } while (0);
}

/**
 * Finds the first unlocked entry of a list unused for five or more frames.
 *
 * @behavior Skips entries with any of flags 0x702 and records the first too-recent one when *recent is NULL.
 * @param cacheContext Unused.
 * @param list List to scan.
 * @param recent Holds or receives the recent fallback entry.
 * @return The stale entry, or NULL.
 */
CacheEvictionEntry *Cache_FindEvictableResource(s32 cacheContext, EntryList *list, CacheEvictionEntry **recent)
{
    CacheEvictionEntry *e = list->first;

    if (*recent == 0) {
        for (; e != 0; e = e->next) {
            if (!(e->flags & 0x702)) {
                if ((u32)(g_resourceCacheManager.frameSlot.queues.activity.count - e->stamp) >= 5) {
                    return e;
                }
                *recent = e;
                break;
            }
        }
    }
    for (; e != 0; e = e->next) {
        if (!(e->flags & 0x702) && (u32)(g_resourceCacheManager.frameSlot.queues.activity.count - e->stamp) >= 5) {
            return e;
        }
    }
    return 0;
}

#if defined(VERSION_US)
/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */
unsigned int g_cacheAcquireLoadRequestWithEvictionZeroTail[1] = {
    0x00000000,
};
#endif

/* CACHE_REPLACERESOURCEBLOCK.CPP */

const char s_headerText[7] = "header\000";

/* CACHE_ALLOCATEMEMORY.CPP */

#if defined(VERSION_DE) || defined(VERSION_EU_X) || defined(VERSION_US)
const char g_allocText[6] = "alloc\000";
#endif

#if defined(VERSION_EU)
const char g_allocText[8] =
    "alloc\000\000\000";
#endif

#if defined(VERSION_US_REV1)
const char s_allocText[6] = "alloc";
#endif

/* G_OVERLAYTWORESOURCEHALFWORD.CPP */

#if defined(VERSION_US_REV1)
unsigned short g_cacheResourceHalfword[1] __attribute__((aligned(2))) = { 0x4461 };
#endif
