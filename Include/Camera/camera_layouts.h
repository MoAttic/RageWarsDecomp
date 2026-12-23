#ifndef CAMERA_CAMERA_LAYOUTS_H
#define CAMERA_CAMERA_LAYOUTS_H
#include "types.h"

/**
 * The world record that holds the camera shake effects.
 * @behavior The camera finds the shake effects that act on a view through this layout.
 */
typedef struct TransformWorld {
    s32 identifier;
    char pad4[0x11AC-4];
    CShake *effects;
} TransformWorld;
#endif
