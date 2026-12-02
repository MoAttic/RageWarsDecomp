#include "Common/os_timer_interrupt_internals.h"

extern __OSViContext *__osViCurr;

void *osViGetCurrentFramebuffer(void) {
    u32 saveMask = __osDisableInt();
    void *framep = __osViCurr->framep;
    __osRestoreInt(saveMask);
    return framep;
}
