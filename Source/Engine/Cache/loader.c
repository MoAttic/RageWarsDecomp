#include "Texture/cartridge_dma_and_audio_timing_views.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/Cache/list.h"
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#include "Engine/Cache/loader.h"
#include "Engine/Cache/read_messages.h"
#endif
#if defined(VERSION_US_REV1)
#include "Engine/textload.h"
#endif
#if defined(VERSION_US_REV1)
#endif

/* LOADER.CPP */

typedef struct Queue Queue;

/* The worker owns a table of read-request slots (its requests array); all of them start on the available list. */
/**
 * Read request table shape.
 *
 * @behavior Gives the byte stride and the count of the worker's read request slots.
 */
enum {
    READ_REQUEST_STRIDE = 32, /* bytes of one request slot */
    READ_REQUEST_COUNT = 528 /* request slots of the worker */
};

/**
 * Creates and starts the cartridge read worker.
 *
 * @behavior Creates the 512-entry request queue and the completion queue bound to the PI event, empties the
 *    available and pending lists and puts all 528 request slots on the available list. Fills 0x400 stack bytes
 *    with the low byte of count, then creates and starts the worker thread.
 * @param worker Read worker record; MUST stay valid while the thread runs.
 * @param count Thread id, also used as the stack fill byte.
 */
void Cartridge_StartReadWorker(CartridgeReadWorker *worker, s32 count) {
    OSMesgQueue *completionQueue;
    s32 requestIndex;
    s32 requestOffset;

    osCreateMesgQueue(&worker->requestQueueStorage, &worker->requestMessages, 512);
    completionQueue = &worker->completionQueueStorage;
    osCreateMesgQueue(completionQueue, &worker->completionMessage, 1);
    osSetEventMesg(8, completionQueue, 2001);
    List_InitializeIntrusive(&worker->available, 24, 28);
    List_InitializeIntrusive(&worker->pending, 24, 28);
    requestIndex = 0;
    requestOffset = 3688;
    do {
        ((struct CartridgeReadRequest *) ((char *)worker + requestOffset))->active = 0;
        List_AppendIntrusive(&worker->available, (char *)worker + requestOffset);
        requestIndex += 1;
        requestOffset += 32;
    } while (requestIndex < 528);
    XPlus_FillMemory(&worker->stack, count, 0x400);
    osCreateThread(&worker->thread, count, &addrLow_Cartridge_RunReadWorker, worker, &worker->stack[sizeof(((CartridgeReadWorker *)0)->stack) / sizeof(((CartridgeReadWorker *)0)->stack[0])], g_cartridgeReadWorkerPriority);
    osStartThread(&worker->thread);
}

/**
 * Reads a cartridge range into memory and waits until it is done.
 *
 * @behavior Cuts the range into chunks of at most 0x2000 bytes. Each chunk is jammed at the front of the worker
 *    queue and awaited on a private reply queue before the next one. A zero byteCount still queues one empty
 *    chunk.
 * @param cartridgeReadWorker Read worker.
 * @param sourceAddress Device address to read from.
 * @param byteCount Number of bytes.
 * @param extra Memory destination of at least byteCount bytes.
 * @hazard When no request slot is free it returns early, without error, with the rest of the range unread.
 */
void Cartridge_ReadChunksAndWait(struct CartridgeReadWorker *cartridgeReadWorker, u32 sourceAddress, s32 byteCount, void *extra) {
    char queue[24];
    s32 queue_init;
    s32 completed;
    s32 remaining;
    s32 length;
    Chunk *chunk;

    osCreateMesgQueue(queue, (intptr_t) &queue_init, 1);
    remaining = byteCount;
    do {
        chunk = Cartridge_AcquireReadRequest(cartridgeReadWorker);
        length = 0x2000;
        if (chunk == 0) {
            break;
        }
        chunk->source = sourceAddress + (byteCount - remaining);
        chunk->destination = (char *) extra + (byteCount - remaining);
        if ((u32) remaining < 8193U) {
            length = remaining;
        }
        chunk->length = length;
        chunk->queue = queue;
        osJamMesg(&cartridgeReadWorker->requestQueueStorage, chunk, 1);
        osRecvMesg(queue, &completed, 1);
        remaining -= length;
    } while (remaining != 0);
}

/**
 * Queues a cartridge read for the worker without waiting for it.
 *
 * @behavior A direct read jams one request for the whole length at the front of the worker queue. Otherwise the
 *    read is cut into chunks of at most 0x2000 bytes, sent in order, and only the last chunk carries the reply
 *    queue and value. Sends block while the worker queue is full.
 * @param worker Read worker.
 * @param source Device address to read from.
 * @param length Number of bytes.
 * @param destination Memory destination; MUST stay valid until the read completes.
 * @param queue Reply queue given to the last chunk, or 0 for no reply.
 * @param value Reply message given to the last chunk.
 * @param direct Nonzero queues one request instead of chunks.
 * @hazard When no request slot is free the rest is dropped without error, and the reply is never sent.
 */
