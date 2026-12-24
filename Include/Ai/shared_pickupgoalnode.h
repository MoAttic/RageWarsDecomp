#ifndef AI_SHARED_PICKUPGOALNODE_H
#define AI_SHARED_PICKUPGOALNODE_H
#include "Ai/portal_isnodemovementblocked.h"
struct CNavData_t;
#ifndef AI_PICKUP_GOAL_SEARCH_DECLARATIONS_H
#define AI_PICKUP_GOAL_SEARCH_DECLARATIONS_H
#include "types.h"
#include "Common/navigation_graph.h"
#include "Common/runtime_declarations.h"

extern CNavData g_navigationGraph;

extern void Portal_ResetSearchState(struct CNavData_t *graph);
extern s32 Nav_AddPickupGoalsByObjectIds(s32 *ids);


#endif
#endif
