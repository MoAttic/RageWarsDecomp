#ifndef AI_NAV_PORTAL_H
#define AI_NAV_PORTAL_H
#include "Ai/Nav/farthest.h"
#include "Common/navigation_graph.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct AiConfig;
struct AiController;
struct Brain;
struct CNavData_t;
struct NavigationSearchNode;
struct Player;
struct Shared_Arg0;

extern void Portal_DispatchActorBehavior(void *controller);
extern void Portal_InitSearchNode(void *searchNode, s32 nodeKey);
extern void Portal_LoadCollisionTable(void *);
extern void Portal_LinkNavigationObjects(struct Shared_Arg0 *navigationGraph);
void Portal_SearchPath(CNavData *graph, struct NavigationSearchNode *start);
int Portal_FindLinkIndex(struct CNavData_t *graph, int from, int to);
extern s32 Portal_FindNearestPointIndex(struct CNavData_t *pointSet, void *point);
extern void Portal_UpdateActorCurrentNode(struct CNavData_t *graph, struct Player *actor);
extern void *Portal_GetStridedTableEntry(struct CNavData_t *object, int index);
extern void * Portal_GetGraphPoint(void *table, int index);
extern void * Portal_FindSearchNode(char *object, s32 current);
extern void Portal_ResetSearchState(struct CNavData_t *graph);
extern void Portal_UpdateAlternatingActionBursts(struct AiController *controller, struct AiConfig *aiConfig);
extern void Portal_InitializeRandomActionSettings(void *object, void *settings);
extern void Portal_UpdateMeterGatedActionBurst(void *object, void *settings);
extern void Portal_UpdateCountedEffectAction(struct Brain *controller, struct AiConfig *config);
extern void Portal_UpdateRandomActionPulse(void *controller, void *settings);
extern void Portal_UpdateTimedActionBurst(void *controller, void *settings);
extern void Portal_UpdateHeldActionBurst(void *controller, void *settings);
extern s32 Portal_CollectIncidentLinks(CNavData *, s32, s32 *, s32 *);
f32 Portal_GetEngagementDistance(struct AiController *controller);
extern void Portal_AssignPlatformEndpoints(struct CNavData_t *graph);
s32 Portal_FindPortalRoute(CNavData *graph, s32 startNode, u8 portalKind, s32 maxDepth);
s32 Portal_SearchPortalRoute(CNavData *graph, s32 previousNode, s32 currentNode, u8 portalKind, s32 remainingDepth, f32 *routeDistance, f32 distanceLimit);
f32 Portal_EstimateGoalDistance(CNavData *graph, NavigationSearchNode *node);
s32 Portal_IsReversibleLink(Link *link);
s32 Portal_IsNodeMovementBlocked(s32 **nodeStorage, void *instance, s32 nodeKey);

#endif
