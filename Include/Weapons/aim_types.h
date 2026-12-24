#ifndef WEAPONS_AIM_TYPES_H
#define WEAPONS_AIM_TYPES_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/objb.h"

/**
 * Result of an aim computation.
 * @behavior An aim result is read as a position, a full quaternion or four words.
 */
typedef union AimOutput {
    CVector3 xyz; /**< Aim position. */
    CQuatern full; /**< Aim rotation. */
    Shared_Quad words; /**< Raw words of the result. */
} AimOutput;

/**
 * Crosshair icons a weapon shows.
 * @behavior Aiming picks the idle icon without a lock target and the locked icon with one.
 */
typedef struct AimWeapon {
    char pad0[14];
    s16 idleIcon; /**< Crosshair icon without a lock target; -1 hides it. */
    s16 lockedIcon; /**< Crosshair icon while a target is locked. */
} AimWeapon;



#endif
