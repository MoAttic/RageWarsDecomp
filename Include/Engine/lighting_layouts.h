#ifndef ENGINE_LIGHTING_LAYOUTS_H
#define ENGINE_LIGHTING_LAYOUTS_H
#include "types.h"

typedef struct HitBox {
    u8 pad0[0x60];
    u32 signature[16];
    f32 minX;
    f32 minY;
    f32 minZ;
    f32 maxX;
    f32 maxY;
    f32 maxZ;
    u8 padB8[2];
    u8 flagBA;
    u8 padBB[2];
    u8 flagBD;
    u8 padBE[2];
} HitBox;
#endif
