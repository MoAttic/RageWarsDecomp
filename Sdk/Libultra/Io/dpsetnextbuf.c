
/* Points the RDP command DMA at a new display-list buffer, returning -1 if the RDP is busy, otherwise clearing the XBUS flag, waiting for it to drop and writing the physical start and end addresses (libultra osDpSetNextBuffer). */
#include "../../Include/libgultra.h"

/* Uncached RDP DMA registers; every access retains the shared volatile word type. */
#define RDP_DMA_START_REG 0xA4100000U
#define RDP_DMA_END_REG 0xA4100004U
#define RDP_DMA_STATUS_REG 0xA410000CU



s32 osDpSetNextBuffer(void *bufPtr, u64 size) {
    if (__osDpDeviceBusy()) {
        return -1;
    }
    IO_WRITE(RDP_DMA_STATUS_REG, 1);
    do {
    } while (IO_READ(RDP_DMA_STATUS_REG) & 1);
    IO_WRITE(RDP_DMA_START_REG, osVirtualToPhysical(bufPtr));
    IO_WRITE(RDP_DMA_END_REG, osVirtualToPhysical(bufPtr) + size);
    return 0;
}
