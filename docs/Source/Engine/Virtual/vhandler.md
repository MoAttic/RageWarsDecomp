<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Unicol/unicol.md) | [Up](../../../Home.md) | [Next](../../Frontend/achievement.md)

# vhandler

Source: `Include/Engine/Virtual/vhandler.h`, `Source/Engine/Virtual/vhandler.c`

## Data

### struct VirtualRegionOwnerState

```c
struct VirtualRegionOwnerState
```

State of the owner of a virtual region.

Behavior:

- Holds the owner handle and the queue its page requests are sent to.

### struct RegionDesc

```c
struct RegionDesc
```

Description of a virtual region.

Behavior:

- Holds the region size, the region record and the page mapping table.

### struct ResourcePageThread

```c
struct ResourcePageThread
```

Thread that waits for a resource page.

Behavior:

- Holds the thread state, the TLB slot, and the message and address of the page fault it waits on.

### struct ResourcePageJob

```c
struct ResourcePageJob
```

Job that loads one resource page.

Behavior:

- Holds the source address, the byte size, the page number, the page mapping, the waiting thread and the TLB slot of the page.

### struct PageList

```c
struct PageList
```

No docblock yet.

### struct PageChain

```c
struct PageChain
```

No docblock yet.

## Functions

### fill

```c
static inline void fill(void *dst, u8 value, s32 n);
```

Fills memory with a byte.

Parameters:

- `dst`: First byte to write.
- `value`: Byte to store.
- `n`: Number of bytes.

### Vhandler_InitializePagerEuroExtended

```c
void Vhandler_InitializePagerEuroExtended(void);
```

Initializes the resource pager for the extended EU build.

Behavior:

- Clears the pager state, the lookup and the slot tables, unmaps the TLB, sets up the 24 page entries and the job queues and creates the page load worker thread. It also creates the memory range above 4 MiB when the console has it.

### readLink

```c
static __inline__ ResourcePageMapping *readLink(ResourcePageMapping **value);
```

Reads a page mapping link.

Parameters:

- `value`: Address of the link.

Returns: The linked mapping.

### writeLink

```c
static __inline__ void writeLink(ResourcePageMapping **where, ResourcePageMapping *value);
```

Writes a page mapping link.

Parameters:

- `where`: Address of the link.
- `value`: Mapping to link.

### Vhandler_RecycleTlbSlot

```c
int Vhandler_RecycleTlbSlot(void);
```

Takes the next TLB slot in round robin order.

Behavior:

- Advances the slot counter, wrapping at 24 back to the second counter, and clears the page marks of the slot it takes.

Returns: The slot index.

### Vhandler_MapResourcePage

```c
void Vhandler_MapResourcePage(s16 flags, ResourcePageMapping *item, s32 pageVirtualAddress, u8 *out);
```

Maps a resource page into the TLB.

Behavior:

- Finds or takes a TLB slot for the page pair, records the page in the slot and maps the page and its neighbour with osMapTLB.

Parameters:

- `flags`: Page flags, bit 0 for the odd page.
- `item`: Page mapping to map.
- `pageVirtualAddress`: Virtual address of the page.
- `out`: Slot lookup bytes of the page pair.

### Vhandler_UnmapResourcePage

```c
void Vhandler_UnmapResourcePage(ResourcePageMapping *mapping);
```

Unmaps a resource page from the TLB.

Behavior:

- Returns when the page has no slot. Otherwise it clears the page from its slot, remaps the other page of the pair alone or frees the slot, and clears the mapping's slot.

Parameters:

- `mapping`: Page mapping to unmap.

### detachPage

```c
static __inline__ void detachPage(ResourcePageMapping *mapping);
```

Detaches a page mapping from the recency list and moves the list's head or tail when it was at that end.

Parameters:

- `mapping`: Mapping to detach.

### oldestPage

```c
static __inline__ ResourcePageMapping *oldestPage(PageList *list);
```

Reads the page at the head of a page list, which was used longest ago.

Parameters:

- `list`: Page list.

Returns: The first mapping.

### appendPage

```c
static __inline__ void appendPage(ListHeader *list, ListLink *node);
```

Links a node in at the tail of a list.

Parameters:

- `list`: List to extend.
- `node`: Node to link.

### findPageRegion

```c
static __inline__ Region *findPageRegion(u32 page);
```

Finds the pager region that holds a page.

Parameters:

- `page`: Page number.

Returns: The region, or null when no region holds the page.

### Vhandler_HandleResourcePageRequest

```c
void Vhandler_HandleResourcePageRequest(void);
```

Handles a TLB fault on a resource page.

Behavior:

- Reads the faulted thread. For a TLB fault of a mapped region it counts the request. A page that is resident is remapped when unmapped and the thread restarts. A page that is not resident takes a job, reuses the oldest page and queues the load for the worker. A fault outside any region waits out a short delay, writes back the data cache and restarts the thread through the exception handler.

### Vhandler_UpdatePagerStatistics

```c
void Vhandler_UpdatePagerStatistics(void);
```

Updates the pager statistics.

Behavior:

- Takes the maximum and minimum age of the 24 page slots while aging each by one. It sums the bytes of all regions and stores the byte total, the two ages and the head flag word in the statistics buffer.

### Vhandler_MapBootstrapAddressRange

```c
void Vhandler_MapBootstrapAddressRange(void);
```

Maps the bootstrap address range.

Behavior:

- Maps TLB entry 31 for the range at 0x200000 to physical 0x100000.

