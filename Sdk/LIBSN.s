#include "Pr/R4300.h"
#include "Sys/asm.h"
#include "Sys/regdef.h"

/* pfs_setwatchpoint.s */
/* Origin: probably SN Systems libsn/libgultra debugger support (header comment says pfs_setwatchpoint.s); same body as libsn/setwatchpoint.s. Assembly because it writes CP0 WatchLo/WatchHi. The version-specific lead-in words below appear to be neighbouring bytes of the original object, not part of the routine. */
.text
.set noreorder
.set noat

/* Pfs_SetWatchpointAddress: Set the CP0 WatchLo watchpoint to a doubleword-aligned address with read/write flags from a1, then touch WatchHi. */
LEAF(Pfs_SetWatchpointAddress)
#if VERSION_DE
    jr      ra
#elif VERSION_US_REV1
    andi    v0, v0, 0xC0
#endif
    sll     a0, a0, 4
    srl     a0, a0, 4
    addi    v0, zero, -0x8
    and     a0, v0, a0
    andi    a1, a1, 0x3
    or      a0, a1, a0
    mtc0    a0, C0_WATCHLO
    nop
    nop
    nop
    nop
    mfc0    zero, C0_WATCHHI
    nop
    nop
    nop
    jr      ra
    nop
END(Pfs_SetWatchpointAddress)
