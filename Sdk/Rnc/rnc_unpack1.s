#include "Sys/asm.h"
#include "Sys/regdef.h"

/* Origin: probably Rob Northen Compression (RNC ProPack) unpacker, hand assembly in the original RNC decoder as linked into the game; exact RNC source file name not known. Assembly because it is the entry wrapper around the hand-written decoder and moves arguments into its fixed registers. */
.text
.set noreorder
.set noat

/* Rnc_UnpackMethod1: Entry for RNC method 1: save registers, load s0 to s3 from a0 to a3 and run Rnc_DecodeMethod1. */
LEAF(Rnc_UnpackMethod1)
    addi    sp, sp, -0x28
    sw      s0, 0(sp)
    sw      s1, 0x4(sp)
    sw      s2, 0x8(sp)
    sw      s3, 0xC(sp)
    sw      s4, 0x10(sp)
    sw      s5, 0x14(sp)
    sw      s6, 0x18(sp)
    sw      s7, 0x1C(sp)
    sw      ra, 0x20(sp)
    addu    s0, a0, zero
    addu    s1, a1, zero
    addu    s2, a2, zero
    addu    s3, a3, zero
    jal     Rnc_DecodeMethod1
    nop
    lw      s0, 0(sp)
    lw      s1, 0x4(sp)
    lw      s2, 0x8(sp)
    lw      s3, 0xC(sp)
    lw      s4, 0x10(sp)
    lw      s5, 0x14(sp)
    lw      s6, 0x18(sp)
    lw      s7, 0x1C(sp)
    lw      ra, 0x20(sp)
    addi    sp, sp, 0x28
    jr      ra
    nop
END(Rnc_UnpackMethod1)
