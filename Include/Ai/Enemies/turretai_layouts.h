#ifndef AI_ENEMIES_TURRETAI_LAYOUTS_H
#define AI_ENEMIES_TURRETAI_LAYOUTS_H
#include "types.h"
#include "Ai/cbarrel.h"

/**
 * The stack space of a turret's target search.
 * @behavior A turret search records what it found in targetInfo; the frame holds a second record's worth of
 * space behind it that nothing reads.
 */
typedef struct NavResult {
    BarrelTargetInfo targetInfo; /**< Kind, target, turn and distance of the found target. */
    u8 pad44[0x44];
} NavResult;
#endif
