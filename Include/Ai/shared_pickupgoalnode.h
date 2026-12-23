#ifndef AI_SHARED_PICKUPGOALNODE_H
#define AI_SHARED_PICKUPGOALNODE_H
#include "Ai/portal_isnodemovementblocked.h"
struct Shared_PickupGoalNode;
struct CNavData_t;
#ifndef AI_PICKUP_GOAL_SEARCH_DECLARATIONS_H
#define AI_PICKUP_GOAL_SEARCH_DECLARATIONS_H
#include "types.h"
#include "Common/navigation_graph.h"
typedef struct Shared_PickupGoalNode Shared_PickupGoalNode;
/**
 * A pickup goal node of the navigation graph.
 * @behavior Computer players treat the node as a place to run to for a pickup, within its radius.
 */
struct Shared_PickupGoalNode {
    s32 id;
    u32 reservedElements[3];
    struct Shared_PickupGoalNode *next;
    f32 radius;
    u32 reservedElements1[7];
    s32 goal;
};

#include "Common/runtime_declarations.h"

extern CNavData g_navigationGraph;

extern void Portal_ResetSearchState(struct CNavData_t *graph);
extern s32 Nav_AddPickupGoalsByObjectIds(s32 *ids);


#endif
#endif
