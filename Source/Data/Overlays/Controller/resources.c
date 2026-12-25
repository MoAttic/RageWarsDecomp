#include "Data/ActorStateCallbacks/actor_state_callback_labels.h"
#include "Ai/Nav/targetfollow.h"
#include "Ai/Nav/roam.h"
#include "Ai/Nav/combat.h"
#include "Ai/Nav/farthest.h"
#include "Ai/Nav/combatinit.h"
#include "Ai/Nav/nav_updaterangedcombat.h"
#include "Ai/Nav/nav_updateclosecombat.h"
#include "Ai/Nav/objectchase.h"
#include "Ai/Nav/carrier.h"
#include "Ai/Nav/jumproute.h"
#include "Data/data_address_symbols.h"
#include "Ai/Nav/nav_controller_states.h"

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


/* Each navigation state stores both handlers and their tuning. */
#if defined(VERSION_US_REV1)
NavControllerStateRecord g_navControllerStateRecords[13] __attribute__((aligned(4))) = {
    { 1, (void *)((unsigned int)Nav_InitTargetFollowing - 0x80000000U), (void *)((unsigned int)Nav_UpdateTargetRouteFollow - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 2, (void *)((unsigned int)Nav_InitRoamingWithJumps - 0x80000000U), (void *)((unsigned int)Nav_UpdateRoamingWithJumps - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 3, (void *)((unsigned int)Nav_InitPursuitStrafe - 0x80000000U), (void *)((unsigned int)Nav_UpdatePursuitStrafe - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 4, (void *)((unsigned int)Nav_InitRangedCombat - 0x80000000U), (void *)((unsigned int)Nav_UpdateRangedCombat - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 5, (void *)((unsigned int)Nav_InitCloseCombat - 0x80000000U), (void *)((unsigned int)Nav_UpdateCloseCombat - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 6, (void *)((unsigned int)Nav_InitCombatTargetApproach - 0x80000000U), (void *)((unsigned int)Nav_ApproachCombatTargetAlongRoute - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 7, (void *)((unsigned int)Nav_InitRetreatMovement - 0x80000000U), (void *)((unsigned int)Nav_UpdateRetreatMovement - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 8, (void *)((unsigned int)Nav_ResetObjectArrivalChase - 0x80000000U), (void *)((unsigned int)Nav_UpdateObjectArrivalChase - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 9, (void *)((unsigned int)Nav_InitUnclaimedMarkerSearch - 0x80000000U), (void *)((unsigned int)Nav_SeekUnclaimedMarker - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 10, (void *)((unsigned int)Nav_InitCarrierRoute - 0x80000000U), (void *)((unsigned int)Nav_FollowMarkerCarrierRoute - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 11, (void *)((unsigned int)Nav_InitTimedJumpRoute - 0x80000000U), (void *)((unsigned int)Nav_UpdateTransientJumpRoute - 0x80000000U), 0, 0, 1.0f, 5, 0 },
    { 12, addrLow_Nav_InitNearbyUnrestrictedGoal, addrLow_Nav_SeekNearbyUnrestrictedGoal, 0, 0, 1.0f, 5, 0 },
    { 13, addrLow_Nav_InitVisiblePursuit, addrLow_Nav_UpdateVisiblePursuit, 0, 0, 1.0f, 5, 0 },
};
typedef char g_navControllerStateRecordsSizeCheck[(sizeof(g_navControllerStateRecords) == 0x1A0) ? 1 : -1];

/**
 * Closing 32-byte record of g_navControllerStateRecords.
 * @behavior Word 0 is the -1 end marker of the state ids; the other seven record words are zero.
 */
s32 g_navControllerEnd[8] = { -1 };
#endif
