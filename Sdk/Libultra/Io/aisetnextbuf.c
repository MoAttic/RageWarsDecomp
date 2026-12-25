#include "Common/runtime_declarations.h"
#include "../../Include/libgultra.h"
#include <Pr/rcp.h>

/* aisetnextbuf.c */

/**
 * Queues an audio buffer for the next audio interface DMA.
 * @param bufPtr the samples to play
 * @param size the buffer length in bytes
 * @return 0 once queued, -1 if the interface is busy
 * @note A buffer that follows one ending on an 8 KiB boundary is queued from 0x2000 bytes earlier.
 */
s32 osAiSetNextBuffer(void *bufPtr, u32 size) {
    char *bptr = bufPtr;

    if (g_audioDmaBoundaryWorkaroundFlag[0] != 0) {
        bptr -= 0x2000;
    }
    if ((((u32)bufPtr + size) & 0x1FFF) == 0) {
        g_audioDmaBoundaryWorkaroundFlag[0] = 1;
    } else {
        g_audioDmaBoundaryWorkaroundFlag[0] = 0;
    }
    if (__osAiDeviceBusy() != 0) {
        return -1;
    }
    IO_WRITE(AI_DRAM_ADDR_REG, osVirtualToPhysical(bptr));
    IO_WRITE(AI_LEN_REG, size);
    return 0;
}

/* OSAISETNEXTBUFFER_DATA.CPP */
#if defined(VERSION_US_REV1)
unsigned int g_osaisetnextbufferDataConstantWords[8] = {
    0x00000010, 0x00000010, 0x00000020, 0x00000000, 0xC1200000, 0x00000000, 0x00000000, 0x00000000,
};

/* ROM-grounded data: src/ragewars_ai_boundary_flag_us_rev1.c */
#if defined(VERSION_US_REV1)
u8 g_osaisetnextbufferDataTextBytes = 0;
#endif
#endif
