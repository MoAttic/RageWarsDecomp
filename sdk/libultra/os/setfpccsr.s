#include "sys/asm.h"
#include "sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for __osSetFpcCsr. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* __osSetFpcCsr: Write FPU control/status register 31 and return the old value. */
LEAF(__osSetFpcCsr)
    cfc1    v0, $31
    ctc1    a0, $31
    jr      ra
    nop
END(__osSetFpcCsr)
