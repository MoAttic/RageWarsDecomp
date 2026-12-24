#include "../../Include/thread_queue.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/navigation_graph.h"
#include "Common/particle_lighting.h"
#include <Pr/os_internal_reg.h>
#include "../../Include/Libultra.h"

/* osSetThreadPri, drafted from ultralib src/os/setthreadpri.c (2.0I-L, non-debug). */



extern OSThread *__osRunningThread;

extern void __osEnqueueAndYield(OSThread **queue);

void osSetThreadPri(OSThread *t, s32 pri)
{
    register u32 saveMask;
    OSThread **runQueue;

    saveMask = __osDisableInt();

    if (t == 0) {
        t = __osRunningThread;
    }

    if (t->priority != pri) {
        t->priority = pri;

        if (t != __osRunningThread && t->state != 1) {
            __osDequeueThread(t->queue, t);
            __osEnqueueThread(t->queue, t);
        }

        runQueue = (OSThread **)&__osRunQueue;
        if (__osRunningThread->priority < (*runQueue)->priority) {
            __osRunningThread->state = 2;
            __osEnqueueAndYield(runQueue);
        }
    }

    __osRestoreInt(saveMask);
}

