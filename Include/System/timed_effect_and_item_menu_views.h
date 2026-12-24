#ifndef SYSTEM_TIMED_EFFECT_AND_ITEM_MENU_VIEWS_H
#define SYSTEM_TIMED_EFFECT_AND_ITEM_MENU_VIEWS_H
#include "Common/hud_effects.h"
#include "Common/runtime_declarations.h"
#include "Render/animation_frame_and_ribbon_views.h"
struct EffectColorContribution;
/**
 * Color contribution of a timed effect.
 * @behavior The effect code reads the alpha, auxiliary alpha and color channels through this layout.
 */
struct EffectColorContribution {
    struct Animator animator;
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
