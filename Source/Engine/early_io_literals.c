#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier image retains fragments of debug names between SDK constants. */
const struct {
    f32 offsets[3];
    char symbol[4];
    f32 scales[4];
} g_earlyIoScales = {
    { 0.0f, 0.5f, 0.5f },
    "ICKU",
    { 30.0f, 0.0f, 0.5f, 2147483648.0f },
};

const struct {
    char symbol[8];
    char path[16];
} g_earlyEpiReadText = {
    "UP_KEX",
    "io/epirawread.c",
};

#if defined(VERSION_EU_X)
const char g_earlyAiObjectPrefix[8] = "AI_OBJEC";
#endif

/* The middle of PICKUP_KEY5e belongs to the intervening asset in EU X. */
const char g_earlyKeyPrefix[4] = "PICK";
#if defined(VERSION_EU)
const char g_earlyKeyMiddle[4] = "UP_K";
#endif
const char g_earlyKeySuffix[4] = "EY5e";

#if defined(VERSION_EU)
const char g_earlySpecialFragment[4] = "T_SP";
const char g_earlyCellFragment[4] = "R_CE";
#endif
#endif
