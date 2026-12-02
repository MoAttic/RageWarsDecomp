#include "Common/texture.h"

extern void *__osViNext;

void osViBlack(u8 blackEnabled) {
    u32 savedInterruptMask;
    u16 *ptr;
    u16 v;

    savedInterruptMask = __osDisableInt();
    if (blackEnabled & 0xFF) {
        ptr = (u16 *)__osViNext;
        v = *ptr | 0x20;
    } else {
        ptr = (u16 *)__osViNext;
        v = *ptr & 0xFFDF;
    }
    *ptr = v;
    __osRestoreInt(savedInterruptMask);
}

