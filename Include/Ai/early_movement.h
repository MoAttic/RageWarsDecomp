#ifndef AI_EARLY_MOVEMENT_H
#define AI_EARLY_MOVEMENT_H

#include "types.h"

/* The two earlier player tables have the same six word row layout as
 * g_playerMovementStateWordsDe. Some asset boundaries divide a row. */
/**
 * The three code and data targets of an early movement state row.
 * @behavior A movement state runs its enter and update routines and uses its collision table through these pointers.
 */
typedef struct {
    const u32 *enter;
    const u32 *update;
    const u8 *collision;
} EarlyMovementTargets;

/**
 * The flags, animation and mode of an early movement state row.
 * @behavior A movement state plays its animation and behaves by its flags and mode through these values.
 */
typedef struct {
    u32 flags;
    s32 animation;
    u16 mode;
    u16 reserved;
} EarlyMovementSettings;

/**
 * One row of the early player movement state table.
 * @behavior Each movement state of an early build has one row that names what it runs and how it behaves.
 */
typedef struct {
    EarlyMovementTargets targets;
    EarlyMovementSettings settings;
} EarlyMovementRow;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Collision data that more than one of the earlier state tables points at. */
extern const u8 g_earlyFlyCollision[];
extern const u8 g_earlyDefaultCollision[];
extern const u8 g_earlyGroundCollision[];
extern const u8 g_earlyTravelCollision[];
extern const u8 g_earlyDeathCollision[];
#endif

#endif
