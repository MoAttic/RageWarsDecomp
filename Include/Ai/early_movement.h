#ifndef AI_EARLY_MOVEMENT_H
#define AI_EARLY_MOVEMENT_H

#include "types.h"

/* The two earlier player tables have the same six word row layout as
 * g_playerMovementStateWordsDe. Some asset boundaries divide a row. */
typedef struct {
    const u32 *enter;
    const u32 *update;
    const u8 *collision;
} EarlyMovementTargets;

typedef struct {
    u32 flags;
    s32 animation;
    u16 mode;
    u16 reserved;
} EarlyMovementSettings;

typedef struct {
    EarlyMovementTargets targets;
    EarlyMovementSettings settings;
} EarlyMovementRow;

#endif
