#ifndef ENGINE_GEOMETRY_LAYOUTS_H
#define ENGINE_GEOMETRY_LAYOUTS_H
#include "types.h"

/**
 * Material record used to set up the graphics state for a mesh.
 *
 * @behavior Holds the flags, the cached texture index, the texture resource, the primitive and environment
 *    colors and the S and T texture masks.
 */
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
