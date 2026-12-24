#include "Ai/weapon_fire_state_table_row.h"
#include "Data/WeaponCallbacks/weapon_fire_state_table.h"
#include "Ai/early_weapon_symbols.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier counterpart of g_weaponFireStateCallbackTable. The callbacks
 * use low instruction addresses. Animation choices use runtime pointers. */

const struct {
    const u32 *enter;
    const u32 *update;
} g_earlySwitchCallbacks = { g_earlyInitializeSwitch, g_earlyResetControllerAndSpin };

const struct {
    s32 reserved;
    s32 animation;
    f32 scale;
    s32 mode;
    s32 flags;
    WeaponFireStateTableRow states[3];
    s32 nextState;
} g_earlySwitchAndIdle = {
    0, 20000, 1.0f, 0, 0,
    {
        { 1, g_earlyReleaseHandles, g_earlyIdleSelection, 0, 20010, 1.0f, 2, 0 },
        { 2, g_earlyReleaseLinkedHandles, g_earlyAlternateFire, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, g_earlyAlternateFire, 0, 20110, 1.0f, 0, 0 },
    },
    4,
};

const struct {
    const u32 *enter;
    const u32 *update;
} g_earlyChargeCallbacks = { g_earlyInitializeCharge, g_earlyTriggerRelease };

const u32 g_earlyChargeReserved = 0;

#if defined(VERSION_EU)
const u32 *const g_earlyChargeChoices = g_earlyAnimationChoicesA;
const u32 *const g_earlyLoopChoices = g_earlyAnimationChoicesB;
#endif

const struct {
    f32 scale;
    s32 mode;
    s32 flags;
    s32 state;
    const u32 *enter;
    const u32 *update;
    s32 reserved;
} g_earlyChargeAndLoopState = {
    1.0f, 3, 0, 8, g_earlyChargeAndLoop, g_earlyHeldFire, 0,
};

const struct {
    f32 scale;
    s32 mode;
    s32 flags;
    WeaponFireStateTableRow idle;
    WeaponFireStateTableRow end;
    struct WeaponStateTableHeader baseTable;
    s32 spinState;
    const u32 *spinEnter;
} g_earlyIdleAndSpinHeader = {
    1.0f, 3, 0,
    { 7, 0, g_earlyIdleSelection, 0, 20249, 1.0f, 3, 0 },
    { -1 },
    { (struct WeaponStateTable *)g_objectTemplateWords, { 0 } }, 2, 0,
};
#endif
