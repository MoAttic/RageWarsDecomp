#include "Common/pakqueuestate.h"
#include "Engine/Audio/T2SoundElement.h"

#if defined(VERSION_EU)
#include "Sched/sky_postscreenmessage.h"
#include "Sched/sky_postscreenmessage.h"
#include "Sched/sky_postscreenmessage.h"
#include "../../Include/Sched/osscremoveclient.H"
extern s32 g_schedulerFrameCountdown, g_frontendCurrentVideoModeIndex;
extern OSViMode g_schedulerAlternateVideoMode;
extern OSViMode g_videoModeLabels[];

extern void Frontend_UpdateScreenMode(void);

extern void SoundElement_FadeOutMusic(void);
#include "Engine/Audio/voice.h"
extern void SoundVoicePool_StopAll(void *);


void Sched_RunEventLoopEu(OSSched *sc) {
    void *msg;
    OSScClientWork *client;
    OSViMode *mode;
    for (;;) {
        osRecvMesg(&sc->interruptQ, &msg, 1);
        switch ((s32)msg) {
        case 0x29A:
            if (g_schedulerShutdownPending && --g_schedulerFrameCountdown <= 0) {
                osViSetYScale(g_schedulerVideoYScale);
                mode = &g_schedulerAlternateVideoMode;
                if (g_frontendCurrentVideoModeIndex == 0) mode = &g_videoModeLabels[0];
                osViSetMode(mode);
                osViBlack(1);
                osViSetSpecialFeatures(2);
                for (;;) {}
            }
            Sched_HandleRetrace(sc);
            Frontend_UpdateScreenMode();
            break;
        case 0x29B: Sched_HandleRspCompletion(sc); break;
        case 0x29C: Sched_HandleRdpCompletion(sc); break;
        case 0x29D:
            SoundElement_FadeOutMusic();
            SoundElement_StopAudioExceptKey(-1);
            SoundVoicePool_StopAll(SoundVoicePool_GetGlobalState());
            client = sc->clientList;
            g_schedulerShutdownPending = 1;
            g_schedulerFrameCountdown = 20;
            while (client) {
                osSendMesg(client->queue, &sc->retraceMsg, 0);
                client = client->next;
            }
            break;
        case 6: Sched_HandleTaskCommands(sc); break;
        }
    }
}
#endif










extern s32 g_resourceLoadPriorityBoost, g_resourceLoadIdlePriority;
extern s32 g_schedulerFrameQueueReadIndex, g_schedulerRetracesSinceSwap, g_schedulerPendingFramebuffer, g_schedulerSwapPending, g_schedulerQueuedFrameCount;

/**
 * Handles one vertical retrace: swaps a due framebuffer, restarts a stalled graphics task and tells clients.
 * @param sc the scheduler
 */
void Sched_HandleRetrace(OSSched *sc) {
    OSScTask *event = 0;
    OSScTask *nextRspTask = 0;
    OSScTask *nextRdpTask = 0;
    s32 flags;
    OSScTask *pending;
    OSScClientWork *work;
    Frame *schedule;

    if (g_resourceLoadPriorityBoost != 0) {
        g_resourceLoadPriorityBoost--;
        if (g_resourceLoadPriorityBoost == 0) osSetThreadPri(&g_resourceCacheWorker, g_resourceLoadIdlePriority);
    }
    sc->frameCount++;
    while (osRecvMesg(&sc->cmdQ, &event, 0) != -1) __scAppendList(sc, event);
    g_schedulerRetracesSinceSwap++;
    if (g_schedulerSwapPending != 0) {
        g_schedulerRetracesSinceSwap = 0;
        g_schedulerSwapPending = 0;
        ((s32 *)g_displayedFramebufferAndRefreshRate)[0] = g_schedulerPendingFramebuffer;
        g_schedulerPendingFramebuffer = 0;
    }
    if (g_schedulerQueuedFrameCount != 0) {
        schedule = g_schedulerFramebufferSchedule[g_schedulerFrameQueueReadIndex];
        if ((u32)(g_schedulerRetracesSinceSwap + 1) >= schedule->ticks) {
            g_schedulerPendingFramebuffer = (s32)schedule->colorImage;
            osViSwapBuffer((s32)schedule->colorImage);
            g_schedulerQueuedFrameCount--;
            g_schedulerSwapPending++;
            g_schedulerFrameQueueReadIndex++;
            if ((u32)g_schedulerFrameQueueReadIndex >= (u32)g_renderFrameBufferCount) g_schedulerFrameQueueReadIndex = 0;
        }
    }
    if (sc->curRSPTask == 0 && sc->curRDPTask == 0) {
        pending = sc->gfxListHead;
        if (pending != 0 && pending->list.t.type == 1 && pending->state == 0x32) {
            pending->state = 2;
            sc->curRSPTask = sc->gfxListHead;
            sc->gfxListHead = sc->gfxListHead->next;
            if (sc->gfxListHead == 0) sc->gfxListTail = 0;
            Sched_HandleRspCompletion(sc);
        }
    }
    g_schedulerRetraceCount++;
    if (g_schedulerRetraceCount == 0x4B0) *(char *)0 = 0;
    if (sc->doAudio != 0 && sc->curRSPTask != 0) __scYield(sc);
    else {
        flags = (sc->curRSPTask == 0) * 2 | (sc->curRDPTask == 0);
        if (Sched_SelectRunnableTasks(sc, &nextRspTask, &nextRdpTask, flags) != flags) Sched_StartSelectedTasks(sc, nextRspTask, nextRdpTask);
    }
    /* Notify retrace clients with room below the two-message limit before polling Paks. */
    work = sc->clientList;
    while (work != 0) {
        if (work->queue->validCount < 2) osSendMesg(work->queue, sc, 0);
        work = work->next;
    }
    Control_PollControllerPaks();
}
