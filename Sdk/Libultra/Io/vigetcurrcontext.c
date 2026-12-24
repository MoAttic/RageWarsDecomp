#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include <Pr/os_internal_reg.h>

/** Returns __osViCurr. */
extern __OSViContext *__osViCurr;

__OSViContext *__osViGetCurrentContext(void) {
    return __osViCurr;
}

extern __OSViContext *__osViNext;

void osViSetEvent(OSMesgQueue *messageQueue, OSMesg retraceMessage, u32 retraceInterval) {
    u32 savedInterruptMask;
    __OSViContext *rec;

    savedInterruptMask = __osDisableInt();
    rec = __osViNext;
    rec->msgq = messageQueue;
    rec->msg = retraceMessage;
    rec->retraceCount = retraceInterval;
    __osRestoreInt(savedInterruptMask);
}

