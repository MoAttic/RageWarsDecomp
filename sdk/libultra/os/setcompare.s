#include "PR/R4300.h"
#include "sys/asm.h"
#include "sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for __osSetCompare. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* __osSetCompare: Write CP0 Compare. */
LEAF(__osSetCompare)
    mtc0    a0, C0_COMPARE
    jr      ra
    nop
END(__osSetCompare)
