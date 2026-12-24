#ifndef ENGINE_VIRTUAL_VHANDLER_H
#define ENGINE_VIRTUAL_VHANDLER_H
#include "Common/virtual_pager.h"
#include "Common/sky_layers.h"
#include "types.h"
typedef struct RegionDesc RegionDesc;
typedef struct VirtualRegionOwnerState VirtualRegionOwnerState;

struct ListHeader;
struct ListLink;
struct RegionDesc;
struct ResourcePageMapping;
struct VirtualRegionOwnerState;
/**
 * Request that releases a virtual region.
 *
 * @behavior Holds the request type, the region address and the queue that receives the region record.
 */
struct VirtualRegionOwnerState {
    /** Pager request type, 2. */
    s16 type;
    /** Virtual start address of the region. */
    u32 handle;
    /** Queue that receives the released region record. */
    s32 queue;
};

/**
 * Request that places a new virtual region.
 *
 * @behavior Holds the request type, the region size, the region record and the reply queue.
 */
struct RegionDesc {
    /** Pager request type, 3. */
    s16 type;
    /** Size of the region data in bytes. */
    s32 size;
    /** Record to fill, followed by room for its page table. */
    struct Region *region;
    /** Queue that receives the start address. */
    void *replyQueue;
};

/**
 * Job that loads one resource page, one of the pager's job blocks.
 *
 * @behavior Alias of struct Channels, the name the pager state gives its job blocks.
 */
typedef struct Channels ResourcePageJob;

extern int Vhandler_RecycleTlbSlot(void);
extern void Vhandler_HandleResourcePageRequest(void);
extern void Vhandler_MapResourcePage(s16 flags, struct ResourcePageMapping *item, s32 pageVirtualAddress, u8 *out);
extern void Vhandler_UnmapResourcePage(struct ResourcePageMapping *mapping);
extern void Virtual_AppendPageChainNode(struct ListHeader *pageChain, void *pageNode);
extern void Virtual_PrependPageChainNode(struct ListHeader *pageChain, struct ListLink *pageNode);
extern struct ResourcePageMapping *Virtual_AcquireRecycledPage(void);
/* Pager state and entry points that exist only at their map addresses (no C definition). */
struct CartridgeReadWorker;
extern struct CartridgeReadWorker g_cartridgeReadWorker;
extern struct ResourcePageMapping *g_pagerLruHead;
extern struct Region g_pagerRegionHead;
extern char g_pagerDispatcherRomEntry[];
extern char g_pagerPendingQueue[];

extern void *Virtual_FindRegionForPage(u32 virtualPage);
extern void Virtual_FinishPageJob(ResourcePageJob *req);
extern void *Vhandler_AllocateVirtualRegion(s32 sourceAddress, s32 unusedArgument, s32 regionLabel);
#endif
