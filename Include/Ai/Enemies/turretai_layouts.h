#ifndef AI_ENEMIES_TURRETAI_LAYOUTS_H
#define AI_ENEMIES_TURRETAI_LAYOUTS_H
#include "types.h"

typedef union NavRider { TurretRiderTargetView target; Rider rider; struct { char pad0[0x9C]; f32 heading; char padA0[0x124-0xA0]; f32 speed; char pad128[8];
    CVector3 aim; } nav; } NavRider;
typedef union NavResult { Result result; struct { s32 kind; void *target; f32 projection; char padC[0x88-0xC]; } workspace;
    } NavResult;
#endif
