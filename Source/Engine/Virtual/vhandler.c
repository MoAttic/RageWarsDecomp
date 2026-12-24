#include "Io/debug_memory.h"
#include "Pr/os_internal_error.h"
#include "Engine/session.h"
#include "Engine/textload.h"
#include "Engine/lists.h"
#include "Sched/sky_postscreenmessage.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/Virtual/vhandler.h"
#include "Engine/Cinema/cinema.h"
#include "Common/cache_allocateresource.h"
#include "Engine/Cache/loader.h"
#include "Engine/defs.h"
#include "Cache/cache_allocateresourceat.h"

/**
 * Fills memory with a byte.
 *
 * @behavior Writes value to n consecutive bytes, one at a time.
 * @param dst First byte to write.
 * @param value Byte to store.
 * @param n Number of bytes, not negative.
 */
static inline void fill(void *dst, u8 value, s32 n) {
    u8 *p = dst;

    while (n--) {
        *p++ = value;
    }
}

/**
 * Initializes the TLB based resource pager and starts its dispatcher thread.
 *
 * @behavior Clears the pager state, unmaps the TLB, sets up the 24 TLB slot records, the 24 page mappings in the usage list, three queues, 8 free page jobs and a 256-page region at page 0x400. Above 4 MiB it maps 0x400000 onto the memory past the reported size, loading it from the cartridge when at least 5 MiB is reported. It takes over the CPU fault event and starts the dispatcher thread.
 * @note The name says EuroExtended, but startup calls it in every version.
 */
void Vhandler_InitializePagerEuroExtended(void) {
    u32 extra;
    u32 i;

    extra = Defs_GetMemorySize() + K0BASE;
    if (extra <= (K0BASE + 0x400000)) {
        extra = 0;
    }
    fill(&g_resourcePager, 0, sizeof(PagerState));
    fill(g_resourcePager.lookup, 0xFF, sizeof(g_resourcePager.lookup));
    fill(g_resourcePager.slots, 0xFF, sizeof(g_resourcePager.slots));
    osUnmapTLBAll();
    for (i = 0; i < 24; i++) {
        g_resourcePager.entries[i].id = 0xFFFF;
        g_resourcePager.entries[i].team = 0xFF;
        g_resourcePager.entries[i].slot = 0xFF;
    }
    g_resourcePager.fBF4 = 0;
    g_resourcePager.head = 0;
    for (i = 0; i < 24; i++) {
        g_resourcePager.slots[i].chain.next = 0;
        g_resourcePager.slots[i].chain.prev = 0;
        Virtual_AppendPageChainNode((ListHeader *)&g_resourcePager.head, &g_resourcePager.slots[i]);
        g_resourcePager.slots[i].chain.index = i;
    }
    osCreateMesgQueue(&g_resourcePager.completion, g_resourcePager.list0Data, 33);
    osCreateMesgQueue(&g_resourcePager.jobs, g_resourcePager.list1Data, 8);
    osCreateMesgQueue(&g_resourcePager.pending, g_resourcePager.list2Data, 8);
    g_resourcePager.regions.start = 0x400;
    g_resourcePager.regions.pages = 256;
    g_resourcePager.regions.map = g_resourcePager.lookup;
    g_resourcePager.regions.next = 0;
    g_resourcePager.regions.source = (u8 (*)[4096])((u32) g_pagerCartridgeData | 0xB0000000);
    g_resourcePager.fD72 = 0;
    if (Defs_GetMemorySize() > 5242879) {
        Cartridge_ReadChunksAndWait(&g_cartridgeReadWorker, g_pagerCartridgeData, g_pagerExpansionDataSize, extra);
    }
    if (extra != 0) {
        osMapTLB(0, 0x1FE000, 0x400000, extra + K0BASE, -1, 7);
        g_resourcePager.fD70 = 1;
        g_resourcePager.fD72 = 1;
    }
    for (i = 0; i < 8; i++) {
        osSendMesg(&g_resourcePager.jobs, &g_resourcePager.channels[i], 1);
    }
    g_resourcePager.eventMessage = 0;
    osSetEventMesg(12, &g_resourcePager.completion, &g_resourcePager.eventMessage);
    XPlus_FillMemory(g_resourcePager.pool, 99, 0x200);
    osCreateThread(g_resourcePager.queue, 99, g_pagerWorkerRomEntry, 0, g_resourcePager.queueData, 147);
    osStartThread(g_resourcePager.queue);
}

/* Array views share measured storage: FF F2A - FF B5B = 0x3CF;
 * the two four-byte-stride index streams occupy adjacent bytes. */


