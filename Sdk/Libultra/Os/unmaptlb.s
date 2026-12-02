#include "Pr/R4300.h"
#include "Sys/asm.h"
#include "Sys/regdef.h"

/* Origin: libultra (Nintendo N64 SDK, os/ directory), hand assembly in the original SDK for osUnmapTLB. Assembly because it uses CP0, FPU control or cache/TLB instructions. */
.text
.set noreorder
.set noat

/* osUnmapTLB: Invalidate TLB entry a0 (tlbwi with an unmapped EntryHi). */
LEAF(osUnmapTLB)
    mfc0    t0, C0_ENTRYHI
    mtc0    a0, C0_INX
    lui     t1, 0x8000
    mtc0    t1, C0_ENTRYHI
    mtc0    zero, C0_ENTRYLO0
    mtc0    zero, C0_ENTRYLO1
    nop
    tlbwi
    nop
    nop
    nop
    nop
    mtc0    t0, C0_ENTRYHI
    jr      ra
    nop
END(osUnmapTLB)
