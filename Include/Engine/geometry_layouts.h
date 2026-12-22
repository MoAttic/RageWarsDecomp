#ifndef ENGINE_GEOMETRY_LAYOUTS_H
#define ENGINE_GEOMETRY_LAYOUTS_H
#include "types.h"

struct Shared_GfxMaterial {
    u32 flags;
    u8 pad4[3];
    u8 cachedTextureIndex;
    s32 textureResource;
    u8 padC[4];
    u8 primitiveRed;
    u8 primitiveGreen;
    u8 primitiveBlue;
    u8 primitiveAlpha;
    u8 environmentRed;
    u8 environmentGreen;
    u8 environmentBlue;
    u8 environmentAlpha;
    u16 textureMaskS;
    u16 textureMaskT;
};
#endif
