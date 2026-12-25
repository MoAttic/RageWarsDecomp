#ifndef COMMON_DISPLAY_H
#define COMMON_DISPLAY_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/vector.h"
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include <Pr/sched.h>
struct Frame;
typedef struct Frame Frame;
/**
 * @behavior Represents one 0x140-byte frame of the three-frame display ring, with its RSP tasks, completion message, color image and display lists.
 */
struct Frame {
    /** Bytes 0x000 to 0x013. @behavior Their content is unknown; no code reads or writes them by name. */
    char pad0[0x14];
    /** Direction vector at 0x014. @behavior SetN64_SetFrameDirection MUST store it normalized. */
    CVector3 direction;
    /** Graphics task at 0x020. @behavior SetN64_SubmitFrameTasks MUST fill it before sending it. */
    OSScTask task;
    /** Second graphics task at 0x088. @behavior MUST be sent only when dual is set. */
    OSScTask secondTask;
    /** Completion message at 0x0F0. @behavior Its type MUST be 2, the scheduler's done message. */
    OSScMsg done;
    /** Color image at 0x110. @behavior The frame MUST draw into it and the scheduler MUST swap to it. */
    void *colorImage;
    /** Primary display list at 0x114. @behavior MUST point to the command buffer of the current parity. */
    Gfx *commands;
    /** Second display list at 0x118. @behavior MUST point to the secondary buffer of the current parity. */
    Gfx *secondCommands;
    /** Byte length of commands at 0x11C. @behavior MUST be set before the task is submitted. */
    u32 commandBytes;
    /** Byte length of secondCommands at 0x120. @behavior MUST be set for a dual frame. */
    u32 secondCommandBytes;
    /** Frame timing ticks at 0x124. @behavior The scheduler MUST NOT swap the frame until that many retraces passed. */
    u32 ticks;
    /** Nonzero at 0x128 when the frame also sends secondTask. @behavior MUST select the task flags. */
    s32 dual;
    /** Previous ring frame at 0x12C. @behavior SetN64_InitFrameRing MUST link it. */
    struct Frame *previous;
    /** Next ring frame at 0x130. @behavior SetN64_InitFrameRing MUST link it. */
    struct Frame *next;
    /** Bytes 0x134 to 0x13F. @behavior Their content is unknown; no code reads or writes them by name. */
    char pad134[0xC];
};
typedef struct Display Display;
/**
 * @behavior Holds the ring of three display frames at the start of the game session, plus a pointer to the current frame.
 */
struct Display {
    /** The frame ring. @behavior Frames MUST be linked in order by previous and next. */
    Frame frames[3];
    /** Frame being built, at 0x3C0. @behavior SetN64_AdvanceDisplayFrame MUST move it along the ring. */
    struct Frame *current;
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
