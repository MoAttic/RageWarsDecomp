#include "Pr/R4300.h"
#include "Sys/asm.h"
#include "Sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for osWritebackDCacheAll. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* osWritebackDCacheAll: Write back the whole data cache (index loop). */
LEAF(osWritebackDCacheAll)
    lui     t0, 0x8000
    li      t2, 0x2000
    addu    t1, t0, t2
    addiu   t1, t1, -0x10
1:
    cache   (C_IINV | CACH_PD), 0(t0)
    sltu    AT, t0, t1
    bnez    AT, 1b
    addiu   t0, t0, 0x10
    jr      ra
    nop
END(osWritebackDCacheAll)
