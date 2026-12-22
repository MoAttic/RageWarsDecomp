#include "types.h"

#if defined(VERSION_EU)
/* In the alternate image these slots are part of the asset segment. */
const char g_faultNewline[4] = "\n";
const char g_faultOpenParen[4] = "(";
const char g_faultControlRegisters[3][4] = { "pc", "sp", "ra" };
const char g_faultArgumentRegisters[7][4] = { "a0", "a1", "a2", "a3", "v0", "v1", "sr" };
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const struct {
    char heading[12];
    char bounds[3][8];
} g_faultStackLabels = { "Call stack ", { "(top:", " bot:", " low:" } };

const char g_faultBuildLabel[16] = "TUROK2 BUILD ";

const struct {
    char warp[2][12];
    char player[8];
    char coordinates[8];
    char thread[32];
    char file[8];
    char line[12];
} g_faultPlayerLabels = {
    { "WARP ID   ", "NO WARP ID" }, "PLAYER", " XYZ ",
    "ASSERTION FAILED!! in thread ", "\nFile: ", "  Line: "
};

const struct {
    char condition[8];
    char thread[20];
    char cause[8];
} g_faultThreadLabels = { ") = 0", "Fault in thread ", "cause" };

const char g_faultBadAddress[12] = "badvaddr";

const struct {
    char status[8];
    char prefix[4];
    f32 constants[4];
    char build[16];
    char assertion[20];
    char line[8];
    char resume[20];
    char suppress[16];
    char debug[16];
    char suffix[4];
} g_faultAssertionLabels = {
    "fpcsr", "It$", { 4.0f, 10.2399998f, 10.2399998f, 10.2399998f },
    "TUROK BUILD ", "ASSERTION FAILED!!", "\nLine: ",
    "\n\nZLR - Continue", "\nBLR - Suppress", "\nALR - Debug", "It$"
};
#endif
