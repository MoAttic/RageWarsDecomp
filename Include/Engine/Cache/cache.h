#ifndef ENGINE_CACHE_CACHE_H
#define ENGINE_CACHE_CACHE_H
#include "types.h"
struct IntrusiveList;
struct ResourceNodePair;
extern void Cache_ReleaseResourceCompletely(void *cacheContext, struct IntrusiveList *resource);
#include "types.h"
extern s32 Cache_RequestWordCountedResourcePinned(s32 unusedCache, void **handle, s32 resourceKey, void *loadTag);
#include "Audio/hashtable.h"
#include "Common/manager.h"
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include <Pr/os_internal_reg.h>
#include <Pr/os_internal_si.h>
#include "Common/osthread_s.h"
#include "Common/resourcelockstate.h"
#include "Common/small_records.h"

struct CacheResourceNode;
struct CachedResource;
/**
 * Request queues, frame slot counters, heap lock and activity state of the resource cache, g_resourceRequestManager.
 *
 * @behavior Is the tail of the resource manager, nested in ResourceLockState, with its own map symbol.
 */
struct Manager {
    /** Queue of the completion worker (+0x0). */
    OSMesgQueue requests;
    /** Backing store of the queue (+0x18). */
    OSMesg requestMessages[64];
    /** Stack of the completion worker, growing down (+0x118). */
    u8 completionWorkerStack[0x800];
    /** Free load requests. */
    IntrusiveList available;
    /** Allocated load requests that are not yet in flight. */
    IntrusiveList pending;
    /** Load requests in flight. */
    IntrusiveList active;
    /** Marked resource count of each frame slot. */
    s32 slotActivity[2];
    /** Number of free resource nodes. */
    s32 freeNodeCount;
    /** Queue of the heap lock, on which tasks wait. */
    OSMesgQueue heapLockQueue;
    /** Backing store of the heap lock queue. */
    OSMesg heapLockMessage;
    /** Number of holders and waiters of the heap lock. */
    s32 heapLockUsers;
    /** Queue that wakes a task waiting for a frame slot. */
    OSMesgQueue completionWakeQueue;
    /** Backing store of the wake queue. */
    OSMesg completionWakeMessage[1];
    /** Activity flag, which forces direct loads when nonzero, and frame stamp. */
    ResourceManagerState activity;
};
/**
 * Pair of cache resource nodes.
 *
 * @behavior Holds the two input nodes of a paired resource request.
 */
struct ResourceNodePair {
    /** First input node, replaced by the built resource. */
    struct CacheResourceNode *first;
    /** Second input node. */
    struct CacheResourceNode *second;
};
/**
 * Selected frame slot, completion worker and queues of the resource cache, g_resourceSlotLockState.
 *
 * @behavior Is the part of the resource manager from the selected slot on, so that one base reaches the slot and the heap lock queue.
 */
typedef struct ResourceLockState {
    /** Selected frame slot, or -1. */
    s32 slot;
    /** Completion worker thread. */
    OSThread completionWorker;
    /** Request queues, heap lock and activity state. */
    struct Manager queues;
} ResourceLockState;
extern struct CachedResource *Cache_RequestPairedResource(s32 cacheContext, s32 key, struct CachedResource *first, struct CachedResource *second, s32 mode, void *owner, void *tag, void *spare, s32 async);

/**
 * Compaction cursor, request records and node lists of the resource cache, g_resourceAllocationCandidate.
 *
 * @behavior Is the part of the resource manager that compaction walks, with its own map symbol.
 */
typedef struct ResourceCompaction {
    /** Node at which the next compaction pass resumes, or NULL. */
    struct CacheEvictionNode *cursor;
    /** Array of load requests. */
    struct ResourceLoadRequest *requestRecords;
    /** Nodes in use, most recently used first. */
    IntrusiveList entries;
    /** Nodes in use with a heap block, in address order. */
    IntrusiveList recent;
} ResourceCompaction;

/**
 * Resource manager of the cache, g_resourceCacheManager.
 *
 * @behavior Holds the node pool, the node lists, the frame slot flags and the worker and queue state.
 */
struct ResMgr {
    /** Array of resource nodes. */
    struct CMemEntry *nodes;
    /** Stack of free nodes. */
    struct CMemEntry **slots;
    /** Compaction cursor, request records and node lists. */
    ResourceCompaction compaction;
    /** Nonzero while a frame slot protects the resources it uses. */
    s32 slotProtected[2];
    /** Nonzero while a task waits for a frame slot to be released. */
    s32 slotWaiting[2];
    /** Selected slot, completion worker and queues. */
    ResourceLockState frameSlot;
};

extern void Cache_ClearCurrentResourceSlot(void);

extern void *Cache_AcquirePendingResourceEntry(s32 cacheContext, s32 requestFlags);

extern void *Cache_RetainResourceByKey(s32 cache, s32 resourceKey);

extern void Cache_CompactResourceHeap(s32, s32);

extern void Cache_RunResourceCompletionWorker(void *arg);
struct CacheResourceNode;
void Cache_ReplaceResourceBlock(s32 cacheContext, struct CacheResourceNode **handle, struct CacheResourceNode *replacement);
void **Cache_RequestPackSection(s32 unusedCache, void *handle, s32 sectionSelector, s32 resourceKey, void *world, void *resourceTag, void *loadTag);
extern struct Manager g_resourceRequestManager;
extern void Cache_DetachResourceRequest(void *cacheContext, void *resourceCacheEntry);
#include "Engine/Cache/heap.h"
#include "Common/packed_callback_symbols.h"
#include "Common/controller_motor_state.h"
#include "Common/os_timer_interrupt_internals.h"
typedef struct ResourceNodePair ResourceNodePair;
typedef struct Manager Manager;
extern void Cache_ReleasePendingResourceEntry(s32 cacheContext, s32 entryAddress);
extern s32 g_resourceRecencyList;
extern s32 g_resourceCacheFrameStamp;
extern OSMesgQueue g_resourceHeapLockQueue;

extern void Cache_TouchResourceByKey(s32 unusedCache, s32 resourceKey);

extern s32 g_resourceFreeNodeCount;
extern ResourceLockState g_resourceSlotLockState;
extern int g_resourceHeapLockUsers;
extern int g_resourceSlotProtected[];
extern void Cache_WaitForResourceSlotRelease(s32 slot);
extern struct CacheResourceNode *Cache_AllocateResourceNodeStorage(s32 pool, s32 byteCount, u32 allocationFlags, const void *evicted);

extern OSMesgQueue g_resourceHeapLockQueue;
extern void *Cache_AcquireResourceNodeWithEviction(s32 cacheContext, s32 flags);
extern void Cache_InsertResourceByAddress(s32 cacheContext, void *object);
#endif
