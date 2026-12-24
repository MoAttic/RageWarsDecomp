#ifndef AI_EARLY_WATER_MOVEMENT_H
#define AI_EARLY_WATER_MOVEMENT_H

#include "Ai/early_movement.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Callbacks and collision data of the earlier wading, floating, swimming and reset states. */
extern const u32 g_earlyEnterWading[];
extern const u32 g_earlyUpdateWadingState[];
extern const u8 g_earlyWadingCollision[];
extern const u32 g_earlyAbsorbImpact[];
extern const u32 g_earlyUpdateFloatingState[];
extern const u8 g_earlyFloatingCollision[];
extern const u32 g_earlyDampMotion[];
extern const u32 g_earlyResetMovementInput[];
extern const u32 g_earlyEnterSwimming[];
extern const u32 g_earlyUpdateSwimmingState[];
extern const u8 g_earlySwimmingCollision[];
extern const u32 g_earlyResetObjectVelocity[];
extern const u32 g_earlyResetStunAndMotion[];
extern const u32 g_earlyStartAimPreviousPositionAtReset[];
extern const u32 g_earlyAimPreviousPositionAtReset[];
extern const u32 g_earlyResetPlayerAfterDeath[];
extern const u32 g_earlyUpdateAfterReset[];
#endif

#endif
