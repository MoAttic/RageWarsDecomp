#include "Common/aiprofile.h"
#include "Engine/sched.h"
#include "Engine/Audio/T2SoundElement.h"
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#include "Sched/sky_postscreenmessage.h"
#endif
#if defined(VERSION_US)
#include "Sched/sky_postscreenmessage.h"
#endif
#if defined(VERSION_US)
#include "Sched/sky_postscreenmessage.h"
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#include "Voice/voice.h"
#endif

/* SCHED_SELECTRUNNABLETASKS.CPP */

/**
 * Picks the tasks the RSP and RDP run next.
 *
 * @behavior Hands the RSP to a waiting audio task unless the graphics head is flagged 0x10, and otherwise looks at the head graphics task. A task is skipped while its framebuffer is displayed or pending. A runnable task takes the RSP, the RDP or both by its flags and state and leaves the list when it takes its last processor. It recurses while the processor mask keeps changing.
 * @param scheduler Scheduler holding the audio and graphics task lists.
 * @param rspTaskOut Receives the task for the RSP, left alone when none is chosen.
 * @param rdpTaskOut Receives the task for the RDP, left alone when none is chosen.
 * @param processorMask Free processors, bit 1 for the RSP and bit 0 for the RDP.
 * @return The mask of processors still free after the choice.
 */
s32 Sched_SelectRunnableTasks(OSSched *scheduler, OSScTask **rspTaskOut, OSScTask **rdpTaskOut, s32 processorMask) {
    OSScTask *gfxListHead;
    OSScTask *audioListHead;
    OSScTask *next;
    OSScTask *runnableGraphicsTask;
    s32 initialProcessorMask;
    s32 graphicsTaskFlags;
    s32 state;
    s32 availableProcessors;

    availableProcessors = processorMask;
    gfxListHead = scheduler->gfxListHead;
    audioListHead = scheduler->audioListHead;
    initialProcessorMask = availableProcessors;
    if ((scheduler->doAudio != 0) && (availableProcessors & 2)) {
        if ((gfxListHead == 0) || !(gfxListHead->flags & 0x10)) {
            *rspTaskOut = audioListHead;
            scheduler->doAudio = 0;
            next = scheduler->audioListHead->next;
            availableProcessors &= ~2;
            scheduler->audioListHead = next;
            if (next == 0) {
                scheduler->audioListTail = 0;
            }
        } else {
            *rspTaskOut = gfxListHead;
            availableProcessors &= ~2;
        }
    } else {
        if (gfxListHead == 0) {
            runnableGraphicsTask = 0;
        } else if ((s32)gfxListHead->framebuffer == *(s32 *)&g_displayedFramebufferAndRefreshRate[0]) {
            runnableGraphicsTask = 0;
        } else if (gfxListHead->framebuffer == osViGetCurrentFramebuffer()) {
            runnableGraphicsTask = 0;
        } else if ((s32)gfxListHead->framebuffer == g_schedulerPendingFramebuffer) {
            runnableGraphicsTask = 0;
        } else {
            runnableGraphicsTask = gfxListHead;
        }
        if (runnableGraphicsTask != 0) {
            graphicsTaskFlags = gfxListHead->flags & 7;
            switch (graphicsTaskFlags) {
            case 1:
            case 4:
            case 5:
                break;
            case 3:
                if (gfxListHead->state & 0x20) {
                    if (availableProcessors & 2) {
                        *rspTaskOut = gfxListHead;
                        availableProcessors &= ~2;
                        if (gfxListHead->state & 1) {
                            *rdpTaskOut = gfxListHead;
                            availableProcessors &= ~1;
                        }
                        scheduler->gfxListHead = scheduler->gfxListHead->next;
                        if (scheduler->gfxListHead == 0) {
                            scheduler->gfxListTail = 0;
                        }
                    }
                } else if (availableProcessors == 3) {
                    *rdpTaskOut = gfxListHead;
                    *rspTaskOut = gfxListHead;
                    scheduler->gfxListHead = scheduler->gfxListHead->next;
                    availableProcessors = 0;
                    if (scheduler->gfxListHead == 0) {
                        scheduler->gfxListTail = 0;
                    }
                }
                break;
            case 2:
            case 6:
            case 7:
                state = gfxListHead->state;
                if (state & 2) {
                    if (availableProcessors & 2) {
                        *rspTaskOut = gfxListHead;
                        availableProcessors &= ~2;
                    }
                } else if ((state & 1) && (availableProcessors & 1)) {
                    *rdpTaskOut = gfxListHead;
                    scheduler->gfxListHead = scheduler->gfxListHead->next;
                    availableProcessors &= ~1;
                    if (scheduler->gfxListHead == 0) {
                        scheduler->gfxListTail = 0;
                    }
                }
                break;
            }
        }
    }
    if (availableProcessors != initialProcessorMask) {
        availableProcessors = Sched_SelectRunnableTasks(scheduler, rspTaskOut, rdpTaskOut, availableProcessors);
    }
    return availableProcessors;
}

/**
 * Initialises the scheduler and starts its thread.
 *
 * @behavior Marks the scheduler active, clears its task lists and counters, creates its two eight-slot message queues, binds the retrace and RSP and RDP completion events and the video retrace event to the interrupt queue, then creates and starts the scheduler thread.
 * @param panel Scheduler record being initialised.
 * @param threadStack Stack top of the scheduler thread.
 * @param priority Thread priority.
 * @param unusedVideoMode Video mode, not used.
 * @param style Retrace count the video event waits for.
 */
