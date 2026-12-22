#include "WeaponStateTables/weapon_state_tables.h"
#include "Ai/player_reaction_rate_data.h"

#if defined(VERSION_US_REV1)
extern char addrLow_Weapon_ApproachSpinPhaseAndRelease[];
extern char addrLow_Weapon_EmptyAlternateFireHook[];
extern char addrLow_Weapon_EnterChargeStateWithCues[];
extern char addrLow_Weapon_InitializeFireStateCallbacks[];
extern char addrLow_Weapon_PlayStartupCue80C[];
extern char addrLow_Weapon_ReleaseLinkedActorHandles[];
extern char addrLow_Weapon_RequestReleaseOnEnabledEvent[];
extern char addrLow_Weapon_SetDelayAndRequestAlternateFireState[];
extern char addrLow_Weapon_UpdateAlternateTriggerCompletion[];
extern char addrLow_Weapon_UpdateHeldAlternateFire_Ovl1F[];
extern char addrLow_Weapon_UpdateSpecialFireAndAmmo[];
extern char addrLow_Weaponai_ToggleFiringModeWithAmmoCheck[];
extern char addrLow_Weaponai_TryEnterAlternateAmmoMode[];
extern char addrLow_Weaponai_TryEnterAlternateFireState[];
extern char addrLow_Weaponai_TryEnterAmmoCostState[];
extern char addrLow_Weaponai_TryEnterChargedAlternateMode[];
extern char addrLow_Weaponai_UpdateAnimatedFiringMode[];
extern char addrLow_Weaponai_UpdateForceMarkerTrigger[];
extern char addrLow_Weaponai_UpdateHeldFire[];
extern char addrLow_Weaponai_UpdateSpinAndRepeatCue[];

WeaponStateScriptTable g_weaponStateScripts = {
    { /* toggleFire */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 2, addrLow_Weapon_ReleaseLinkedActorHandles, addrLow_Weaponai_ToggleFiringModeWithAmmoCheck, 0, 20100, 1.0f, 0, 0 },
            { 3, 0, addrLow_Weaponai_ToggleFiringModeWithAmmoCheck, 0, 20100, 1.0f, 0, 0 },
            { 4, addrLow_Weapon_EnterChargeStateWithCues, addrLow_Weaponai_UpdateSpinAndRepeatCue, 0, 20200, 1.0f, 3, 0 },
            { -1 },
        }
    },
    { /* animatedFire */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 2, 0, addrLow_Weaponai_UpdateAnimatedFiringMode, 0, 20100, 1.0f, 0, 0 },
            { 3, 0, addrLow_Weaponai_UpdateAnimatedFiringMode, 0, 20110, 1.0f, 0, 0 },
            { -1 },
        }
    },
    { /* heldFire */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 8, addrLow_Weapon_SetDelayAndRequestAlternateFireState, addrLow_Weaponai_UpdateHeldFire, 0, (u32)g_weaponAnimationChoicesB, 1.0f, 3, 0 },
            { -1 },
        }
    },
    { /* ammoCost */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 2, 0, addrLow_Weaponai_TryEnterAmmoCostState, 0, 20100, 1.0f, 0, 0 },
            { 3, 0, addrLow_Weaponai_TryEnterAmmoCostState, 0, 20100, 1.0f, 0, 0 },
            { 11, addrLow_Weapon_EmptyAlternateFireHook, addrLow_Weapon_UpdateHeldAlternateFire_Ovl1F, 0, 20200, 1.0f, 0, 0 },
            { -1 },
        }
    },
    { /* alternateFire */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 2, 0, addrLow_Weaponai_TryEnterAlternateFireState, 0, 20100, 1.0f, 0, 0 },
            { 3, 0, addrLow_Weaponai_TryEnterAlternateFireState, 0, 20100, 1.0f, 0, 0 },
            { -1 },
        }
    },
    { /* specialFire */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 2, 0, addrLow_Weapon_UpdateSpecialFireAndAmmo, 0, 20100, 1.0f, 0, 0 },
            { 3, 0, addrLow_Weapon_UpdateSpecialFireAndAmmo, 0, 20110, 1.0f, 0, 0 },
            { -1 },
        }
    },
    { /* alternateAmmo */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 2, addrLow_Weapon_ReleaseLinkedActorHandles, addrLow_Weaponai_TryEnterAlternateAmmoMode, 0, 20100, 1.0f, 0, 0 },
            { 3, 0, addrLow_Weaponai_TryEnterAlternateAmmoMode, 0, 20110, 1.0f, 0, 0 },
            { 5, 0, addrLow_Weapon_RequestReleaseOnEnabledEvent, 0, 20200, 1.0f, 3, 0 },
            { -1 },
        }
    },
    { /* alternateTrigger */
        (struct WeaponStateTable *)&g_weaponStateScripts.alternateAmmo, { 0 },
        {
            { 5, addrLow_Weapon_PlayStartupCue80C, addrLow_Weapon_UpdateAlternateTriggerCompletion, 0, 20200, 1.0f, 3, 0 },
            { -1 },
        }
    },
    30.0f,
    { /* chargedAlternate */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 2, 0, addrLow_Weaponai_TryEnterChargedAlternateMode, 0, 20100, 1.0f, 0, 0 },
            { 3, 0, addrLow_Weaponai_TryEnterChargedAlternateMode, 0, 20110, 1.0f, 0, 0 },
            { 5, 0, addrLow_Weapon_ApproachSpinPhaseAndRelease, 0, 20100, 1.0f, 3, 0 },
            { -1 },
        }
    },
    { /* forceMarker */
        (struct WeaponStateTable *)&g_weaponFireStateCallbackTable, { 0 },
        {
            { 2, 0, addrLow_Weaponai_UpdateForceMarkerTrigger, 0, 20100, 1.0f, 0, 0 },
            { 3, 0, addrLow_Weaponai_UpdateForceMarkerTrigger, 0, 20110, 1.0f, 0, 0 },
            { -1 },
        }
    },
    addrLow_Weapon_InitializeFireStateCallbacks, 0,
};
typedef char WeaponStateScriptsSizeCheck[sizeof(g_weaponStateScripts) == 0x54C ? 1 : -1];
#endif
