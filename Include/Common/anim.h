#ifndef COMMON_ANIM_H
#define COMMON_ANIM_H
#include "types.h"

/**
 * Playback state of one animation track.
 * @behavior The resource MUST be resident before the frame fields are sampled.
 */
struct Anim {
    s32 time; /* current frame position, float bits */
    s16 current; /* playing animation */
    s16 next; /* requested animation */
    u16 frames; /* frames in the animation */
    u8 blending; /* cycle completed flag */
    u8 active; /* nonzero while playing */
    s32 length; /* loop target frame */
    void *resource; /* resident resource handle */
};

typedef struct Anim Anim;

#endif
