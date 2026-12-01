#include "Data/Weapon_callbacks/g_weapon_resetcontrollerandspinencodedcallback.h"
#include "Data/Ovl1_d/weapon_charge_and_loop_sound_callback_address.h"
#include "Data/Weapon_callbacks/weapon_fire_state_table.h"
#include "Ai/player_reaction_rate_data.h"
extern char addrLow_Weaponai_SelectReleasedFireState[];
extern char addrLow_Weapon_AdvanceSpinAndTriggerMode[];
extern char addrLow_Weapon_PlayStartupCue9E2[];
extern char addrLow_Weaponai_UpdateSpinAndAlternateFire[];
extern char addrLow_Weapon_ReleaseHandlesAndExitState39[];
extern char addrLow_Weapon_ReleaseLinkedActorHandles[];
extern char addrLow_Weapon_InitializeChargeForWeaponEight[];
extern char addrLow_Weapon_UpdateIdleWeaponSelection[];
extern char addrLow_Weapon_UpdateTriggerReleaseState[];
extern char addrLow_Weaponai_InitializeSwitchForSingleRound[];
extern char addrLow_Weaponai_UpdateAlternateFire[];
extern char addrLow_Weaponai_UpdateHeldFire[];

#if defined(VERSION_US_REV1)

/* Rates read by Playerai_UpdateTargetFacing and Playerai_UpdateReactionReserve. */

/* Linker fill between the rate and the next constant: no instruction reads it and the other builds hold other words here. */


/* Mirror flags read by Player_BuildWeaponHandTransform, followed by two unread zero words. */


/* Base state table of the weapon fire state machine (Weapon_InitializeFireStateCallbacks installs it). */
WeaponFireStateCallbackTable g_weaponFireStateCallbackTable = {
    0,
    { 0 },
    {
        { 0, addrLow_Weaponai_InitializeSwitchForSingleRound, g_Weapon_ResetControllerAndSpinEncodedCallback, 0, 20000, 1.0f, 0, 0 },
        { 1, addrLow_Weapon_ReleaseHandlesAndExitState39, addrLow_Weapon_UpdateIdleWeaponSelection, 0, 20010, 1.0f, 2, 0 },
        { 2, addrLow_Weapon_ReleaseLinkedActorHandles, addrLow_Weaponai_UpdateAlternateFire, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, addrLow_Weaponai_UpdateAlternateFire, 0, 20110, 1.0f, 0, 0 },
#if defined(VERSION_US_REV1)
        { 4, addrLow_Weapon_InitializeChargeForWeaponEight, addrLow_Weapon_UpdateTriggerReleaseState, 0, (u32)g_weaponAnimationChoicesA, 1.0f, 3, 0 },
#else
        { 4, addrLow_Weapon_ReleaseLinkedActorHandles, addrLow_Weapon_UpdateTriggerReleaseState, 0, (u32)g_weaponAnimationChoicesA, 1.0f, 3, 0 },
#endif
        { 8, addrLow_Weapon_InitializeChargeAndLoopSound, addrLow_Weaponai_UpdateHeldFire, 0, (u32)g_weaponAnimationChoicesB, 1.0f, 3, 0 },
        { 7, 0, addrLow_Weapon_UpdateIdleWeaponSelection, 0, 20249, 1.0f, 3, 0 },
        { -1 },
    },
};

/* Spin weapon states searched before the base table. */
WEAPON_STATE_TABLE(4) g_weaponSpinFireStateTable = {
    (struct WeaponStateTable *)&g_weaponFireStateCallbackTable,
    { 0 },
    {
        { 2, 0, addrLow_Weaponai_UpdateSpinAndAlternateFire, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, addrLow_Weaponai_UpdateSpinAndAlternateFire, 0, 20110, 1.0f, 0, 0 },
        { 5, addrLow_Weapon_PlayStartupCue9E2, addrLow_Weapon_AdvanceSpinAndTriggerMode, 0, 20200, 1.0f, 3, 0 },
        { -1 },
    },
};

/* Trigger release weapon states searched before the base table. */
WEAPON_STATE_TABLE(5) g_weaponTriggerReleaseFireStateTable = {
    (struct WeaponStateTable *)&g_weaponFireStateCallbackTable,
    { 0 },
    {
        { 4, 0, addrLow_Weaponai_SelectReleasedFireState, 0, 20200, 1.0f, 3, 0 },
        { 8, 0, addrLow_Weaponai_SelectReleasedFireState, 0, 20200, 1.0f, 3, 0x20 },
        { 5, 0, addrLow_Weapon_UpdateTriggerReleaseState, 0, 20210, 1.0f, 3, 0x20 },
        { 9, 0, addrLow_Weapon_UpdateTriggerReleaseState, 0, 20550, 1.0f, 3, 0x20 },
        { -1 },
    },
};
#endif
