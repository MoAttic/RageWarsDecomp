#include "types.h"
#include "Engine/Cache/decmprsr.h"
#include "Common/lldivresult.h"

extern s32 g_resourceLoadPriorityBoost;

void __scYield(void *scheduler) {
    OSScTask *currentRspTask;
    currentRspTask = ((OSSched *)scheduler)->curRSPTask;
    if (currentRspTask->list.t.type == 1) {
        currentRspTask->state = (s32) (currentRspTask->state | 0x10);
        osSpTaskYield();
    }
}

void Sched_HandleTaskCommands(void *scheduler) {
    OSScTask *node = 0;
    s32 value1 = 0;
    s32 value2 = 0;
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
    if (((s32 (*)(void *, s32 *, s32 *, s32))Sched_SelectRunnableTasks)(scheduler, &value1, &value2, flags) != flags) {
        ((void (*)(void *, s32, s32))Sched_StartSelectedTasks)(scheduler, value1, value2);
    }
}

int Sched_GetInterruptQueueAddress(int scheduler) {
    return scheduler + 0x40;
}
