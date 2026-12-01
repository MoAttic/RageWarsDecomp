#include "Data/Ovl1_f/weapon_charge_callback_address.h"
#include "Data/Weapon_event_callbacks/resource_callback_labels.h"
#include "Common/runtime_declarations.h"

/* WEAPON_STATE_TABLES.CPP */
#if defined(VERSION_US_REV1)
extern char addrLow_Weapon_ApproachSpinPhaseAndRelease[];
extern char addrLow_Weapon_InitializeFireStateCallbacks[];
extern char addrLow_Weapon_RequestReleaseOnEnabledEvent[];
extern char addrLow_Weapon_UpdateAlternateTriggerCompletion[];
extern char addrLow_Weaponai_TryEnterAlternateAmmoMode[];
extern char addrLow_Weaponai_TryEnterChargedAlternateMode[];
extern char addrLow_Weaponai_UpdateForceMarkerTrigger[];
WeaponStateScriptTable g_weaponStateScripts = {
    { 0, 0, 0, 0, 0, 0,
      0, (void *)&g_weaponFireStateCallbackTable, 0, 0, 0, 0,
      0, 0, 0 },
    {
        { 2, (unsigned int)addrLow_Weapon_ReleaseLinkedActorHandlesEntryVariant2,
          (unsigned int)addrLow_Weaponai_TryEnterAlternateAmmoMode, 0x00000000, 20100, 1.0f, 0, 0 },
        { 3, 0x00000000, (unsigned int)addrLow_Weaponai_TryEnterAlternateAmmoMode, 0x00000000, 20110, 1.0f, 0, 0 },
        { 5, 0x00000000, (unsigned int)addrLow_Weapon_RequestReleaseOnEnabledEvent, 0x00000000, 20200, 1.0f, 3, 0 },
    },
    -1,
    { 0, 0, 0, 0, 0, 0,
      0, (void *)((char *)&g_weaponChargeSpinTarget + 804), 0, 0, 0, 0,
      0, 0, 0 },
    {
        { 5, (unsigned int)addrLow_Weapon_PlayStartupCue80C,
          (unsigned int)addrLow_Weapon_UpdateAlternateTriggerCompletion, 0x00000000, 20200, 1.0f, 3, 0 },
    },
    -1,
    {
        { 0, 0, 0, 0, 0, 0, 0 },
        3e+01f,
        { (void *)&g_weaponFireStateCallbackTable, 0, 0, 0, 0, 0, 0, 0 },
    },
    {
        { 2, 0x00000000, (unsigned int)addrLow_Weaponai_TryEnterChargedAlternateMode, 0x00000000, 20100, 1.0f, 0, 0 },
        { 3, 0x00000000, (unsigned int)addrLow_Weaponai_TryEnterChargedAlternateMode, 0x00000000, 20110, 1.0f, 0, 0 },
        { 5, 0x00000000, (unsigned int)addrLow_Weapon_ApproachSpinPhaseAndRelease, 0x00000000, 20100, 1.0f, 3, 0 },
    },
    -1,
    { 0, 0, 0, 0, 0, 0,
      0, (void *)&g_weaponFireStateCallbackTable, 0, 0, 0, 0,
      0, 0, 0 },
    {
        { 2, 0x00000000, (unsigned int)addrLow_Weaponai_UpdateForceMarkerTrigger, 0x00000000, 20100, 1.0f, 0, 0 },
        { 3, 0x00000000, (unsigned int)addrLow_Weaponai_UpdateForceMarkerTrigger, 0x00000000, 20110, 1.0f, 0, 0 },
    },
    -1,
    { 0, 0, 0, 0, 0, 0,
      0, (void *)addrLow_Weapon_InitializeFireStateCallbacks, 0 },
};

#endif
