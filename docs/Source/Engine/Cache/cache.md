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

- Under the heap lock sizes the pool at 1024 nodes (2048 above 4 MiB), carves the node, slot and link arrays from the front of the runtime heap, resets the lists, frees every node and request and sets up the hash table and request queue. Then creates and starts the completion worker. The activity flag starts clear on US and set elsewhere.

Parameters:

- `cacheContext`: Unused.
- `count`: Thread id of the completion worker, also the stack fill value.

### find_stale

```c
static inline CMemEntry *find_stale(CMemEntry **recent);
```

Finds the first unlocked node last used five or more frames ago, walking from the least recently used end.

Behavior:

- Walks from g_resourceCompactionEntries, the tail of the recency list, skipping nodes with any of flags 0x702. Writes only recent.

Parameters:

- `recent`: Receives the first unlocked node when that one is too recent; otherwise untouched.

Returns: The stale node, or NULL when there is none.

### pool_alloc

```c
static inline void *pool_alloc(s32 byteCount);
```

Takes a free resource node and puts it at the head of the recency list.

Behavior:

- Pops the free node stack, clears the node, sets flags 0x800 plus the caller bits 0xC and stamps the current frame.

Parameters:

- `byteCount`: Allocation flags; only bits 2 and 3 are kept.

Returns: The node, or NULL when the pool is empty.

Note: The caller MUST hold the heap lock.

### Cache_WaitForResourceSlotRelease

```c
void Cache_WaitForResourceSlotRelease(s32 slot);
```

Waits until no resource stays protected by either frame slot.

Behavior:

- For the selected slot, clears its protected flag and node bits at once. Every other slot with marked resources is flagged as waited on; the heap lock is then dropped while one wake message per such slot is received, and taken again.

Parameters:

- `slot`: Unused.

Note: The caller MUST hold the heap lock.

### Cache_EvictResource

```c
s32 Cache_EvictResource(s32 cacheContext, s32 evictionMode, s32 keep_recent);
```

Frees one reclaimable resource, preferring the least recently used stale one.

Behavior:

- Picks the first unlocked node unused for five or more frames, else, when keep_recent is zero, the first unlocked node. Detaches its request, frees its heap block, unlinks it, clears the compaction cursor if it points there and pushes it on the free node stack.

Parameters:

- `cacheContext`: Unused.
- `evictionMode`: Unused.
- `keep_recent`: Nonzero to spare nodes used in the last five frames.

Returns: Heap_FreeAllocation result, the largest data size the freed region can now hold; 0 when nothing was evicted.

Note: The caller MUST hold the heap lock.

### Cache_AcquireResourceNodeWithEviction

```c
void *Cache_AcquireResourceNodeWithEviction(s32 cacheContext, s32 flags);
```

Takes a free resource node, evicting one resource when the pool is empty.

Behavior:

- Tries the pool; if empty evicts one resource, allowing recently used victims only with flag 0x10, and retries when that freed something.

Parameters:

- `cacheContext`: Unused.
- `flags`: Allocation flags; bits 0xC are stored on the node and 0x10 permits recent victims.

Returns: The node, or NULL when none could be made available.

Note: The caller MUST hold the heap lock.

### Cache_CompactResourceHeap

```c
void Cache_CompactResourceHeap(s32 cacheContext, s32 compactAll);
```

Slides movable resource blocks toward the start of the heap to close gaps.

Behavior:

- Walks a persistent cursor over the address list, restarting when compactAll is set or it is empty. A node without flags 0x701 that lies above the first free block is freed, reallocated from the front and, if lower, moved and reinserted in address order. Without compactAll it stops after the first such node.

Parameters:

- `cacheContext`: Unused.
- `compactAll`: Nonzero to process the whole list in one call.

Note: The caller MUST hold the heap lock.

### Cache_RetainResourceByKey

```c
void *Cache_RetainResourceByKey(s32 unusedCache, s32 resourceKey);
```

Looks a resource up by key and takes a reference on it.

Behavior:

