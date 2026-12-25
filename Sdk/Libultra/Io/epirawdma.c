#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/navigation_graph.h"
#include "Common/particle_lighting.h"
#include <Pr/rcp.h>

/* 802BE040_7.CPP */

/* 802BE040_57.CPP */
/* osEPiRawStartDma, drafted from ultralib src/io/epirawdma.c with the 2.0I EPI_SYNC of PRinternal/piint.h. */
extern OSPiHandle *g_peripheralDomainHandles[2];

/**
 * Starts a cartridge DMA on a parallel interface handle, loading its timings if the domain changed.
 * @param pihandle the device handle
 * @param direction 0 to read the device, 1 to write it
 * @param devAddr offset from the base address of the device
 * @param dramAddr the RDRAM buffer
 * @param size bytes to copy
 * @return 0 once started, -1 for an unknown direction
 */
s32 __osEPiRawStartDma(OSPiHandle *pihandle, s32 direction, u32 devAddr, void *dramAddr, u32 size)
{
    u32 stat;
    u32 domain;
    stat = IO_READ(PI_STATUS_REG);
    while (stat & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY))
        stat = IO_READ(PI_STATUS_REG);
    domain = pihandle->domain;
    if (g_peripheralDomainHandles[domain] != pihandle) {
        OSPiHandle *cHandle = g_peripheralDomainHandles[domain];
        if (domain == 0) {
            if (cHandle->latency != pihandle->latency) IO_WRITE(PI_BSD_DOM1_LAT_REG, pihandle->latency);
            if (cHandle->pageSize != pihandle->pageSize) IO_WRITE(PI_BSD_DOM1_PGS_REG, pihandle->pageSize);
            if (cHandle->relDuration != pihandle->relDuration) IO_WRITE(PI_BSD_DOM1_RLS_REG, pihandle->relDuration);
            if (cHandle->pulse != pihandle->pulse) IO_WRITE(PI_BSD_DOM1_PWD_REG, pihandle->pulse);
        } else {
            if (cHandle->latency != pihandle->latency) IO_WRITE(PI_BSD_DOM2_LAT_REG, pihandle->latency);
            if (cHandle->pageSize != pihandle->pageSize) IO_WRITE(PI_BSD_DOM2_PGS_REG, pihandle->pageSize);
            if (cHandle->relDuration != pihandle->relDuration) IO_WRITE(PI_BSD_DOM2_RLS_REG, pihandle->relDuration);
            if (cHandle->pulse != pihandle->pulse) IO_WRITE(PI_BSD_DOM2_PWD_REG, pihandle->pulse);
        }
        g_peripheralDomainHandles[domain] = pihandle;
    }
    IO_WRITE(PI_DRAM_ADDR_REG, osVirtualToPhysical(dramAddr));
    IO_WRITE(PI_CART_ADDR_REG, (pihandle->baseAddress | devAddr) & 0x1FFFFFFF);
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

