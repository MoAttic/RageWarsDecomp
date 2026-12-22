#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Older instruction labels. The corresponding code is absent from these
 * images. The US revision preserves both slot patterns beside the same
 * version text and bit length lookup, respectively. */

extern const u32 g_earlyVersionSlot0[];
extern const u32 g_earlyVersionDefault[];
extern const u32 g_earlyVersionSlot8[];
extern const u32 g_earlyVersionSlot10[];
extern const u32 g_earlyVersionSlot11[];
extern const u32 g_earlyVersionSlot40[];
extern const u32 g_earlyVersionSlot41[];
extern const u32 g_earlyVersionSlot42[];
extern const u32 g_earlyVersionSlot43[];
extern const u32 g_earlyVersionSlot44[];
extern const u32 g_earlyVersionSlot45[];
extern const u32 g_earlyVersionSlot46[];
extern const u32 g_earlyVersionSlot47[];

const u32 *const g_earlyVersionDispatch[48] = {
    g_earlyVersionSlot0, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionSlot8,
    g_earlyVersionDefault, g_earlyVersionSlot10, g_earlyVersionSlot11,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionDefault, g_earlyVersionDefault,
    g_earlyVersionDefault, g_earlyVersionSlot40, g_earlyVersionSlot41,
    g_earlyVersionSlot42, g_earlyVersionSlot43, g_earlyVersionSlot44,
    g_earlyVersionSlot45, g_earlyVersionSlot46, g_earlyVersionSlot47,
};

extern const u32 g_earlyBitLengthSlot0[];
extern const u32 g_earlyBitLengthSlot1[];
extern const u32 g_earlyBitLengthSlot2[];
extern const u32 g_earlyBitLengthSlot3[];
extern const u32 g_earlyBitLengthSlot4[];
extern const u32 g_earlyBitLengthSlot5[];
extern const u32 g_earlyBitLengthSlot6[];
extern const u32 g_earlyBitLengthSlot7[];
extern const u32 g_earlyBitLengthSlot8[];

const u32 *const g_earlyBitLengthDispatch[9] = {
    g_earlyBitLengthSlot0, g_earlyBitLengthSlot1, g_earlyBitLengthSlot2,
    g_earlyBitLengthSlot3, g_earlyBitLengthSlot4, g_earlyBitLengthSlot5,
    g_earlyBitLengthSlot6, g_earlyBitLengthSlot7, g_earlyBitLengthSlot8,
};
#endif
