#include "Common/osviscale.h"
#include <Pr/os_internal_reg.h>

extern __OSViContext *__osViNext;
void osViSetYScale(f32 yScale) {
    u32 savedInterruptMask;
    savedInterruptMask = __osDisableInt();
    (((struct __OSViContext *) ((s8 *) __osViNext))->y.factor) = yScale;
    (((struct __OSViContext *) ((s8 *) __osViNext))->state) = (u16) ((((struct __OSViContext *) ((s8 *) __osViNext))->state) | 4);
    __osRestoreInt(savedInterruptMask);
}
