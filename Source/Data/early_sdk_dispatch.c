#include "types.h"
#include "Data/data_address_symbols.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Instruction labels in the earlier SDK switches. */

/* Effect types 1 through 6 in drvrnew.c. */
const u32 *const g_earlyFxTypes[6] = {
    g_earlyFxSmallRoom, g_earlyFxBigRoom,
    g_earlyFxChorus, g_earlyFxFlange,
    g_earlyFxEcho, g_earlyFxCustom,
};

/* Volume, pan and effect amount share the envelope update path. */
const u32 *const g_earlyVoiceUpdates[17] = {
    g_earlyVoiceFree, g_earlyVoiceOther,
    g_earlyVoiceOther, g_earlyVoiceOther,
    g_earlyVoiceOther, g_earlyVoiceOther,
    g_earlyVoiceOther, g_earlyVoiceOther,
    g_earlyVoiceOther, g_earlyVoiceOther,
    g_earlyVoiceOther, g_earlyVoiceUpdate,
    g_earlyVoiceUpdate, g_earlyVoiceAlternateStart,
    g_earlyVoiceStart, g_earlyVoiceStop,
    g_earlyVoiceUpdate,
};

const struct {
    const u32 *parameters[9];
    u8 record[8];
} g_earlyResampler = {
    {
        g_earlyResampleSource, g_earlyResampleIgnore,
        g_earlyResampleIgnore, g_earlyResampleReset,
        g_earlyResampleIgnore, g_earlyResampleIgnore,
        g_earlyResampleRatio, g_earlyResampleUnity,
        g_earlyResampleMotion,
    },
    { 0, 0x94, 0x10, 0, 0x0B, 0, 0, 0 },
};

/* Device manager requests 10 through 16. */
const u32 *const g_earlyDeviceRequests[7] = {
    g_earlyDeviceLoopback, g_earlyDeviceRead,
    g_earlyDeviceWrite, g_earlyDeviceOther,
    g_earlyDeviceOther, g_earlyDeviceExtendedRead,
    g_earlyDeviceExtendedWrite,
};

/* Conversion characters from '%' through 'x' in xprintf.c. */
const u32 *const g_earlyPrintfConversions[84] = {
    g_earlyPrintfPercent, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfFloat, g_earlyPrintfOther,
    g_earlyPrintfFloat, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfUnsigned,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfChar, g_earlyPrintfSigned,
    g_earlyPrintfFloat, g_earlyPrintfFloat,
    g_earlyPrintfFloat, g_earlyPrintfOther,
    g_earlyPrintfSigned, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfCount,
    g_earlyPrintfUnsigned, g_earlyPrintfPointer,
    g_earlyPrintfOther, g_earlyPrintfOther,
    g_earlyPrintfString, g_earlyPrintfOther,
    g_earlyPrintfUnsigned, g_earlyPrintfOther,
    g_earlyPrintfOther, g_earlyPrintfUnsigned,
};
#endif
