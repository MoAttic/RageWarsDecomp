#ifndef ENGINE_GEOMETRY_LAYOUTS_H
#define ENGINE_GEOMETRY_LAYOUTS_H
#include "types.h"

/**
 * Material record used to set up the graphics state for a mesh.
 *
 * @behavior Geometry_SetupMaterial reads it and caches the texture frame in it.
 */
struct Shared_GfxMaterial {
    /** Material flag bits. @behavior They MUST choose the texture and blend setup. */
    u32 flags;
    /** Render mode of the material. @behavior The setup MUST leave it unchanged. */
    s16 renderMode;
    /** Node type of the material. @behavior The setup MUST leave it unchanged. */
    u8 nodeType;
    /** Texture frame last loaded. @behavior An animated material MUST update it. */
    u8 cachedTextureIndex;
    /** Texture set resource. @behavior Zero MUST skip the texture. */
    s32 textureResource;
    /** Size of the texture set. @behavior The setup MUST leave it unchanged. */
    u32 textureSetSize;
    /** Primitive color red. @behavior It MUST feed the primitive color. */
    u8 primitiveRed;
    /** Primitive color green. @behavior It MUST feed the primitive color. */
    u8 primitiveGreen;
    /** Primitive color blue. @behavior It MUST feed the primitive color. */
    u8 primitiveBlue;
    /** Primitive color alpha. @behavior It MUST feed the primitive color. */
    u8 primitiveAlpha;
    /** Environment color red. @behavior It MUST feed the environment color. */
    u8 environmentRed;
    /** Environment color green. @behavior It MUST feed the environment color. */
    u8 environmentGreen;
    /** Environment color blue. @behavior It MUST feed the environment color. */
    u8 environmentBlue;
    /** Environment color alpha. @behavior It MUST feed the environment color. */
    u8 environmentAlpha;
    /** Texture mask in S. @behavior Tile setup MUST use it. */
    u16 textureMaskS;
    /** Texture mask in T. @behavior Tile setup MUST use it. */
    u16 textureMaskT;
};
#endif
