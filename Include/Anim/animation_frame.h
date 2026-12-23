#ifndef ANIM_ANIMATION_FRAME_H
#define ANIM_ANIMATION_FRAME_H
#include "types.h"

/**
 * Published animation descriptor prefix; callers receive a frame pointer.
 * @behavior A caller reads the frame kind, duration, texture shifts and material settings at the start of an animation frame.
 */
struct Shared_AnimFrame {
    u8 kind;
    u8 frameDuration;
    u8 shiftS;
    u8 shiftT;
    u8 primitiveMinimumLod;
    u8 materialCombineKind;
};
/**
 * Animation descriptor with its frames.
 * @behavior A caller learns the frame count, the variation count and the first frame of an animation.
 */
typedef struct Shared_AnimInfo {
    s32 count;
    s32 variationCount;
    struct Shared_AnimFrame *frame;
} Shared_AnimInfo;
#endif
