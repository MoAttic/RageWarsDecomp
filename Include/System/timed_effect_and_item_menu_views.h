#ifndef SYSTEM_TIMED_EFFECT_AND_ITEM_MENU_VIEWS_H
#define SYSTEM_TIMED_EFFECT_AND_ITEM_MENU_VIEWS_H
#include "Common/hud_effects.h"
#include "Common/runtime_declarations.h"
struct EffectColorContribution;
/**
 * Color contribution of a timed effect.
 * @behavior The effect code reads the alpha, auxiliary alpha and color channels through this layout.
 */
struct EffectColorContribution {
    char pad0[0x14];
    f32 auxiliaryAlpha;
    char pad14[0x24 - 0x14 - sizeof(f32)];
    f32 alpha;
    char pad24[0x34 - 0x24 - sizeof(f32)];
    f32 red;
    char pad34[0x38 - 0x34 - sizeof(f32)];
    f32 green;
    char pad38[0x3C - 0x38 - sizeof(f32)];
    f32 blue;
};

/**
 * Sprite of an image.
 * @behavior The sprite code keeps the format, data pointers, size, extents and step of the sprite in this record.
 */
struct GameSprite {
    s32 format;
    char *data;
    s32 primaryData;
    s32 secondaryData;
    f32 width;
    f32 height;
    f32 extentX;
    f32 extentY;
    f32 step;
};
typedef struct GameSprite GameSprite;
#endif