void Cartridge_SubmitReadChunks(struct CartridgeReadWorker *worker, u32 source, s32 length, void *destination,
    Queue *queue, s32 value, s32 direct) {
    s32 remaining;
    s32 chunk_length;
    Chunk *chunk;

    if (direct != 0) {
        chunk = Cartridge_AcquireReadRequest(worker);
        if (chunk != 0) {
            chunk->source = source;
            chunk->destination = destination;
            chunk->length = length;
            chunk->queue = queue;
            chunk->value = value;
            osJamMesg(&worker->requestQueueStorage, chunk, 1);
        }
    } else {
        remaining = length;
        do {
            chunk = Cartridge_AcquireReadRequest(worker);
            chunk_length = 0x2000;
            if (chunk == 0) {
                break;
            }
            chunk->source = source + (length - remaining);
            chunk->destination = (char *)destination + (length - remaining);
            if ((u32)remaining < 8193U) {
                chunk_length = remaining;
            }
            remaining -= chunk_length;
            chunk->length = chunk_length;
            if (remaining != 0) {
                chunk->queue = 0;
                chunk->value = 0;
            } else {
                chunk->queue = queue;
                chunk->value = value;
            }
            osSendMesg(&worker->requestQueueStorage, (s32)chunk, 1);
        } while ((chunk != 0) && (remaining != 0));
    }
}

#if defined(VERSION_US_REV1)
/**
 * Thread body of the cartridge read worker in the US rev 1 build.
 *
 * @behavior Never returns. It waits on the request queue. The debug timer start message arms a periodic timer that posts the debug tick, and a debug tick runs the debug link commands when the texture preview is enabled. Any other message is a read request: the buffer is written back, read from the device through a PI DMA, awaited on the completion queue and invalidated, acknowledged to its reply queue when one is given, and finally retired.
 * @param cartridgeReadWorker Address of the read worker.
 * @note Thread entry: callers MUST start it through Cartridge_StartReadWorker.
 */
void Cartridge_RunReadWorkerRev1(s32 cartridgeReadWorker) {
    struct OSTimer_s timer;
    struct CartridgeReadRequest *request;
    void *done;

    for (;;) {
        osRecvMesg(&((struct CartridgeReadWorker *)(cartridgeReadWorker))->requestQueueStorage, &request, 1);
        if ((u32)request == CARTRIDGE_START_DEBUG_TIMER) {
            osSetTimer(&timer, 0, 3750000, &((struct CartridgeReadWorker *)(cartridgeReadWorker))->requestQueueStorage, (OSMesg)CARTRIDGE_DEBUG_TICK);
        } else if ((u32)request == CARTRIDGE_DEBUG_TICK) {
            if (TextLoad_IsArtsendTexturePreviewEnabled() != 0) {
                Libultra_RunDebugLinkCommands();
            }
        } else {
            osWritebackDCache(request->buffer, request->size);
            __osPiRawStartDma(0, request->devAddr, request->buffer, request->size);
            osRecvMesg(&((struct CartridgeReadWorker *)(cartridgeReadWorker))->completionQueueStorage, &done, 1);
            osInvalDCache(request->buffer, request->size);
            if (request->replyQueue != 0) {
                osSendMesg(request->replyQueue, request->replyMsg, 1);
            }
            Cartridge_ReleaseReadRequest(cartridgeReadWorker, request);
        }
    }
}
#endif

#if !(defined(VERSION_US_REV1))
/**
 * Thread body of the cartridge read worker.
 *
 * @behavior Never returns. For each request it writes back the buffer, starts a PI DMA from the device address, waits on the completion queue, invalidates the buffer, acknowledges the reply queue when one is given, and retires the request. The US rev 1 routine alone handles timer messages.
 * @param worker Read worker.
 * @note Thread entry: callers MUST start it through Cartridge_StartReadWorker.
 */
void Cartridge_RunReadWorker(CartridgeReadWorker *worker) {
    CartridgeReadRequest *request;
    void *done;

    for (;;) {
        osRecvMesg(&worker->requestQueueStorage, &request, 1);
        osWritebackDCache(request->buffer, request->size);
        __osPiRawStartDma(0, request->devAddr, request->buffer, request->size);
        osRecvMesg(&worker->completionQueueStorage, &done, 1);
        osInvalDCache(request->buffer, request->size);
        if (request->replyQueue != 0) {
            osSendMesg(request->replyQueue, request->replyMsg, 1);
        }
        Cartridge_ReleaseReadRequest(worker, request);
    }
}
#endif

/**
 * Takes a free read request slot from the worker.
 *
 * @behavior With interrupts disabled, it moves the first available request to the front of the pending list and marks it active.
 * @param cartridgeReadWorker Read worker that owns the slots.
 * @return The request, or 0 when every slot is in use.
 * @note The caller MUST send the request to the worker, which returns the slot.
 */
void *Cartridge_AcquireReadRequest(CartridgeReadWorker *cartridgeReadWorker) {
    u32 mask;
    void *head;

    mask = __osDisableInt();
    head = cartridgeReadWorker->available.head;
    if (head != 0) {
        List_RemoveIntrusive(&cartridgeReadWorker->available, head);
        ((CartridgeReadRequest *)head)->active = 1;
        List_PrependIntrusive(&cartridgeReadWorker->pending, head);
    }
    __osRestoreInt(mask);
    return head;
}

/**
 * Returns a finished read request to the available list.
 *
 * @behavior With interrupts disabled, it removes the request from the pending list, marks it inactive and puts it at the front of the available list.
 * @param worker Address of the read worker.
 * @param request Request on the pending list.
 */
void Cartridge_ReleaseReadRequest(s32 worker, CartridgeReadRequest *request) {
    u32 mask;

    mask = __osDisableInt();
    List_RemoveIntrusive(&((CartridgeReadWorker *)worker)->pending, request);
    request->active = 0;
    List_PrependIntrusive(&((CartridgeReadWorker *)worker)->available, request);
    __osRestoreInt(mask);
}
