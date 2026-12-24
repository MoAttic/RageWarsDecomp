#ifndef ENGINE_VIRTUAL_VHANDLER_H
#define ENGINE_VIRTUAL_VHANDLER_H
#include "Common/virtual_pager.h"
#include "Common/sky_layers.h"
#include "types.h"
typedef struct RegionDesc RegionDesc;
typedef struct VirtualRegionOwnerState VirtualRegionOwnerState;

struct ResourcePageThread;
struct ListHeader;
struct ListLink;
struct RegionDesc;
struct ResourcePageMapping;
struct VirtualRegionOwnerState;
/**
 * State of the owner of a virtual region.
 *
 * @behavior Holds the owner handle and the queue its page requests are sent to.
 */
struct VirtualRegionOwnerState {
    s32 reservedWord;
    u32 handle;
    s32 queue;
};

/**
 * Description of a virtual region.
 *
 * @behavior Holds the region size, the region record and the page mapping table.
 */
struct RegionDesc {
    s32 pad0;
    s32 size;
    struct Region *region;
    void *mapping;
};

/**
 * Thread that waits for a resource page.
 *
 * @behavior Holds the thread state, the TLB slot, and the message and address of the page fault it waits on.
 */
typedef struct ResourcePageThread {
    u8 padBeforeState[0x12]; s16 state;
    u8 padBeforeSlot[3]; u8 slot;
    u8 padBeforeMessage[0x108]; u32 message, address;
} ResourcePageThread;

/**
 * Job that loads one resource page.
 *
 * @behavior Holds the source address, the byte size, the page number, the page mapping, the waiting thread and the TLB slot of the page.
 */
typedef struct ResourcePageJob {
    u32 unusedBeforeSource; u8 *source; u32 size;
    u16 page; u8 reservedE[2];
    struct ResourcePageMapping *mapping;
    struct ResourcePageThread *thread;
    u8 *slot;
} ResourcePageJob;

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
