#ifndef RENDER_MATERIAL_COLOR_AND_FOG_VIEWS_H
#define RENDER_MATERIAL_COLOR_AND_FOG_VIEWS_H
#include "types.h"
#include "Common/model_instance.h"
#include "Common/sharedplayer.h"
typedef struct SharedModelTintMaterial SharedModelTintMaterial;
typedef struct Owner104 Owner104;
typedef struct Material Material;
/**
 * Material flags as render code reads them.
 *
 * @behavior Lets drawing test the node type byte of a material.
 */
struct Material {
    /** Material flag word. @behavior Readers of this view MUST leave it unchanged. */
    s32 materialFlags;
    /** Render mode of the material. @behavior Readers of this view MUST leave it unchanged. */
    s16 renderMode;
    /** Node type of the material. @behavior Drawing MUST choose its passes by it. */
    u8 flags;
};
/**
 * Actor whose flag word drawing reads.
 *
 * @behavior Lets the owner filtered passes test the low half of the actor flag word.
 */
struct Owner104 {
    /** Actor header and body. @behavior Drawing MUST leave it unchanged. */
    ObjectSceneChangeInstanceModel instance;
    /** Number of animations. @behavior Drawing MUST leave it unchanged. */
    u8 animationCount;
    /** Number of models. @behavior Drawing MUST leave it unchanged. */
    u8 modelCount;
    /** World-space bounding box. @behavior Drawing MUST leave it unchanged. */
    Box bounds;
    /** Upper half of the actor flag word. @behavior Drawing MUST NOT test it here. */
    u16 upperFlags;
    /** Lower half of the actor flag word. @behavior Its bits MUST filter the drawn model parts. */
    unsigned short flags;
};
/**
 * Tint material of a shared model, laid out as a mesh material.
 *
 * @behavior Menu and effect drawing override the flags, color and fog of the tint.
 */
struct SharedModelTintMaterial {
    /** Material flag word. @behavior Tinting MUST set and restore its bits. */
    s32 flags;
    /** Render mode of the material. @behavior Tinting MUST leave it unchanged. */
    s16 renderMode;
    /** Node type of the material. @behavior Tinting MUST leave it unchanged. */
    u8 nodeType;
    /** Texture frame last loaded. @behavior Texture setup MUST own it. */
    u8 lastTextureFrame;
    /** Texture set resource. @behavior MAY be zero. */
    s32 texture;
    /** Size of the texture set. @behavior Tinting MUST leave it unchanged. */
    u32 textureSetSize;
    /** Primitive RGBA color. @behavior Tinting MUST write it. */
    u8 color[4];
    /** Environment color used as fog. @behavior Tinting MUST write it. */
    u8 fog[4];
};
/**
 * Model instance waiting to be drawn.
 *
 * @behavior The renderer reads the matrix, lights, vertices and segmented flag of a queued instance.
 */
struct QueuedModelInstance {
    /** Matrix of the instance. @behavior Drawing MUST load it. */
    void *matrix;
    /** Lights of the instance. @behavior Lighting setup MUST read them. */
    void *lights;
    /** Vertices of the instance. @behavior Drawing MUST bind them. */
    void *vertices;
    /** Set when addresses are segmented. @behavior Drawing MUST choose the address form by it. */
    s32 segmented;
};
typedef struct QueuedModelInstance QueuedModelInstance;
/* The fill/tint override the material and menu drawers apply: g_menuModelFillEnabled is its mode (0 = off, 1..6 colour/fade
 * modes) and g_menuModelFillColor its colour, RGBA 0..255 plus the fade target alpha [4]. The ROM reaches the two through
 * separate addresses (a shared struct base breaks 18 exact fns), so they are two objects. */
extern s32 g_menuModelFillEnabled;
extern f32 g_menuModelFillColor[5];
extern f32 g_menuModelFillRed;
extern f32 g_menuModelFillGreen;
extern f32 g_menuModelFillBlue;
extern f32 g_menuModelFillAlpha;
extern f32 g_menuModelFillTargetAlpha;
#endif
