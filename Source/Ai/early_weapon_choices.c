#include "Data/WeaponCallbacks/weapon_fire_state_table.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier lists match g_weaponAnimationChoicesA through C. The
 * terminator of each list occupies the following asset section. */
const struct {
    f32 unit;
    struct WeaponAnimationChoice choices[4];
} g_earlyChargeAnimations = {
    1.0f,
    { { 20210, 10 }, { 20220, 10 }, { 20230, 10 }, { 20240, 10 } },
};

const struct WeaponAnimationChoice g_earlyLoopAnimations[4] = {
    { 20550, 10 }, { 20551, 10 }, { 20552, 10 }, { 20553, 10 },
};

const struct WeaponAnimationChoice g_earlyAlternateAnimations[4] = {
    { 20510, 10 }, { 20520, 10 }, { 20530, 10 }, { 20540, 10 },
};

/* The state table starts six words into the section. */
const struct {
    u32 prefix[5];
    f32 offset;
    const struct WeaponStateTable *next;
    u32 reservedWords[7];
    s32 firstState;
} g_earlyWeaponStateHeader = {
    { 0 }, -3.0f, 0, { 0 }, 0,
};
#endif