- Under the heap lock walks the hash chain; a hit raises the reference count, sets flag 0x100, stamps the frame and moves the node to the head of the recency list.

Parameters:

- `unusedCache`: Unused.
- `resourceKey`: Resource key.

Returns: The resource node, or NULL when the key is not registered.

### Cache_LockHeap

```c
static inline void Cache_LockHeap(void);
```

Takes the heap lock.

Behavior:

- Raises g_resourceHeapLockUsers with interrupts masked and, unless it became 1, blocks on the request manager lock queue.

### Cache_UnlockHeap

```c
static inline void Cache_UnlockHeap(void);
```

Releases the heap lock.

Behavior:

- Lowers g_resourceHeapLockUsers with interrupts masked and, unless it reached 0, posts to the request manager lock queue.

### Cache_FindRequestByKey

```c
static inline void Cache_FindRequestByKey(u32 key, ResourceLoadRequest **out);
```

Looks up the load request registered under a key.

Behavior:

- Checks the home hash bucket, then its collision chain. Writes only out.

Parameters:

- `key`: Resource key.
- `out`: Receives the request, or NULL when the key is not registered.

Note: The caller MUST hold the heap lock.

### Cache_AddResourceReference

```c
static inline void Cache_AddResourceReference(CachedResource *node);
```

Adds one reference to a cached resource.

Behavior:

- Raises count and sets flag 0x100.

Parameters:

- `node`: Resource to hold.

### Cache_StampResource

```c
static inline void Cache_StampResource(CachedResource *node);
```

Marks a resource as used this frame.

Behavior:

- Stores the frame stamp and moves the node to the head of the recency list.

Parameters:

- `node`: Resource that was used.

### Cache_AllocateResourceNode

```c
static inline CachedResource *Cache_AllocateResourceNode(u32 size, u32 flags);
```

Allocates a referenced resource node with a heap block.

Behavior:

- Takes a node with eviction, adds a reference, allocates size bytes (from the back with flag 0x20) and inserts the node in the address list. On heap failure it drops the reference and returns the node to the pool.

Parameters:

- `size`: Block size in bytes.
- `flags`: Allocation flags kept on the node.

Returns: The node, or NULL when no node or block was available.

Note: The caller MUST hold the heap lock.

### Cache_RequestResource

```c
void *Cache_RequestResource(s32 cacheContext, u32 key, u32 source, u32 size, u32 mode, s32 owner, void *tag, const char *spare, u32 direct);
```

Returns a cached resource by key, loading it from the cartridge when needed.

Behavior:

- A registered request of no more than size bytes is a hit: its node gains a reference and is returned. Otherwise a request, node and block are allocated. A direct load reads, post-processes and registers before returning. A queued load is handed to the cartridge worker and returns NULL; one already in flight also returns NULL.

Parameters:

- `cacheContext`: Unused.
- `key`: Resource key.
- `source`: Cartridge address.
- `size`: Bytes to load, rounded up to even for the request.
- `mode`: Allocation flags; replaced by (mode & 0x1C) | 0x22 when tag is set.
- `owner`: Word stored on the request.
- `tag`: Post-load step, or NULL.
- `spare`: Unused; callers pass a name string.
- `direct`: Nonzero to load synchronously; also forced by the manager mask.

Returns: The resource node, or NULL when it is still loading or cannot be allocated.

Note: A returned node carries a reference the caller MUST release; a queued load drops its own reference once it completes.

### addref

```c
static inline void addref(CachedResource *node);
```

Adds one reference to a cached resource.

Behavior:

- Raises count and sets flag 0x100.

Parameters:

- `node`: Resource to hold.

### stamp

```c
static inline void stamp(CachedResource *node);
```

Marks a resource as used this frame.

Behavior:

- Stores the frame stamp and moves the node to the head of the recency list.

Parameters:

- `node`: Resource that was used.

### unref

```c
static inline void unref(CachedResource *node);
```

Drops one reference to a cached resource.

Behavior:

- Lowers count and clears flag 0x100 at zero.

Parameters:

- `node`: Resource to let go.

