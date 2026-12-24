#include "Ui/XFiles/x_plus.h"
#include "Data/Gfxdata/audio_decodeframe_data.h"
#include "Engine/Cache/decmprsr.h"
#include "Engine/Cache/heap.h"
#include "Engine/Cache/loader.h"
#include "Common/packed_callback_symbols.h"
#include "Engine/Audio/Audiomgr/audiomgr_worker_dma_and_frame.h"
#include "Engine/Audio/AUDIOMGR.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"

/* AUDIOMGR.CPP */

/**
 * Sets up the runtime heap and starts the loaders that sit on it.
 *
 * @behavior Sizes the heap from g_runtimeHeapStart to the end of RAM (0x80400000 with 4 MB) and zero fills it. It creates the g_runtimeHeap arena, starts the resource load worker (priority 3) and the cartridge read worker (priority 4), and initialises the pager and the resource cache.
 */
void Audiomgr_InitHeap(void) {
    u8 *heapStart;
    s32 heapEnd;
    s32 size;

    heapEnd = 0x80400000;
    heapStart = g_runtimeHeapStart;
    if (Defs_GetMemorySize() != 0x400000) {
        heapEnd = Defs_GetMemorySize() | 0x80000000;
    }

    size = heapEnd - (s32)heapStart;
    XPlus_FillMemory(heapStart, 0, size);
    Heap_InitializeArena(&g_runtimeHeap, heapStart, size);
    Cache_StartResourceLoadWorker(&g_resourceCacheWorker, 3);
    Cartridge_StartReadWorker(&g_cartridgeReadWorker, 4);

#if defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
Vhandler_InitializePagerEuroExtended
#elif defined(VERSION_EU_X)
Vhandler_InitializePagerEuroExtended
#else
Vhandler_InitializePagerEuroExtended
#endif
(0, 0);
    Cache_InitializeResourceCache(0, 5);
}


/**
 * Prepares the audio synthesizer and starts the audio worker thread.
 *
 * @behavior Sets the AI output rate and the frame sample count (rounded up to a multiple of 16), initialises the synthesizer, and allocates from config->heap 60 DMA cache buffers, 2 command buffers and 3 audio frame tasks. It creates the completion, event and DMA queues, binds the AI event to message 7, clears the worker stack, starts the thread and sends it message 7.
 * @param config Synthesizer configuration; its heap MUST be set. Receives the DMA callback and output rate.
 * @param priority Thread priority of the audio worker.
 * @param timing Output frequency in Hz, frame time in sixtieths of a second and command buffer length in 8 byte commands.
 */
