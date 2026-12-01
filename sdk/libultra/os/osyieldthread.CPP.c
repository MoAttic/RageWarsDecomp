#include "Common/Lone/os_runnable_thread_queue.h"
#include "Common/os_timer_nodes.h"

/* osyieldthread.CPP */
extern s32 __osProbeTLB(void);

u32 osVirtualToPhysical(void *virtualAddress) {
    if ((s32)virtualAddress < 0 && (u32)virtualAddress <= 0x9FFFFFFFU) {
        return (u32)virtualAddress & 0x1FFFFFFF;
    }
    if ((u32)(virtualAddress + 0x60000000) > 0x1FFFFFFFU) {
        /* The assembly reads the probe address from a0 and returns -1 on a
           miss or invalid entry. This call supplies no explicit argument. */
        return __osProbeTLB();
    }
    return (u32)virtualAddress & 0x1FFFFFFF;
}

s32 __osEnqueueAndYield(s32 *, s32);
extern void *__osRunningThread;

void osYieldThread(void)
{
  u32 savedInterruptMask;
  s32 *runnableQueue;
  s8 *runningThreadBytes;
  int runnableState;
  savedInterruptMask = __osDisableInt();
  ((OSThread *)(runningThreadBytes = (s8 *) __osRunningThread))->state = (runnableState = 2);
  runnableQueue = &__osRunQueue;
  __osEnqueueAndYield(runnableQueue, runnableState);
  __osRestoreInt(savedInterruptMask);
}
