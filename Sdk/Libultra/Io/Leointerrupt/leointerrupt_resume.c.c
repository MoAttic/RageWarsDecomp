#include "../../../Include/thread_queue.h"
#include "Common/Lone/os_runnable_thread_queue.h"
#include "../../../Include/Libultra/Io/leointerrupt_resume.h"

/* leointerrupt_resume.c */
void __osLeoAbnormalResume(void) {
    DiskTransferInfo *diskTransferInfo;
    u32 status;

    status = *(volatile u32 *)0xA4600010;
    diskTransferInfo = (DiskTransferInfo *)(g_currentDiskPeripheralHandle + 0x14);
    while (status & 3) {
        status = *(volatile u32 *)0xA4600010;
    }
    *(volatile u32 *)0xA5000510 = diskTransferInfo->bmControl | 0x10000000;
    status = *(volatile u32 *)0xA4600010;
    while (status & 3) {
        status = *(volatile u32 *)0xA4600010;
    }
    *(volatile u32 *)0xA5000510 = diskTransferInfo->bmControl;
    __osLeoResume();
    {
        volatile u32 *statusAddr = (volatile u32 *)0xA4600010;
        s32 mask = 0x100401;
        s32 *flagsAddr = &__OSGlobalIntMask;
        s32 flags = *flagsAddr;

        *statusAddr = 2;
        *flagsAddr = flags | mask;
    }
}

void __osLeoResume(void) {
    OSMesgQueue *node;
    s32 validCountValue;
    s32 v1;
    s32 v0;
    s32 rem;

    node = g_piInterruptManager.cur;
    if (node != 0) {
        validCountValue = node->validCount;
        v1 = node->msgCount;
        if (validCountValue < v1) {
            v0 = node->first + validCountValue;
            rem = v0 % v1;
            node->msg[rem] = g_piInterruptManager.message;
            node->validCount = node->validCount + 1;
            if (node->mtqueue->next != 0) {
                __osEnqueueThread(&__osRunQueue, __osPopThread(&node->mtqueue));
            }
        }
    }
}
