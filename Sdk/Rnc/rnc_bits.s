#include "Sys/asm.h"
#include "Sys/regdef.h"

/* Origin: probably Rob Northen Compression (RNC ProPack) unpacker, hand assembly in the original RNC decoder as linked into the game; exact RNC source file name not known. Assembly because it shares registers (t6, t7, s3) with the other hand-written RNC routines. */
.text
.set noreorder
.set noat

/* Rnc_ReadBits: Take t1 bits (mask t0) from the bit buffer in t6, refilling when the count in t7 goes negative. */
LEAF(Rnc_ReadBits)
    and     t0, t6, t0
    sub     t7, t7, t1
    bgez    t7, 1f
    nop
    addu    t9, ra, zero
    jal     Rnc_RefillBitBuffer
    nop
    addu    ra, t9, zero
1:
    jr      ra
    srlv    t6, t6, t1
END(Rnc_ReadBits)

/* Rnc_RefillBitBuffer: Refill the 16-bit bit buffer from the input stream at s3. */
LEAF(Rnc_RefillBitBuffer)
    add     t7, t7, t1
    srlv    t6, t6, t7
    addi    s3, s3, 0x4
    lbu     AT, -0x2(s3)
    lbu     v0, -0x1(s3)
    addi    s3, s3, -0x2
    sll     AT, AT, 16
    sll     v0, v0, 24
    or      t6, t6, v0
    or      t6, t6, AT
    sub     t1, t1, t7
    addi    t7, zero, 0x10
    jr      ra
    sub     t7, t7, t1
END(Rnc_RefillBitBuffer)
