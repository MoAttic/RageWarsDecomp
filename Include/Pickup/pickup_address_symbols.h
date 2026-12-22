#ifndef PICKUP_PICKUP_ADDRESS_SYMBOLS_H
#define PICKUP_PICKUP_ADDRESS_SYMBOLS_H
#include "types.h"
#include "Common/earlier_record_types.h"
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern const EarlyPickupLabel g_earlyPickupLabels[103];
extern const u32 g_earlyPickupHandlePowerWeaponPickup[];
extern const u32 g_earlyPickupApplyAmmo[];
extern const u32 g_earlyPickupApplyHealth[];
extern const u32 g_earlyPickupApplyLifePoints[];
extern const u32 g_earlyPickupApplySpecialPickup[];
extern const u32 g_earlyPickupApplyPowerup[];
extern const u32 g_earlyPickupApplyAmmoBundle[];
extern const u32 g_earlyPickupShield[];
extern const u32 g_earlyPickupEffect[];
extern const u32 g_earlyPickupRange[];
extern const u32 g_earlyPickupContinue[];
extern const u32 g_earlyPickupItemMenu[];
#endif
#endif
