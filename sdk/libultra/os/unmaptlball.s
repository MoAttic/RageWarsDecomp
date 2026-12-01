#include "PR/R4300.h"
#include "sys/asm.h"
#include "sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for osUnmapTLBAll. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* osUnmapTLBAll: Invalidate all TLB entries 0 to 30 (tlbwi loop). */
LEAF(osUnmapTLBAll)
    mfc0    t0, C0_ENTRYHI
    li      t1, 0x1E
    lui     t2, 0x8000
    mtc0    t2, C0_ENTRYHI
    mtc0    zero, C0_ENTRYLO0
    mtc0    zero, C0_ENTRYLO1
1:
    mtc0    t1, C0_INX
    nop
    tlbwi
    nop
    nop
    addi    t1, t1, -0x1
    bgez    t1, 1b
    nop
    mtc0    t0, C0_ENTRYHI
    jr      ra
    nop
END(osUnmapTLBAll)
