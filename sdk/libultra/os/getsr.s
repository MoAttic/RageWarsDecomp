#include "PR/R4300.h"
#include "sys/asm.h"
#include "sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for __osGetSR. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* __osGetSR: Return CP0 Status. */
LEAF(__osGetSR)
    mfc0    v0, C0_SR
    jr      ra
    nop
END(__osGetSR)
