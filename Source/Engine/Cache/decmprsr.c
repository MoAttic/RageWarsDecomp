#include "Common/heap_arena.h"
#include "Texture/cache_recycleloadrequest.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/Cache/decmprsr.h"
#include "Engine/link.h"

/* DECMPRSR.CPP */

/**
 * Creates and starts the resource load worker thread.
 *
 * @behavior Creates the worker's 128-slot request queue, fills its 4096-byte stack with the low byte of the thread id, creates the thread at the idle priority and starts it.
 * @param worker Worker record to start; it MUST stay allocated while the thread runs.
 * @param id Thread id, also used as the stack fill pattern.
 */
void Cache_StartResourceLoadWorker(ResourceLoadWorker *worker, s32 id) {
    osCreateMesgQueue(&worker->requests, worker->messages, 128);
    XPlus_FillMemory(worker->stack, id, 0x1000);
    osCreateThread(worker, id, &addrLow_Cache_RunResourceLoadWorker, worker,
        worker->stack + sizeof(worker->stack), g_resourceLoadIdlePriority);
    osStartThread(worker);
}

/**
 * Runs a resource request on the worker and waits for it.
 *
 * @behavior Gives the request a private reply queue, sets g_resourceLoadPriorityBoost to 2, raises the worker to the busy priority, puts the request at the front of the worker queue, and blocks until the worker replies.
 * @param worker Worker that runs the request.
 * @param message Request to run; its replyQueue field is overwritten.
 * @return Always 1.
 * @hazard The request keeps a pointer to a reply queue on this stack frame after the call returns.
 */
s32 Cache_SubmitResourceLoadAndWait(ResourceLoadWorker *worker, ResourceLoadRequest *message) {
    OSMesgQueue completionQueue;
    s32 replyMessageStorage;
    void *completedRequest;
    s32 busyPriority;

    osCreateMesgQueue(&completionQueue, &replyMessageStorage, 1);
    busyPriority = g_resourceLoadBusyPriority;
    message->replyQueue = &completionQueue;
    g_resourceLoadPriorityBoost = 2;
    osSetThreadPri(worker, busyPriority);
    osJamMesg(&worker->requests, message, 1);
    osRecvMesg(&completionQueue, &completedRequest, 1);
    return 1;
}

/**
 * Queues a resource request without waiting.
 *
 * @behavior Sets the reply queue of the request and sends it to the worker without blocking.
 * @param worker Worker that takes the request.
 * @param request Request to queue.
 * @param replyQueue Queue that receives the request when it completes.
 * @return 1 when the request was queued, 0 when the worker queue is full.
 */
s32 Cache_TrySubmitResourceLoad(ResourceLoadWorker *worker, ResourceRequest *request, void *replyQueue) {
    request->replyQueue = replyQueue;
    return ~osSendMesg(&worker->requests, request, 0) != 0;
}

/**
 * Waits until the resource load worker has drained its request queue.
 *
 * @behavior While requests remain queued it raises the worker to the busy priority, then drops it back to the idle priority.
 * @param resourceLoadWorker Worker to drain.
 * @return No meaningful value. The function ends without a return statement.
 * @note Only the queued count is tested, so a request already taken off the queue is not waited for by this test.
 */
s32 Cache_WaitForResourceLoads(ResourceLoadWorker *resourceLoadWorker) {
    if (resourceLoadWorker->requests.validCount != 0) {
        do {
            osSetThreadPri(resourceLoadWorker, g_resourceLoadBusyPriority);
        } while (resourceLoadWorker->requests.validCount != 0);
    }
    osSetThreadPri(resourceLoadWorker, g_resourceLoadIdlePriority);
}

#if defined(VERSION_US)
/**
 * Thread body of the resource load worker in the US build.
 *
 * @behavior Never returns. It waits for a request, stamps the worker with the frame counter, runs the request's dispatch callback, and posts the request on its reply queue.
 * @param worker Worker that owns the request queue.
 */
void Cache_RunResourceLoadWorkerUs(ResourceLoadWorker *worker)
{
    ResourceRequest *request;

    for (;;) {
        osRecvMesg(&worker->requests, (void **)&request, 1);
        worker->timestamp = g_gameFrameCounter;
        request->dispatch(request->argument, request);
        osSendMesg(request->replyQueue, request, 1);
    }
}
#endif

#if defined(VERSION_EU)
/**
 * Thread body of the resource load worker in the EU build.
 *
 * @behavior Never returns. It waits for a request, stamps the worker with the frame counter, runs the request's dispatch callback, and posts the request on its reply queue.
 * @param worker Worker that owns the request queue.
 */
void Cache_RunResourceLoadWorkerEu(ResourceLoadWorker *worker)
{
    ResourceRequest *request;

    for (;;) {
        osRecvMesg(&worker->requests, (void **)&request, 1);
        worker->timestamp = g_gameFrameCounter;
        request->dispatch(request->argument, request);
        osSendMesg(request->replyQueue, request, 1);
    }
}
#endif

#if defined(VERSION_DE)
/**
 * Thread body of the resource load worker in the DE build.
 *
 * @behavior Never returns. It waits for a request, stamps the worker with the frame counter, runs the request's dispatch callback, and posts the request on its reply queue.
 * @param worker Worker that owns the request queue.
 */
void Cache_RunResourceLoadWorkerDe(ResourceLoadWorker *worker)
{
    ResourceRequest *request;

    for (;;) {
        osRecvMesg(&worker->requests, (void **)&request, 1);
        worker->timestamp = g_gameFrameCounter;
        request->dispatch(request->argument, request);
        osSendMesg(request->replyQueue, request, 1);
    }
}
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Thread body of the resource load worker in the EU X and US rev 1 builds.
 *
 * @behavior Never returns. It waits for a request, stamps the worker with the frame counter, runs the request's dispatch callback, and posts the request on its reply queue.
 * @param worker Worker that owns the request queue.
 */
void Cache_RunResourceLoadWorkerEuX(ResourceLoadWorker *worker)
{
    ResourceRequest *request;

    for (;;) {
        osRecvMesg(&worker->requests, (void **)&request, 1);
        worker->timestamp = g_gameFrameCounter;
        request->dispatch(request->argument, request);
        osSendMesg(request->replyQueue, request, 1);
    }
}
#endif
