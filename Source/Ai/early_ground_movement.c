#include "Ai/early_ground_movement.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const EarlyMovementTargets g_earlyFlightTargets = { g_earlyZeroBodyVelocity, g_earlyUpdateFlyMode, g_earlyFlyCollision };

const struct {
    EarlyMovementSettings settings;
    const u32 *nextEnter;
} g_earlyFlightSettings = { { 0, 1, 2, 0 }, 0 };

const struct {
    const u32 *update;
    const u8 *collision;
} g_earlyFlightContinuation = { g_earlyUpdateFlyMode, g_earlyFlyCollision };

const EarlyMovementSettings g_earlyFlightContinuationSettings = { 0, 1, 2, 0 };

const EarlyMovementTargets g_earlyStandingTargets = { g_earlyStartMovingOnStickInput, g_earlyUpdateStandingState, g_earlyGroundCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[2];
} g_earlyGroundMovement = {
    { 0, 1, 2, 0 },
    {
        { { g_earlyStartWalkingMovement, g_earlyUpdateWalkingMovement, g_earlyGroundCollision }, { 0, 2010, 3, 0 } },
        { { g_earlyStartGroundMoveState, g_earlyUpdateGroundMoveState, g_earlyGroundCollision }, { 0, 2660, 3, 0 } },
    },
};

const EarlyMovementTargets g_earlyJumpTargets = { g_earlyBeginJump, g_earlyUpdateJumpAscent, g_earlyJumpCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[3];
} g_earlyAirMovement = {
    { 0x800, 2030, 2, 0 },
    {
        { { 0, g_earlyUpdateJumpAirMotion, g_earlyJumpCollision }, { 0x800, 2030, 2, 0 } },
        { { g_earlyBeginLateralLeap, g_earlyUpdateLateralLeap, g_earlyGroundCollision }, { 0, 2030, 2, 0 } },
        { { 0, g_earlyUpdateLeapMotion, g_earlyGroundCollision }, { 0, 2030, 2, 0 } },
    },
};


/* The second table shares callbacks and collision data but selects different animations. */
const EarlyMovementTargets g_earlyAlternateFlightTargets = { g_earlyZeroBodyVelocity, g_earlyUpdateFlyMode, g_earlyFlyCollision };

const struct {
    EarlyMovementSettings settings;
    const u32 *nextEnter;
} g_earlyAlternateFlightSettings = { { 0, 1, 2, 0 }, 0 };

const struct {
    const u32 *update;
    const u8 *collision;
} g_earlyAlternateFlightContinuation = { g_earlyUpdateFlyMode, g_earlyFlyCollision };

const EarlyMovementSettings g_earlyAlternateFlightContinuationSettings = { 0, 1, 2, 0 };

const EarlyMovementTargets g_earlyAlternateStandingTargets = { g_earlyStartMovingOnStickInput, g_earlyUpdateStandingState, g_earlyGroundCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[2];
} g_earlyAlternateGroundMovement = {
    { 0, 24100, 2, 0 },
    {
        { { g_earlyStartWalkingMovement, g_earlyUpdateWalkingMovement, g_earlyGroundCollision }, { 0, 24105, 3, 0 } },
        { { g_earlyStartGroundMoveState, g_earlyUpdateGroundMoveState, g_earlyGroundCollision }, { 0, 2660, 3, 0 } },
    },
};

const EarlyMovementTargets g_earlyAlternateJumpTargets = { g_earlyBeginJump, g_earlyUpdateJumpAscent, g_earlyJumpCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[3];
} g_earlyAlternateAirMovement = {
    { 0x800, 24109, 2, 0 },
    {
        { { 0, g_earlyUpdateJumpAirMotion, g_earlyJumpCollision }, { 0x800, 24109, 2, 0 } },
        { { g_earlyBeginLateralLeap, g_earlyUpdateLateralLeap, g_earlyGroundCollision }, { 0, 24109, 2, 0 } },
        { { 0, g_earlyUpdateLeapMotion, g_earlyGroundCollision }, { 0, 24109, 2, 0 } },
    },
};

#endif
