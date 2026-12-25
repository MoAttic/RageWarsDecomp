#include "../../../Include/thread_queue.h"
#include "Common/packed_callback_symbols.h"
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/ctx.h"
#include <Pr/rcp.h>

/* Disk drive buffer manager control register and the bit that resets the manager. */
#define LEO_BM_CTL          0x05000510
#define LEO_BM_CTL_RESET    0x10000000

/* leointerrupt_resume.c */
/**
 * Resets the disk buffer manager after a transfer error and resumes the event.
 * @behavior Toggles the reset bit of LEO_BM_CTL, wakes the PI event queue, clears the PI interrupt and unmasks it.
 */
void __osLeoAbnormalResume(void) {
    __OSTranxInfo *transferInfo;
    u32 status;

    status = IO_READ(PI_STATUS_REG);
    transferInfo = &((OSPiHandle *)g_currentDiskPeripheralHandle)->transferInfo;
    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = IO_READ(PI_STATUS_REG);
    }
    IO_WRITE(LEO_BM_CTL, transferInfo->bmCtlShadow | LEO_BM_CTL_RESET);
    status = IO_READ(PI_STATUS_REG);
    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = IO_READ(PI_STATUS_REG);
    }
    IO_WRITE(LEO_BM_CTL, transferInfo->bmCtlShadow);
    __osLeoResume();
    {
        volatile u32 *statusAddr = (volatile u32 *)PHYS_TO_K1(PI_STATUS_REG);
        s32 mask = 0x100401;
        s32 *flagsAddr = &__OSGlobalIntMask;
        s32 flags = *flagsAddr;

        *statusAddr = PI_CLR_INTR;
        *flagsAddr = flags | mask;
    }
}

/**
 * Delivers the pending PI event message.
 * @behavior Appends the registered message to the PI event queue if it has room and wakes one waiting thread.
 */
void __osLeoResume(void) {
    OSMesgQueue *node;
    s32 validCount;
    s32 capacity;
    s32 position;
    s32 slot;

    node = g_piInterruptManager.cur;
    if (node != 0) {
        validCount = node->validCount;
        capacity = node->msgCount;
        if (validCount < capacity) {
            position = node->first + validCount;
            slot = position % capacity;
            node->msg[slot] = g_piInterruptManager.message;
            node->validCount = node->validCount + 1;
            if (node->mtqueue->next != 0) {
                __osEnqueueThread(&__osRunQueue, __osPopThread(&node->mtqueue));
            }
        }
    }
}
