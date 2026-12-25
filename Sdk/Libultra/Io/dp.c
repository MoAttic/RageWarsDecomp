#include <Pr/rcp.h>

/* 802B7488_9.CPP */

/**
 * Reports whether the display processor DMA is busy.
 * @return non zero while DPC_STATUS_REG has its DMA busy bit set
 */
int __osDpDeviceBusy(void) {
    int flag = IO_READ(DPC_STATUS_REG) & DPC_STATUS_DMA_BUSY;
    return flag != 0;
}
