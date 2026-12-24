#ifndef COMMON_TIMING_WORLD_H
#define COMMON_TIMING_WORLD_H
#include "types.h"
#include "Common/gameplay_camera.h"
#include "Common/textlayermetrics.h"
#include "Common/sessionhandlerrow.h"
/**
 * Frontend timing world with the screen message viewport, elapsed time, mode transitions and fade.
 *
 * @behavior The frame timing code advances it once per frame.
 */
typedef struct TimingWorld {
 /** World bytes before the message owner. @readers none through this view. @behavior Fields unnamed. */
 char pad0[0x255C8];
 /** Screen message owner of the frontend. @behavior Drawing MUST use its camera. */
 ScreenMessageOwner viewport;
 /** World bytes between the message owner and the timer. @readers none through this view. @behavior Fields unnamed. */
 char padAfterViewport[0x26DB0 - 0x255C8 - sizeof(ScreenMessageOwner)];
 /** Seconds elapsed. @behavior MUST advance each frame. */
 f32 elapsedTime;
 /** Mode before the current one. @behavior A mode change MUST record it. */
 s32 previousMode;
 /** Mode in effect. @behavior MUST change only through a transition. */
 u32 currentMode;
 /** Mode asked for. @behavior The transition MUST move to it. */
 u32 pendingMode;
 /** Selects the fast fade. @behavior MUST choose the fade rate. */
 u8 fadeFast;
 /** Fade direction. @behavior Zero MUST mean no fade. */
 u8 fadeMode;
 /** Fade level. @behavior MUST follow fadeMode. */
 f32 fade;
 /** Nonzero runs the timing. @behavior A clear value MUST hold the world. */
 s32 enabled;
 /** Transition state word. @behavior Session code MUST own it. */
 s32 reservedTransitionState;
 /** Nonzero holds a pending transition. @behavior The pending mode MUST wait while set. */
 s32 transitionBlocked;
 /** Live menu nodes. @behavior MUST follow the menu list. */
 s32 menuNodeCount;
} TimingWorld;
/**
 * Frame callback table.
 *
 * @behavior Holds a draw callback followed by the two other state dispatch slots.
 */
typedef struct FrameCallback {
 /** Draw callback. @behavior MAY be null. */
 void (*draw)(struct TimingWorld *);
 /** Second dispatch slot. @behavior MAY be null. */
 void (*auxiliary0)(struct TimingWorld *);
 /** Third dispatch slot. @behavior MAY be null. */
 void (*auxiliary1)(struct TimingWorld *);
} FrameCallback;
#endif
