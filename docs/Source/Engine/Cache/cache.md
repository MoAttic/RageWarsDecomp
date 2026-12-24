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

### Cache_AllocateResource

```c
struct CacheResourceNode *Cache_AllocateResource(s32 unusedCache, s32 byteCount, u32 allocationFlags, const void *context);
```

Allocates an uncached resource node with a heap block under the heap lock.

Behavior:

- Calls Cache_AllocateResourceNodeStorage while holding the lock.

Parameters:

- `unusedCache`: Unused.
- `byteCount`: Block size in bytes.
- `allocationFlags`: Node flags; 0x20 allocates from the back.
- `context`: Forwarded to the storage helper, which ignores it.

Returns: A node holding one reference whose data field is the payload, or NULL.

### Cache_AllocateResourceAt

```c
struct CacheResourceNode *Cache_AllocateResourceAt(void *address, void *requestedAddress, s32 byteCount, char *name);
```

Allocates a fixed resource block at a requested heap address.

Behavior:

- Under the heap lock takes a node, allocates at the address, marks it with flags 3 and inserts it in the address list; on heap failure the node is returned to the pool.

Parameters:

- `address`: Unused.
- `requestedAddress`: Heap address to allocate at.
- `byteCount`: Block size in bytes.
- `name`: Unused.

Returns: The node, without a reference, or NULL.

### Cache_LockResource

```c
void Cache_LockResource(void *cacheContext, CacheResourceNode *resource);
```

Takes a reference on a resource and marks it used, under the heap lock.

Behavior:

- Stamps the node, moves it to the head of the recency list, raises its references and sets flag 0x100.

Parameters:

- `cacheContext`: Unused.
- `resource`: Resource node.

### Cache_UnlockResource

```c
void Cache_UnlockResource(void *cacheContext, CacheResourceNode *resource);
```

Drops a reference on a resource under the heap lock.

Behavior:

- Lowers the references and clears flag 0x100 at zero.

Parameters:

- `cacheContext`: Unused.
- `resource`: Resource node with at least one reference.

### Cache_ReleaseResource

```c
void Cache_ReleaseResource(void *cacheContext, void *resource);
```

Releases a resource completely under the heap lock.

Behavior:

- Calls Cache_ReleaseResourceCompletely.

Parameters:

- `cacheContext`: Unused.
- `resource`: Resource node.

### Cache_DrainAndCompactResources

```c
void Cache_DrainAndCompactResources(s32 unusedHeap);
```

Evicts every unlocked resource and compacts the heap.

Behavior:

- Under the heap lock waits for the frame slots, evicts until nothing more frees, including recently used nodes, and compacts the whole heap.

Parameters:

- `unusedHeap`: Unused.

### Cache_SelectResourceSlot

```c
void Cache_SelectResourceSlot(s32 cacheContext, s32 resourceSlot);
```

Starts protecting resources for a frame slot.

Behavior:

- Under the heap lock stores the selected slot and sets its protected flag.

Parameters:

- `cacheContext`: Unused.
- `resourceSlot`: Frame resource slot, 0 or 1.

### Cache_FinishResourceSlot

```c
s32 Cache_FinishResourceSlot(void);
```

Ends marking for the selected frame slot.

Behavior:

- Under the heap lock reads the selected slot's protected flag and sets the selection to -1.

Returns: The protected flag, 0 when a slot wait cleared it.

Note: A slot MUST be selected. Frame submission calls it through an old-style declaration that passes a zero.

### Cache_MarkResourceInUse

```c
void Cache_MarkResourceInUse(s32 cacheContext, CacheResourceNode *resource);
```

Pointer hazard: With no slot selected (-1) it reads g_resourceSlotProtected out of bounds.

Protects a resource until the selected frame slot is released.

Behavior:

- Under the heap lock, when the selected slot is protected and the node lacks its bit (0x200 slot 0, 0x400 slot 1), sets it and counts it in the slot activity.

