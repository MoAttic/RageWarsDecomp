#ifndef COMMON_NAVIGATION_NODE_AND_ROUTE_VIEWS_H
#define COMMON_NAVIGATION_NODE_AND_ROUTE_VIEWS_H
#include "types.h"
#include "Common/navigation_graph.h"



struct ActorMotionResource;
struct NavigationNodeFlagsView;
typedef struct NavigationNodeFlagsView NavigationNodeFlagsView;


extern float g_portalRelatedGoalDefaultValue;





struct IntPair;




union NavigationPackedFlags;
typedef union NavigationPackedFlags NavigationPackedFlags;

union NavigationPackedFlags;
/**
 * @behavior Overlays the packed navigation attribute word as a full 32 bit value or as its high half.
 */
union NavigationPackedFlags {
    u32 word;
    u16 highHalf;
};

struct NavigationNodeFlagsView;
/**
 * @behavior Views a navigation node and exposes its packed flags at offset 0xC.
 */
struct NavigationNodeFlagsView {
    char pad0[0xC];
    NavigationPackedFlags flags;
};




extern float g_portalResetSearchValue;








extern float g_portalNodeInitialValue;






#include "Common/aiprofile.h"



#include "Common/rec.h"
/**
 * @behavior Views a moving platform that navigation routes use, with its position, motion resource, object id and motion state.
 */
typedef struct NavigationPlatform {
    u8 pad0[8];
    CVector3 pos;
    u8 pad14[4];
    struct ActorMotionResource *resource;
    u8 pad1C[0xC8];
    u16 objectId;
    u8 padE6[0x8A];
    ActorMotionState motion;
    u8 pad2E0[8];
} NavigationPlatform;
/**
 * @behavior Holds the header of a platform route with a reserved halfword and the route entry count.
 */
typedef struct PlatformRoute { s16 reserved; s16 count; } PlatformRoute;
#endif
