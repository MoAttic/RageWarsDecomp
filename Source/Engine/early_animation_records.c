#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Fragments of the embedded build alternate between literal data and
 * symbol records. Version boundaries divide the alert and cover names. */
const struct {
    u32 zeroWords[3];
    s32 sentinel;
    u32 enabled;
    u8 record[12];
} g_earlyPickupRecord = {
    { 0 }, -1, 1, { 0, 0x94, 0x10, 0, 0x0B, 0, 0, 0, 0, 0, 0x2A, 0x41 },
};

/* Follows IMAGEN_HUB_K. */
const char g_earlyHubTerminator[4] = { 0 };

const u32 g_earlyColorPadding = 0;

const struct {
    u32 zeroWords[2];
    u16 tag;
    u16 padding;
    u16 size;
    u16 end;
} g_earlyColorRecord = { { 0 }, 0x9666, 0, 4, 0 };

const struct {
    u32 header[3];
    u32 value;
    u32 zeroWords[2];
#if defined(VERSION_EU_X)
    char name[8];
#endif
} g_earlyAlertSuffix = {
    { 0 }, 20, { 0 },
#if defined(VERSION_EU_X)
    "LERT4equ",
#endif
};

const struct {
    u32 reserved;
    s32 mask;
    f32 scales[3];
    u32 count;
    u32 flags[5];
    u32 tag;
    u32 size;
    u32 zeroWords[5];
    s32 sentinel;
} g_earlyAnimationParameters = {
    0, -2054, { 0.02f, 0.02f, 0.1f }, 18,
    { 0, 0, 1, 0, 0 }, 0x9666, 4, { 0 }, -1,
};

/* Immediately precedes the <unallocated> diagnostic. */
const u32 g_earlyUnallocatedFlag = 0x400;

const struct {
#if defined(VERSION_EU_X)
    f32 step;
#endif
    f32 base;
    s32 sentinel;
    char name[8];
    u32 zeroWords[2];
} g_earlyCoverSuffix = {
#if defined(VERSION_EU_X)
    0.125f,
#endif
    0.0f, -1, "D_TA", { 0 },
};

const struct {
    char name[8];
    u32 flags[5];
} g_earlyAnimationFlags = { "_ANI", { 0, 0, 1, 0, 1 } };

/* Second word of the preceding G_ENDDL command. */
const u32 g_earlyDisplayListEndWord = 0;
#endif