/**
 * Reads a page mapping link.
 *
 * @behavior Returns the stored pointer and writes nothing.
 * @param value Address of the link.
 * @return The linked mapping, or null.
 */
static __inline__ ResourcePageMapping *readLink(ResourcePageMapping **value) { return *value; }

/**
 * Writes a page mapping link.
 *
 * @behavior Stores the mapping pointer in the link.
 * @param where Address of the link.
 * @param value Mapping to link, or null.
 */
static __inline__ void writeLink(ResourcePageMapping **where, ResourcePageMapping *value) { *where = value; }


/**
 * Takes the next TLB slot in round robin order.
 *
 * @behavior Advances the slot counter, restarting from the second counter's value on reaching 24. For each page mapping recorded in the taken slot it sets the mapping's slot and the record's index to 0xFF. The TLB itself is not touched.
 * @return The slot index.
 */
int Vhandler_RecycleTlbSlot(void) {
    u16 previous;
    s16 index;
    previous = g_pagerPageCounters[0];
    g_pagerPageCounters[0] = previous + 1;
    if ((s16)(previous + 1) >= 24) {
        g_pagerPageCounters[0] = g_pagerPageCounters[1];
    }
    index = (s16)previous;
    if (g_pagerTlbSlots[index].team != 0xFF) {
        g_pagerPageMappings[g_pagerTlbSlots[index].team].slot = 0xFF;
        g_pagerTlbSlots[index].team = 0xFF;
    }
    if (g_pagerTlbSlots[index].slot != 0xFF) {
        g_pagerPageMappings[g_pagerTlbSlots[index].slot].slot = 0xFF;
        g_pagerTlbSlots[index].slot = 0xFF;
    }
    return index;
}

/**
 * Enters a resident resource page into the TLB, sharing the entry with its pair page.
 *
 * @behavior Reuses the pair page's TLB slot or takes a new one. A new slot also adopts a resident pair page and moves it to the recent end of the usage list. It records the virtual page and slot in the mapping, stores the mapping index in the page table and writes the two-page TLB entry with osMapTLB.
 * @param flags Virtual page number; bit 0 selects the odd page of the pair.
 * @param item Page mapping that holds the page.
 * @param pageVirtualAddress Ignored; the value is overwritten before use.
 * @param out The page's byte in its region's page table.
 * @hazard The usage list unlink dereferences a null pointer if the pair page is its only entry.
 */
void Vhandler_MapResourcePage(s16 flags, ResourcePageMapping *item, s32 pageVirtualAddress, u8 *out) {
    u8 *pair;
    s32 mapped;
    s32 slot;
    ResourcePageMapping *entry;
    u32 first;
    s32 second;
    pair = out;
    if (flags & 1) pair = out - 1;
    if (pair[0] != 0xFF && g_pagerSlotLookupStorage.marks[pair[0] * 16] != 0xFF) {
        slot = g_pagerSlotLookupStorage.marks[pair[0] * 16];
        g_pagerTlbSlots[(s16)slot].slot = item->index;
    } else if (pair[1] != 0xFF && g_pagerSlotLookupStorage.marks[pair[1] * 16] != 0xFF) {
        slot = g_pagerSlotLookupStorage.marks[pair[1] * 16];
        g_pagerTlbSlots[(s16)slot].team = item->index;
    } else {
        slot = Vhandler_RecycleTlbSlot();
        if (flags & 1) {
            g_pagerTlbSlots[(s16)slot].slot = item->index;
            if (pair[0] != 0xFF) {
                entry = &g_resourcePager.slots[pair[0]].chain;
                g_pagerTlbSlots[(s16)slot].team = entry->index;
                entry->slot = slot;
                if (readLink(&entry->prev) != 0) readLink(&entry->prev)->next = readLink(&entry->next);
                else { g_pagerLruHead = readLink(&entry->next); readLink(&entry->next)->prev = 0; }
                if (readLink(&entry->next) != 0) readLink(&entry->next)->prev = readLink(&entry->prev);
                else { g_pagerLruTail = readLink(&entry->prev); readLink(&entry->prev)->next = 0; }
                writeLink(&entry->next, 0);
                writeLink(&entry->prev, g_resourcePager.tail);
                if (g_resourcePager.tail != 0) g_resourcePager.tail->next = entry;
                g_pagerLruTail = entry;
                if (g_pagerLruHead == 0) g_pagerLruHead = entry;
            }
        } else {
            g_pagerTlbSlots[(s16)slot].team = item->index;
            if (pair[1] != 0xFF) {
                entry = &g_resourcePager.slots[pair[1]].chain;
                g_pagerTlbSlots[(s16)slot].slot = entry->index;
                entry->slot = slot;
                if (readLink(&entry->prev) != 0) readLink(&entry->prev)->next = readLink(&entry->next);
                else { g_pagerLruHead = readLink(&entry->next); readLink(&entry->next)->prev = 0; }
                if (readLink(&entry->next) != 0) readLink(&entry->next)->prev = readLink(&entry->prev);
                else { g_pagerLruTail = readLink(&entry->prev); readLink(&entry->prev)->next = 0; }
                writeLink(&entry->next, 0);
                writeLink(&entry->prev, g_resourcePager.tail);
                if (g_resourcePager.tail != 0) g_resourcePager.tail->next = entry;
                g_pagerLruTail = entry;
                if (g_pagerLruHead == 0) g_pagerLruHead = entry;
            }
        }
        g_pagerTlbSlots[(s16)slot].id = flags & 0xFFFE;
    }
    item->id = flags;
    item->slot = slot;
    *out = item->index;
    mapped = (s16)slot;
    pageVirtualAddress = g_pagerTlbSlots[mapped].id << 12;
    if (g_pagerTlbSlots[mapped].team != 0xFF)
        first = ((uintptr_t)&g_pagerPageStorage & 0x3FFFFFF) + (g_pagerTlbSlots[mapped].team << 12);
    else first = -1;
    osMapTLB(mapped, 0, pageVirtualAddress, first,
        g_pagerTlbSlots[(s16)slot].slot != 0xFF ? ((uintptr_t)&g_pagerPageStorage & 0x3FFFFFF) + (g_pagerTlbSlots[(s16)slot].slot << 12) : -1, 7);
}

