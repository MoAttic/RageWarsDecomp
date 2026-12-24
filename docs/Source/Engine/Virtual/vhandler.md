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

Behavior:

- Writes value to n consecutive bytes, one at a time.

Parameters:

- `dst`: First byte to write.
- `value`: Byte to store.
- `n`: Number of bytes, not negative.

### Vhandler_InitializePagerEuroExtended

```c
void Vhandler_InitializePagerEuroExtended(void);
```

Initializes the TLB based resource pager and starts its dispatcher thread.

Behavior:

- Clears the pager state, unmaps the TLB, sets up the 24 TLB slot records, the 24 page mappings in the usage list, three queues, 8 free page jobs and a 256-page region at page 0x400. Above 4 MiB it maps 0x400000 onto the memory past the reported size, loading it from the cartridge when at least 5 MiB is reported. It takes over the CPU fault event and starts the dispatcher thread.

Note: The name says EuroExtended, but startup calls it in every version.

### readLink

```c
static __inline__ ResourcePageMapping *readLink(ResourcePageMapping **value);
```

Reads a page mapping link.

Behavior:

- Returns the stored pointer and writes nothing.

Parameters:

- `value`: Address of the link.

Returns: The linked mapping, or null.

### writeLink

```c
static __inline__ void writeLink(ResourcePageMapping **where, ResourcePageMapping *value);
```

Writes a page mapping link.

Behavior:

- Stores the mapping pointer in the link.

Parameters:

- `where`: Address of the link.
- `value`: Mapping to link, or null.

### Vhandler_RecycleTlbSlot

```c
int Vhandler_RecycleTlbSlot(void);
```

Takes the next TLB slot in round robin order.

Behavior:

- Advances the slot counter, restarting from the second counter's value on reaching 24. For each page mapping recorded in the taken slot it sets the mapping's slot and the record's index to 0xFF. The TLB itself is not touched.

Returns: The slot index.

### Vhandler_MapResourcePage

```c
void Vhandler_MapResourcePage(s16 flags, ResourcePageMapping *item, s32 pageVirtualAddress, u8 *out);
```

Pointer hazard: The usage list unlink dereferences a null pointer if the pair page is its only entry.

Enters a resident resource page into the TLB, sharing the entry with its pair page.

Behavior:

- Reuses the pair page's TLB slot or takes a new one. A new slot also adopts a resident pair page and moves it to the recent end of the usage list. It records the virtual page and slot in the mapping, stores the mapping index in the page table and writes the two-page TLB entry with osMapTLB.

Parameters:

- `flags`: Virtual page number; bit 0 selects the odd page of the pair.
- `item`: Page mapping that holds the page.
- `pageVirtualAddress`: Ignored; the value is overwritten before use.
- `out`: The page's byte in its region's page table.

### Vhandler_UnmapResourcePage

```c
void Vhandler_UnmapResourcePage(ResourcePageMapping *mapping);
```

Removes a resource page from the TLB.

Behavior:

- Returns when the mapping has no TLB slot. Otherwise it removes the page from the slot record, remaps the entry with the other page alone, or unmaps it and clears the record's page number when neither remains. It sets the mapping's slot to 0xFF.

Parameters:

- `mapping`: Page mapping to unmap.

### detachPage

```c
static __inline__ void detachPage(ResourcePageMapping *mapping);
```

Pointer hazard: Detaching the only entry writes through a null pointer.

Detaches a page mapping from the usage list.

Behavior:

- Joins its neighbours and moves g_pagerLruHead or g_pagerLruTail when the mapping was at that end. The mapping's own links are left as they were.

Parameters:

- `mapping`: Mapping in the list.

### oldestPage

```c
static __inline__ ResourcePageMapping *oldestPage(PageList *list);
```

Reads the head of a page list, the page used longest ago.

Behavior:

- Returns the head pointer and writes nothing.

Parameters:

- `list`: Page list.

Returns: The first mapping, or null for an empty list.

### appendPage

```c
static __inline__ void appendPage(ListHeader *list, ListLink *node);
```

Links a node in at the tail of a list.

Behavior:

- Sets the node's links, moves the tail to the node and also the head when the list was empty.

Parameters:

- `list`: List to extend.
- `node`: Node not linked into the list.

### findPageRegion

```c
static __inline__ Region *findPageRegion(u32 page);
```

Finds the pager region that holds a virtual page.

Behavior:

- Walks the regions from the one inside the pager state. It writes nothing.

Parameters:

- `page`: Virtual page number (address divided by 4096).

Returns: The region, or null when no region holds the page.

### Vhandler_HandleResourcePageRequest

```c
void Vhandler_HandleResourcePageRequest(void);
```

Serves a CPU fault, loading or remapping the resource page that was touched.

Behavior:

- For a TLB modification or load fault inside a region it counts the request. A resident page is mapped if needed and the faulted thread restarts. An absent page takes a free job, recycles the oldest mapping and queues the load, leaving the thread stopped. Any other fault waits two seconds, writes back the data cache, disables interrupts and jumps to the boot entry.

Note: Blocks the dispatcher while no page job is free.

### Vhandler_UpdatePagerStatistics

```c
void Vhandler_UpdatePagerStatistics(void);
```

Ages the page mappings and records pager statistics.

Behavior:

- Adds 1 to the age of all 24 page mappings and writes into the pager counters, from byte 0x10, the oldest and youngest prior age, the age of the least recently used mapping, and the total bytes of all regions.

### Vhandler_MapBootstrapAddressRange

```c
void Vhandler_MapBootstrapAddressRange(void);
```

Maps the low 2 MiB of physical memory at virtual 0x200000.