### Vhandler_AllocateVirtualRegion

```c
void *Vhandler_AllocateVirtualRegion(s32 sourceAddress, s32 unusedArgument, s32 regionLabel);
```

Allocates a virtual region for a resource.

Behavior:

- Rounds the source size to an even number of 4 KiB pages and requests a cache block for the page table. It sends an allocation request to the pager dispatcher and waits for the reply with the region's virtual address.

Parameters:

- `sourceAddress`: Size of the data in bytes.
- `unusedArgument`: Unused.
- `regionLabel`: Label of the region.

Returns: The virtual address of the region.

### Vhandler_FreeVirtualRegion

```c
void Vhandler_FreeVirtualRegion(s32 regionHandle);
```

Frees a virtual region.

Behavior:

- Sends a release request to the pager dispatcher, waits for the reply and releases the cache resource of the region.

Parameters:

- `regionHandle`: Virtual address of the region.

### Vhandler_GetPagerCounters

```c
void Vhandler_GetPagerCounters(struct PagerCounters *outCounters);
```

Returns the pager counters.

Behavior:

- Copies the pager's counters record to the output.

Parameters:

- `outCounters`: Receives the counters.

### Vhandler_RunPagerDispatcher

```c
void Vhandler_RunPagerDispatcher(void);
```

Runs the pager dispatcher thread.

Behavior:

- Creates the load worker thread, then loops forever on the pager message queue. It dispatches page faults, finished page jobs, region assignments and region releases to their handlers by the request type.

### Vhandler_RunPageLoadWorker

```c
void Vhandler_RunPageLoadWorker(void *threadArg);
```

Runs the page load worker thread.

Behavior:

- Loops on the pending job queue. For a job whose slot is not yet loaded it reads the page from the cartridge into the page storage and invalidates the caches. It then marks the job finished and sends it back to the dispatcher.

Parameters:

- `threadArg`: Unused.

### Vhandler_RemovePageChainNode

```c
void Vhandler_RemovePageChainNode(PageChain *list, ResourcePageMapping *node);
```

Unlinks a page node from its chain.

Behavior:

- Joins the node's neighbours, updating the head or the tail of the chain when the node was at an end.

Parameters:

- `list`: Chain header.
- `node`: Node to unlink.

### Virtual_AppendPageChainNode

```c
void Virtual_AppendPageChainNode(ListHeader *pageChain, void *nodeStorage);
```

Appends a page node to a chain.

Behavior:

- Links the node after the tail and makes it the tail, and the head when the chain was empty.

Parameters:

- `pageChain`: Chain header.
- `nodeStorage`: Node to append.

### Virtual_PrependPageChainNode

```c
void Virtual_PrependPageChainNode(ListHeader *pageChain, ListLink *pageNode);
```

Prepends a page node to a chain.

Behavior:

- Links the node before the head and makes it the head, and the tail when the chain was empty.

Parameters:

- `pageChain`: Chain header.
- `pageNode`: Node to prepend.

### Virtual_FindRegionForPage

```c
void *Virtual_FindRegionForPage(u32 virtualPage);
```

Finds the region that holds a virtual page.

Behavior:

- Walks the region list for the region whose page range contains the page.

Parameters:

- `virtualPage`: Virtual page number.

Returns: The region, or null.

### Virtual_AcquireRecycledPage

```c
ResourcePageMapping *Virtual_AcquireRecycledPage(void);
```

Takes the least recently used page for reuse.

Behavior:

- Removes the head of the least recently used list, clears its entry in its region's page table and resets its id and age.

Returns: The recycled page mapping.

### Virtual_ReleaseVirtualRegion

```c
void Virtual_ReleaseVirtualRegion(VirtualRegionOwnerState *allocation);
```

Releases a virtual region.

Behavior:

- Finds the region whose start page equals the handle and unlinks it from the region list. It unmaps every mapped page of the region, clears its id and sends the region back to the requester.

Parameters:

- `allocation`: Release request.

### Virtual_AssignVirtualRegion

```c
void Virtual_AssignVirtualRegion(RegionDesc *desc);
```

Assigns a virtual address range to a new region.

Behavior:

- Places the region after the last region of the list, rounding its start up to an even page and to at least page 0x800. It stores the start and the page count, clears the page table to 0xFF and sends the start address back to the requester.

Parameters:

- `desc`: Region request.

### Virtual_FinishPageJob

```c
void Virtual_FinishPageJob(ResourcePageJob *req);
```

Finishes a page load job.

Behavior:

- A page that was just loaded is appended at the tail of the least recently used list, mapped and has its caches invalidated. A page that was already resident is put at the head of the list. It then restarts the faulted thread and returns the job to the job queue.

Parameters:

- `req`: Page job.

### Virtual_RegionLifecycleNoOp

```c
void Virtual_RegionLifecycleNoOp(void);
```

Region lifecycle hook with no work to do in this version.

Behavior:

- Returns at once and touches no state.

---

## Related

- Uses: [sky_layers](../../../Include/Common/sky_layers.md), [virtual_pager](../../../Include/Common/virtual_pager.md), [debug_memory](../../../Include/Io/debug_memory.md), [sky_postscreenmessage](../../../Include/Sched/sky_postscreenmessage.md), [types](../../../Include/types.md), [loader](../Cache/loader.md), [Source/Engine/session](../session.md), [textload](../textload.md)
- Used By: none
- Related Blobs: none