/**
 * Removes a resource page from the TLB.
 *
 * @behavior Returns when the mapping has no TLB slot. Otherwise it removes the page from the slot record, remaps the entry with the other page alone, or unmaps it and clears the record's page number when neither remains. It sets the mapping's slot to 0xFF.
 * @param mapping Page mapping to unmap.
 */
void Vhandler_UnmapResourcePage(ResourcePageMapping *mapping) {
    s32 slot;

    if (mapping->slot == 0xFF) {
        return;
    }
    if (mapping->id & 1) {
        g_pagerTlbSlots[mapping->slot].slot = 0xFF;
        slot = mapping->slot;
        if (g_pagerTlbSlots[slot].team == 0xFF) {
            goto unmap;
        }
        osMapTLB(slot, 0, g_pagerTlbSlots[slot].id << 12,
                      ((intptr_t)&g_pagerPageStorage & 0x3FFFFFF) + (g_pagerTlbSlots[slot].team << 12), -1, 7);
    } else {
        g_pagerTlbSlots[mapping->slot].team = 0xFF;
        slot = mapping->slot;
        if (g_pagerTlbSlots[slot].slot == 0xFF) {
        unmap:
            osUnmapTLB(slot);
            g_pagerTlbSlots[mapping->slot].id = 0xFFFF;
        } else {
            osMapTLB(slot, 0, g_pagerTlbSlots[slot].id << 12, -1,
                          ((intptr_t)&g_pagerPageStorage & 0x3FFFFFF) + (g_pagerTlbSlots[slot].slot << 12), 7);
        }
    }
    mapping->slot = 0xFF;
}

/**
 * Detaches a page mapping from the usage list.
 *
 * @behavior Joins its neighbours and moves g_pagerLruHead or g_pagerLruTail when the mapping was at that end. The mapping's own links are left as they were.
 * @param mapping Mapping in the list.
 * @hazard Detaching the only entry writes through a null pointer.
 */
static __inline__ void detachPage(ResourcePageMapping *mapping) {
    if (readLink(&mapping->prev)) readLink(&mapping->prev)->next = readLink(&mapping->next);
    else {
        g_pagerLruHead = readLink(&mapping->next);
        readLink(&mapping->next)->prev = 0;
    }
    if (readLink(&mapping->next)) readLink(&mapping->next)->prev = readLink(&mapping->prev);
    else {
        g_pagerLruTail = readLink(&mapping->prev);
        readLink(&mapping->prev)->next = 0;
    }
}
/* The pager uses the same two-pointer list operations as its worker. */
/**
 * The usage list as the pager helpers see it.
 *
 * @behavior Overlays g_pagerLruHead and g_pagerLruTail so both ends are reached through one list pointer.
 */
typedef struct PageList {
    /** Least recently used mapping. */
    ResourcePageMapping *head;
    /** Most recently used mapping. */
    ResourcePageMapping *tail;
} PageList;
/**
 * Reads the head of a page list, the page used longest ago.
 *
 * @behavior Returns the head pointer and writes nothing.
 * @param list Page list.
 * @return The first mapping, or null for an empty list.
 */