void Audiomgr_InitializeAudioWorker(ALSynConfig *config, s32 priority, AudioInitializeTiming *timing) {
    u32 i;
    f32 samplesPerFrame;
    g_audioDmaState.initialized = 0;
    config->dmaproc = (void *)&g_audioDmaInitializerEntry;
    config->outputRate = osAiSetFrequency(timing->frequency);
    samplesPerFrame = (f32)timing->frameTime * config->outputRate * (1.0f / 60.0f);
    g_audioSamplesPerFrame = (s32)samplesPerFrame;
    if ((f32)g_audioSamplesPerFrame < samplesPerFrame) g_audioSamplesPerFrame++;
    if (g_audioSamplesPerFrame & 15) g_audioSamplesPerFrame = (g_audioSamplesPerFrame & ~15U) + 16;
    alInit(&g_audioSynthGlobals, config);
    g_audioDmaCacheEntries[0].prev = 0;
    g_audioDmaCacheEntries[0].next = 0;
    for (i = 0; i < 59; i++) {
        alLink(&g_audioDmaCacheEntries[i+1], &g_audioDmaCacheEntries[i]);
        g_audioDmaCacheEntries[i].buffer = alHeapDBAlloc(0, 0, config->heap, 1, 768);
    }
    g_audioDmaCacheEntries[i].buffer = alHeapDBAlloc(0, 0, config->heap, 1, 768);
    for (i = 0; i < 2; i++) g_audioCommandBuffers[i] = alHeapDBAlloc(0, 0, config->heap, 1, timing->samples * 8);
    g_audioCommandBufferSamples = timing->samples;
    for (i = 0; i < 3; i++) {
        g_audioFrameTasks[i] = alHeapDBAlloc(0, 0, config->heap, 1, sizeof(AudioWork));
        g_audioFrameTasks[i]->samples = alHeapDBAlloc(0, 0, config->heap, 1, g_audioSamplesPerFrame * 4);
        g_audioFrameTasks[i]->queue = &g_audioTaskCompletionQueue;
        g_audioFrameTasks[i]->message = g_audioFrameTasks[i];
        g_audioFrameTasks[i]->task.type = 2;
        g_audioFrameTasks[i]->task.boot = rspbootTextStart; g_audioFrameTasks[i]->task.bootSize = (u32)g_graphicsMicrocodeText - (u32)rspbootTextStart;
        g_audioFrameTasks[i]->task.flags = 0;
        g_audioFrameTasks[i]->task.code = g_audioMicrocodeText; g_audioFrameTasks[i]->task.codeSize = sizeof(g_audioMicrocodeText);
        g_audioFrameTasks[i]->task.codeData = g_audioMicrocodeData; g_audioFrameTasks[i]->task.codeDataSize = sizeof(g_audioMicrocodeData);
        g_audioFrameTasks[i]->task.yield = 0; g_audioFrameTasks[i]->task.yieldSize = 0;
        g_audioFrameTasks[i]->task.stack = 0; g_audioFrameTasks[i]->task.stackSize = 0;
        g_audioFrameTasks[i]->task.output = 0; g_audioFrameTasks[i]->task.outputSize = 0;
    }
    osCreateMesgQueue(&g_audioTaskCompletionQueue, g_audioTaskCompletionMessages, 10);
    osCreateMesgQueue(&g_audioWorkerEventQueue, g_audioWorkerEventMessages, 10);
    osCreateMesgQueue(&g_audioDmaCompletionQueue, g_audioDmaCompletionMessages, 60);
    osSetEventMesg(6, &g_audioWorkerEventQueue, 7);
    g_audioCacheCountdownHead = 0;
    g_audioHeap = config->heap;
    XPlus_FillMemory(g_audioWorkerStack, 8, sizeof(g_audioWorkerStack));
    osCreateThread(g_audioWorkerThread, 8, (void (*)(void))&g_audioWorkerEntry, 0, g_audioWorkerStack + sizeof(g_audioWorkerStack), priority);
    osStartThread(g_audioWorkerThread);
    osSendMesg(&g_audioWorkerEventQueue, (OSMesg)7, 0);
}

/* AUDIOMGR_WORKER_DMA_AND_FRAME.CPP */

/**
 * Thread body of the audio worker.
 *
 * @behavior Registers with the system scheduler and loops on g_audioWorkerEventQueue. Message 7, or every 21st message 1, renders frames until the AI reports it is full, then decrements every nonzero cache countdown once. Each pass stores the previous pass's run time in microseconds in g_audioWorkerElapsedTicks.
 * @note The stop flag is never set, so the loop does not end and alClose is never reached.
 */
void Audiomgr_RunAudioWorker(void) {
    u32 stop, argument, frame;
    u64 previous;
    OSScClientWork client;
    union { void *message; u32 words[2]; } event;
    CacheCountdownEntry *entry;
    void *entryObject;
    stop = 0;
    argument = stop;
    frame = stop;
    previous = 0;
    osScAddClient(&g_systemScheduler, &client, &g_audioWorkerEventQueue);
    do {
        g_audioWorkerElapsedTicks = ((osGetTime() - previous) << 6) / 3000ULL;
        osRecvMesg(&g_audioWorkerEventQueue, &event.message, 1);
        previous = osGetTime();
        switch (event.words[0]) {
        case 1:
            frame++;
            if (frame < 21) break;
            frame = 0;
        case 7:
            g_audioWorkerEventCount++;
            while (!(osAiGetStatus() & 0x80000000)) {
                Audiomgr_RenderAudioFrame(g_audioFrameTasks[g_audioTaskFrameIndex % 3], argument);
            }
            entryObject = g_audioCacheCountdownHead;
            for (entry = entryObject; entry; entry = entry->next) {
                if (entry->state) entry->state--;
            }
            break;
        case 4:
            break;
        }
    } while (stop == 0);
    alClose(&g_audioSynthGlobals);
}

