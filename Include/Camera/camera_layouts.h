#ifndef CAMERA_CAMERA_LAYOUTS_H
#define CAMERA_CAMERA_LAYOUTS_H
#include "types.h"

typedef struct TransformWorld {
    s32 identifier;
    char pad4[0x11AC-4];
    CShake *effects;
} TransformWorld;
#endif
