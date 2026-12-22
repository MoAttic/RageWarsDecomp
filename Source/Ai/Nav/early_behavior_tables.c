#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Each navigation behavior reserves twenty slots. The directory starts
 * with the second row. Assets supply the final nineteen empty slots
 * of the route rebuild row and the end of the pursuit state. */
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

const struct {
    const u32 *rows[13][20];
    const u32 *rebuild;
} g_earlyNavBehaviors = {
    {
        {
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyWheelAdvanceWheelProbe,
            g_earlyNavRefineBallisticAim,
        },
        {
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavUpdateRouteIntermediateGoal,
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavCheckCloseAttackRoute,
            g_earlyNavRefineBallisticAim,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyUpdateCloseAttack,
            g_earlyNavAdvancePickupRouteSelection,
            g_earlyNavSelectWeaponFromThirdAmmoGroup,
            g_earlyNavRefineBallisticAim,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyUpdateCloseAttack,
            g_earlyNavAdvancePickupRouteSelection,
            g_earlyNavSelectWeaponFromSecondAmmoGroup,
            g_earlyNavRefineBallisticAim,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyUpdateCloseAttack,
            g_earlyNavSelectWeaponFromFirstAmmoGroup,
            g_earlyNavRefineBallisticAim,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavSelectSecondAmmoGroupVariantOne,
            g_earlyNavRefineBallisticAim,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavSelectSecondAmmoGroupVariantTwo,
            g_earlyNavRefineBallisticAim,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavSelectPickupGoal,
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavSelectSecondAmmoGroupVariantTwo,
            g_earlyNavRefineBallisticAim,
            g_earlyNavSelectPlayerState,
        },
        {
            g_earlyNavSelectCloseAttackPickupGoal,
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavSelectPlayerState,
            g_earlyNavSelectWeaponFromSecondAmmoGroup,
            g_earlyNavRefineBallisticAim,
        },
        {
            g_earlyNavSelectChaseObjectGoal,
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavSelectWeaponFromSecondAmmoGroup,
            g_earlyNavRefineBallisticAim,
        },
        {
            g_earlyNavSelectStationaryObjectGoal,
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
        },
    },
    g_earlyNavRebuildRequestedGoalRoute,
};

const struct {
    const u32 *last[20];
    const u32 *const *directory[14];
} g_earlyNavDirectory = {
    {
            g_earlyNavRebuildRequestedGoalRoute,
            g_earlyNavCollectEnemyTargets,
            g_earlyTargetUpdateTargetSelection,
            g_earlyNavSelectWeaponFromThirdAmmoGroup,
            g_earlyNavRefineBallisticAim,
            g_earlyNavSelectPlayerState,
    },
    {
        g_earlyNavBehaviors.rows[1], g_earlyNavBehaviors.rows[2],
        g_earlyNavBehaviors.rows[3], g_earlyNavBehaviors.rows[4],
        g_earlyNavBehaviors.rows[5], g_earlyNavBehaviors.rows[6],
        g_earlyNavBehaviors.rows[7], g_earlyNavBehaviors.rows[8],
        g_earlyNavBehaviors.rows[9], g_earlyNavBehaviors.rows[10],
        g_earlyNavBehaviors.rows[11], g_earlyNavBehaviors.rows[12],
        &g_earlyNavBehaviors.rebuild, g_earlyNavDirectory.last,
    },
};

const struct {
    u32 header[8];
    struct {
        s32 id;
        const u32 *enter;
        const u32 *update;
        u32 collision;
        u32 animation;
        f32 scale;
        s32 threshold;
        u32 flags;
    } states[13];
    s32 pursuitId;
    const u32 *enterPursuit;
    const u32 *updatePursuit;
} g_earlyNavStates = {
    { 0 },
    {
        { 0, g_earlyNavResetPatrolRouteSelection, g_earlyNavUpdatePatrolRoute, 0, 0, 1.0f, 5, 0 },
        { 1, g_earlyNavInitTargetFollowing, g_earlyNavUpdateTargetRouteFollow, 0, 0, 1.0f, 5, 0 },
        { 2, g_earlyNavInitRoamingWithJumps, g_earlyNavUpdateRoamingWithJumps, 0, 0, 1.0f, 5, 0 },
        { 3, g_earlyNavInitPursuitStrafe, g_earlyNavUpdatePursuitStrafe, 0, 0, 1.0f, 5, 0 },
        { 4, g_earlyNavInitRangedCombat, g_earlyNavUpdateRangedCombat, 0, 0, 1.0f, 5, 0 },
        { 5, g_earlyNavInitCloseCombat, g_earlyNavUpdateCloseCombat, 0, 0, 1.0f, 5, 0 },
        { 6, g_earlyNavInitCombatTargetApproach, g_earlyNavApproachCombatTargetAlongRoute, 0, 0, 1.0f, 5, 0 },
        { 7, g_earlyNavInitRetreatMovement, g_earlyNavUpdateRetreatMovement, 0, 0, 1.0f, 5, 0 },
        { 8, g_earlyNavResetObjectArrivalChase, g_earlyNavUpdateObjectArrivalChase, 0, 0, 1.0f, 5, 0 },
        { 9, g_earlyNavInitUnclaimedMarkerSearch, g_earlyNavSeekUnclaimedMarker, 0, 0, 1.0f, 5, 0 },
        { 10, g_earlyNavInitCarrierRoute, g_earlyNavFollowMarkerCarrierRoute, 0, 0, 1.0f, 5, 0 },
        { 11, g_earlyNavInitTimedJumpRoute, g_earlyNavUpdateTransientJumpRoute, 0, 0, 1.0f, 5, 0 },
        { 12, g_earlyNavInitNearbyUnrestrictedGoal, g_earlyNavSeekNearbyUnrestrictedGoal, 0, 0, 1.0f, 5, 0 },
    },
    13, g_earlyNavInitVisiblePursuit, g_earlyNavUpdateVisiblePursuit,
};
#endif
