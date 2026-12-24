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

Builds the resource cache manager and starts its completion worker thread.

Behavior:

- Takes the heap lock, sizes the node pool at 1024 entries (doubled when the console has more than 4 MiB), and carves the node, slot and link arrays from the front of the runtime heap. It resets the lists, fills the free slot stack with every node, links every request record into the free list, and initializes the resource hash table and request queue. After releasing the lock it creates and starts the completion worker thread. The US build starts with the activity flag clear and the other builds start with it set.

Parameters:

- `cacheContext`: Unused context word.
- `count`: Thread id given to the completion worker, also used as its stack fill value.

### find_stale

```c
static inline CMemEntry *find_stale(CMemEntry **recent);
```

Finds an unlocked resource node last used five or more frames ago, searching in list order.

Parameters:

- `recent`: Receives the first unlocked node that is too recent, when one is met first.

Returns: The stale node, or null when there is none.

### pool_alloc

```c
static inline void *pool_alloc(s32 byteCount);
```

Takes a free resource node, resets it, stamps it with the current frame and puts it at the head of the entry list.

Parameters:

- `byteCount`: Allocation flags, of which bits 2 and 3 are kept on the node.

Returns: The node, or null when the pool is empty.

### Cache_WaitForResourceSlotRelease

```c
void Cache_WaitForResourceSlotRelease(s32 slot);
```

Waits until every busy resource slot other than the locked one has been released.

Behavior:

- Scans both slots. The locked slot has its protection cleared. Each other active slot is flagged as owned and counted. With the heap lock held it drops the lock while it receives one completion message per counted slot, then takes the lock again.

Parameters:

- `slot`: Unused slot argument.

### Cache_EvictResource

```c
s32 Cache_EvictResource(s32 cacheContext, s32 evictionMode, s32 keep_recent);
```

Frees the oldest reclaimable resource node and returns it to the free node stack.

Behavior:

- Picks the first unlocked node last used five or more frames ago, or falls back to the first unlocked node when keep_recent is zero. The chosen node is detached, its heap block freed, and it is removed from the recency and address lists and cleared. It is pushed on the free node stack. Returns zero when no node qualified.

Parameters:

- `cacheContext`: Unused context word.
- `evictionMode`: Unused eviction mode.
- `keep_recent`: Nonzero to refuse nodes used in the last five frames.

Returns: The result of freeing the heap block, or 0 when nothing was evicted.

### Cache_AcquireResourceNodeWithEviction

```c
void *Cache_AcquireResourceNodeWithEviction(s32 cacheContext, s32 flags);
```

Takes a free resource node, evicting one resource if the pool is empty.

Behavior:

- Tries the node pool first. If it is empty it evicts one resource, permitting recent victims only when flag 0x10 is set, and retries once when the eviction freed something.

Parameters:

- `cacheContext`: Unused context word.
- `flags`: Allocation flags that become part of the node flags, with 0x10 allowing recent victims.

Returns: The acquired node, or null when no node could be made available.

### Cache_CompactResourceHeap

```c
void Cache_CompactResourceHeap(s32 cacheContext, s32 compactAll);
```

Slides resource blocks down toward the start of the heap to close gaps.

Behavior:

- Walks the compaction cursor over the recent list, restarting it when compactAll is set or it is empty. Each unlocked node above the heap floor has its block freed, reallocated from the front of the heap and copied down if the new address is lower. Moved nodes are queued and, after the walk, reinserted in address order into the by-address list with flag 0x1000 set. Without compactAll it moves at most one node.

Parameters:

- `cacheContext`: Unused context word.
- `compactAll`: Nonzero to process the whole list instead of a single node.

### Cache_RetainResourceByKey

```c
void *Cache_RetainResourceByKey(s32 unusedCache, s32 resourceKey);
```

Looks up a resource by key and takes a reference on it.

Behavior:

- Under the heap lock it hashes the key and walks the bucket chain. A found resource has its reference count raised, its retained flag set, the frame stamp recorded and is moved to the head of the recency list. The lock is released before returning.

Parameters:

- `unusedCache`: Unused cache context.
- `resourceKey`: Key of the resource to find.

Returns: The retained resource node, or null when the key is not cached.

### Cache_LockHeap

```c
static inline void Cache_LockHeap(void);
```

Takes the heap lock: the first user passes straight through and later users wait on the manager's lock queue.

### Cache_UnlockHeap

```c
static inline void Cache_UnlockHeap(void);
```

Drops the heap lock and wakes the next waiting user, if any.

### Cache_FindRequestByKey

```c
static inline void Cache_FindRequestByKey(u32 key, ResourceLoadRequest **out);
```

Looks up the load request registered under a key: the home bucket first, then its collision chain.

Parameters:

