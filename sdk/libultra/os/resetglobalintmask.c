#include <PR/os_internal_reg.h>

/* 802C0390_6.CPP */

/* 802C04C0.CPP */
void __osResetGlobalIntMask(OSHWIntr interruptMask) {
    u32 savedInterruptMask;
    s32 *p;

    savedInterruptMask = __osDisableInt();
    p = &__OSGlobalIntMask;
    *p &= ~interruptMask | 0x401;
    __osRestoreInt(savedInterruptMask);
}