Parameters:

- `cacheContext`: Unused.
- `resource`: Resource node.

### Cache_SendCompletionMessage

```c
void Cache_SendCompletionMessage(s32 unusedCache, s32 message);
```

Tells the completion worker that a frame slot finished.

Behavior:

- Posts the value to the request manager queue, waiting if full.

Parameters:

- `unusedCache`: Unused.
- `message`: Frame resource slot, 0 or 1.

### Cache_ReplaceResourceBlock

```c
void Cache_ReplaceResourceBlock(s32 cacheContext, struct CacheResourceNode **handle, struct CacheResourceNode *replacement);
```

Releases the resource a handle holds and stores a replacement.

Behavior:

- Under the heap lock clears flag 2, drops all references, frees and recycles the node unless flags 0x702 remain, then writes replacement through handle.

Parameters:

- `cacheContext`: Unused.
- `handle`: Slot holding a non-null node, such as a load request's node field.
- `replacement`: New node, or NULL.

### Cache_ReplaceResourcePairFirst

```c
void Cache_ReplaceResourcePairFirst(s32 unusedCache, ResourceNodePair *resourcePair, CacheResourceNode *replacementResource);
```

Releases both inputs of a paired request and installs its result.

Behavior:

- Under the heap lock drops one reference from each non-null node of the pair, then stores the replacement as first. second keeps its old pointer.

Parameters:

- `unusedCache`: Unused.
- `resourcePair`: Pair of nodes, the node and extra fields of a paired request.
- `replacementResource`: Built resource node.

### Cache_TouchResourceByKey

```c
void Cache_TouchResourceByKey(s32 unusedCache, s32 resourceKey);
```

Marks a registered resource as used without referencing it.

Behavior:

- Under the heap lock looks the key up and, on a hit, stamps the node and moves it to the head of the recency list.

Parameters:

- `unusedCache`: Unused.
- `resourceKey`: Resource key.

### Cache_RequestWordCountedResource

```c
void **Cache_RequestWordCountedResource(s32 unusedCache, void **resourceHandle, s32 resourceKey, void *loadTag, s32 direct);
```

Loads a resource whose first word gives its length in words.

Behavior:

- Requests 4 bytes at the key address, reads the count, releases that node and requests count * 4 + 15 rounded down to 8 bytes with loadTag.

Parameters:

- `unusedCache`: Unused.
- `resourceHandle`: Receives the data address on success.
- `resourceKey`: Cartridge address, also the key.
- `loadTag`: Post-load step of the full load, or NULL.
- `direct`: Nonzero to load synchronously.

Returns: The resource node, or NULL when either request is not available.

### Cache_RequestWordCountedResourcePinned

```c
s32 Cache_RequestWordCountedResourcePinned(s32 unusedCache, void **handle, s32 resourceKey, void *loadTag);
```

Pointer hazard: Neither request is checked; a failed load dereferences NULL.

Synchronously loads a word-counted resource with fixed, locked flags.

Behavior:

- Like Cache_RequestWordCountedResource with mode 27 and direct loads for both requests.

Parameters:

- `unusedCache`: Unused.
- `handle`: Receives the data address.
- `resourceKey`: Cartridge address, also the key.
- `loadTag`: Post-load step, or NULL.

Returns: The resource node address.

### Cache_RequestPackSection

```c
void **Cache_RequestPackSection(s32 unusedCache, void *handle, s32 sectionSelector, s32 resourceKey, void *world, void *resourceTag, void *loadTag);
```

Synchronously loads one section of a cartridge pack.

Behavior:

- Locates the section and requests it with mode 27, keyed by its cartridge address.

Parameters:

- `unusedCache`: Unused.
- `handle`: Pack handle for SetN64_LocatePackSection.
- `sectionSelector`: Section selector passed to the locator.
- `resourceKey`: Pack address passed to the locator.
- `world`: Owner word of the request.
- `resourceTag`: Post-load step, or NULL.
- `loadTag`: Passed as the unused name argument.