- `key`: Resource key.
- `out`: Receives the request, or null when the key is not registered.

### Cache_AddResourceReference

```c
static inline void Cache_AddResourceReference(CachedResource *node);
```

Adds one reference to a cached resource and marks it referenced.

Parameters:

- `node`: Resource to hold.

### Cache_StampResource

```c
static inline void Cache_StampResource(CachedResource *node);
```

Records the current frame stamp on a resource and moves it to the head of the recency list.

Parameters:

- `node`: Resource that was used.

### Cache_AllocateResourceNode

```c
static inline CachedResource *Cache_AllocateResourceNode(u32 size, u32 flags);
```

Takes a resource node and a heap block of the requested size for it, and gives the node back when the heap has no room.

Parameters:

- `size`: Size of the block in bytes.
- `flags`: Allocation flags kept on the node.

Returns: The node, or null when no node or block was free.

### Cache_RequestResource

```c
void *Cache_RequestResource(s32 cacheContext, u32 key, u32 source, u32 size, u32 mode, s32 owner, void *tag, const char *spare, u32 direct);
```

Requests a resource by key, loading it from the cartridge when it is not cached.

Behavior:

- A cached resource with enough priority is returned at once with an added reference. Otherwise it allocates a request, a node and a heap block, and registers the request as active. A direct request reads the cartridge and finalizes before returning the node. A queued request hands the read to the cartridge worker and returns null.

Parameters:

- `cacheContext`: Unused context word.
- `key`: Resource key to look up.
- `source`: Cartridge address to read from.
- `size`: Number of bytes to load.
- `mode`: Allocation mode flags.
- `owner`: Owner word stored on the request.
- `tag`: Optional post-load work marker, nonzero adds the extra load step.
- `spare`: Unused.
- `direct`: Nonzero to load synchronously.

Returns: The resource node when it is available now, or null when it is still loading or could not be allocated.

### addref

```c
static inline void addref(CachedResource *node);
```

Adds one reference to a cached resource and marks it referenced.

Parameters:

- `node`: Resource to hold.

### stamp

```c
static inline void stamp(CachedResource *node);
```

Records the current frame stamp on a resource and moves it to the head of the recency list.

Parameters:

- `node`: Resource that was used.

### unref

```c
static inline void unref(CachedResource *node);
```

Drops one reference to a cached resource and clears its referenced mark with the last one.

Parameters:

- `node`: Resource to let go.

### acquire

```c
static inline void acquire(void);
```

Takes the heap lock: the first user passes and later users wait on the manager's lock queue.

### release

```c
static inline void release(void);
```

Drops the heap lock and wakes the next waiting user, if any.

### lock

```c
static inline void lock(void);
```

Takes the heap lock for the manager thread: the first user passes and later users wait on the lock queue.

### unlock

```c
static inline void unlock(void);
```

Drops the heap lock of the manager thread and wakes the next waiting user, if any.

### Cache_RequestPairedResource

```c
CachedResource *Cache_RequestPairedResource(s32 cacheContext, s32 key, CachedResource *first, CachedResource *second, s32 mode, void *owner, void *tag, void *spare, s32 async);
```

Requests a resource that depends on two other resources and loads it asynchronously.

Behavior:

- Under the lock it looks the key up and returns an existing node with an added reference. Otherwise, unless a request for the key is already active, it takes a fresh request and fills it from the arguments with the two input nodes. It then runs the load either synchronously or by submitting it to the resource worker. A failed submit gives back the references on both input nodes and recycles the request.

Parameters:

- `cacheContext`: Unused context word.
- `key`: Resource key to look up.
- `first`: First input node, may be null.
- `second`: Second input node, may be null.
- `mode`: Allocation mode flags.
- `owner`: Owner word stored on the request.
- `tag`: Optional marker for post-load work.
- `spare`: Unused.
- `async`: Nonzero to load without waiting, combined with the manager's global mask.

Returns: The resource node when it is available now, or null.

### Cache_RunResourceCompletionWorker

```c
void Cache_RunResourceCompletionWorker(void *arg);
```

Thread body that finishes resource loads as the cartridge reads complete.

Behavior:

- Loops forever receiving messages from the request manager queue. A message below 2 acknowledges a released resource slot. Otherwise the request clears flag 2. Flag 8 retries the submit and, if it fails, drops the node's references, frees an unreferenced node and recycles the request. Any other request is finalized through Cache_FinalizeResourceLoad.

Parameters:

- `arg`: Unused thread argument.

### find

```c
static inline void find(s32 key, ResourceLoadRequest **out);
```

Looks up the load request registered under a key: the home bucket first, then its collision chain.

Parameters:

- `key`: Resource key.
- `out`: Receives the request, or null when the key is not registered.

### release_cache_drawmemoryusage