### acquire

```c
static inline void acquire(void);
```

Takes the heap lock for a paired request.

Behavior:

- Raises g_resourceHeapLockUsers with interrupts masked and, unless it became 1, blocks on the heap lock queue.

### release

```c
static inline void release(void);
```

Releases the heap lock of a paired request.

Behavior:

- Lowers g_resourceHeapLockUsers with interrupts masked and, unless it reached 0, posts to the heap lock queue.

### lock

```c
static inline void lock(void);
```

Takes the heap lock for the completion worker.

Behavior:

- Raises g_resourceHeapLockUsers with interrupts masked and, unless it became 1, blocks on the heap lock queue.

### unlock

```c
static inline void unlock(void);
```

Releases the heap lock of the completion worker.

Behavior:

- Lowers g_resourceHeapLockUsers with interrupts masked and, unless it reached 0, posts to the heap lock queue.

### Cache_RequestPairedResource

```c
CachedResource *Cache_RequestPairedResource(s32 cacheContext, s32 key, CachedResource *first, CachedResource *second, s32 mode, void *owner, void *tag, void *spare, s32 async);
```

Returns a resource built from two input resources, building it when not cached.

Behavior:

- A registered key returns its node with a new reference. Unless the key is in flight, a request holding both inputs, each referenced, is filled and queued. It is then built by the resource worker, waiting when async is nonzero, else submitted without waiting; a failed submit drops both references and recycles the request.

Parameters:

- `cacheContext`: Unused.
- `key`: Resource key.
- `first`: First input node, or NULL.
- `second`: Second input node, or NULL.
- `mode`: Allocation flags stored on the request.
- `owner`: Word stored on the request.
- `tag`: Build step run by the resource worker.
- `spare`: Unused.
- `async`: Despite the name, nonzero builds before returning; also forced by the manager mask.

Returns: The resource node when available now, otherwise NULL.

Note: The manager MUST stay one object so the compiler can reach its lock queue from any member already in a base register. g_resourceHeapLockUsers MUST stay a separate symbol: each reference materialises its own address.

### Cache_RunResourceCompletionWorker

```c
void Cache_RunResourceCompletionWorker(void *arg);
```

Thread body that finishes resource loads and frame slot releases.

Behavior:

- Loops on the request manager queue. A message below 2 acknowledges that frame slot. Otherwise it clears request flag 2; with flag 8 it submits the post-load step and, on failure, drops all node references, frees the node unless locked and recycles the request. Without flag 8 it registers the load and drops one reference.

Parameters:

- `arg`: Unused.

### find

```c
static inline void find(s32 key, ResourceLoadRequest **out);
```

Looks up the load request registered under a key.

Behavior:

- Checks the home hash bucket, then its collision chain. Writes only out.

Parameters:

- `key`: Resource key.
- `out`: Receives the request, or NULL when the key is not registered.

Note: The caller MUST hold the heap lock.

### release_cache_drawmemoryusage

```c
static inline void release_cache_drawmemoryusage(s32 node);
```

Returns a resource node to the free node stack.

Behavior:

- Unlinks it from the recency and address lists, clears the compaction cursor if it points there, zeroes its flags and pushes it. The heap block is not freed.

Parameters:

- `node`: Address of the node.

Note: The caller MUST hold the heap lock.

### Cache_FinalizeResourceLoad

```c
ResourceLoadRequest *Cache_FinalizeResourceLoad(s32 cacheContext, ResourceLoadRequest *request, s32 dropReference);
```

Registers a loaded request under its key, resolving duplicates.

Behavior:

- Moves the request off the in-flight list. Against an existing entry for the key the larger byte count wins (the existing one on a tie); the loser is recycled and its block freed, unless a replaced node is locked. The winner is hashed and owns its node. A request without a node is recycled.

Parameters:

- `cacheContext`: Unused.
- `request`: Request that finished loading.
- `dropReference`: Nonzero to drop one reference of the newly registered node.

Returns: The request now registered for the key, or NULL when the request had no node.

