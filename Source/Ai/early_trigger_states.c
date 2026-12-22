#include "Ai/weapon_fire_state_table_row.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The spin and trigger release tables precede the weapon variants.
 * A base table pointer and seven padding words precede each state list. */
extern u32 g_earlySpinAlternate[];
extern u32 g_earlyStartupCue[];
extern u32 g_earlyAdvanceSpin[];
extern u32 g_earlySelectReleased[];
extern u32 g_earlyToggleMode[];
extern u32 g_earlyEnterChargeCues[];
extern u32 g_earlyRepeatSpin[];
extern u32 g_earlyToggleAmmoMode[];
extern u32 g_earlyStartRepeat[];
extern u32 g_earlyUpdateRepeat[];
extern u32 g_earlyAnimatedFire[];
extern u32 g_earlyDelayStateEight[];
extern u32 g_earlyReleaseLinkedHandles[];
extern u32 g_earlyTriggerRelease[];
extern u32 g_objectTemplateWords[];
extern u32 g_earlyHeldFire[];

#if defined(VERSION_EU)
const u32 *const g_earlySpinUpdate = g_earlySpinAlternate;
const u32 *const g_earlyAlternateSpinUpdate = g_earlySpinAlternate;
const u32 *const g_earlyReleaseUpdate = g_earlyTriggerRelease;
const u32 *const g_earlyAlternateReleaseUpdate = g_earlyTriggerRelease;
#endif

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags, nextState;
    const u32 *nextEnter;
} g_earlySpinIdle = { 0, 20100, 1.0f, 0, 0, 3, 0 };

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags, nextState;
} g_earlySpinFire = { 0, 20110, 1.0f, 0, 0, 5 };

const struct {
    const u32 *enter, *update;
} g_earlySpinCallbacks = { g_earlyStartupCue, g_earlyAdvanceSpin };

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags;
    WeaponFireStateTableRow end;
    const u32 *baseTable;
    u32 padding[7];
    WeaponFireStateTableRow release[2];
    s32 nextState;
    const u32 *nextEnter;
} g_earlySpinAndRelease = {
    0, 20200, 1.0f, 3, 0, { -1 },
    g_objectTemplateWords, { 0 },
    {
        { 4, 0, g_earlySelectReleased, 0, 20200, 1.0f, 3, 0 },
        { 8, 0, g_earlySelectReleased, 0, 20200, 1.0f, 3, 0x20 },
    },
    5, 0,
};

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags, nextState;
    const u32 *nextEnter;
} g_earlyReleaseFire = { 0, 20210, 1.0f, 3, 0x20, 9, 0 };

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags;
    WeaponFireStateTableRow end;
    u32 firstTag;
    const u32 *firstBase;
    u32 firstPadding[7];
    WeaponFireStateTableRow toggle[4];
    u32 secondTag;
    const u32 *secondBase;
    u32 secondPadding[7];
    WeaponFireStateTableRow ammo[2];
    s32 nextState;
} g_earlyTriggerVariants = {
    0, 20550, 1.0f, 3, 0x20, { -1 },
    20, g_objectTemplateWords, { 0 },
    {
        { 2, g_earlyReleaseLinkedHandles, g_earlyToggleMode, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, g_earlyToggleMode, 0, 20100, 1.0f, 0, 0 },
        { 4, g_earlyEnterChargeCues, g_earlyRepeatSpin, 0, 20200, 1.0f, 3, 0 },
        { -1 },
    },
    8, g_objectTemplateWords, { 0 },
    {
        { 2, g_earlyReleaseLinkedHandles, g_earlyToggleAmmoMode, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, g_earlyToggleAmmoMode, 0, 20100, 1.0f, 0, 0 },
    },
    4,
};

const struct {
    const u32 *enter, *update;
} g_earlyRepeatCallbacks = { g_earlyStartRepeat, g_earlyUpdateRepeat };

const struct {
    s32 reserved, animation;
    f32 scale;
    s32 mode, flags;
    WeaponFireStateTableRow end;
    const u32 *animatedBase;
    u32 animatedPadding[7];
    WeaponFireStateTableRow animated[3];
    const u32 *heldBase;
    u32 heldPadding[7];
    s32 heldState;
    const u32 *enter, *update;
    s32 heldReserved;
} g_earlyAnimatedAndHeld = {
    0, 20200, 1.0f, 3, 0, { -1 },
    g_objectTemplateWords, { 0 },
    {
        { 2, 0, g_earlyAnimatedFire, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, g_earlyAnimatedFire, 0, 20110, 1.0f, 0, 0 },
        { -1 },
    },
    g_objectTemplateWords, { 0 },
    8, g_earlyDelayStateEight, g_earlyHeldFire, 0,
};
#endif
