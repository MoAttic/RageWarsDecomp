#ifndef AI_NAV_H
#define AI_NAV_H
#include "Common/actorrec.h"
#include "Common/ai_behaviour_types.h"
#include "Common/navigation_graph.h"
#include "Game/weaponselect.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct ActorRec;
struct AiController;
struct AiTarget;
struct Brain;
struct CNavData_t;
struct CloseAttackActor;
struct CloseAttackBrain;
struct LevelActor;
struct ObjNavComputeScaledPointCentroid;
struct ObjNavFindSpecialLinkedCandidate;
struct Player;
struct RouteChaseActor;
struct Selection;
struct SelectionNavAppendDirectionalRouteStage;
struct Self;

extern void Nav_FollowMarkerCarrierRoute(struct AiTarget *aiTarget);
extern void Nav_InitCarrierRoute(struct AiTarget *aiTarget);
extern void Nav_UpdatePursuitStrafe(struct Player *actor);
extern void Nav_InitCloseCombat(struct CloseAttackActor *actor);
extern void Nav_InitRangedCombat(struct CloseAttackActor *actor);
extern void Nav_InitVisiblePursuit(struct CloseAttackActor *actor);
extern void Nav_UpdateRetreatMovement(void *actorObject);
extern void Nav_InitCombatTargetApproach(void *actor);
extern void Nav_SeekUnclaimedMarker(void *actor);
extern void Nav_SeekNearbyUnrestrictedGoal(struct LevelActor *actor);
extern void Nav_ApproachCombatTargetAlongRoute(struct CloseAttackActor *actor);
extern void Nav_InitRetreatMovement(struct LevelActor *actor);
extern void Nav_InitNearbyUnrestrictedGoal(struct LevelActor *actor);
extern void Nav_InitUnclaimedMarkerSearch(void *actor);
extern void Nav_AccumulateNodeTickCosts(struct AiController *controller);
extern void Nav_AddPickupCategoryCosts(struct AiController *controller);
extern s32 Nav_ComputeScaledPointCentroid(struct ObjNavComputeScaledPointCentroid *request);
extern int Nav_FindSpecialLinkedCandidate(struct ObjNavFindSpecialLinkedCandidate *request);
extern void Nav_RequestRandomArmedWeapon(void *brain);
extern void Nav_SetLinkedActorNodeCosts(char *actor);
extern void Nav_InitPursuitStrafe(void *closeAttackActor);
extern void Nav_ResetObjectArrivalChase(void *actor);
extern void Nav_SetPickupGoalWeights(void *);
extern void Nav_UpdateTransientJumpRoute(struct LevelActor *route);
void Nav_InitTimedJumpRoute(struct LevelActor *route);
s32 Nav_SelectPickupGoal(struct AiController *actor);
extern void Nav_UpdateCloseCombat(struct CloseAttackActor *actor);
extern void Nav_UpdateRangedCombat(struct CloseAttackActor *actor);
extern void Nav_UpdateVisiblePursuit(struct Self *actor);
extern void Nav_UpdateObjectArrivalChase(struct RouteChaseActor *actor);
extern s32 Nav_IsPickupObjectInPairCategory(s32 objectId);
extern s32 Nav_AddInactiveObjectGoals(void);
extern s32 Nav_IsPickupObjectInSixEntryCategory(s32 objectId);
s32 Nav_GetWeaponPickupGoalClass(void **pickupHandle);
extern void Nav_InitRoamingWithJumps(struct LevelActor *actor);
extern void Nav_ChooseNewRoamingGoal(void *actor);
extern void Nav_UpdateRoamingWithJumps(struct LevelActor *actor);
/* AI functions referenced by address from dispatch tables in the AI slice. */
int Nav_SelectSecondAmmoGroupVariantOne(void *controller);
int Nav_SelectSecondAmmoGroupVariantTwo(void *controller);
int Nav_SelectWeaponFromFirstAmmoGroup(void *controller);
int Nav_SelectWeaponFromSecondAmmoGroup(void *controller);
int Nav_SelectWeaponFromThirdAmmoGroup(void *controller);
s32 Nav_CheckCloseAttackRoute(struct Brain *brain);
s32 Nav_RebuildRequestedGoalRoute(void *controller);
s32 Nav_RefineBallisticAim(struct ActorRec *actor);
s32 Nav_UpdateRouteIntermediateGoal(struct AiController *owner);
extern void Nav_AddGoalNode(struct CNavData_t *obj, int id);
extern s32 Nav_SelectPlayerState(struct AiController *controller);
extern s32 Nav_AddPickupGoalsByObjectIds(s32 *ids);
s32 Target_UpdateTargetSelection(void *object);
s32 Target_IsPreferredTargetAccepted(struct AiController *controller);
s32 Target_CountAcceptedTargets(struct AiController *controller);
s32 Target_FindNearestFlaggedTarget(struct AiController *controller);
extern s32 Nav_AdvancePickupRouteSelection(struct Selection *sel);
extern s32 Nav_AppendDirectionalRouteStage(struct SelectionNavAppendDirectionalRouteStage *sel);
extern s32 Nav_InsertPickupRouteNode(struct SelectionNavAppendDirectionalRouteStage *sel);
extern s32 Nav_SelectCloseAttackPickupGoal(struct CloseAttackBrain *closeAttackBrain);
extern s32 Nav_SelectChaseObjectGoal(void *actor);
extern s32 Nav_SelectStationaryObjectGoal(struct AiController *controller);
extern void Nav_SelectFlaggedRoamingGoal(void *actor);
int Nav_OpenSearchNode(void *navigationSearchNode);
void *Nav_TakeLowestCostOpenNode(void *cNavData);
void Nav_CloseSearchNode(void *object);
int Nav_IsSearchNodeOpen(void *navigationSearchNode);
int Nav_IsSearchNodeClosed(void *navigationSearchNode);
s32 Nav_HasOpenSearchNodes(CNavData *cNavData);
void Nav_ClearSearchNodeStatus(void *controller);
s32 Nav_IsBallisticArcObstructed(ActorRec *actor, f32 scale, f32 lateral);
s32 Nav_ShouldSeekUnclaimedTeamMarker(void **controller);
s32 Nav_EvaluateCaptureFlagMarkerSearch(void **controller);
#if defined(VERSION_EU)
int Nav_SelectPickupGoalEu(void *self);
#endif
int Nav_PickupGoalReturnZero(void);
void Nav_SelectAvailableWeapon(WeaponSelectBrain *brain, s32 *ammo);
void Nav_SelectFarthestReachableNeighbor(AiController *object);

#endif
