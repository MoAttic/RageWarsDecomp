#include "Ai/weapon_fire_state_table_row.h"
#include "Data/WeaponCallbacks/weapon_fire_state_table.h"
#include "Ai/early_weapon_symbols.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Ammo and alternate fire tables in the earlier builds. The final table
 * inherits the alternate ammo list at word 402 of the template region. */

#if defined(VERSION_EU)
const u32 *const g_earlyHeldChoices = g_earlyAnimationChoicesB;
const u32 *const g_earlyAmmoCostIdle = g_earlyAmmoCost;
const u32 *const g_earlyAmmoCostFire = g_earlyAmmoCost;
const u32 *const g_earlyAlternateIdle = g_earlyAlternateEight;
const u32 *const g_earlyAlternateFireUpdate = g_earlyAlternateEight;
#endif

const struct {
    f32 scale;
    s32 mode, flags;
    WeaponFireStateTableRow end;
    struct WeaponStateTableHeader base;
    s32 nextState;
    const u32 *enter;
} g_earlyHeldAndAmmo = {
    1.0f, 3, 0, { -1 }, { (struct WeaponStateTable *)g_objectTemplateWords, { 0 } }, 2, 0,
};

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags, nextState;
    const u32 *enter;
} g_earlyAmmoIdleSettings = { 0, 20100, 1.0f, 0, 0, 3, 0 };

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags;
    WeaponFireStateTableRow stateB;
    WeaponFireStateTableRow end;
    struct WeaponStateTableHeader base;
    s32 nextState;
    const u32 *enter;
} g_earlyAmmoCostStates = {
    0, 20100, 1.0f, 0, 0,
    { 11, g_earlyStartStateB, g_earlyUpdateStateB, 0, 20200, 1.0f, 0, 0 },
    { -1 }, { (struct WeaponStateTable *)g_objectTemplateWords, { 0 } }, 2, 0,
};

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags, nextState;
    const u32 *enter;
} g_earlyAlternateIdleSettings = { 0, 20100, 1.0f, 0, 0, 3, 0 };

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags;
    WeaponFireStateTableRow end;
    struct WeaponStateTableHeader specialBase;
    WeaponFireStateTableRow special[3];
    struct WeaponStateTableHeader alternateBase;
    WeaponFireStateTableRow alternate[4];
    struct WeaponStateTableHeader completionBase;
    s32 nextState;
} g_earlySpecialFireStates = {
    0, 20100, 1.0f, 0, 0, { -1 },
    { (struct WeaponStateTable *)g_objectTemplateWords, { 0 } },
    {
        { 2, 0, g_earlySpecialFireAmmo, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, g_earlySpecialFireAmmo, 0, 20110, 1.0f, 0, 0 },
        { -1 },
    },
    { (struct WeaponStateTable *)g_objectTemplateWords, { 0 } },
    {
        { 2, g_earlyReleaseLinkedHandles, g_earlyAlternateAmmo, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, g_earlyAlternateAmmo, 0, 20110, 1.0f, 0, 0 },
        { 5, 0, g_earlyRequestRelease, 0, 20200, 1.0f, 3, 0 },
        { -1 },
    },
    { (struct WeaponStateTable *)&g_objectTemplateWords[402], { 0 } }, 5,
};

const struct {
    const u32 *enter, *update;
} g_earlyAlternateCallbacks = { g_earlyAlternateCue, g_earlyAlternateCompletion };

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags;
    WeaponFireStateTableRow end;
} g_earlyAlternateEnd = { 0, 20200, 1.0f, 3, 0, { -1 } };
#endif
