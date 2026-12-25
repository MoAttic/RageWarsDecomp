#include "Common/runtime_declarations.h"
#include <Pr/rcp.h>

/**
 * Starts a cartridge DMA once the parallel interface is idle.
 * @param direction 0 to read the cartridge, 1 to write it
 * @param devAddr offset into the cartridge
 * @param dramAddr the RDRAM buffer
 * @param size bytes to copy
 * @return 0 once started, -1 for an unknown direction
 */
s32 __osPiRawStartDma(s32 direction, u32 devAddr, void *dramAddr, u32 size)
{
    register u32 stat;

    stat = IO_READ(PI_STATUS_REG);
    while (stat & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY))
        stat = IO_READ(PI_STATUS_REG);

    IO_WRITE(PI_DRAM_ADDR_REG, osVirtualToPhysical(dramAddr));
    IO_WRITE(PI_CART_ADDR_REG, (g_cartridgeRomBaseAddress | devAddr) & 0x1FFFFFFF);

    switch (direction) {
        case 0:
            IO_WRITE(PI_WR_LEN_REG, size - 1);
            break;
        case 1:
            IO_WRITE(PI_RD_LEN_REG, size - 1);
            break;
        default:
            return -1;
    }
    return 0;
}
