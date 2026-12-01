#include "Data/Actor_state_callbacks/actor_state_callback_labels.h"
#include "Ai/Nav/targetfollow.h"
#include "Ai/Nav/roam.h"
#include "Ai/Nav/combat.h"
#include "Ai/Nav/nav_initpursuitstrafe.h"
#include "Ai/Nav/combatinit.h"
#include "Ai/Nav/nav_updaterangedcombat.h"
#include "Ai/Nav/nav_updateclosecombat.h"
#include "Ai/Nav/farthest.h"
#include "Ai/Nav/objectchase.h"
#include "Ai/Nav/nav_resetobjectarrivalchase.h"
#include "Ai/Nav/carrier.h"
#include "Ai/Nav/jumproute.h"

/* G_NAVREFINEBALLISTICAIMCALLBACKREFINEBALLISTICAIM.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK65.CPP */


/* G_NAVROUTETHENENEMYTARGETSCALLBACKS.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK24.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK23.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK3.CPP */


/* G_NAVSELECTPLAYERSTATECALLBACKSELECTPLAYERSTATE.CPP */


/* G_NAVPICKUPGOALCALLBACKS.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK47.CPP */


/* G_NAVSELECTSECONDAMMOGROUPVARIANTTWOCALLBACKSELECTSECONDAMMOGROUPVARIANTTWO.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK50.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK54.CPP */


/* G_NAVCLOSEATTACKPICKUPGOALCALLBACKS.CPP */


/* G_TARGETUPDATETARGETSELECTIONCALLBACKUPDATETARGETSELECTION.CPP */


/* G_NAVSELECTPLAYERSTATECALLBACKS.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK5.CPP */


/* G_NAVCHASEOBJECTGOALCALLBACKS.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK14.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK32.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK52.CPP */


/* G_NAVSTATIONARYOBJECTGOALCALLBACKS.CPP */


/* G_NAVROUTEONLYCALLBACKS.CPP */


/* G_NAVFINALROUTETHENENEMYTARGETSCALLBACKS.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK48.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK58.CPP */


/* G_RESOURCESENCODEDWORDSBLOCK53.CPP */


/* G_NAVSELECTPLAYERSTATECALLBACK.CPP */


/* K_ACTORHANDLERANDNAVGOALPOINTERS.CPP */


/* CONTROLLER_STATES.CPP: nav controller states 1-11 in id order, each its enter and update handlers then its tuning words. */
#if defined(VERSION_US_REV1)
typedef struct NavControllerStateRecord {
    s32 id;
    void * enter;
    void * update;
    u32 reserved[2];
    f32 scale;
    s32 threshold;
    u32 flags;
} NavControllerStateRecord;

NavControllerStateRecord g_navControllerStateRecords[11] __attribute__((aligned(4))) = {
    { 1, (void *)((unsigned int)Nav_InitTargetFollowing - 0x80000000U), (void *)((unsigned int)Nav_UpdateTargetRouteFollow - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 2, (void *)((unsigned int)Nav_InitRoamingWithJumps - 0x80000000U), (void *)((unsigned int)Nav_UpdateRoamingWithJumps - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 3, (void *)((unsigned int)Nav_InitPursuitStrafe - 0x80000000U), (void *)((unsigned int)Nav_UpdatePursuitStrafe - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 4, (void *)((unsigned int)Nav_InitRangedCombat - 0x80000000U), (void *)((unsigned int)Nav_UpdateRangedCombat - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 5, (void *)((unsigned int)Nav_InitCloseCombat - 0x80000000U), (void *)((unsigned int)Nav_UpdateCloseCombat - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 6, (void *)((unsigned int)Nav_InitCombatTargetApproach - 0x80000000U), (void *)((unsigned int)Nav_ApproachCombatTargetAlongRoute - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 7, (void *)((unsigned int)Nav_InitRetreatMovement - 0x80000000U), (void *)((unsigned int)Nav_UpdateRetreatMovement - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 8, (void *)((unsigned int)Nav_ResetObjectArrivalChase - 0x80000000U), (void *)((unsigned int)Nav_UpdateObjectArrivalChase - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 9, (void *)((unsigned int)Nav_InitUnclaimedMarkerSearch - 0x80000000U), (void *)((unsigned int)Nav_SeekUnclaimedMarker - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 10, (void *)((unsigned int)Nav_InitCarrierRoute - 0x80000000U), (void *)((unsigned int)Nav_FollowMarkerCarrierRoute - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
    { 11, (void *)((unsigned int)Nav_InitTimedJumpRoute - 0x80000000U), (void *)((unsigned int)Nav_UpdateTransientJumpRoute - 0x80000000U), { 0x00000000, 0x00000000 }, 1.0f, 5, 0x00000000 },
};
typedef char g_navControllerStateRecordsSizeCheck[(sizeof(g_navControllerStateRecords) == 0x160) ? 1 : -1];

/* Nav controller state 12, seek a nearby unrestricted goal; its tuning words open the player controller block that follows. */
struct {
    s32 id;
    void * enter;
    void * update;
} g_navNearbyGoalStateHandlers __attribute__((aligned(4))) = { 12, (void *)addrLow_Nav_InitNearbyUnrestrictedGoal, (void *)addrLow_Nav_SeekNearbyUnrestrictedGoal };
#endif
