#ifndef ENGINE_VISDATA_H
#define ENGINE_VISDATA_H
#include "types.h"
#include "Common/vector.h"
typedef struct Frustum Frustum;

/**
 * Equation of a plane.
 *
 * @behavior Holds a unit normal and the plane's distance along it.
 */
struct PlaneEquation {
    CVector3 normal;
    f32 distance;
};
typedef struct PlaneEquation PlaneEquation;

/**
 * Six clip planes of a view volume.
 *
 * @behavior Holds six planes as normal x, y, z and distance.
 */
struct Frustum {
    f32 planes[6][4];
};
#if defined(VERSION_US)
extern void Visdata_EmptyInitializeHookSecondUs(void);
#endif
#if defined(VERSION_US)
extern void Visdata_EmptyReleaseHookSecondUs(void);
#endif
#endif
