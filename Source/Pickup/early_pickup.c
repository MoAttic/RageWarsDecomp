#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Pickup diagnostics from the earlier European builds. */

const struct {
    char sourcePath[40];
    char self[8];
    char pickup[8];
    char weaponIndex[76];
    f32 scales[31];
    char intelType[52];
    u32 padding;
} g_pickupChecks = {
    "C:/Projects/DM/n64/Source/pickup.cpp",
    "pThis",
    "pPickup",
    "(pInfo->m_WeaponType >= 0 ) && (pInfo->m_WeaponType < NO_OF_WEAPON_TYPES)",
    {
        105.0f, 195.0f, 195.0f, 300.0f, 255.0f,
        255.0f, 225.0f, 150.0f, 255.0f, 255.0f,
        150.0f, 255.0f, 255.0f, 180.0f, 225.0f,
        225.0f, 450.0f, 270.0f, 255.0f, 255.0f,
        180.0f, 255.0f, 255.0f, 300.0f, 255.0f,
        255.0f, 300.0f, 255.0f, 255.0f, 0.0150000006f,
        2.14748365e+09f,
    },
    "pPickup->ah.ih.m_pI->m_nType == PICKUP_INTEL_TYPE",
    0,
};

const struct {
    f32 scales[2];
    char version[12];
    u32 padding;
} g_pickupVersionInfo = {
    { 120.0f, 120.0f },
    "N64 V1.00",
    0,
};

/* The earlier switch indexes pickup IDs 1800 through 1807. These targets
 * are instruction labels within the switch, not function entry points. */
extern const u32 g_earlyPickupShield[];
extern const u32 g_earlyPickupEffect[];
extern const u32 g_earlyPickupRange[];
extern const u32 g_earlyPickupContinue[];
extern const u32 g_earlyPickupItemMenu[];

const u32 *const g_specialPickupTargets[8] = {
    g_earlyPickupShield,
    g_earlyPickupEffect,
    g_earlyPickupRange,
    g_earlyPickupRange,
    g_earlyPickupContinue,
    g_earlyPickupContinue,
    g_earlyPickupContinue,
    g_earlyPickupItemMenu,
};
#endif
