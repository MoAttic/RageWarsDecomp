#ifndef RENDER_MATERIAL_COLOR_AND_FOG_VIEWS_H
#define RENDER_MATERIAL_COLOR_AND_FOG_VIEWS_H
#include "types.h"
typedef struct SharedModelTintMaterial SharedModelTintMaterial;
typedef struct Owner104 Owner104;
typedef struct Material Material;
/**
 * Material flags.
 * @behavior Render code reads the material flag byte through this layout.
 */
struct Material {
    u8 pad[6];
    u8 flags;
};
/**
 * Owner flags.
 * @behavior Render code reads the owner's flags halfword through this layout.
 */
struct Owner104 {
    char pad0[0x102];
    unsigned short flags;
};
/**
 * Tint material of a shared model.
 * @behavior Render code reads the flags, color and fog of the tint through this layout.
 */
struct SharedModelTintMaterial {
    s32 flags;
    u8 padding4[0xC];
    u8 color[4];
    u8 fog[4];
};
/**
 * Model instance waiting to be drawn.
 * @behavior The renderer reads the matrix, lights, vertices and segmented flag of a queued instance from this record.
 */
struct QueuedModelInstance {
    void *matrix;
    void *lights;
    void *vertices;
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
