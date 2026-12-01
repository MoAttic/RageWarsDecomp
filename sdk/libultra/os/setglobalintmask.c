#include <PR/os_internal_reg.h>



void __osSetGlobalIntMask(OSHWIntr interruptMask) {
    u32 mask;
    s32 *p;

    mask = __osDisableInt();
    p = &__OSGlobalIntMask;
    *p |= interruptMask;
    __osRestoreInt(mask);
}
