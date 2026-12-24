#ifndef ENGINE_AUDIO_AUDIOMGR_H
#define ENGINE_AUDIO_AUDIOMGR_H
#include "Data/Overlays/Debug/constants_addresses.h"
#include "types.h"
#include <Pr/sched.h>
#include "Engine/defs.h"
#include "Common/cartridgereadworker.h"

/**
 * Audio work of one frame, as the frame renderer fills it.
 *
 * @behavior Holds the sample buffer, its sample count and the scheduler task that runs the frame's command list.
 */
struct AudioFrameTask {
    s16 *samples; /* buffer the audio interface plays */
    s16 frameSamples; /* samples rendered into the buffer */
    OSScTask task; /* scheduler task of the frame's audio command list */
};
typedef struct AudioFrameTask AudioFrameTask;


struct AudioFrameTask;
extern s32 * Audiomgr_InitializeDmaState(s32 * * dmaState);

extern s32 Audiomgr_RenderAudioFrame(struct AudioFrameTask *audioTask, u32 workerArgument);
struct CartridgeReadWorker;
extern struct CartridgeReadWorker g_cartridgeReadWorker;
#if defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
extern void Vhandler_InitializePagerEuroExtended(s32, s32);
#endif
extern void Cache_InitializeResourceCache(s32, s32);
extern u32 g_audioTaskCompletionMessages[10], g_audioWorkerEventMessages[10], g_audioDmaCompletionMessages[60];
extern u8 g_audioWorkerThread[], g_audioWorkerStack[10240];
extern u8 g_audioMicrocodeText[4096], g_audioMicrocodeData[2048];
extern char g_audioDmaInitializerEntry, g_audioWorkerEntry;
#endif