/**
 * Hands the synthesizer its sample DMA state and window callback.
 *
 * @behavior On first use it makes the DMA cache entries the free list, empties the used list and sets the initialized flag of g_audioDmaState. Every call writes the state address through the argument.
 * @param dmaStateOutput Receives the address of g_audioDmaState; MUST be non-null.
 * @return Address of the sample DMA window callback entry.
 */
s32 *Audiomgr_InitializeDmaState(s32 **dmaStateOutput) {
    if (g_audioDmaState.initialized == 0) {
        g_audioDmaState.firstFree = (struct Window *)&g_audioDmaCacheEntries;
        g_audioDmaState.firstUsed = 0;
        g_audioDmaState.initialized = 1U;
    }
    *dmaStateOutput = (s32 *)&g_audioDmaState;
    return &g_sound_GetSampleDmaWindowAddressEntry;
}

/**
 * Renders one audio frame and runs its command list on the RSP.
 *
 * @behavior Retires finished sample windows and builds the command list under the sound context lock. If commands were produced it writes back the data cache, sends the task to the scheduler, flips the command buffer, updates the sound context, blocks until the task completes and hands the samples to the audio interface.
 * @param audioTask Audio frame task that receives the command list and sample count.
 * @param workerArgument Not used.
 * @return 1 when a task was run and its samples queued, 0 when the synthesizer produced no commands.
 */
s32 Audiomgr_RenderAudioFrame(AudioFrameTask *audioTask, u32 workerArgument)
{
    s32 completed;
    s32 event;
    s32 value;
    void *item;
    Sound_RetireCompletedSampleWindows(audioTask);
    value = osVirtualToPhysical(audioTask->samples);
    audioTask->frameSamples = (u16)g_audioSamplesPerFrame;
    SoundElement_AcquireContextLock();
    item = alAudioFrame(g_audioCommandBuffers[g_audioCommandBufferIndex], &completed, value, audioTask->frameSamples);
    SoundElement_ReleaseContextLock();
    if (completed != 0)
    {
        audioTask->task.list.t.data_ptr = (u64 *)g_audioCommandBuffers[g_audioCommandBufferIndex];
        audioTask->task.list.t.data_size = ((((s32) item) - ((s32) g_audioCommandBuffers[g_audioCommandBufferIndex])) >> 3) << 3;
        osWritebackDCacheAll();
        Sched_SendSchedulerTask(&g_systemScheduler, (s32)&audioTask->task);
        g_audioCommandBufferIndex ^= 1;
        SoundElement_UpdateContext();
        osRecvMesg(&g_audioTaskCompletionQueue, &event, 1);
        osAiSetNextBuffer(audioTask->samples, audioTask->frameSamples << 2);
        return 1;
    }
    if (completed || audioTask->frameSamples)
    {
        return 0;
    }
    else
    {
        return 0;
    }
}

/* AUDIOMGR_INIT.CPP */

#if defined(VERSION_US)
char s_AudiomgrInitIMsgTText[8] =
    "iMsgT\000\000@";
#endif

#if defined(VERSION_EU_X)
float k_AudiomgrInitConstants[2] = {
    1.0f, 1.0f,
};
#endif

#if defined(VERSION_DE)
float k_AudiomgrInit[2] = {
    0.5f, 127.0f,
};
#endif

#if defined(VERSION_US_REV1)
float g_AudiomgrInit[2] = {
    1.0f, 1.0f,
};
#endif
