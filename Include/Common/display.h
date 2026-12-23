#ifndef COMMON_DISPLAY_H
#define COMMON_DISPLAY_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/vector.h"
#include <platform_sdk.h>
#include <Pr/sched.h>
struct Frame;
typedef struct Frame Frame;
/**
 * @behavior Represents one 0x140-byte frame of the three-frame display ring, with its RSP tasks, completion message, color image and display lists.
 */
struct Frame {
    char pad0[0x14];
    CVector3 direction; /* 0x014: SetN64_SetFrameDirection */
    OSScTask task; /* 0x020 */
    OSScTask secondTask; /* 0x088 */
    OSScMsg done; /* 0x0F0: type 2 */
    void *colorImage; /* 0x110 */
    Gfx *commands; /* 0x114 */
    Gfx *secondCommands; /* 0x118 */
    u32 commandBytes; /* 0x11C */
    u32 secondCommandBytes; /* 0x120 */
    u32 ticks; /* 0x124: retrace count when the frame was built */
    s32 dual; /* 0x128: the frame also sends secondTask */
    struct Frame *previous; /* 0x12C */
    struct Frame *next; /* 0x130 */
    char pad134[0xC];
};
typedef struct Display Display;
/**
 * @behavior Holds the ring of three display frames at the start of the game session, plus a pointer to the current frame.
 */
struct Display {
    Frame frames[3];
    struct Frame *current; /* 0x3C0 */
};
/* g_currentRenderFrame is the session's ring.current (g_gameSession + 0x3C0 in every version). Code reads it as
 * g_gameSession.ring.current; this scalar name stays only where the ROM schedules the load as a plain scalar
 * (MIXED: Camera_DrawActiveViews, SetN64_DrawIntroBackdrop, SetN64_DrawSplashImage move it across Gfx stores). */
extern struct Frame *g_currentRenderFrame;
extern struct Frame *g_currentTaskFrame; /* the frame being built */
extern Gfx *g_displayListBuffers[2]; /* command buffers, alternating per frame */
/* The render-buffer allocator writes the two primary buffers as their own symbols, as the ROM addresses them (link-only aliases). */
extern Gfx *g_primaryDisplayListBufferZero;
extern Gfx *g_primaryDisplayListBufferAlternate;
extern Gfx *g_secondaryDisplayListBufferAlternate, *g_secondaryDisplayListBufferZero; /* second command buffers */
extern u64 *g_graphicsMicrocodeDataSize; /* RSP output buffer */
extern s32 g_graphicsMicrocodeTextSize; /* its size */
extern struct Frame *g_schedulerFramebufferSchedule[]; /* built frames waiting for their buffer swap */
#endif