static __inline__ ResourcePageMapping *oldestPage(PageList *list) {
    return list->head;
}
/**
 * Links a node in at the tail of a list.
 *
 * @behavior Sets the node's links, moves the tail to the node and also the head when the list was empty.
 * @param list List to extend.
 * @param node Node not linked into the list.
 */
static __inline__ void appendPage(ListHeader *list, ListLink *node) {
    ListLink *tail;
    node->next = 0;
    node->prev = list->tail;
    tail = list->tail;
    if (tail) tail->next = node;
    list->tail = node;
    if (!list->head) list->head = node;
}
/**
 * Finds the pager region that holds a virtual page.
 *
 * @behavior Walks the regions from the one inside the pager state. It writes nothing.
 * @param page Virtual page number (address divided by 4096).
 * @return The region, or null when no region holds the page.
 */
static __inline__ Region *findPageRegion(u32 page) {
    Region *region;
    for (region = &g_resourcePager.regions; region != 0; region = region->next) {
        if (page >= region->start && page < region->start + region->pages) break;
    }
    return region;
}
/**
 * Serves a CPU fault, loading or remapping the resource page that was touched.
 *
 * @behavior For a TLB modification or load fault inside a region it counts the request. A resident page is mapped if needed and the faulted thread restarts. An absent page takes a free job, recycles the oldest mapping and queues the load, leaving the thread stopped. Any other fault waits two seconds, writes back the data cache, disables interrupts and jumps to the boot entry.
 * @note Blocks the dispatcher while no page job is free.
 */
void Vhandler_HandleResourcePageRequest(void) {
    OSThread *thread;
    Region *region;
    ResourcePageMapping *mapping;
    ResourcePageJob *job;
    u8 *slot;
    u32 page, kind;
    u64 start, elapsed;
    f32 duration;
    f32 scale;
    f32 limit;
    thread = __osGetCurrFaultedThread();
    kind = thread->context.cause & 0x7C;
    if (kind == 4 || kind == 8) {
        g_resourcePager.counters.requests++;
        page = thread->context.badvaddr >> 12;
        region = findPageRegion(page);
        if (region) {
            g_resourcePager.counters.lastAddress = thread->context.badvaddr;
            slot = &region->map[page - region->start];
            if (*slot != 0xFF) {
                mapping = &g_resourcePager.slots[*slot].chain;
                if (mapping->slot == 0xFF) {
                    detachPage(mapping);
                    Vhandler_MapResourcePage(page, mapping, (u8)thread->id, slot);
                    appendPage((ListHeader *)&g_pagerLruHead, (ListLink *)mapping);
                }
                thread->flags = 2;
                osStartThread(thread);
                return;
            }
            osRecvMesg(&g_resourcePager.jobs, (void **)&job, 1);
            g_resourcePager.counters.misses++;
            job->source = region->source[page - region->start];
            job->size = 4096;
            mapping = oldestPage((PageList *)&g_pagerLruHead);
            detachPage(mapping);
            Vhandler_UnmapResourcePage(mapping);
            if (mapping->id != 0xFFFF) {
                Region *previousRegion = Virtual_FindRegionForPage(mapping->id);
                previousRegion->map[mapping->id - previousRegion->start] = 0xFF;
                mapping->id = 0xFFFF;
            }
            mapping->age = 0;
            job->mapping = mapping;
            job->page = page;
            job->slot = slot;
            job->thread = thread;
            osSendMesg(&g_resourcePager.pending, job, 1);
            return;
        }
        start = osGetTime();
        scale = k_pagerRequestStatisticScale;
        limit = k_pagerRequestStatisticLimit;
        do {
            elapsed = ((osGetTime() - start) << 6) / 3000;
            duration = elapsed;
        } while (duration * scale < limit);
    } else {
        start = osGetTime();
        scale = k_pagerMissStatisticScale;
        limit = k_pagerMissStatisticLimit;
        do {
            elapsed = ((osGetTime() - start) << 6) / 3000;
            duration = elapsed;
        } while (duration * scale < limit);
    }
    osWritebackDCacheAll();
    osSetIntMask(1);
    ((void (*)(void))(K0BASE + 0x400))();
    g_pagerLastMappedSlot = -1;
    thread->flags = 2;
    osStartThread(thread);
}


/**
 * Ages the page mappings and records pager statistics.
 *
 * @behavior Adds 1 to the age of all 24 page mappings and stores oldestAge, youngestAge, leastRecentAge and regionBytes of the pager counters. The two extremes are the ages before the increment.
 */
