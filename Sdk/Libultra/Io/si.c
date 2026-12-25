#include <Pr/rcp.h>

/**
 * Reports whether the serial interface has a DMA or an IO read in progress.
 * @return non zero while SI_STATUS_REG has either busy bit set
 */
int __osSiDeviceBusy(void) {
    return (IO_READ(SI_STATUS_REG) & (SI_STATUS_DMA_BUSY | SI_STATUS_RD_BUSY)) != 0;
}
