#include "Ai/Weapon/weapon.h"
#include "Ai/weaponai.h"
#include "Weapons/charge_and_linked_actor_handles.h"
#include "Ai/weapon_fire_state_table_row.h"
#include "Weapons/startup_cues_and_side_yaw.h"

#if defined(VERSION_US) || defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X)
/* The fire-state table stores callbacks without the KSEG0 base. */
#define ENCODE_FIRE_CALLBACK(callback) ((void *)((u32)(callback) - 0x80000000U))

WeaponFireStateTableRow k_weaponFireStateTable[5] = {
    { (u32)&g_weaponFireStateCallbackTable, 0, 0, 0, 0, 0.0f, 0, 0 },
    { 2, ENCODE_FIRE_CALLBACK(Weapon_ReleaseLinkedActorHandles), ENCODE_FIRE_CALLBACK(Weapon_UpdateNormalFireAction), 0, 0x4E84, 1.0f, 0, 0 },
    { 3, 0, ENCODE_FIRE_CALLBACK(Weapon_UpdateNormalFireAction), 0, 0x4E84, 1.0f, 0, 0 },
    { 4, ENCODE_FIRE_CALLBACK(Weapon_InitializeChargeAndStartupCues), ENCODE_FIRE_CALLBACK(Weaponai_UpdateChargeAndRepeatCue), 0, 0x4EE8, 1.0f, 3, 0 },
    { 0xFFFFFFFF, 0, 0, 0, 0, 0.0f, 0, 0 },
};
#undef ENCODE_FIRE_CALLBACK
#endif
