#ifndef CAMERA_CAMERA_LAYOUTS_H
#define CAMERA_CAMERA_LAYOUTS_H
#include "types.h"
#include "Common/gameplay_camera.h"

/**
 * The world record that holds the camera shake effects.
 * @behavior The camera finds the shake effects that act on a view through this layout.
 */
typedef struct TransformWorld {
    GameplayCamera camera;
    MessageBuffer storage;
    IntrusiveList activeMessages;
    CShake shakes[8];
    IntrusiveList freeEffects;
    IntrusiveList activeEffects;
} TransformWorld;
#endif
