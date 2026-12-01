#include "sys/asm.h"
#include "sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for __osGetFpcCsr. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* __osGetFpcCsr: Return FPU control/status register 31. */
LEAF(__osGetFpcCsr)
    cfc1    v0, $31
    jr      ra
    nop
END(__osGetFpcCsr)
