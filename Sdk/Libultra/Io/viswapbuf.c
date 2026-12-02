#include "Common/osviscale.h"
#include <Pr/os_internal_reg.h>

extern __OSViContext *__osViNext;

void osViSwapBuffer(void *framebuffer) {
    u32 savedMask;

    savedMask = __osDisableInt();
    __osViNext->framep = framebuffer;
    __osViNext->state |= 0x10;
    __osRestoreInt(savedMask);
}

