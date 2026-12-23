#ifndef AI_ENEMIES_TURRETAI_LAYOUTS_H
#define AI_ENEMIES_TURRETAI_LAYOUTS_H
#include "types.h"

/**
 * The result of a turret's target search.
 * @behavior A turret search records the kind and the target it found, with how far in front of the turret it lies.
 */
typedef union NavResult { Result result; struct { s32 kind; void *target; f32 projection; char padC[0x88-0xC]; } workspace;
    } NavResult;
#endif