Note: The caller MUST hold the heap lock.

### mainHeap

```c
static inline struct Heap *mainHeap(void);
```

Views the main heap through its heap record.

Behavior:

- Casts g_runtimeHeap, which other units declare as a plain byte.

Returns: The main heap.

### lock_cache_drawmemoryusage

```c
static inline void lock_cache_drawmemoryusage(void);
```

Takes the heap lock for the memory display.

Behavior:

- Raises g_resourceHeapLockUsers with interrupts masked and, unless it became 1, blocks on the heap lock queue.

### unlock_cache_drawmemoryusage

```c
static inline void unlock_cache_drawmemoryusage(void);
```

Releases the heap lock of the memory display.

Behavior:

- Lowers g_resourceHeapLockUsers with interrupts masked and, unless it reached 0, posts to the heap lock queue.

### Cache_DrawMemoryUsage

```c
void Cache_DrawMemoryUsage(s32 cacheContext, s32 left, s32 top, s32 right, s32 bottom);
```

Draws a debug bar of runtime heap usage into a rectangle.

Behavior:

- Appends display list commands: a grey frame, the region below the first block in olive, then each resource by address (flag 1 yellow, referenced red, slot-protected blue, else green), referenced non-fixed ones last. Unlocked nodes five or more frames stale get a white inset. Holds the heap lock while walking.

Parameters:

- `cacheContext`: Unused.
- `left`: Left edge in pixels.
- `top`: Top edge in pixels.
- `right`: Right edge in pixels.
- `bottom`: Bottom edge in pixels.

### Cache_AllocateMemory

```c
struct Record *Cache_AllocateMemory(s32 size);
```

Allocates a fixed block from the resource heap, evicting and compacting if needed.

Behavior:

- Allocates size + 16 bytes as a node with flags 0x33. On failure it waits for frame slots, evicts every unlocked resource, compacts and retries once. Stores the node pointer at the start of the block.

Parameters:

- `size`: Payload size in bytes.

Returns: The address 16 bytes into the block, or NULL when both attempts fail.

Note: Release it with Cache_FreeMemory.

### Cache_IsResourceRetained

```c
int Cache_IsResourceRetained(void *resource);
```

Tests whether a cached resource is referenced.

Behavior:

- Reads flag 0x100; writes nothing.

Parameters:

- `resource`: Resource node.

Returns: 0x100 when referenced, otherwise 0.

### Cache_RetainResource

```c
void Cache_RetainResource(CacheResourceNode *resource);
```

Adds one reference to a cached resource without locking.

Behavior:

- Raises the reference count and sets flag 0x100.

Parameters:

- `resource`: Resource node.

### Cache_ReleaseResourceReference

```c
void Cache_ReleaseResourceReference(CacheResourceNode *resource);
```

Drops one reference from a cached resource without locking.

Behavior:

- Lowers the reference count and clears flag 0x100 at zero.

Parameters:

- `resource`: Resource node with at least one reference.

### Cache_RunCompactionPasses

```c
void Cache_RunCompactionPasses(s32 cacheContext);
```

Runs the per-frame cache upkeep and incremental heap compaction.

Behavior:

- Advances the frame stamp; US decrements a nonzero activity flag while other builds set it to 1. Then, under the heap lock, runs ten single-node compaction passes.

Parameters:

- `cacheContext`: Unused.

---

## Related

- Uses: [manager](../../../Include/Common/manager.md), [osthread_s](../../../Include/Common/osthread_s.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [small_records](../../../Include/Common/small_records.md), [vector4f](../../../Include/Common/vector4f.md), [weapon_marker_and_profile_views](../../../Include/Common/weapon_marker_and_profile_views.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [types](../../../Include/types.md), [heap](heap.md), [Source/Engine/session](../session.md)
- Used By: [gobjinst](../Instance/gobjinst.md), [simpinst](../Instance/simpinst.md), [Source/Engine/Instance/statinst](../Instance/statinst.md), [Source/Ovlgame/scene](../../Ovlgame/scene.md)
- Related Blobs: none
