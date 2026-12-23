<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Audio/soundinfo.md) | [Up](../../../Home.md) | [Next](decmprsr.md)

# cache

Source: `Include/Engine/Cache/cache.h`, `Source/Engine/Cache/cache.c`

## Data

### struct Manager

```c
struct Manager
```

Request manager of the resource cache.

Behavior:

- Holds the request message queue with its 64 messages, the pending and active request lists, the lock and the interrupt mask.

### struct CacheAllocationNodeView

```c
struct CacheAllocationNodeView
```

Allocation node of the resource cache.

Behavior:

- Holds the payload word and three reserved words.

### struct ResourceNodePair

```c
struct ResourceNodePair
```

Pair of cache resource nodes.

Behavior:

- Holds the first and the second node of a paired resource request.

### struct ResourceLockState

```c
struct ResourceLockState
```

Resource manager slot and its wait queue.

Behavior:

- Holds the slot number and the queue that tasks wait on while the slot is locked.

### struct ResLink

```c
struct ResLink
```

Link of a resource request in the resource manager.

Behavior:

- Holds the owner and the links to the next and previous request link.

### struct ResMgr

```c
struct ResMgr
```

Resource manager of the cache.

Behavior:

- Holds the memory entries and their slots, the request links, the entry and recent lists, the enable flags and selection, the completion worker thread with its stack, and the free link and active request lists.

### struct ResourceCompaction

```c
struct ResourceCompaction
```

No docblock yet.

## Functions

### Cache_InitializeResourceCache

```c
void Cache_InitializeResourceCache(s32 cacheContext, s32 count);
```

No docblock yet.

### find_stale

```c
static inline CMemEntry *find_stale(CMemEntry **recent);
```

No docblock yet.

### pool_alloc

```c
static inline void *pool_alloc(s32 byteCount);
```

No docblock yet.

### Cache_WaitForResourceSlotRelease

```c
void Cache_WaitForResourceSlotRelease(s32 slot);
```

No docblock yet.

### Cache_EvictResource

```c
s32 Cache_EvictResource(s32 cacheContext, s32 evictionMode, s32 keep_recent);
```

No docblock yet.

### Cache_AcquireResourceNodeWithEviction

```c
void *Cache_AcquireResourceNodeWithEviction(s32 cacheContext, s32 flags);
```

No docblock yet.

### Cache_CompactResourceHeap

```c
void Cache_CompactResourceHeap(s32 cacheContext, s32 compactAll);
```

No docblock yet.

### Cache_RetainResourceByKey

```c
void *Cache_RetainResourceByKey(s32 unusedCache, s32 resourceKey);
```

No docblock yet.

### Cache_LockHeap

```c
static inline void Cache_LockHeap(void);
```

No docblock yet.

### Cache_UnlockHeap

```c
static inline void Cache_UnlockHeap(void);
```

No docblock yet.

### Cache_FindRequestByKey

```c
static inline void Cache_FindRequestByKey(u32 key, ResourceLoadRequest **out);
```

No docblock yet.

### Cache_AddResourceReference

```c
static inline void Cache_AddResourceReference(CachedResource *node);
```

No docblock yet.

### Cache_StampResource

```c
static inline void Cache_StampResource(CachedResource *node);
```

No docblock yet.

### Cache_AllocateResourceNode

```c
static inline CachedResource *Cache_AllocateResourceNode(u32 size, u32 flags);
```

No docblock yet.

### Cache_RequestResource

```c
void *Cache_RequestResource(s32 cacheContext, u32 key, u32 source, u32 size, u32 mode, s32 owner, void *tag, const char *spare, u32 direct);
```

No docblock yet.

### addref

```c
static inline void addref(CachedResource *node);
```

No docblock yet.

### stamp

```c
static inline void stamp(CachedResource *node);
```

No docblock yet.

### unref

```c
static inline void unref(CachedResource *node);
```

No docblock yet.

### acquire

```c
static inline void acquire(void);
```

No docblock yet.

### release

```c
static inline void release(void);
```

No docblock yet.

### lock

```c
static inline void lock(void);
```

No docblock yet.

### unlock

```c
static inline void unlock(void);
```

No docblock yet.

### Cache_RequestPairedResource

```c
CachedResource *Cache_RequestPairedResource(s32 cacheContext, s32 key, CachedResource *first, CachedResource *second, s32 mode, void *owner, void *tag, void *spare, s32 async);
```

No docblock yet.

### Cache_RunResourceCompletionWorker

```c
void Cache_RunResourceCompletionWorker(void *arg);
```

No docblock yet.

### find

```c
static inline void find(s32 key, ResourceLoadRequest **out);
```

No docblock yet.

### release_cache_drawmemoryusage

```c
static inline void release_cache_drawmemoryusage(s32 node);
```

No docblock yet.

### Cache_FinalizeResourceLoad

```c
ResourceLoadRequest *Cache_FinalizeResourceLoad(s32 cacheContext, ResourceLoadRequest *request, s32 dropReference);
```

No docblock yet.

### mainHeap

```c
static inline struct Heap *mainHeap(void);
```

No docblock yet.

### lock_cache_drawmemoryusage

```c
static inline void lock_cache_drawmemoryusage(void);
```

No docblock yet.

### unlock_cache_drawmemoryusage

```c
static inline void unlock_cache_drawmemoryusage(void);
```

No docblock yet.

### Cache_DrawMemoryUsage

```c
void Cache_DrawMemoryUsage(s32 cacheContext, s32 left, s32 top, s32 right, s32 bottom);
```

No docblock yet.

### Cache_AllocateMemory

```c
struct Record *Cache_AllocateMemory(s32 size);
```

No docblock yet.

### Cache_IsResourceRetained

```c
int Cache_IsResourceRetained(void *resource);
```

No docblock yet.

### Cache_RetainResource

```c
void Cache_RetainResource(CacheResourceNode *resource);
```

No docblock yet.

### Cache_ReleaseResourceReference

```c
void Cache_ReleaseResourceReference(CacheResourceNode *resource);
```

No docblock yet.

### Cache_RunCompactionPasses

```c
void Cache_RunCompactionPasses(s32 cacheContext);
```

No docblock yet.

---

## Related

- Uses: [controller_motor_state](../../../Include/Common/controller_motor_state.md), [manager](../../../Include/Common/manager.md), [osthread_s](../../../Include/Common/osthread_s.md), [small_records](../../../Include/Common/small_records.md), [weapon_marker_and_profile_views](../../../Include/Common/weapon_marker_and_profile_views.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [types](../../../Include/types.md), [heap](heap.md), [defs](../defs.md), [Source/Engine/session](../session.md)
- Used By: [game_object_move_to_xz_keep_height_retained_words](../../Data/Engine/Instance/game_object_move_to_xz_keep_height_retained_words.md), [gobjinst_packaffinematrixwords_encoded_bytes](../../Data/Engine/Instance/gobjinst_packaffinematrixwords_encoded_bytes.md), [gobjinst](../Instance/gobjinst.md), [simpinst](../Instance/simpinst.md), [Source/Engine/Instance/statinst](../Instance/statinst.md), [Source/Ovlgame/scene](../../Ovlgame/scene.md)
- Related Blobs: none
