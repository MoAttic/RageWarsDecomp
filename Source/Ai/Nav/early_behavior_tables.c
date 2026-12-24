#include "Ai/Nav/early_behavior_tables.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Each navigation behavior reserves twenty slots. The directory starts
 * with the second row. Assets supply the final nineteen empty slots
 * of the route rebuild row and the end of the pursuit state. */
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
