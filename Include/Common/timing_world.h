#ifndef COMMON_TIMING_WORLD_H
#define COMMON_TIMING_WORLD_H
#include "types.h"
#include "Common/gameplay_camera.h"
#include "Common/textlayermetrics.h"
#include "Common/sessionhandlerrow.h"
/**
 * @behavior Frontend timing world holding the screen message viewport, elapsed time, mode transitions, fade state and menu node count.
 */
typedef struct TimingWorld {
 char pad0[0x255C8];
 ScreenMessageOwner viewport;
 char padAfterViewport[0x26DB0 - 0x255C8 - sizeof(ScreenMessageOwner)]; f32 elapsedTime;
 s32 previousMode; u32 currentMode,pendingMode;
 u8 fadeFast; u8 fadeMode;
 char padAfterFadeMode[2]; f32 fade;
 s32 enabled;
 s32 reservedTransitionState;
 s32 transitionBlocked;
 s32 menuNodeCount;
} TimingWorld;
/**
 * @behavior Frame callback table holding a draw callback followed by the remaining two state dispatch slots.
 */
typedef struct FrameCallback {
 void (*draw)(struct TimingWorld *);
 void (*auxiliary0)(struct TimingWorld *);
 void (*auxiliary1)(struct TimingWorld *);
} FrameCallback;
#endif
