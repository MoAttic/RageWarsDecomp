#ifndef AI_NAV_EARLY_BEHAVIOR_TABLES_H
#define AI_NAV_EARLY_BEHAVIOR_TABLES_H

#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Navigation routines that the earlier behavior rows point at. */
extern const u32 g_earlyNavCollectEnemyTargets[];
extern const u32 g_earlyTargetUpdateTargetSelection[];
extern const u32 g_earlyWheelAdvanceWheelProbe[];
extern const u32 g_earlyNavRefineBallisticAim[];
extern const u32 g_earlyNavRebuildRequestedGoalRoute[];
extern const u32 g_earlyNavSelectPlayerState[];
extern const u32 g_earlyNavUpdateRouteIntermediateGoal[];
extern const u32 g_earlyNavCheckCloseAttackRoute[];
extern const u32 g_earlyUpdateCloseAttack[];
extern const u32 g_earlyNavAdvancePickupRouteSelection[];
extern const u32 g_earlyNavSelectWeaponFromThirdAmmoGroup[];
extern const u32 g_earlyNavSelectWeaponFromSecondAmmoGroup[];
extern const u32 g_earlyNavSelectWeaponFromFirstAmmoGroup[];
extern const u32 g_earlyNavSelectSecondAmmoGroupVariantOne[];
extern const u32 g_earlyNavSelectSecondAmmoGroupVariantTwo[];
extern const u32 g_earlyNavSelectPickupGoal[];
extern const u32 g_earlyNavSelectCloseAttackPickupGoal[];
extern const u32 g_earlyNavSelectChaseObjectGoal[];
extern const u32 g_earlyNavSelectStationaryObjectGoal[];
extern const u32 g_earlyNavResetPatrolRouteSelection[];
extern const u32 g_earlyNavUpdatePatrolRoute[];
extern const u32 g_earlyNavInitTargetFollowing[];
extern const u32 g_earlyNavUpdateTargetRouteFollow[];
extern const u32 g_earlyNavInitRoamingWithJumps[];
extern const u32 g_earlyNavUpdateRoamingWithJumps[];
extern const u32 g_earlyNavInitPursuitStrafe[];
extern const u32 g_earlyNavUpdatePursuitStrafe[];
extern const u32 g_earlyNavInitRangedCombat[];
extern const u32 g_earlyNavUpdateRangedCombat[];
extern const u32 g_earlyNavInitCloseCombat[];
extern const u32 g_earlyNavUpdateCloseCombat[];
extern const u32 g_earlyNavInitCombatTargetApproach[];
extern const u32 g_earlyNavApproachCombatTargetAlongRoute[];
extern const u32 g_earlyNavInitRetreatMovement[];
extern const u32 g_earlyNavUpdateRetreatMovement[];
extern const u32 g_earlyNavResetObjectArrivalChase[];
extern const u32 g_earlyNavUpdateObjectArrivalChase[];
extern const u32 g_earlyNavInitUnclaimedMarkerSearch[];
extern const u32 g_earlyNavSeekUnclaimedMarker[];
extern const u32 g_earlyNavInitCarrierRoute[];
extern const u32 g_earlyNavFollowMarkerCarrierRoute[];
extern const u32 g_earlyNavInitTimedJumpRoute[];
extern const u32 g_earlyNavUpdateTransientJumpRoute[];
extern const u32 g_earlyNavInitNearbyUnrestrictedGoal[];
extern const u32 g_earlyNavSeekNearbyUnrestrictedGoal[];
extern const u32 g_earlyNavInitVisiblePursuit[];
extern const u32 g_earlyNavUpdateVisiblePursuit[];
#endif

#endif