void Vhandler_UpdatePagerStatistics(void) {
    u32 maximumAge;
    u32 minimumAge;
    s32 slotIndex;
    u32 *slotAge;
    u32 age;
    Region *region;
    s32 allocatedBytes;
    u16 pagesValue;
    s32 *out;
    s32 *ordered;

    maximumAge = 0;
    minimumAge = K0BASE;
    slotIndex = 0;
    slotAge = &g_pagerSlotAgeHead;
    do {
        age = *slotAge;
        if (maximumAge < age) {
            maximumAge = age;
        }
        if (age < minimumAge) {
            minimumAge = age;
        }
        *slotAge = age + 1;
        slotIndex += 1;
        slotAge += 4;
    } while (slotIndex < 24);

    region = &g_pagerRegionHead;
    allocatedBytes = 0;
    if (&g_pagerRegionHead != 0) {
        do {
            pagesValue = region->pages;
            region = region->next;
            allocatedBytes += pagesValue << 12;
        } while (region != 0);
    }

    out = g_pagerStatisticBuffer;
    ordered = out;
    *ordered = allocatedBytes;
    ordered[-3] = maximumAge;
    ordered[-2] = minimumAge;
    __builtin_memcpy(&out[-1], &g_pagerLruHead->age, sizeof(g_pagerLruHead->age));
}

/**
 * Maps the low 2 MiB of physical memory at virtual 0x200000.
 *
 * @behavior Writes TLB entry 31 with two 1 MiB pages, 0x200000 to physical 0 and 0x300000 to physical 0x100000.
 */
void Vhandler_MapBootstrapAddressRange(void) {
    osMapTLB(31, 0x1FE000, 0x200000, 0, 0x100000, 7);
}

/**
 * Creates a demand paged virtual region over a range of cartridge data.
 *
 * @behavior Allocates a cache block for the region record and its page table, asks the pager dispatcher to place it, and blocks until the reply arrives.
 * @param sourceAddress Size of the data in bytes, despite the name.
 * @param unusedArgument Unused.
 * @param regionLabel Cartridge address of the data, despite the name; stored as the region's page source.
 * @return Virtual start address of the region.
 */
void *Vhandler_AllocateVirtualRegion(s32 sourceAddress, s32 unusedArgument, s32 regionLabel)
{
  char completionQueueStorage[24];
  int pageTableBytes;
  Block10 blk;
  s32 completionMessage;
  u32 pageCount;
  void *unusedPointer;
  u32 rounded;
  struct CacheResourceNode *resourceResult;
  struct Draw *regionAllocation;
  int evenPageCount;
  pageCount = ((u32) (sourceAddress + 0xFFF)) >> 12;
  evenPageCount = (pageCount + 1) & (~1);
  if (1)
  {
    osCreateMesgQueue(completionQueueStorage, (s32) (&completionMessage), 1);
    blk.operation = 3;
    blk.sourceAddress = sourceAddress;
    blk.completionQueue = (void **) completionQueueStorage;
    pageTableBytes = pageCount * 4;
    rounded = evenPageCount + 24;
    resourceResult = Cache_AllocateResource(0, pageTableBytes + rounded, 3, &s_virtualRegionText);
    regionAllocation = resourceResult->data;
    blk.region = regionAllocation;
    regionAllocation->model = (void **)resourceResult;
  }
  ((struct Draw *)blk.region)->allocationMode = regionLabel;
  osSendMesg(&g_resourcePager.completion, &blk.operation, 1);
  osRecvMesg(completionQueueStorage, &unusedPointer, 1);
  return unusedPointer;
}

/**
 * Frees a virtual region.
 *
 * @behavior Sends a release request to the pager dispatcher, blocks for the region record it returns and releases that record's cache resource.
 * @param regionHandle Virtual start address returned by Vhandler_AllocateVirtualRegion.
 * @hazard Pointers into the region MUST NOT be used afterwards.
 */
void Vhandler_FreeVirtualRegion(s32 regionHandle) {
    char completionQueueStorage[24];
    BlockVirtualFreeVirtualRegion block;
    s32 completionMessage;
    struct Draw *unusedPointer;

    osCreateMesgQueue(completionQueueStorage, (intptr_t)&completionMessage, 1);
    block.type = 2;
    block.value = regionHandle;
    block.data = completionQueueStorage;
    osSendMesg(&g_resourcePager.completion, &block, 1);
    osRecvMesg(completionQueueStorage, &unusedPointer, 1);
    Cache_ReleaseResource(0, (unusedPointer)->model);
}

/**
 * Returns the pager counters.
 *
 * @behavior Copies the pager's 0x20-byte counters record, without locking.
 * @param outCounters Receives the counters.
 */