Returns: The resource node, or NULL.

### Cache_AllocResourceBlock

```c
struct CacheResourceNode *Cache_AllocResourceBlock(s32 unusedCache, void *handle, s32 total);
```

Allocates the output block of a resource build under the heap lock.

Behavior:

- Takes a node using the request's mode flags, adds a reference, allocates the block (from the back with flag 0x20) and inserts it by address; on heap failure the node returns to the pool.

Parameters:

- `unusedCache`: Unused.
- `handle`: Load request whose mode supplies the flags.
- `total`: Block size in bytes.

Returns: The node, or NULL.

### Cache_AllocatePinnedResourceBlock

```c
struct CacheResourceNode *Cache_AllocatePinnedResourceBlock(s32 cacheContext, s32 handle, s32 byteCount);
```

Allocates a locked block from the back of the heap under the heap lock.

Behavior:

- Takes a node, adds a reference, allocates from the back, marks flags 0x22 and inserts it by address; on heap failure the node returns to the pool.

Parameters:

- `cacheContext`: Unused.
- `handle`: Unused.
- `byteCount`: Block size in bytes.

Returns: The node, or NULL.

### Cache_SetResourceActivityState

```c
void Cache_SetResourceActivityState(unsigned int value);
```

Sets the cache activity flag.

Behavior:

- Writes g_resourceCacheManager.activity.active.

Parameters:

- `value`: New flag value.

### Cache_GetResourceActivityState

```c
int Cache_GetResourceActivityState(void);
```

Reads the cache activity flag.

Behavior:

- Reads g_resourceCacheManager.activity.active.

Returns: The flag value.

### Cache_GetPendingRequestCount

```c
int Cache_GetPendingRequestCount(void);
```

Returns the number of free load requests, despite its name.

Behavior:

- Reads g_resourcePendingRequestCount, the count of the free request list.

Returns: Number of unused request records.

### Cache_GetFreeResourceNodeCount

```c
int Cache_GetFreeResourceNodeCount(void);
```

Returns the number of free resource nodes.

Behavior:

- Reads the free node stack depth.

Returns: Number of free nodes.

### Cache_GetResourceEntryCount

```c
int Cache_GetResourceEntryCount(void);
```

Returns the number of resource nodes in use.

Behavior:

- Reads g_resourceEntryCount, the count of the recency list.

Returns: Number of nodes in the list.

### Cache_ReadResourceEntryCount

```c
int Cache_ReadResourceEntryCount(void);
```

Returns the number of resource nodes in use.

Behavior:

- Reads g_resourceEntryCount, the count of the recency list.

Returns: Number of nodes in the list.

### Cache_QueryResourceEntryCount

```c
int Cache_QueryResourceEntryCount(void);
```

Returns the number of resource nodes in use.

Behavior:

- Reads g_resourceEntryCount, the count of the recency list.

Returns: Number of nodes in the list.

### Cache_ReturnZero

```c
int Cache_ReturnZero(void);
```

Constant zero query.

Behavior:

- Touches no state.

Returns: Always 0.

### Cache_FreeMemory

```c
void Cache_FreeMemory(void *allocation);
```

Frees a block obtained from Cache_AllocateMemory.

Behavior:

- Reads the node pointer 16 bytes before the payload and releases that resource completely under the heap lock.

Parameters:

- `allocation`: Payload pointer from Cache_AllocateMemory; MUST NOT be NULL.

### Cache_AllocateResourceNodeStorage

```c
struct CacheResourceNode *Cache_AllocateResourceNodeStorage(s32 pool, s32 byteCount, u32 allocationFlags, const void *evicted);
```

Allocates a referenced node and its heap block.

Behavior:

- Takes a node with eviction, adds a reference, allocates the block (from the back with flag 0x20) and inserts it by address; on heap failure the node returns to the pool.

