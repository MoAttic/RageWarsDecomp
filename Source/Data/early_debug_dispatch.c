#include "types.h"
#include "Data/data_address_symbols.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Older instruction labels. The corresponding code is absent from these
 * images. The US revision preserves both slot patterns beside the same
 * version text and bit length lookup, respectively. */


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


const u32 *const g_earlyBitLengthDispatch[9] = {
    g_earlyBitLengthSlot0, g_earlyBitLengthSlot1, g_earlyBitLengthSlot2,
    g_earlyBitLengthSlot3, g_earlyBitLengthSlot4, g_earlyBitLengthSlot5,
    g_earlyBitLengthSlot6, g_earlyBitLengthSlot7, g_earlyBitLengthSlot8,
};
#endif