void Vhandler_GetPagerCounters(struct PagerCounters *outCounters) {
    *outCounters = g_resourcePager.counters;
}


/**
 * Runs the pager dispatcher thread.
 *
 * @behavior Creates and starts the page load worker thread, then loops forever on the pager queue, handling by request type: 0 CPU fault, 1 finished page job, 2 region release, 3 region assignment. Other types are ignored.
 */
void Vhandler_RunPagerDispatcher(void) {
    OSMesg request;

    XPlus_FillMemory(g_resourcePager.pool2, 98, sizeof(g_resourcePager.pool2));
    osCreateThread(g_resourcePager.queueData, 98, g_pagerDispatcherRomEntry, 0, g_resourcePager.pool2 + sizeof(g_resourcePager.pool2), 148);
    osStartThread(g_resourcePager.queueData);
    for (;;) {
        osRecvMesg(&g_resourcePager.completion, &request, 1);
        switch (((Request *)request)->type) {
        case 0:
            Vhandler_HandleResourcePageRequest();
            break;
        case 1:
            Virtual_FinishPageJob(request);
            break;
        case 3:
            Virtual_AssignVirtualRegion(request);
            break;
        case 2:
            Virtual_ReleaseVirtualRegion(request);
            break;
        }
    }
}


/**
 * Runs the page load worker thread.
 *
 * @behavior Loops forever on the pending job queue. When the page is still not resident it reads it from the cartridge into the mapping's page buffer and invalidates both caches for it. It then marks the job as type 1 and sends it to the dispatcher.
 * @param threadArg Unused.
 */
void Vhandler_RunPageLoadWorker(void *threadArg) {
    OSMesgQueue queue;
    OSMesg queueMessage;
    OSMesg message;

    osCreateMesgQueue(&queue, &queueMessage, 1);
    for (;;) {
        osRecvMesg(&g_resourcePager.pending, &message, 1);
        if (*((ResourcePageJob *)message)->slot == 0xFF) {
            Cartridge_ReadChunksAndWait(&g_cartridgeReadWorker, ((ResourcePageJob *)message)->source, (void *)((((ResourcePageJob *)message)->size + 1) & ~1),
                             (uintptr_t)&g_pagerPageStorage + (((ResourcePageJob *)message)->mapping->index << 12));
            osInvalDCache(&g_pagerPageStorage + (((ResourcePageJob *)message)->mapping->index << 12), 0x1000);
            osInvalICache(&g_pagerPageStorage + (((ResourcePageJob *)message)->mapping->index << 12), 0x1000);
        }
        ((Request *)message)->type = 1;
        osSendMesg(&g_resourcePager.completion, message, 1);
    }
}

/**
 * Ends of a chain of page mappings.
 *
 * @behavior Both ends are NULL for an empty chain.
 */
typedef struct PageChain {
    /** First mapping of the chain. */
    ResourcePageMapping *head;
    /** Last mapping of the chain. */
    ResourcePageMapping *tail;
} PageChain;

/**
 * Unlinks a page node from its chain.
 *
 * @behavior Joins the node's neighbours and moves the chain's head or tail when the node was at that end.
 * @param list Chain header.
 * @param node Node in the chain.
 * @hazard Removing the only node writes through a null pointer.
 */
void Vhandler_RemovePageChainNode(PageChain *list, ResourcePageMapping *node) {
    if (node->prev != 0) {
        node->prev->next = node->next;
    } else {
        list->head = node->next;
        node->next->prev = 0;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    } else {
        list->tail = node->prev;
        node->prev->next = 0;
    }
}


/**
 * Appends a page node to a chain.
 *
 * @behavior Links the node after the tail and makes it the tail, and also the head when the chain was empty.
 * @param pageChain Chain header.
 * @param nodeStorage Node to append, beginning with its links; it MUST NOT already be in the chain.
 */
void Virtual_AppendPageChainNode(ListHeader *pageChain, void *nodeStorage) {
    ListLink *previousTail;

    ((ListLink *)nodeStorage)->next = 0;
    ((ListLink *)nodeStorage)->prev = pageChain->tail;
    previousTail = pageChain->tail;
    if (previousTail != 0) {
        previousTail->next = nodeStorage;
    }
    pageChain->tail = nodeStorage;
    if (pageChain->head == 0) {
        pageChain->head = nodeStorage;
    }
}

/**
 * Prepends a page node to a chain.
 *
 * @behavior Links the node before the head and makes it the head, and also the tail when the chain was empty.
 * @param pageChain Chain header.
 * @param pageNode Node to prepend; it MUST NOT already be in the chain.
 */