```c
static inline void release_cache_drawmemoryusage(s32 node);
```

Unlinks a resource node from the entry and recency lists, clears its flags and returns it to the free node stack.

Parameters:

- `node`: Address of the node.

### Cache_FinalizeResourceLoad

```c
ResourceLoadRequest *Cache_FinalizeResourceLoad(s32 cacheContext, ResourceLoadRequest *request, s32 dropReference);
```

Registers a loaded request under its key and resolves duplicate requests.

Behavior:

- Moves the request to the pending list. When it has a node and another request is already registered for the same key, the one with the lower priority is dropped and its data freed. The winner is stored in the hash table and owns its node. With dropReference set it also gives back one node reference. A request without a node is recycled.

Parameters:

- `cacheContext`: Unused context word.
- `request`: The request that finished loading.
- `dropReference`: Nonzero to release one reference on the request's node.

Returns: The request now registered for the key, or null when the request had no node.

### mainHeap

```c
static inline struct Heap *mainHeap(void);
```

Reads the main heap through its heap record.

Returns: The main heap.

### lock_cache_drawmemoryusage

```c
static inline void lock_cache_drawmemoryusage(void);
```

Takes the heap lock while the memory display reads the cache: the first user passes and later users wait.

### unlock_cache_drawmemoryusage

```c
static inline void unlock_cache_drawmemoryusage(void);
```

Drops the heap lock after the memory display has read the cache and wakes the next waiting user, if any.

### Cache_DrawMemoryUsage

```c
void Cache_DrawMemoryUsage(s32 cacheContext, s32 left, s32 top, s32 right, s32 bottom);
```

Draws a vertical bar chart of heap usage into a rectangle.

Behavior:

- Fills a bordered background, then paints the used part of the main heap and every cached resource in address order. Flag 0x1 is yellow, a referenced resource red, a flag 0x600 resource blue and the rest green, each with a darker edge. Unlocked resources that are five or more frames stale get a white marker. The heap lock is held while it walks the lists.

Parameters:

- `cacheContext`: Unused context word.
- `left`: Left edge of the chart.
- `top`: Top edge of the chart.
- `right`: Right edge of the chart.
- `bottom`: Bottom edge of the chart.

### Cache_AllocateMemory

```c
struct Record *Cache_AllocateMemory(s32 size);
```

Allocates a block from the resource heap, compacting once if the first try fails.

Behavior:

- Adds 16 bytes for a header and tries to allocate a node under the heap lock. On failure it waits for resource slots, runs allocation candidate selection until it returns zero, compacts the whole heap and tries again. On success it stores the node pointer at the start of the block and returns the address 16 bytes in.

Parameters:

- `size`: Payload size in bytes.

Returns: The payload address, or null when the allocation fails twice.

### Cache_IsResourceRetained

```c
int Cache_IsResourceRetained(void *resource);
```

Tests whether a cached resource is referenced.

Behavior:

- Returns the retained bit 0x100 of the node flags.

Parameters:

- `resource`: Resource node to test.

Returns: Nonzero when the retained flag is set.

### Cache_RetainResource

```c
void Cache_RetainResource(CacheResourceNode *resource);
```

Adds one reference to a cached resource.

Behavior:

- Raises the reference count by one and sets the retained flag 0x100.

Parameters:

- `resource`: Resource node to retain.

### Cache_ReleaseResourceReference

```c
void Cache_ReleaseResourceReference(CacheResourceNode *resource);
```

Drops one reference from a cached resource.

Behavior:

- Lowers the reference count by one and clears the retained flag 0x100 when it reaches zero.

Parameters:

- `resource`: Resource node to release.

### Cache_RunCompactionPasses

```c
void Cache_RunCompactionPasses(s32 cacheContext);
```

Per-frame cache maintenance that advances the activity counters and compacts the heap.

Behavior:

- Decrements the activity counter on the US build, or sets it on the other builds, and advances the frame counter. Under the heap lock it runs ten single-node compaction passes and then releases the lock.

Parameters:

- `cacheContext`: Unused context word.

---

## Related

- Uses: [manager](../../../Include/Common/manager.md), [osthread_s](../../../Include/Common/osthread_s.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [small_records](../../../Include/Common/small_records.md), [vector4f](../../../Include/Common/vector4f.md), [weapon_marker_and_profile_views](../../../Include/Common/weapon_marker_and_profile_views.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [types](../../../Include/types.md), [heap](heap.md), [Source/Engine/session](../session.md)
- Used By: [gobjinst](../Instance/gobjinst.md), [simpinst](../Instance/simpinst.md), [Source/Engine/Instance/statinst](../Instance/statinst.md), [Source/Ovlgame/scene](../../Ovlgame/scene.md)
- Related Blobs: none
