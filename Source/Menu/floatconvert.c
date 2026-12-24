#include "Menu/floatconvert.h"
#if ((defined(VERSION_EU)))
#include "types.h"
#endif

/* A float and its IEEE-754 bit pattern. */
typedef union FloatBits {
    float value;
    unsigned int bits;
    /* The two halves in memory order: on the big-endian target halves[0] is the high half. */
    unsigned short halves[2];
} FloatBits;

/* Returns the high half of the float's bit pattern: the sign, exponent and top mantissa bits. */
/**
 * Packs a float into 16 bits by keeping the upper half of its bit pattern.
 * @param value Float to pack.
 * @return Sign, exponent and top 7 mantissa bits of value.
 * @behavior Reads only; the low 16 mantissa bits are dropped.
 */
unsigned short Menu_GetFloatHighWord(float value) {
    return ((unsigned short *)&value)[0];
}

#if defined(VERSION_EU)

/**
 * Unpacks a float stored as the upper half of its bit pattern.
 * @param value Packed value; only the low 16 bits matter.
 * @return The float whose upper half is value and whose lower half is zero.
 * @behavior Has no side effects.
 */
f32 Menu_ExpandFloatHighWord(s32 value) {
    u32 bits = value << 16;
    return *(f32 *)&bits;
}
/* Stale code words (j, move, jr ra, nop); no instruction reads it. */
unsigned int g_floatConvertStaleCode[4] = {
    0x080AA151, 0x02602821, 0x03E00008, 0x00000000,
};
#endif

#if !(defined(VERSION_EU))
/**
 * Unpacks a float stored as the upper half of its bit pattern.
 * @param floatHighBits Packed value; only the low 16 bits matter.
 * @return The float whose upper half is floatHighBits and whose lower half is zero.
 * @behavior Has no side effects.
 */
float Menu_ExpandFloatHighWord(int floatHighBits) {
    int tmp = floatHighBits << 16;
    return *(float *)&tmp;
}
#endif
