#include <Pr/rcp.h>

/**
 * Reports whether the signal processor DMA or IO is busy.
 * @return non zero while SP_STATUS_REG has a DMA busy, DMA full or IO full bit set
 */
int __osSpDeviceBusy(void) {
    int flag = IO_READ(SP_STATUS_REG) & (SP_STATUS_DMA_BUSY | SP_STATUS_DMA_FULL | SP_STATUS_IO_FULL);
    return flag != 0;
}
