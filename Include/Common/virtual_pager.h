#ifndef COMMON_VIRTUAL_PAGER_H
#define COMMON_VIRTUAL_PAGER_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"

struct RegionDesc;
struct VirtualRegionOwnerState;
struct BlockVirtualFreeVirtualRegion;

struct VirtualRegionOwnerState;

struct VirtualRegionOwnerState;

extern void Virtual_ReleaseVirtualRegion(struct VirtualRegionOwnerState *allocation);

struct Channels;
typedef struct Channels Channels;



struct DialogPlayerState;






struct Block10;

union PagerSlotLookupStorage;
/**
 * The mapping slot bytes of the pager, g_pagerSlotLookupStorage.
 * @behavior Byte view that starts at the slot member of the first page mapping; 16 bytes apart are the next mappings.
 */
union PagerSlotLookupStorage {
    /** The slot byte of mapping n is at index n * 16. */
    u8 marks[4096];
};

struct ResourcePageMapping;
/**
 * One page buffer of the resource pager and the virtual page it holds.
 * @behavior The mappings form a list from the least to the most recently used.
 */
struct ResourcePageMapping {
    /** Next mapping, used more recently. */
    struct ResourcePageMapping *next;
    /** Previous mapping, used less recently. */
    struct ResourcePageMapping *prev;
    /** Virtual page number held, or 0xFFFF. */
    u16 id;
    /** Index of the mapping and of its page buffer. */
    u8 index;
    /** TLB slot that maps the page, or 0xFF. */
    u8 slot;
    /** Statistic passes since the page was loaded. */
    s32 age;
};

extern float g_collisionMotionRetreatDistance;

struct Region;
/**
 * A virtual address region backed by cartridge pages.
 * @behavior The pager resolves a fault by finding the region whose page range holds the address.
 */
struct Region {
    /** Next region, at higher addresses. */
    struct Region *next;
    /** First virtual page number. */
    u16 start;
    /** Number of pages. */
    u16 pages;
    /** Cartridge pages that back the region. */
    u8 (*source)[4096];
    /** Cache node of the block that holds this record; unset on the pager's first region. */
    struct CacheResourceNode *resource;
    /** Page table: the mapping index of each resident page, or 0xFF. */
    u8 *map;
} __attribute__((aligned(8)));

struct Region;
struct RegionDesc;

struct RegionDesc;

extern void Virtual_AssignVirtualRegion(struct RegionDesc *desc);


struct SlotVirtualInitializePagerEuroExtended;
typedef struct SlotVirtualInitializePagerEuroExtended SlotVirtualInitializePagerEuroExtended;

struct ResourcePageMapping;
typedef struct ResourcePageMapping ResourcePageMapping;

struct BlockVirtualFreeVirtualRegion;

struct Channels;
/**
 * Page load job block, also named ResourcePageJob.
 * @behavior A free job waits in the pager's job queue; a filled one goes to the load worker and back.
 */
struct Channels {
    /** Pager request type, 1 when the page is loaded. */
    s16 type;
    /** Cartridge address of the page. */
    u8 *source;
    /** Number of bytes to load. */
    u32 size;
    /** Virtual page number. */
    u16 page;
    /** Mapping that receives the page. */
    struct ResourcePageMapping *mapping;
    /** Faulted thread to restart. */
    struct OSThread_s *thread;
    /** The page's byte in its region's page table. */
    u8 *slot;
};

struct SlotVirtualInitializePagerEuroExtended;
/**
 * Page mapping storage of the pager state.
 * @behavior Each entry is one resource page mapping.
 */
struct SlotVirtualInitializePagerEuroExtended {
    /** The mapping. */
    ResourcePageMapping chain;
};

/**
 * Pager statistics, the first 0x20 bytes of the pager state.
 * @behavior Vhandler_GetPagerCounters copies the record out whole.
 */
struct PagerCounters {
    /** Faults that hit a region. */
    s32 requests;
    /** Faults that needed a page load. */
    s32 misses;
    /** Address of the last fault inside a region. */
    u32 lastAddress;
    /** Word that no code reads or writes after the initial clear. */
    u32 unusedCounter;
    /** Largest page mapping age at the last statistic pass. */
    u32 oldestAge;
    /** Smallest page mapping age at the last statistic pass. */
    u32 youngestAge;
    /** Age of the least recently used mapping. */
    u32 leastRecentAge;
    /** Total bytes of all regions. */
    s32 regionBytes;
};
struct PagerState;


union PagerSlotLookupStorage;
typedef union PagerSlotLookupStorage PagerSlotLookupStorage;

/* g_pagerPageMappings: the page mappings of the resource pager */
typedef struct ResourcePageMapping SlotVirtualReleaseVirtualRegion;

struct NodeVirtualFindRegionForPage;
typedef struct NodeVirtualFindRegionForPage NodeVirtualFindRegionForPage;

struct NodeVirtualFindRegionForPage;
/**
 * A region as the page search reads it.
 * @behavior Exposes the link and the page range.
 */
struct NodeVirtualFindRegionForPage {
    /** Next region. */
    struct NodeVirtualFindRegionForPage *next;
    /** First virtual page number. */
    u16 firstPage;
    /** Number of pages. */
    u16 pageCount;
};

struct Region;
typedef struct Region Region;

struct PagerState;


struct Block10;






#endif