Behavior:

- Writes TLB entry 31 with two 1 MiB pages, 0x200000 to physical 0 and 0x300000 to physical 0x100000.

### Vhandler_AllocateVirtualRegion

```c
void *Vhandler_AllocateVirtualRegion(s32 sourceAddress, s32 unusedArgument, s32 regionLabel);
```

Creates a demand paged virtual region over a range of cartridge data.

Behavior:

- Allocates a cache block for the region record and its page table, asks the pager dispatcher to place it, and blocks until the reply arrives.

Parameters:

- `sourceAddress`: Size of the data in bytes, despite the name.
- `unusedArgument`: Unused.
- `regionLabel`: Cartridge address of the data, despite the name; stored as the region's page source.

Returns: Virtual start address of the region.

### Vhandler_FreeVirtualRegion

```c
void Vhandler_FreeVirtualRegion(s32 regionHandle);
```

Pointer hazard: Pointers into the region MUST NOT be used afterwards.

Frees a virtual region.

Behavior:

- Sends a release request to the pager dispatcher, blocks for the region record it returns and releases that record's cache resource.

Parameters:

- `regionHandle`: Virtual start address returned by Vhandler_AllocateVirtualRegion.

### Vhandler_GetPagerCounters

```c
void Vhandler_GetPagerCounters(struct PagerCounters *outCounters);
```

Returns the pager counters.

Behavior:

- Copies the pager's 0x20-byte counters record, without locking.

Parameters:

- `outCounters`: Receives the counters.

### Vhandler_RunPagerDispatcher

```c
void Vhandler_RunPagerDispatcher(void);
```

Runs the pager dispatcher thread.

Behavior:

- Creates and starts the page load worker thread, then loops forever on the pager queue, handling by request type: 0 CPU fault, 1 finished page job, 2 region release, 3 region assignment. Other types are ignored.

### Vhandler_RunPageLoadWorker

```c
void Vhandler_RunPageLoadWorker(void *threadArg);
```

Runs the page load worker thread.

Behavior:

- Loops forever on the pending job queue. When the page is still not resident it reads it from the cartridge into the mapping's page buffer and invalidates both caches for it. It then marks the job as type 1 and sends it to the dispatcher.

Parameters:

- `threadArg`: Unused.

### Vhandler_RemovePageChainNode

```c
void Vhandler_RemovePageChainNode(PageChain *list, ResourcePageMapping *node);
```

Pointer hazard: Removing the only node writes through a null pointer.

Unlinks a page node from its chain.

Behavior:

- Joins the node's neighbours and moves the chain's head or tail when the node was at that end.

Parameters:

- `list`: Chain header.
- `node`: Node in the chain.

### Virtual_AppendPageChainNode

```c
void Virtual_AppendPageChainNode(ListHeader *pageChain, void *nodeStorage);
```

Appends a page node to a chain.

Behavior:

- Links the node after the tail and makes it the tail, and also the head when the chain was empty.

Parameters:

- `pageChain`: Chain header.
- `nodeStorage`: Node to append, beginning with its links; it MUST NOT already be in the chain.

### Virtual_PrependPageChainNode

```c
void Virtual_PrependPageChainNode(ListHeader *pageChain, ListLink *pageNode);
```

Prepends a page node to a chain.

Behavior:

- Links the node before the head and makes it the head, and also the tail when the chain was empty.

Parameters:

- `pageChain`: Chain header.
- `pageNode`: Node to prepend; it MUST NOT already be in the chain.

### Virtual_FindRegionForPage

```c
void *Virtual_FindRegionForPage(u32 virtualPage);
```

Finds the region that holds a virtual page.

Behavior:

- Walks the region list from g_pagerRegionHead and writes nothing.

Parameters:

- `virtualPage`: Virtual page number.

Returns: The region whose page range holds it, or null.

### Virtual_AcquireRecycledPage

```c
ResourcePageMapping *Virtual_AcquireRecycledPage(void);
```

Pointer hazard: The list MUST hold at least two mappings, or the unlink writes through a null pointer.

Takes the least recently used page mapping for reuse.

Behavior:

- Removes the head of the usage list, unmaps it from the TLB, marks its page absent in its region's page table and resets its page number and age.

Returns: The detached mapping; the caller MUST link it back into the list.

### Virtual_ReleaseVirtualRegion

```c
void Virtual_ReleaseVirtualRegion(VirtualRegionOwnerState *allocation);
```

Pointer hazard: The handle is not validated: an unknown address, or that of the first region, leads to a null dereference.

Releases a virtual region on the dispatcher.

Behavior:

- Unlinks the region that starts at the handle's page, unmaps each of its resident pages and marks their mappings unused, then sends the region record to the reply queue.

Parameters:

- `allocation`: Release request with the region address and reply queue.

### Virtual_AssignVirtualRegion

```c
void Virtual_AssignVirtualRegion(RegionDesc *desc);
```

Places a new region in virtual address space.

Behavior:

- Appends the region after the last one, starting on an even page at or above page 0x800. It puts the page table right after the record, fills an even number of its entries with 0xFF and sends the start address to the reply queue.

Parameters:

- `desc`: Request with the size in bytes, the region storage and the reply queue.

### Virtual_FinishPageJob

```c
void Virtual_FinishPageJob(ResourcePageJob *req);
```

Completes a page load job and restarts the faulted thread.

Behavior:

- A newly loaded page joins the recent end of the usage list, is mapped and has its caches invalidated. If the page became resident meanwhile, the job's unused mapping goes to the old end for reuse. Either way the thread restarts and the job returns to the free job queue.

Parameters:

- `req`: Finished page job.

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
