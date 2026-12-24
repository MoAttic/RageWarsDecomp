#ifndef RENDER_ANIMATION_FRAME_AND_RIBBON_VIEWS_H
#define RENDER_ANIMATION_FRAME_AND_RIBBON_VIEWS_H
#include "types.h"
#include "Common/effectcontribution.h"
#include "Common/sharedplayer.h"
typedef struct Animator Animator;
typedef struct Morph Morph;

/**
 * Morph state of a ribbon.
 * @behavior Ribbon drawing MUST blend between the two keys by the step.
 */
struct Morph {
    s32 count; /* number of blends */
    struct Blend *blends; /* blend table */
    struct Key *first; /* key blended from */
    struct Key *second; /* key blended toward */
    union {
        f32 firstFrame; /* frame of the first key */
        f32 scaleS; /* horizontal scale of the morph */
    };
    union {
        f32 secondFrame; /* frame of the second key */
        f32 scaleT; /* vertical scale of the morph */
    };
    f32 textureScaleS; /* horizontal texture scale */
    f32 textureScaleT; /* vertical texture scale */
    f32 step; /* interpolation position between the keys */
};

/**
 * State of a script driven animator.
 * @behavior An update MUST run script commands until one has to wait, then keep interpolating toward its targets.
 */
struct Animator {
    s32 reservedWord; /* not read by the animator code */
    s32 mode; /* current script command: 0 idle, 1 wait, 4 value ramp, 6 color ramp */
    f32 time; /* seconds left to wait, or elapsed in a ramp */
    f32 *loop; /* script start, or null when stopped */
    f32 *script; /* next script word */
    f32 value; /* animated scalar */
    f32 valueFrom; /* scalar at the start of the ramp */
    f32 valueTo; /* scalar at the end of the ramp */
    f32 valueDuration; /* seconds of the scalar ramp */
    f32 alpha; /* animated alpha */
    f32 alphaFrom; /* alpha at the start of the color ramp */
    f32 alphaTo; /* alpha at the end of the color ramp */
    f32 colourDuration; /* seconds of the color ramp */
    f32 rgb[3]; /* animated red, green and blue */
    char pad40[0x4];
    f32 rgbFrom[3]; /* color at the start of the ramp */
    char pad50[0x4];
    f32 rgbTo[3]; /* color at the end of the ramp */
};
#endif
