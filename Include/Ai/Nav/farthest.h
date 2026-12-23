#ifndef AI_NAV_FARTHEST_H
#define AI_NAV_FARTHEST_H
#include "types.h"
#include "Common/small_records.h"

struct Link;
/**
 * A link between two navigation nodes.
 * @behavior A computer player may walk from one node to the other by this link, and the type says how it may be used.
 */
struct Link {
    unsigned short from;
    unsigned short to;
    unsigned char type;
};
typedef struct Link Link;

#include "Common/self.h"
#include "Ai/source.h"
#include "Common/ai_behaviour_types.h"
#include "Common/navigation_node_and_route_views.h"
#include "Common/objb.h"
struct CloseAttackActor;
struct ObjNavComputeScaledPointCentroid;
struct ObjNavFindSpecialLinkedCandidate;
extern void Nav_UpdateRetreatMovement(void *actorObject);
extern void Nav_InitCombatTargetApproach(void *actor);
extern void Nav_SeekUnclaimedMarker(void *actor);
extern void Nav_SeekNearbyUnrestrictedGoal(struct Shared_Actor *actor);
extern void Nav_ApproachCombatTargetAlongRoute(struct CloseAttackActor *actor);
extern void Nav_InitRetreatMovement(struct LevelActor *actor);
extern void Nav_InitNearbyUnrestrictedGoal(struct LevelActor *actor);
extern void Nav_InitUnclaimedMarkerSearch(void *actor);
struct AiController;
extern void Nav_AccumulateNodeTickCosts(struct AiController *controller);
extern void Nav_AddPickupCategoryCosts(struct AiController *controller);
extern s32 Nav_ComputeScaledPointCentroid(struct ObjNavComputeScaledPointCentroid *request);
extern int Nav_FindSpecialLinkedCandidate(struct ObjNavFindSpecialLinkedCandidate *request);
extern void Nav_RequestRandomArmedWeapon(void *brain);
extern void Nav_SetLinkedActorNodeCosts(char *actor);

extern void Portal_DispatchActorBehavior(void *controller);

extern void Nav_InitPursuitStrafe(void *closeAttackActor);

extern void Nav_ResetObjectArrivalChase(void *actor);

extern void Nav_SetPickupGoalWeights(void *);

extern void Portal_InitSearchNode(void *searchNode, s32 nodeKey);

extern void Portal_LoadCollisionTable(void *);

extern void Scaled_InitPlayerState(int *state, int player);
#endif