Parameters:

- `pool`: Unused.
- `byteCount`: Block size in bytes.
- `allocationFlags`: Node flags.
- `evicted`: Unused.

Returns: The node, or NULL.

Note: The caller MUST hold the heap lock.

### Cache_ReleaseResourceCompletely

```c
void Cache_ReleaseResourceCompletely(void *cacheContext, struct IntrusiveList *resource);
```

Drops every reference of a resource and frees it unless locked.

Behavior:

- Clears flag 2 and all references. With none of flags 0x702 left it detaches the request, frees the block and recycles the node; a slot-protected node stays cached.

Parameters:

- `cacheContext`: Unused.
- `resource`: Resource node.

Note: The caller MUST hold the heap lock.

### Cache_AcquirePendingResourceEntry

```c
void *Cache_AcquirePendingResourceEntry(s32 cacheContext, s32 requestFlags);
```

Takes a free resource node and puts it at the head of the recency list.

Behavior:

- Pops the free node stack, clears the node, sets flags 0x800 plus bits 0xC and stamps the current frame.

Parameters:

- `cacheContext`: Unused.
- `requestFlags`: Flags; only bits 2 and 3 are kept.

Returns: The node, or NULL when the pool is empty.

Note: The caller MUST hold the heap lock.

### Cache_ReleasePendingResourceEntry

```c
void Cache_ReleasePendingResourceEntry(s32 cacheContext, s32 entryAddress);
```

Returns a resource node to the free node stack.

Behavior:

- Unlinks it from the recency list and, with flag 0x1000, the address list, clears the compaction cursor if it points there, zeroes its flags and pushes it. The heap block is not freed.

Parameters:

- `cacheContext`: Unused.
- `entryAddress`: Address of the node.

Note: The caller MUST hold the heap lock.

### Cache_SelectAllocationCandidate

```c
int Cache_SelectAllocationCandidate(int cacheContext, int keepRecent, int allocationFlags);
```

Evicts one resource with a choice about recently used nodes.

Behavior:

- Calls Cache_EvictResource, sparing recent nodes only when keepRecent is nonzero and flag 0x10 is clear.

Parameters:

- `cacheContext`: Unused.
- `keepRecent`: Nonzero to spare recently used nodes.
- `allocationFlags`: Bit 0x10 overrides keepRecent.

Returns: The eviction result; 0 when nothing was evicted.

Note: The caller MUST hold the heap lock.

### Cache_AllocateHeapWithEviction

```c
void *Cache_AllocateHeapWithEviction(s32 unusedCache, u32 byteCount, s32 allocatorSelection, u32 evictionFlags);
```

Allocates a runtime heap block, evicting resources until it fits.

Behavior:

- Allocates from the chosen end. On failure it evicts until a freed region can hold byteCount or nothing is left, then retries once.

Parameters:

- `unusedCache`: Unused.
- `byteCount`: Block size in bytes.
- `allocatorSelection`: Nonzero allocates from the back.
- `evictionFlags`: Bit 0x10 permits evicting recently used nodes.

Returns: The block, or NULL.

Note: The caller MUST hold the heap lock.
Note: An uninitialized local selects between two identical front allocations; it has no effect.

### Cache_InsertResourceByAddress

```c
void Cache_InsertResourceByAddress(s32 cacheContext, void *object);
```

Inserts a node into the address-ordered resource list.

Behavior:

- Places it before the first node with a higher data address, else at the end, and sets flag 0x1000.

Parameters:

- `cacheContext`: Unused.
- `object`: Node that is not yet in the list.

Note: The caller MUST hold the heap lock.

### Cache_ClearCurrentResourceSlot

```c
void Cache_ClearCurrentResourceSlot(void);
```

Drops all protection of the selected frame slot.

Behavior:

- Clears the slot's node bits, activity and protected flag without locking. A slot MUST be selected.

### take

```c
static inline ResourceLoadRequest *take(s32 active);
```

