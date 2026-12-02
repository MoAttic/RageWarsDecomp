#include "Pr/R4300.h"
#include "Sys/asm.h"
#include "Sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for __osSetSR. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* __osSetSR: Write CP0 Status. */
LEAF(__osSetSR)
    mtc0    a0, C0_SR
    nop
    jr      ra
    nop
END(__osSetSR)
