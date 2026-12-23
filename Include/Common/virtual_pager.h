#ifndef COMMON_VIRTUAL_PAGER_H
#define COMMON_VIRTUAL_PAGER_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"

struct RegionDesc;
struct VirtualRegionOwnerState;
struct BlockVirtualFreeVirtualRegion;
typedef struct BlockVirtualFreeVirtualRegion BlockVirtualFreeVirtualRegion;

struct VirtualRegionOwnerState;

struct VirtualRegionOwnerState;
typedef struct VirtualRegionOwnerState VirtualRegionOwnerState;

extern void Virtual_ReleaseVirtualRegion(struct VirtualRegionOwnerState *allocation);

struct Channels;
typedef struct Channels Channels;



struct DialogPlayerState;




struct NodeVirtualAcquireRecycledPage;
typedef struct NodeVirtualAcquireRecycledPage NodeVirtualAcquireRecycledPage;


struct Block10;
typedef struct Block10 Block10;

union PagerSlotLookupStorage;
/**
 * @behavior Pager slot lookup storage viewed as 4096 raw mark bytes or as two 96 byte slot index tables at offsets 0x3CF and 0x3D0.
 */
union PagerSlotLookupStorage {
    u8 marks[4096];
    struct { u8 padding[0x3CF]; u8 indices[96]; } first;
    struct { u8 padding[0x3D0]; u8 indices[96]; } second;
};

struct ResourcePageMapping;
/**
 * @behavior Resource page mapping node linked to next and previous nodes, with a resource id, an index and slot pair and an age.
 */
struct ResourcePageMapping {
    struct ResourcePageMapping *next;
    struct ResourcePageMapping *prev;
    u16 id;
    union { u16 padA; struct { u8 index; u8 slot; }; };
    s32 age;
};

extern float g_collisionMotionRetreatDistance;

struct Region;
/**
 * @behavior Pager region node with a next link, a start page, a page count, a 4096 byte page source pointer and a page map pointer.
 */
struct Region {
    struct Region *next;
    u16 start;
    u16 pages;
    u8 (*source)[4096];
    s32 padC;
    u8 *map;
    s32 pad14;
};

struct Region;
struct RegionDesc;

struct RegionDesc;
typedef struct RegionDesc RegionDesc;

extern void Virtual_AssignVirtualRegion(struct RegionDesc *desc);


struct SlotVirtualInitializePagerEuroExtended;
typedef struct SlotVirtualInitializePagerEuroExtended SlotVirtualInitializePagerEuroExtended;

struct ResourcePageMapping;
typedef struct ResourcePageMapping ResourcePageMapping;

struct BlockVirtualFreeVirtualRegion;

struct Channels;
/**
 * @behavior Opaque 0x1C byte channel block with no fields accessed by name.
 */
struct Channels {
    char pad0[0x1C];
};

struct SlotVirtualInitializePagerEuroExtended;
/**
 * @behavior Pager slot entry viewed either as raw words with an index byte or as a resource page mapping chain node.
 */
struct SlotVirtualInitializePagerEuroExtended {
    union {
        struct { s32 a; s32 b; char pad8[2]; u8 index; char padB[5]; };
        ResourcePageMapping chain;
    };
};

/**
 * @behavior First 0x20 bytes of the resource pager state holding request, miss and last address statistics, copied out whole by Vhandler_GetPagerCounters.
 */
struct PagerCounters {
    s32 requests;
    s32 misses;
    u32 lastAddress;
    char padC[0x20 - 0xC];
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
 * @behavior Free region list node with a next link, a first page number and a page count.
 */
struct NodeVirtualFindRegionForPage {
    struct NodeVirtualFindRegionForPage *next;
    u16 firstPage;
    u16 pageCount;
};

struct Region;
typedef struct Region Region;

struct PagerState;
typedef struct PagerState PagerState;


struct Block10;


struct NodeVirtualAcquireRecycledPage;
/**
 * @behavior Recycled page list node with a next link, a start page, a size and a data pointer.
 */
struct NodeVirtualAcquireRecycledPage {
    struct NodeVirtualAcquireRecycledPage *next;
    u16 start;
    u16 size;
    char pad8[8];
    u8 *data;
};



#endif
