#include "types.h"
#include "Engine/Cache/decmprsr.h"
#include "Common/lldivresult.h"
#include "../../Include/Sched/osscremoveclient.H"

extern s32 g_resourceLoadPriorityBoost;

/**
 * Asks the running graphics task to yield the signal processor.
 * @param scheduler the scheduler
 */
void __scYield(void *scheduler) {
    OSScTask *currentRspTask;
    currentRspTask = ((OSSched *)scheduler)->curRSPTask;
    if (currentRspTask->list.t.type == 1) {
        currentRspTask->state = (s32) (currentRspTask->state | 0x10);
        osSpTaskYield();
    }
}

/**
 * Moves submitted tasks onto the scheduler lists and starts whatever can run.
 * @param scheduler the scheduler
 */
void Sched_HandleTaskCommands(void *scheduler) {
    OSScTask *node = 0;
    OSScTask *nextRspTask = 0;
    OSScTask *nextRdpTask = 0;
    s32 flags;

    while (osRecvMesg(&((OSSched *)scheduler)->cmdQ, &node, 0) != -1) {
        if (node->list.t.type == 1 && (node->flags & 0x20) && g_resourceLoadPriorityBoost == 0) {
            g_resourceLoadPriorityBoost = 2;
            osSetThreadPri(&g_resourceCacheWorker, g_resourceLoadBusyPriority);
        }
        __scAppendList(scheduler, node);
    }

    if (((OSSched *)scheduler)->doAudio != 0 &&
        ((OSSched *)scheduler)->curRSPTask != 0) {
        __scYield(scheduler);
        return;
    }

    flags = (((OSSched *)scheduler)->curRSPTask == 0) * 2 |
            (((OSSched *)scheduler)->curRDPTask == 0);
    if (Sched_SelectRunnableTasks(scheduler, &nextRspTask, &nextRdpTask, flags) != flags) {
        Sched_StartSelectedTasks(scheduler, nextRspTask, nextRdpTask);
    }
}

/**
 * Returns the address of the interrupt message queue of a scheduler.
 * @param scheduler the scheduler address
 * @return the queue address
 */
int Sched_GetInterruptQueueAddress(int scheduler) {
    return scheduler + 0x40;
}