Takes a free load request.

Behavior:

- Moves the head of the free list to the allocated list and stores active as its flags.

Parameters:

- `active`: Flags value for the request.

Returns: The request, or NULL when none is free.

Note: The caller MUST hold the heap lock.

### Cache_ClearResourceSlotProtection

```c
void Cache_ClearResourceSlotProtection(s32 unusedCache, s32 resourceSlot);
```

Removes a frame slot's protection from every resource node.

Behavior:

- Clears bit 0x200 (slot 0) or 0x400 (slot 1) on all nodes and zeroes the slot activity.

Parameters:

- `unusedCache`: Unused.
- `resourceSlot`: Frame resource slot, 0 or 1.

### Cache_TouchResource

```c
void Cache_TouchResource(void *cacheContext, void *resource);
```

Marks a resource as used this frame.

Behavior:

- Stores the frame stamp and moves the node to the head of the recency list.

Parameters:

- `cacheContext`: Unused.
- `resource`: Resource node.

Note: The caller MUST hold the heap lock.

### Cache_DetachResourceRequest

```c
void Cache_DetachResourceRequest(void *cacheContext, void *resourceCacheEntry);
```

Releases the load request that owns a resource node.

Behavior:

- When the node has an owner, removes its key from the hash table and returns the request to the free list with flags 0. The node's owner pointer is not cleared.

Parameters:

- `cacheContext`: Unused.
- `resourceCacheEntry`: Resource node.

Note: The caller MUST hold the heap lock.
Note: One pointer walks from the node to its owner request, so the node's register is reused for the request.

### Cache_AcquireLoadRequest

```c
void *Cache_AcquireLoadRequest(void);
```

Takes a free load request without evicting.

Behavior:

- Moves the head of the free list to the allocated list with flags 1.

Returns: The request, or NULL.

Note: The caller MUST hold the heap lock.

### Cache_RecycleLoadRequest

```c
void Cache_RecycleLoadRequest(s32 cacheContext, void *request);
```

Returns a load request to the free list.

Behavior:

- Unlinks it from the allocated list, zeroes its flags and prepends it to the free list.

Parameters:

- `cacheContext`: Unused.
- `request`: Request on the allocated list.

Note: The caller MUST hold the heap lock.

### Cache_AcquireLoadRequestWithEviction

```c
void *Cache_AcquireLoadRequestWithEviction(s32 cacheContext,s32 flags);
```

Takes a free load request, evicting resources until one is released.

Behavior:

- Takes a request; when none is free it evicts one resource at a time until a request comes free or nothing is evicted.

Parameters:

- `cacheContext`: Unused.
- `flags`: Bit 0x10 permits evicting recently used nodes.

Returns: The request with flags 1, or NULL.

Note: The caller MUST hold the heap lock.

### Cache_AcknowledgeResourceSlotRelease

```c
void Cache_AcknowledgeResourceSlotRelease(s32 cacheContext, s32 request);
```

Releases a frame slot's resources on behalf of the completion worker.

Behavior:

- If a waiter is flagged, clears the flag and posts the wake queue; then clears the slot's node bits and activity.

Parameters:

- `cacheContext`: Unused.
- `request`: Frame resource slot, 0 or 1.

Note: The caller MUST hold the heap lock.

### Cache_FindEvictableResource

```c
CacheEvictionEntry *Cache_FindEvictableResource(s32 cacheContext, EntryList *list, CacheEvictionEntry **recent);
```

Finds the first unlocked entry of a list unused for five or more frames.

Behavior:

- Skips entries with any of flags 0x702 and records the first too-recent one when *recent is NULL.

Parameters:

- `cacheContext`: Unused.
- `list`: List to scan.
- `recent`: Holds or receives the recent fallback entry.

Returns: The stale entry, or NULL.

### Cache_AllocateResource

```c
struct CacheResourceNode *Cache_AllocateResource(s32 unusedCache, s32 byteCount, u32 allocationFlags, const void *context);
```

