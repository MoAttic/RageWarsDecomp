#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier directory has four translations for each pickup label.
 * The first power weapon's label is in the preceding segment. */
typedef const char *EarlyPickupLabel[4];
extern const EarlyPickupLabel g_earlyPickupLabels[103];
extern const u32 g_earlyPickupHandlePowerWeaponPickup[];
extern const u32 g_earlyPickupApplyAmmo[];
extern const u32 g_earlyPickupApplyHealth[];
extern const u32 g_earlyPickupApplyLifePoints[];
extern const u32 g_earlyPickupApplySpecialPickup[];
extern const u32 g_earlyPickupApplyPowerup[];
extern const u32 g_earlyPickupApplyAmmoBundle[];

typedef struct {
    const EarlyPickupLabel *label;
    u16 id;
    u16 type;
    u16 parameters[6];
    const u32 *apply;
} EarlyLongPickup;

typedef struct {
    const EarlyPickupLabel *label;
    u16 id;
    u16 type;
    u16 parameters[4];
    const u32 *apply;
} EarlyMediumPickup;

typedef struct {
    const EarlyPickupLabel *label;
    u16 id;
    u16 type;
    u16 parameters[2];
    const u32 *apply;
} EarlyShortPickup;

/* The lookup in pickup.c uses 24, 20 and 16 byte record strides. */
const struct {
    struct {
        u16 id;
        u16 type;
        u16 parameters[6];
        const u32 *apply;
    } firstWeapon;
    EarlyLongPickup weapons[3];
    EarlyMediumPickup ammo[6];
    EarlyLongPickup health[8];
    EarlyMediumPickup lifePoints[2];
    EarlyShortPickup special[3];
    EarlyShortPickup powerups[16];
    EarlyLongPickup bundles[16];
    u32 reserved[4];
    u32 enabled;
} g_earlyPickupDefinitions = {
    { 2123, 3596, { 65535, 0, 18, 3, 1, 0 }, g_earlyPickupHandlePowerWeaponPickup },
    {
        { &g_earlyPickupLabels[50], 2124, 3596, { 65535, 0, 19, 4, 3, 0 }, g_earlyPickupHandlePowerWeaponPickup },
        { &g_earlyPickupLabels[51], 2125, 3596, { 65535, 0, 20, 6, 1, 0 }, g_earlyPickupHandlePowerWeaponPickup },
        { &g_earlyPickupLabels[53], 2127, 3596, { 65535, 0, 21, 5, 1, 0 }, g_earlyPickupHandlePowerWeaponPickup },
    },
    {
        { &g_earlyPickupLabels[96], 3012, 3510, { 0, 0, 1, 100 }, g_earlyPickupApplyAmmo },
        { &g_earlyPickupLabels[97], 3013, 3510, { 0, 0, 1, 100 }, g_earlyPickupApplyAmmo },
        { &g_earlyPickupLabels[98], 3014, 3500, { 0, 0, 0, 50 }, g_earlyPickupApplyAmmo },
        { &g_earlyPickupLabels[99], 3015, 3500, { 0, 0, 0, 50 }, g_earlyPickupApplyAmmo },
        { &g_earlyPickupLabels[100], 3016, 3520, { 0, 0, 2, 5 }, g_earlyPickupApplyAmmo },
        { &g_earlyPickupLabels[101], 3017, 3520, { 0, 0, 2, 5 }, g_earlyPickupApplyAmmo },
    },
    {
        { &g_earlyPickupLabels[0], 1701, 1, { 0, 0, 0, 2, 0, 200 }, g_earlyPickupApplyHealth },
        { &g_earlyPickupLabels[1], 1702, 1, { 0, 0, 0, 10, 0, 100 }, g_earlyPickupApplyHealth },
        { &g_earlyPickupLabels[5], 1703, 1, { 299, 0, 0, 100, 0, 100 }, g_earlyPickupApplyHealth },
        { &g_earlyPickupLabels[6], 1704, 1, { 299, 0, 0, 100, 0, 200 }, g_earlyPickupApplyHealth },
        { &g_earlyPickupLabels[1], 1720, 1, { 0, 0, 0, 10, 0, 100 }, g_earlyPickupApplyHealth },
        { &g_earlyPickupLabels[2], 1721, 3560, { 0, 0, 0, 15, 0, 100 }, g_earlyPickupApplyHealth },
        { &g_earlyPickupLabels[3], 1722, 3560, { 0, 0, 0, 25, 0, 100 }, g_earlyPickupApplyHealth },
        { &g_earlyPickupLabels[4], 1723, 3570, { 0, 0, 0, 50, 0, 100 }, g_earlyPickupApplyHealth },
    },
    {
        { 0, 1705, 1, { 0, 0, 1, 0 }, g_earlyPickupApplyLifePoints },
        { 0, 1706, 1, { 0, 0, 10, 0 }, g_earlyPickupApplyLifePoints },
    },
    {
        { &g_earlyPickupLabels[25], 3030, 3598, { 0, 0 }, g_earlyPickupApplySpecialPickup },
        { &g_earlyPickupLabels[26], 3031, 710, { 0, 0 }, g_earlyPickupApplySpecialPickup },
        { &g_earlyPickupLabels[29], 3032, 3530, { 0, 0 }, g_earlyPickupApplySpecialPickup },
    },
    {
        { &g_earlyPickupLabels[9], 1800, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[10], 1801, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[11], 1802, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[12], 1803, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[14], 4380, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[15], 4381, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[16], 4382, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[17], 4383, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[18], 4384, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[19], 4400, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[20], 4401, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[21], 4402, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[22], 4403, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[23], 4404, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[24], 4500, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
        { &g_earlyPickupLabels[13], 1807, 1, { 299, 0 }, g_earlyPickupApplyPowerup },
    },
    {
        { &g_earlyPickupLabels[102], 3033, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3034, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3035, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3036, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3037, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3038, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3039, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3040, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3041, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3042, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3043, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3044, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3045, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3046, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3047, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
        { &g_earlyPickupLabels[102], 3048, 3580, { 0, 0, 0, 0, 0, 0 }, g_earlyPickupApplyAmmoBundle },
    },
    { 0 }, 1,
};
#endif
