#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Debug symbols survive between data records. R_CE precedes LL21,
 * and VER5 follows E_CO in the neighboring segment. */
const char g_earlyCellSuffix[4] = "LL21";

const struct {
    char end[4];
    u32 tag;
} g_earlyItemEndMarker = { "eos", 0x94 };

const struct {
    char symbol[4];
    s32 sentinel;
    u8 record[12];
} g_earlyAlertRecord = {
    "ALER", -1,
    { 0x75, 0xD5, 0, 0, 0, 0x94, 0x10, 0, 0x0B, 0, 0, 0 },
};

const struct {
    char end[8];
    f32 scales[2];
#if defined(VERSION_EU)
    u16 length;
    char name[6];
#endif
} g_earlyAnimationScales = {
    ".eos", { 0.3f, 3.0f },
#if defined(VERSION_EU)
    28, "AI_ANI",
#endif
};

#if defined(VERSION_EU)
const struct {
    char name[13];
    u8 length;
    u8 zeroBytes[2];
} g_earlyGroupName = { "AI_ANIM_GROU", 56, { 0, 0 } };
#endif

const struct {
    u32 zeroWords[10];
    char end[4];
    u32 tag;
} g_earlyGroupEnd = { { 0 }, "eos", 0x94 };

const struct {
    u32 zeroWords[2];
    char name[4];
} g_earlyAirName = { { 0, 0 }, "ANIM" };

#if defined(VERSION_EU)
const char g_earlyAirSuffix[4] = "_AIR";
#endif

const struct {
    f32 angle;
    char name[4];
} g_earlyCoverRecord = { 90.0f, "E_CO" };

const struct {
    u32 header[3];
    char symbol[8];
    f32 angles[3];
    u32 flag;
} g_earlyAngleLimits = {
    { 0, 0x40000, 26 }, "AI_A",
    { 3.14159274f, 0.0f, -3.14159274f }, 1,
};

const struct {
    char end[4];
    u32 tag;
} g_earlyAirEndMarker = { "eos", 0x94 };
#endif