No docblock yet.

### Cache_AllocateResourceAt

```c
struct CacheResourceNode *Cache_AllocateResourceAt(void *address, void *requestedAddress, s32 byteCount, char *name);
```

No docblock yet.

### Cache_LockResource

```c
void Cache_LockResource(void *cacheContext, CacheResourceNode *resource);
```

No docblock yet.

### Cache_UnlockResource

```c
void Cache_UnlockResource(void *cacheContext, CacheResourceNode *resource);
```

No docblock yet.

### Cache_ReleaseResource

```c
void Cache_ReleaseResource(void *cacheContext, void *resource);
```

No docblock yet.

### Cache_DrainAndCompactResources

```c
void Cache_DrainAndCompactResources(s32 unusedHeap);
```

No docblock yet.

### Cache_SelectResourceSlot

```c
void Cache_SelectResourceSlot(s32 cacheContext, s32 resourceSlot);
```

No docblock yet.

### Cache_FinishResourceSlot

```c
s32 Cache_FinishResourceSlot(void);
```

No docblock yet.

### Cache_MarkResourceInUse

```c
void Cache_MarkResourceInUse(s32 cacheContext, CacheResourceNode *resource);
```

No docblock yet.

### Cache_SendCompletionMessage

```c
void Cache_SendCompletionMessage(s32 unusedCache, s32 message);
```

No docblock yet.

### Cache_ReplaceResourceBlock

```c
void Cache_ReplaceResourceBlock(s32 cacheContext, struct CacheResourceNode **handle, struct CacheResourceNode *replacement);
```

No docblock yet.

### Cache_ReplaceResourcePairFirst

```c
void Cache_ReplaceResourcePairFirst(s32 unusedCache, ResourceNodePair *resourcePair, CacheResourceNode *replacementResource);
```

No docblock yet.

### Cache_TouchResourceByKey

```c
void Cache_TouchResourceByKey(s32 unusedCache, s32 resourceKey);
```

No docblock yet.

### Cache_RequestWordCountedResource

```c
void **Cache_RequestWordCountedResource(s32 unusedCache, void **resourceHandle, s32 resourceKey, void *loadTag, s32 direct);
```

No docblock yet.

### Cache_RequestWordCountedResourcePinned

```c
s32 Cache_RequestWordCountedResourcePinned(s32 unusedCache, void **handle, s32 resourceKey, void *loadTag);
```

No docblock yet.

### Cache_RequestPackSection

```c
void **Cache_RequestPackSection(s32 unusedCache, void *handle, s32 sectionSelector, s32 resourceKey, void *world, void *resourceTag, void *loadTag);
```

No docblock yet.

### Cache_AllocResourceBlock

```c
struct CacheResourceNode *Cache_AllocResourceBlock(s32 unusedCache, void *handle, s32 total);
```

No docblock yet.

### Cache_AllocatePinnedResourceBlock

```c
struct CacheResourceNode *Cache_AllocatePinnedResourceBlock(s32 cacheContext, s32 handle, s32 byteCount);
```

No docblock yet.

### Cache_SetResourceActivityState

```c
void Cache_SetResourceActivityState(unsigned int value);
```

Set the global resource activity state.

### Cache_GetResourceActivityState

```c
int Cache_GetResourceActivityState(void);
```

No docblock yet.

### Cache_GetPendingRequestCount

```c
int Cache_GetPendingRequestCount(void);
```

Return how many resource requests are still pending.

### Cache_GetFreeResourceNodeCount

```c
int Cache_GetFreeResourceNodeCount(void);
```

No docblock yet.

### Cache_GetResourceEntryCount

```c
int Cache_GetResourceEntryCount(void);
```

Return the global word at g_resourceEntryCount.

### Cache_ReadResourceEntryCount

```c
int Cache_ReadResourceEntryCount(void);
```

Return how many resource entries are in the cache.

