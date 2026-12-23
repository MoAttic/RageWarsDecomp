#ifndef COMMON_CCOLLISIONINFO2_T_H
#define COMMON_CCOLLISIONINFO2_T_H
#include "types.h"

/**
 * @behavior Describes an object's 28-byte collision response with signed byte instance, wall and ground behaviours and float gravity, bounce and friction constants.
 */
typedef struct CCollisionInfo2_t {
    u32 dwFlags;
    s8 InstanceBehavior;
    s8 WallBehavior;
    s8 GroundBehavior;
    u8 unusedpad;
    f32 GravityAcceleration;
    f32 BounceReturnEnergy;
    f32 GroundFriction;
    f32 AirFriction;
    f32 WaterFriction;
} CCollisionInfo2_t;

#endif
