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

No docblock yet.

### Vhandler_InitializePagerEuroExtended

```c
void Vhandler_InitializePagerEuroExtended(void);
```

No docblock yet.

### readLink

```c
static __inline__ ResourcePageMapping *readLink(ResourcePageMapping **value);
```

No docblock yet.

### writeLink

```c
static __inline__ void writeLink(ResourcePageMapping **where, ResourcePageMapping *value);
```

No docblock yet.

### Vhandler_RecycleTlbSlot

```c
int Vhandler_RecycleTlbSlot(void);
```

No docblock yet.

### Vhandler_MapResourcePage

```c
void Vhandler_MapResourcePage(s16 flags, ResourcePageMapping *item, s32 pageVirtualAddress, u8 *out);
```

No docblock yet.

### Vhandler_UnmapResourcePage

```c
void Vhandler_UnmapResourcePage(ResourcePageMapping *mapping);
```

No docblock yet.

### detachPage

```c
static __inline__ void detachPage(ResourcePageMapping *mapping);
```

No docblock yet.

### oldestPage

```c
static __inline__ ResourcePageMapping *oldestPage(PageList *list);
```

No docblock yet.

### appendPage

```c
static __inline__ void appendPage(ListHeader *list, ListLink *node);
```

No docblock yet.

### findPageRegion

```c
static __inline__ Region *findPageRegion(u32 page);
```

No docblock yet.

### Vhandler_HandleResourcePageRequest

```c
void Vhandler_HandleResourcePageRequest(void);
```

No docblock yet.

### Vhandler_UpdatePagerStatistics

```c
void Vhandler_UpdatePagerStatistics(void);
```

No docblock yet.

### Vhandler_MapBootstrapAddressRange

```c
void Vhandler_MapBootstrapAddressRange(void);
```

No docblock yet.

### Vhandler_AllocateVirtualRegion

```c
void *Vhandler_AllocateVirtualRegion(s32 sourceAddress, s32 unusedArgument, s32 regionLabel);
```

No docblock yet.

### Vhandler_FreeVirtualRegion

```c
void Vhandler_FreeVirtualRegion(s32 regionHandle);
```

No docblock yet.

### Vhandler_GetPagerCounters

```c
void Vhandler_GetPagerCounters(struct PagerCounters *outCounters);
```

No docblock yet.

### Vhandler_RunPagerDispatcher

```c
void Vhandler_RunPagerDispatcher(void);
```

No docblock yet.

### Vhandler_RunPageLoadWorker

```c
void Vhandler_RunPageLoadWorker(void *threadArg);
```

No docblock yet.

### Vhandler_RemovePageChainNode

```c
void Vhandler_RemovePageChainNode(PageChain *list, ResourcePageMapping *node);
```

No docblock yet.

### Virtual_AppendPageChainNode

```c
void Virtual_AppendPageChainNode(ListHeader *pageChain, void *nodeStorage);
```

No docblock yet.

### Virtual_PrependPageChainNode

```c
void Virtual_PrependPageChainNode(ListHeader *pageChain, ListLink *pageNode);
```

No docblock yet.

### Virtual_FindRegionForPage

```c
void *Virtual_FindRegionForPage(u32 virtualPage);
```

No docblock yet.

### Virtual_AcquireRecycledPage

```c
ResourcePageMapping *Virtual_AcquireRecycledPage(void);
```

No docblock yet.

### Virtual_ReleaseVirtualRegion

```c
void Virtual_ReleaseVirtualRegion(VirtualRegionOwnerState *allocation);
```

No docblock yet.

### Virtual_AssignVirtualRegion

```c
void Virtual_AssignVirtualRegion(RegionDesc *desc);
```

No docblock yet.

### Virtual_FinishPageJob

```c
void Virtual_FinishPageJob(ResourcePageJob *req);
```

No docblock yet.

---

## Related

- Uses: [sky_layers](../../../Include/Common/sky_layers.md), [virtual_pager](../../../Include/Common/virtual_pager.md), [debug_memory](../../../Include/Io/debug_memory.md), [sky_postscreenmessage](../../../Include/Sched/sky_postscreenmessage.md), [types](../../../Include/types.md), [loader](../Cache/loader.md), [defs](../defs.md), [Source/Engine/session](../session.md), [textload](../textload.md)
- Used By: none
- Related Blobs: none
