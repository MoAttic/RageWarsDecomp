#include "Common/cache_allocateresource.h"
#include "Ui/XFiles/x_plus.h"
#include <Pr/rcp.h>

extern OSPiHandle *g_peripheralDomainHandles[];

/**
 * Writes one word to a device through its handle, loading its timings if the domain changed.
 * @param handle the device handle
 * @param deviceOffset offset from the base address of the device
 * @param wordValue the word to write
 * @return 0
 */
s32 osEPiRawWriteIo(OSPiHandle *handle, u32 deviceOffset, u32 wordValue) {
    OSPiHandle *previous;
    s32 index;

    while (IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    index = handle->domain;
    previous = g_peripheralDomainHandles[index];
    if (previous != handle) {
        if (index == 0) {
            if (previous->latency != handle->latency) {
                IO_WRITE(PI_BSD_DOM1_LAT_REG, handle->latency);
            }
            if (previous->pageSize != handle->pageSize) {
                IO_WRITE(PI_BSD_DOM1_PGS_REG, handle->pageSize);
            }
            if (previous->relDuration != handle->relDuration) {
                IO_WRITE(PI_BSD_DOM1_RLS_REG, handle->relDuration);
            }
            if (previous->pulse != handle->pulse) {
                IO_WRITE(PI_BSD_DOM1_PWD_REG, handle->pulse);
            }
        } else {
            if (previous->latency != handle->latency) {
                IO_WRITE(PI_BSD_DOM2_LAT_REG, handle->latency);
            }
            if (previous->pageSize != handle->pageSize) {
                IO_WRITE(PI_BSD_DOM2_PGS_REG, handle->pageSize);
            }
            if (previous->relDuration != handle->relDuration) {
                IO_WRITE(PI_BSD_DOM2_RLS_REG, handle->relDuration);
            }
            if (previous->pulse != handle->pulse) {
                IO_WRITE(PI_BSD_DOM2_PWD_REG, handle->pulse);
            }
        }
        g_peripheralDomainHandles[index] = handle;
    }
    *(volatile u32 *)(handle->baseAddress | deviceOffset | 0xA0000000) = wordValue;
    return 0;
}

/**
 * Builds the parallel interface handle of the disk drive and programs its domain timings.
 * @return the disk handle, linked into the handle list
 */
OSPiHandle *osLeoDiskInit(void) {
    OSPiHandle *state;
    struct OSPiHandle_s *handle;
    u32 lock;
    OSPiHandle *previous;
    OSPiHandle **slot;

    state = &g_diskPeripheralHandle;
    state->type = 2;
    state->baseAddress = 0xA5000000;
    state->latency = 3;
    state->pulse = 6;
    state->pageSize = 6;
    state->relDuration = 2;
    state->domain = 1;
    IO_WRITE(PI_BSD_DOM2_LAT_REG, 3);
    IO_WRITE(PI_BSD_DOM2_PWD_REG, 6);
    IO_WRITE(PI_BSD_DOM2_PGS_REG, 6);
    IO_WRITE(PI_BSD_DOM2_RLS_REG, 2);
    state->speed = 0;
    handle = (void *)state;
    XPlus_FillMemory(&handle->transferInfo, 0, sizeof(handle->transferInfo));
    lock = __osDisableInt();
    slot = &g_peripheralHandleList;
    previous = *slot;
    *slot = state;
    g_currentDiskPeripheralHandle = state;
    state->next = previous;
    __osRestoreInt(lock);
    return state;
}

