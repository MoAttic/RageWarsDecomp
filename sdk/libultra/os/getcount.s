#include "PR/R4300.h"
#include "sys/asm.h"
#include "sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for osGetCount. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* osGetCount: Return CP0 Count. */
LEAF(osGetCount)
    mfc0    v0, C0_COUNT
    jr      ra
    nop
END(osGetCount)