void Virtual_PrependPageChainNode(ListHeader *pageChain, ListLink *pageNode) {
    ListLink *previousHead;

    pageNode->prev = 0;
    pageNode->next = pageChain->head;
    previousHead = pageChain->head;
    if (previousHead != 0) {
        previousHead->prev = pageNode;
    }
    pageChain->head = pageNode;
    if (pageChain->tail == 0) {
        pageChain->tail = pageNode;
    }
}

/**
 * Finds the region that holds a virtual page.
 *
 * @behavior Walks the region list from g_pagerRegionHead and writes nothing.
 * @param virtualPage Virtual page number.
 * @return The region whose page range holds it, or null.
 */
void *Virtual_FindRegionForPage(u32 virtualPage) {
    NodeVirtualFindRegionForPage *region;
    u16 firstPage;

    region = (NodeVirtualFindRegionForPage *)&g_pagerRegionHead;
    if (&g_pagerRegionHead != 0) {
    loop_1:
        firstPage = region->firstPage;
        if ((virtualPage < firstPage) || (virtualPage >= (u32)(firstPage + region->pageCount))) {
            region = region->next;
            if (region != 0) {
                goto loop_1;
            }
        }
    }
    return region;
}



/**
 * Takes the least recently used page mapping for reuse.
 *
 * @behavior Removes the head of the usage list, unmaps it from the TLB, marks its page absent in its region's page table and resets its page number and age.
 * @return The detached mapping; the caller MUST link it back into the list.
 * @hazard The list MUST hold at least two mappings, or the unlink writes through a null pointer.
 */
ResourcePageMapping *Virtual_AcquireRecycledPage(void) {
    ResourcePageMapping *entry;
    Region *node;

    entry = g_pagerLruHead;
    if (entry->prev != 0) {
        entry->prev->next = *(ResourcePageMapping * volatile *)&entry->next;
    } else {
        g_pagerLruHead = entry->next;
        (*(ResourcePageMapping * volatile *)&entry->next)->prev = 0;
    }
    if (entry->next != 0) {
        entry->next->prev = *(ResourcePageMapping * volatile *)&entry->prev;
    } else {
        g_pagerLruTail = entry->prev;
        (*(ResourcePageMapping * volatile *)&entry->prev)->next = 0;
    }

    Vhandler_UnmapResourcePage(entry);
    if (entry->id != 0xFFFF) {
        node = Virtual_FindRegionForPage(entry->id);
        node->map[entry->id - node->start] = 0xFF;
        entry->id = 0xFFFF;
    }
    entry->age = 0;
    return entry;
}

/**
 * Releases a virtual region on the dispatcher.
 *
 * @behavior Unlinks the region that starts at the handle's page, unmaps each of its resident pages and marks their mappings unused, then sends the region record to the reply queue.
 * @param allocation Release request with the region address and reply queue.
 * @hazard The handle is not validated: an unknown address, or that of the first region, leads to a null dereference.
 */
void Virtual_ReleaseVirtualRegion(VirtualRegionOwnerState *allocation) {
    Region *node;
    Region *prev;
    u8 *slot;
    s32 i;
    u32 key;

    node = &g_pagerRegionHead;
    key = allocation->handle >> 12;
    prev = 0;
    while (node != 0) {
        if (node->start == key) {
            break;
        }
        prev = node;
        node = node->next;
    }
    prev->next = node->next;
    slot = node->map;
    for (i = 0; i < node->pages; i++) {
        if (*slot != 0xFF) {
            Vhandler_UnmapResourcePage(&g_pagerPageMappings[*slot]);
            g_pagerPageMappings[*slot].id = 0xFFFF;
        }
        slot++;
    }
    osSendMesg(allocation->queue, node, 1);
}

/**
 * Places a new region in virtual address space.
 *
 * @behavior Appends the region after the last one, starting on an even page at or above page 0x800. It puts the page table right after the record, fills an even number of its entries with 0xFF and sends the start address to the reply queue.
 * @param desc Request with the size in bytes, the region storage and the reply queue.
 */
void Virtual_AssignVirtualRegion(RegionDesc *desc)
{
    Region *p;
    Region *prev;
    Region *r;
    unsigned int start;
    s32 pages;
    s32 count;
    u8 *map;
    s32 i;
    s32 fill;

    start = 0;
    pages = (desc->size + 4095) / 0x1000;
    p = &g_pagerRegionHead;
    prev = 0;
    r = desc->region;
    r->map = (u8 *)(r + 1);
    count = (pages + 1) & ~1;
    for (; p != 0; p = p->next) {
        prev = p;
        start = p->start + p->pages;
    }
    if (start & 1) {
        start++;
    }
    if (start < 0x800) {
        start = 0x800;
    }
    i = count;
    r->start = start;
    r->pages = pages;
    r->next = 0;
    prev->next = r;
    map = r->map;
    fill = 0xFF;
    while (i-- != 0) {
        *map++ = fill;
    }
    osSendMesg(desc->replyQueue, start << 12, 1);
}