### Cache_QueryResourceEntryCount

```c
int Cache_QueryResourceEntryCount(void);
```

No docblock yet.

### Cache_ReturnZero

```c
int Cache_ReturnZero(void);
```

No docblock yet.

### Cache_FreeMemory

```c
void Cache_FreeMemory(void *allocation);
```

No docblock yet.

### Cache_AllocateResourceNodeStorage

```c
struct CacheResourceNode *Cache_AllocateResourceNodeStorage(s32 pool, s32 byteCount, u32 allocationFlags, const void *evicted);
```

No docblock yet.

### Cache_ReleaseResourceCompletely

```c
void Cache_ReleaseResourceCompletely(void *cacheContext, struct IntrusiveList *resource);
```

No docblock yet.

### Cache_AcquirePendingResourceEntry

```c
void *Cache_AcquirePendingResourceEntry(s32 cacheContext, s32 requestFlags);
```

No docblock yet.

### Cache_ReleasePendingResourceEntry

```c
void Cache_ReleasePendingResourceEntry(s32 cacheContext, s32 entryAddress);
```

No docblock yet.

### Cache_SelectAllocationCandidate

```c
int Cache_SelectAllocationCandidate(int cacheContext, int keepRecent, int allocationFlags);
```

No docblock yet.

### Cache_AllocateHeapWithEviction

```c
void *Cache_AllocateHeapWithEviction(s32 unusedCache, u32 byteCount, s32 allocatorSelection, u32 evictionFlags);
```

No docblock yet.

### Cache_InsertResourceByAddress

```c
void Cache_InsertResourceByAddress(s32 cacheContext, void *object);
```

No docblock yet.

### Cache_ClearCurrentResourceSlot

```c
void Cache_ClearCurrentResourceSlot(void);
```

No docblock yet.

### take

```c
static inline ResourceLoadRequest *take(s32 active);
```

No docblock yet.

### Cache_ClearResourceSlotProtection

```c
void Cache_ClearResourceSlotProtection(s32 unusedCache, s32 resourceSlot);
```

No docblock yet.

### Cache_TouchResource

```c
void Cache_TouchResource(void *cacheContext, void *resource);
```

No docblock yet.

### Cache_DetachResourceRequest

```c
void Cache_DetachResourceRequest(void *cacheContext, void *resourceCacheEntry);
```

No docblock yet.

### Cache_AcquireLoadRequest

```c
void *Cache_AcquireLoadRequest(void);
```

No docblock yet.

### Cache_RecycleLoadRequest

```c
void Cache_RecycleLoadRequest(s32 cacheContext, void *request);
```

No docblock yet.

### Cache_AcquireLoadRequestWithEviction

```c
void *Cache_AcquireLoadRequestWithEviction(s32 cacheContext,s32 flags);
```

No docblock yet.

### Cache_AcknowledgeResourceSlotRelease

```c
void Cache_AcknowledgeResourceSlotRelease(s32 cacheContext, s32 request);
```

No docblock yet.

### Cache_FindEvictableResource

```c
CacheEvictionEntry *Cache_FindEvictableResource(s32 cacheContext, EntryList *list, CacheEvictionEntry **recent);
```

No docblock yet.

---

## Related

- Uses: [manager](../../../Include/Common/manager.md), [osthread_s](../../../Include/Common/osthread_s.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [small_records](../../../Include/Common/small_records.md), [vector4f](../../../Include/Common/vector4f.md), [weapon_marker_and_profile_views](../../../Include/Common/weapon_marker_and_profile_views.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [types](../../../Include/types.md), [heap](heap.md), [Source/Engine/session](../session.md)
- Used By: [gobjinst](../Instance/gobjinst.md), [simpinst](../Instance/simpinst.md), [Source/Engine/Instance/statinst](../Instance/statinst.md), [Source/Ovlgame/scene](../../Ovlgame/scene.md)
- Related Blobs: none
