#ifndef SYSTEM_TIMED_EFFECT_AND_ITEM_MENU_VIEWS_H
#define SYSTEM_TIMED_EFFECT_AND_ITEM_MENU_VIEWS_H
#include "Common/hud_effects.h"
#include "Common/runtime_declarations.h"
#include "Render/animation_frame_and_ribbon_views.h"
struct EffectColorContribution;

/**
 * Animator read as a menu model color contribution.
 * @behavior The color channels MUST count only while the animator alpha is nonzero; the scalar value always counts.
 */
struct EffectColorContribution {
    struct Animator animator; /* source of color, alpha and auxiliary value */
};

/**
 * Loaded sprite image.
 * @behavior Sprite drawing MUST use the format and data pointers that match the stored size.
 */
struct GameSprite {
    s32 format; /* pixel format of the image */
    char *data; /* loaded resource block */
    s32 primaryData; /* address of the first image plane */
    s32 secondaryData; /* address of the second image plane */
    f32 width; /* pixels */
    f32 height; /* pixels */
    f32 extentX; /* drawn half width */
    f32 extentY; /* drawn half height */
    f32 step; /* texture step per screen pixel */
};
typedef struct GameSprite GameSprite;
#endif
