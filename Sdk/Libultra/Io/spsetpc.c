#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/navigation_graph.h"
#include "Common/particle_lighting.h"
#include <Pr/rcp.h>

/**
 * Sets the signal processor program counter while the processor is halted.
 * @param pc the instruction memory address to run from
 * @return 0 once written, -1 if the processor is running
 */
s32 __osSpSetPc(u32 pc) {
    u32 status = IO_READ(SP_STATUS_REG);

    if (!(status & SP_STATUS_HALT)) {
        return -1;
    }
    IO_WRITE(SP_PC_REG, pc);
    return 0;
}

