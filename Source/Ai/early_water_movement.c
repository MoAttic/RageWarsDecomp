#include "Ai/early_movement.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern const u32 g_earlyEnterWading[];
extern const u32 g_earlyUpdateWadingState[];
extern const u8 g_earlyWadingCollision[];
extern const u32 g_earlyAbsorbImpact[];
extern const u32 g_earlyUpdateFloatingState[];
extern const u8 g_earlyFloatingCollision[];
extern const u32 g_earlyDampMotion[];
extern const u32 g_earlyResetMovementInput[];
extern const u8 g_earlyTravelCollision[];
extern const u32 g_earlyEnterSwimming[];
extern const u32 g_earlyUpdateSwimmingState[];
extern const u8 g_earlySwimmingCollision[];
extern const u32 g_earlyResetObjectVelocity[];
extern const u32 g_earlyResetStunAndMotion[];
extern const u8 g_earlyGroundCollision[];
extern const u32 g_earlyStartAimPreviousPositionAtReset[];
extern const u32 g_earlyAimPreviousPositionAtReset[];
extern const u8 g_earlyFlyCollision[];
extern const u32 g_earlyResetPlayerAfterDeath[];
extern const u32 g_earlyUpdateAfterReset[];
extern const u8 g_earlyDeathCollision[];

const EarlyMovementTargets g_earlyWadingTargets = { g_earlyEnterWading, g_earlyUpdateWadingState, g_earlyWadingCollision };

const EarlyMovementSettings g_earlyWadingSettings = { 0x80, 2210, 2, 0 };

const EarlyMovementTargets g_earlyAlternateWadeTargets = { g_earlyEnterWading, g_earlyUpdateWadingState, g_earlyWadingCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[6];
} g_earlyWaterMovement = {
    { 0x80, 2210, 3, 0 },
    {
        { { g_earlyAbsorbImpact, g_earlyUpdateFloatingState, g_earlyFloatingCollision }, { 0x40, 2210, 2, 0 } },
        { { g_earlyAbsorbImpact, g_earlyUpdateFloatingState, g_earlyFloatingCollision }, { 0x40, 2210, 3, 0 } },
        { { g_earlyDampMotion, g_earlyResetMovementInput, g_earlyTravelCollision }, { 0, 2010, 2, 0 } },
        { { g_earlyDampMotion, g_earlyResetMovementInput, g_earlyTravelCollision }, { 0, 2010, 2, 0 } },
        { { g_earlyEnterSwimming, g_earlyUpdateSwimmingState, g_earlySwimmingCollision }, { 0x100, 2620, 2, 0 } },
        { { g_earlyResetObjectVelocity, g_earlyResetStunAndMotion, g_earlyGroundCollision }, { 1u << 19, 1, 2, 0 } },
    },
};

const EarlyMovementTargets g_earlyResetViewTargets = { g_earlyStartAimPreviousPositionAtReset, g_earlyAimPreviousPositionAtReset, g_earlyFlyCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[1];
} g_earlyResetViewSettings = {
    { 1u << 20, 1, 2, 0 },
    {
        { { g_earlyResetPlayerAfterDeath, g_earlyUpdateAfterReset, g_earlyDeathCollision }, { 0, 0, 1, 0 } },
    },
};


/* The second table shares callbacks and collision data but selects different animations. */
const EarlyMovementTargets g_earlySecondWadingTargets = { g_earlyEnterWading, g_earlyUpdateWadingState, g_earlyWadingCollision };

const EarlyMovementSettings g_earlySecondWadingSettings = { 0x80, 2210, 2, 0 };

const EarlyMovementTargets g_earlySecondAlternateWadeTargets = { g_earlyEnterWading, g_earlyUpdateWadingState, g_earlyWadingCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[6];
} g_earlySecondWaterMovement = {
    { 0x80, 2210, 3, 0 },
    {
        { { g_earlyAbsorbImpact, g_earlyUpdateFloatingState, g_earlyFloatingCollision }, { 0x40, 2210, 2, 0 } },
        { { g_earlyAbsorbImpact, g_earlyUpdateFloatingState, g_earlyFloatingCollision }, { 0x40, 2210, 3, 0 } },
        { { g_earlyDampMotion, g_earlyResetMovementInput, g_earlyTravelCollision }, { 0, 24105, 2, 0 } },
        { { g_earlyDampMotion, g_earlyResetMovementInput, g_earlyTravelCollision }, { 0, 24105, 2, 0 } },
        { { g_earlyEnterSwimming, g_earlyUpdateSwimmingState, g_earlySwimmingCollision }, { 0x100, 24104, 2, 0 } },
        { { g_earlyResetObjectVelocity, g_earlyResetStunAndMotion, g_earlyGroundCollision }, { 1u << 19, 24100, 2, 0 } },
    },
};

const EarlyMovementTargets g_earlySecondResetViewTargets = { g_earlyStartAimPreviousPositionAtReset, g_earlyAimPreviousPositionAtReset, g_earlyFlyCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[1];
} g_earlySecondResetViewSettings = {
    { 1u << 20, 24100, 2, 0 },
    {
        { { g_earlyResetPlayerAfterDeath, g_earlyUpdateAfterReset, g_earlyDeathCollision }, { 0, 0, 1, 0 } },
    },
};

#endif
