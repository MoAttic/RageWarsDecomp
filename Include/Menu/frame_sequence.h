#ifndef MENU_FRAME_SEQUENCE_H
#define MENU_FRAME_SEQUENCE_H
#include "Frontend/frontend.h"
#include "types.h"
struct FrontendArchiveHandleView;
typedef struct FrameSequence FrameSequence;
/**
 * A frame sequence with its target, frame list, current frame, frame count, elapsed time, duration, flags and loop count.
 * @behavior Plays a list of frames on a target over a duration, which a menu steps each tick.
 */
struct FrameSequence {
    char pad0[0x44];
    struct FrontendArchiveHandleView *target;
    s32 *frames;
    s32 frame;
    s32 count;
    s32 elapsed;
    s32 duration;
    s32 flags;
    s32 loops;
};
#endif
