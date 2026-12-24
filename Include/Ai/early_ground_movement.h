#ifndef AI_EARLY_GROUND_MOVEMENT_H
#define AI_EARLY_GROUND_MOVEMENT_H

#include "Ai/early_movement.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Callbacks and collision data of the earlier flight, standing, walking and jumping states. */
extern const u32 g_earlyZeroBodyVelocity[];
extern const u32 g_earlyUpdateFlyMode[];
extern const u32 g_earlyStartMovingOnStickInput[];
extern const u32 g_earlyUpdateStandingState[];
extern const u32 g_earlyStartWalkingMovement[];
extern const u32 g_earlyUpdateWalkingMovement[];
extern const u32 g_earlyStartGroundMoveState[];
extern const u32 g_earlyUpdateGroundMoveState[];
extern const u32 g_earlyBeginJump[];
extern const u32 g_earlyUpdateJumpAscent[];
extern const u8 g_earlyJumpCollision[];
extern const u32 g_earlyUpdateJumpAirMotion[];
extern const u32 g_earlyBeginLateralLeap[];
extern const u32 g_earlyUpdateLateralLeap[];
extern const u32 g_earlyUpdateLeapMotion[];
#endif

#endif
