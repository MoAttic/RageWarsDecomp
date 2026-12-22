#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU)
/* The names begin with DLUS and ARTe in the preceding audio sections. */
const struct {
    char lastLetter;
    u8 record[7];
} g_earlySequenceSymbolEnd = { 'T', { 4, 0, 0, 0, 0x96, 0x66, 0 } };

const struct {
    char suffix[2];
    u8 record[2];
} g_earlyEnvelopeSymbolEnd = { "qu", { 4, 0x2E } };

const u8 g_earlyEpiReadRecord[4] = { 4, 0, 0, 0 };
#endif

const struct {
    char pathTerminator;
    u8 record[11];
} g_earlySaveTail = { 0, { 0, 0, 0x94, 0x10, 0, 0x0B, 0, 0, 0, 0, 0 } };

/* The rest of the bit length table lies in the adjacent asset. */
const u8 g_earlyBitLengthTimesFour[4] = { 0, 4, 8, 8 };

/* The upper two masks in the navigation table look like a float and
 * a vector address in isolation. They complete the run of 32 bits. */
const struct {
    f32 firstScales[6];
    char symbol[8];
    f32 secondScales[6];
    u32 record[3];
    u32 reserved;
    u32 pageMasks[7];
    u32 segmentBase;
    u32 recordTail[2];
    struct {
        u32 mask;
        u32 value;
    } flags[32];
    u32 terminator[2];
    u32 extraEntry[2];
    u32 extraTerminator[2];
    u8 nextRecord[8];
    u32 movementLookup[8];
    f32 movementTuning[7];
} g_earlyNavigationFlags = {
    { 30.0f, 0.0f, 7.5f, 0.0f, 30.0f, 0.0f },
    "CT_SPECI",
    { 30.0f, 0.0f, 7.5f, 0.0f, 30.0f, 0.0f },
    { 0x94, 0x0F000A00, 0 },
    0,
    { 0, 0x6000, 0x1E000, 0x7E000, 0x1FE000, 0x7FE000, 0x1FFE000 },
    1U << 31,
    { 0x9410, 0xB0000 },
    {
        { 1U << 0, 1701 }, { 1U << 1, 1702 },
        { 1U << 2, 1703 }, { 1U << 3, 1704 },
        { 1U << 4, 1705 }, { 1U << 5, 1706 },
        { 1U << 6, 2200 }, { 1U << 7, 2200 },
        { 1U << 8, 2200 }, { 1U << 9, 2200 },
        { 1U << 10, 2200 }, { 1U << 11, 2200 },
        { 1U << 12, 2200 }, { 1U << 13, 2200 },
        { 1U << 14, 2200 }, { 1U << 15, 2200 },
        { 1U << 16, 2200 }, { 1U << 17, 2200 },
        { 1U << 18, 2200 }, { 1U << 19, 2200 },
        { 1U << 20, 2200 }, { 1U << 21, 2200 },
        { 1U << 22, 2200 }, { 1U << 23, 2200 },
        { 1U << 24, 2200 }, { 1U << 25, 2200 },
        { 1U << 26, 2200 }, { 1U << 27, 2200 },
        { 1U << 28, 2200 }, { 1U << 29, 2200 },
        { 1U << 30, 2200 }, { 1U << 31, 2200 },
    },
    { 0, 0 },
    { 1, 2200 },
    { 0, 0 },
    { 0xB4, 0x0F, 0, 0, 0x94, 0x10, 0, 0x0B },
    { 1U << 16, 5U << 16, 4U << 16, 12U << 16, 8U << 16, 10U << 16, 2U << 16, 3U << 16 },
    { 30.0f, 48.0f, 130.0f, 0.25f, 0.09f, 0.05f, 0.5f },
};

const struct {
    u32 lookup[8];
    f32 tuning[7];
    char symbol[4];
} g_earlyMovementLookup = {
    { 1U << 16, 5U << 16, 4U << 16, 12U << 16, 8U << 16, 10U << 16, 2U << 16, 3U << 16 },
    { 30.0f, 48.0f, 130.0f, 0.25f, 0.09f, 0.05f, 0.5f },
    "CKUP",
};
#endif
