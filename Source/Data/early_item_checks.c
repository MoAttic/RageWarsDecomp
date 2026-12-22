#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier item menu diagnostics and surviving pickup name fragments. */

const struct {
    f32 scales[2];
    char symbol[4];
    char source[40];
    char menuCheck[16];
    char playerCheck[16];
    char usedSlots[48];
    char direction[40];
    char menu[8];
    char player[8];
    char camera[8];
} g_earlyItemMenuChecks = {
    { 6.14400005f, 1.0f },
    "LAYE",
    "C:/Projects/DM/n64/Source/itemmenu.cpp",
    "pThis != NULL",
    "pPlayer != NULL",
    "CItemMenu__CheckForUsedItemSlots(pThis) == TRUE",
    "Direction == CITEMMENU_DIRECTION_PREV",
    "pThis",
    "pPlayer",
    "pCamera",
};

const char g_earlyObjectTag[12] = " AI_OBJEEX";
const char g_earlyPickupTag[16] = "CIAL_PICKUP_EX";

#if defined(VERSION_EU)
const struct {
    char path[15];
    char symbol[6];
    u8 record[7];
} g_earlyPiReadPath = {
    "io/pirawread.c",
    "EY4equ",
    { 0xA4, 0x0F, 0, 0, 0x94, 0x10, 0 },
};

const struct {
    char path[15];
    char symbol[13];
} g_earlySpDmaPath = {
    "io/sprawdma.c",
    " AI_OBJECT_SP",
};
#endif
#endif