/**
 * Completes a page load job and restarts the faulted thread.
 *
 * @behavior A newly loaded page joins the recent end of the usage list, is mapped and has its caches invalidated. If the page became resident meanwhile, the job's unused mapping goes to the old end for reuse. Either way the thread restarts and the job returns to the free job queue.
 * @param req Finished page job.
 */
void Virtual_FinishPageJob(ResourcePageJob *req) {
    ResourcePageMapping *link;

    if (*req->slot == 0xFF) {
        link = req->mapping;
        writeLink(&link->next, 0);
        writeLink(&link->prev, g_resourcePager.tail);
        if (g_resourcePager.tail != 0) {
            g_resourcePager.tail->next = link;
        }
        g_pagerLruTail = link;
        if (g_pagerLruHead == 0) {
            g_pagerLruHead = link;
        }
        Vhandler_MapResourcePage(req->page, req->mapping, (u8)req->thread->id, req->slot);
        osInvalDCache((void *)(req->page << 12), 0x1000);
        osInvalICache((void *)(req->page << 12), 0x1000);
    } else {
        link = req->mapping;
        writeLink(&link->prev, 0);
        writeLink(&link->next, g_resourcePager.head);
        if (g_resourcePager.head != 0) {
            g_resourcePager.head->prev = link;
        }
        g_pagerLruHead = link;
        if (g_pagerLruTail == 0) {
            g_pagerLruTail = link;
        }
    }
    req->thread->flags = 2;
    osStartThread(req->thread);
    osSendMesg(g_pagerPendingQueue, req, 1);
}

#if !(defined(VERSION_US_REV1))
const char g_virtualRegionText[15] =
    "Virtual Region\000";
#endif

#if defined(VERSION_US_REV1)
const unsigned char s_virtualRegionText[15] =
    "Virtual Region";
#endif

const float k_vhandlerConstantWords[4] = {
    1.0e-06f, 2.0f, 1.0e-06f, 2.0f,
};

/* Eight version specific bytes separate the weapon offsets
 * from the first debugger boundary. Only the table below is enumerated. */
#if defined(VERSION_DE)
MemoryBoundary g_debugMemoryPrefix = { 0x807FFFFF, MEMORY_READ | MEMORY_WRITE };
#elif defined(VERSION_US)
u32 g_debugMemoryPrefix[2] = { 0x52000058, 0x06000010 };
#elif defined(VERSION_EU)
char g_debugMemoryPrefix[8] = "S MENCHA";
#elif defined(VERSION_EU_X)
f32 g_debugMemoryPrefix[2] = { 255.0f, 255.0f };
#elif defined(VERSION_US_REV1)
f32 g_debugMemoryPrefix[2] = { -512.0f, -131072.0f };
#endif

/* Libsn_EnumerateMemoryRanges skips the user segment and stops at wraparound.
 * Libsn_InitializeHostMemoryAccess updates the two RDRAM limits in place. */
MemoryBoundary g_libsnDefaultMemoryRanges[11] = {
    { 0x7FFFFFFF, 0 },
    { 0x807FFFFF, MEMORY_READ | MEMORY_WRITE },
    { 0x9FFFFFFF, 0 },
    { 0xA07FFFFF, MEMORY_READ | MEMORY_WRITE },
    { 0xA3FFFFFF, 0 },
    { 0xA4001FFF, 11 },
    { 0xA5FFFFFF, 0 },
    { 0xA63FFFFF, 7 },
    { 0xAFFFFFFF, 0 },
    { 0xB1FDFFFF, 7 },
    { 0xFFFFFFFF, 0 },
};

s32 g_pagerLastMappedSlot = -2054;

#if defined(VERSION_DE)
u32 g_pagerSlotFill = 0x92060009;
#elif defined(VERSION_US)
char g_pagerSlotFill[4] = "NE_2";
#elif defined(VERSION_EU)
char g_pagerSlotFill[4] = " - C";
#elif defined(VERSION_EU_X)
f32 g_pagerSlotFill = 1.5629761f;
#elif defined(VERSION_US_REV1)
f32 g_pagerSlotFill = 1.5668863f;
#endif

#if defined(VERSION_DE)
/**
 * Region lifecycle hook with no work to do in this version.
 *
 * @behavior Returns at once and touches no state.
 */
void Virtual_RegionLifecycleNoOp(void) {
}
#endif
