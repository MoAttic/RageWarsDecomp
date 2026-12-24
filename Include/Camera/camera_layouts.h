#ifndef CAMERA_CAMERA_LAYOUTS_H
#define CAMERA_CAMERA_LAYOUTS_H
#include "types.h"
#include "Common/gameplay_camera.h"

/**
 * Screen message owner seen from its primary camera.
 * @behavior Shake effects acting on a view MUST be taken from the active effect list.
 */
typedef struct TransformWorld {
    GameplayCamera camera; /* primary camera */
    MessageBuffer storage; /* message storage handle */
    IntrusiveList activeMessages; /* live messages */
    CShake shakes[8]; /* shake effect storage */
    IntrusiveList freeEffects; /* unused shakes */
    IntrusiveList activeEffects; /* live shakes */
} TransformWorld;
#endif
