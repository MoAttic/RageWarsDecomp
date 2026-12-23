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
 * Returns the high half of a float.
 * @param value float to read.
 * @return the top 16 bits of the float.
 * @behavior Keeps the sign, exponent and top mantissa bits and drops the low half.
 */
unsigned short Menu_GetFloatHighWord(float value) {
    return ((unsigned short *)&value)[0];
}

#if defined(VERSION_EU)

/**
 * Rebuilds a float from its high half.
 * @param value the top 16 bits of a float.
 * @return the float with a zero low half.
 * @behavior Reverses Menu_GetFloatHighWord up to the lost low bits.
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
 * Rebuilds a float from its high half.
 * @param floatHighBits the top 16 bits of a float.
 * @return the float with a zero low half.
 * @behavior Reverses Menu_GetFloatHighWord up to the lost low bits.
 */
float Menu_ExpandFloatHighWord(int floatHighBits) {
    int tmp = floatHighBits << 16;
    return *(float *)&tmp;
}
#endif
