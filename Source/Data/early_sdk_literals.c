#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Serial interface diagnostics and printf flag masks from the earlier European builds. */

const struct {
    f32 scales[3];
    char keyFragment[8];
    char readPath[16];
    u32 recordWord;
    char objectFragment[12];
    char writePath[16];
} g_earlySerialIo = {
    { 30.0f, 0.0f, 2.14748365e+09f },
    "_KEYEX",
    "io/sirawread.c",
    0x2041,
    "I_OBJECTEX",
    "io/sirawwrite.c",
};

const struct {
    char flagCharacters[8];
    u32 masks[6];
    char lengthModifiers[4];
    u32 padding;
} g_earlyPrintfFlags = {
    " +-#0",
    { 1, 2, 4, 8, 0x10, 0 },
    "hlL",
    0,
};

const struct {
    f32 matrixScales[17];
    u8 record[7];
    char symbol[5];
    f32 signedScales[6];
#if defined(VERSION_EU)
    u8 trailingRecord[8];
#endif
} g_earlyMatrixScales = {
    {
        0.0f, 0.0f, 1.75f, 0.0f, 0.0f, 0.0f, 1.75f, 0.0f,
        -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 65536.0f, 1.0f,
        65536.0f, 1.0f / 65536.0f,
    },
    { 0x0B, 0, 0, 0, 0, 0, 0x1D },
    "AI_OB",
    { 1.0f, 2.0f, -2.0f, 1.0f, 2.0f, -2.0f },
#if defined(VERSION_EU)
    { 4, 0, 0, 0, 0x96, 0x66, 0, 0 },
#endif
};

/* Only the first four entries of each 256 byte bit length table are in
 * these sections. Each embedded asset starts at the entry for 4. */
const struct {
    f32 scales[14];
    char symbol[8];
    u8 bitLengths[4];
} g_earlyConversionScales = {
    {
        4.0f, 1.0f, 0.00306796166f, 0.0122718466f, 6.28318548f,
        1.0f / 32768.0f, 23170.4746f, 0.5f, 32767.0f, -32768.0f,
        0.5f, 32767.0f, 0.5f, -32768.0f,
    },
    "ECIAL_PI",
    { 0, 1, 2, 2 },
};

const u8 g_secondBitLengthPrefix[4] = { 0, 1, 2, 2 };
const u8 g_thirdBitLengthPrefix[4] = { 0, 1, 2, 2 };
const u8 g_fourthBitLengthPrefix[4] = { 0, 1, 2, 2 };
#endif