void Sched_InitializeSchedulerThread(Panel *panel, s32 threadStack, s32 priority, s32 unusedVideoMode, unsigned char style) {
    panel->active = 1;
    panel->curRSPTask = 0;
    panel->curRDPTask = 0;
    panel->clientList = 0;
    panel->frameCount = 0;
    panel->audioListHead = 0;
    panel->gfxListHead = 0;
    panel->audioListTail = 0;
    panel->gfxListTail = 0;
    panel->doAudio = 0;
    panel->mode = 4;
    osCreateMesgQueue(panel->row0, panel->row0Slots, 8);
    osCreateMesgQueue(panel->row1, panel->row1Slots, 8);
    osSetEventMesg(4, panel->row0, 667);
    osSetEventMesg(9, panel->row0, 668);
    osSetEventMesg(14, panel->row0, 669);
    osViSetEvent(panel->row0, 666, style);
    osCreateThread(panel->elements, 7, &g_schedulerThreadEntryAddress, panel, threadStack, priority);
    osStartThread(panel->elements);
}

/* SCHED_GETCOMMANDQUEUE.CPP */
/**
 * Gives the queue clients use to submit scheduler commands.
 *
 * @behavior Returns the address of the command queue inside the scheduler.
 * @param storage Scheduler record.
 * @return The command queue.
 */
void *Sched_GetCommandQueue(void *storage) {
    OSSched *object = storage;
    return &object->cmdQ;
}

/* SCHED.CPP */
/**
 * Starts the chosen RSP and RDP tasks.
 *
 * @behavior Stamps the RDP start time for a new graphics task. Starts the RSP task: an audio task writes back the data cache and stamps the audio start time, and a graphics task stamps its start and, unless it was already started, its first-start time. It clears the task state bits 0x30, loads and runs it, and records it as the current RSP task. A different RDP task gets its output buffer set and is recorded as the current RDP task.
 * @param view Scheduler record.
 * @param current Task for the RSP, or 0.
 * @param next Task for the RDP, or 0.
 */
void Sched_StartSelectedTasks(OSSched *view, OSScTask *current, OSScTask *next) {
    s64 now;

    if (next != 0 && (next->flags & 0x20) && !(next->state & 0x10)) {
        g_schedulerRdpTaskStartTime = osGetTime();
    }
    if (current != 0) {
        if (current->list.t.type == 2) {
            osWritebackDCacheAll();
            g_schedulerAudioTaskStartTime = osGetTime();
        } else if (current->flags & 0x20) {
            now = osGetTime();
            g_schedulerGraphicsTaskStartTime = now;
            if (!(current->state & 0x10)) {
                g_schedulerGraphicsInitialStartTime = now;
                g_schedulerAccumulatedGraphicsRspDuration = 0;
            }
        }
        current->state &= ~0x30;
        osSpTaskLoad((s32 *)&current->list.t.type);
        osSpTaskStartGo((s32 *)&current->list.t.type);
        view->curRSPTask = current;
        if (current == next) {
            view->curRDPTask = next;
        }
    }
    if (next != 0 && next != current) {
        osDpSetNextBuffer((s32)next->list.t.output_buff, *next->list.t.output_buff_size);
        g_schedulerRdpBufferSetFlag = 1;
        g_schedulerRdpBufferSetState = 0;
        view->curRDPTask = next;
    }
}

/* SCHED_SENDSCHEDULERTASK.CPP */

/**
 * Queues a task message for the scheduler.
 *
 * @behavior Sends taskMessage on the command queue, then posts message 6 on the interrupt queue so the scheduler thread handles the command. Both sends block when the queue is full.
 * @param schedulerAddress Address of the scheduler record.
 * @param taskMessage Task message to queue.
 */
void Sched_SendSchedulerTask(s32 schedulerAddress, s32 taskMessage) {
    osSendMesg((char *)&((OSSched *)schedulerAddress)->cmdQ, taskMessage, 1);
    osSendMesg((char *)&((OSSched *)schedulerAddress)->interruptQ, 6, 1);
}

/* sched_runeventloopus.CPP */
#if defined(VERSION_US)

/**
 * Event loop of the scheduler thread in the US build.
 *
 * @behavior Never returns. It waits on the interrupt queue and dispatches each message: 0x29A handles a retrace and updates the screen mode, 0x29B and 0x29C handle RSP and RDP completion, 6 handles queued task commands. Message 0x29D fades out the music, stops all audio and voices, tells every client and starts a 20 frame countdown to a black screen and a halt.
 * @param sc Scheduler record.
 */
void Sched_RunEventLoopUs(OSSched *sc) {
    void *msg;
    OSScClientWork *client;
    for (;;) {
        osRecvMesg(&sc->interruptQ, &msg, 1);
        switch ((s32)msg) {
        case 0x29A:
            if (g_schedulerShutdownPending && --g_schedulerFrameCountdown <= 0) {
                osViBlack(1);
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

/* S_SCHEDACCLAIMNETTEXT.CPP */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU)

unsigned int s_SchedACCLAIMNETText[3] = {
    0x3162FFFF, 0x00031C00, 0x00621825,
};
#endif
#if defined(VERSION_EU_X)
#if defined(VERSION_EU)
char s_SchedACCLAIMNETText[12] =
    ".ACCLAIM.NET";
#endif
#endif
#endif
