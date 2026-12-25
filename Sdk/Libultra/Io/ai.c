#include "../../Include/libgultra.h"
#include <Pr/rcp.h>

/**
 * Reports whether the audio interface DMA queue is full.
 * @return 1 if AI_STATUS_REG has its FIFO full bit set, else 0
 */
s32 __osAiDeviceBusy(void) {
    return (s32)IO_READ(AI_STATUS_REG) >> 31 != 0;
}
