#include "types.h"

#if defined(VERSION_EU)
/* Diagnostic strings and constants from the earlier European engine. */

const struct {
    char sourcePath[48];
    char romCurve[12];
    f32 curveScales[5];
    char pointLimit[28];
    f32 pointScales[2];
    char audio[8];
    char scheduler[12];
    char defragger[12];
    char cache[8];
    char loader[8];
    char decompressor[16];
    char fault[8];
    char mainThread[8];
    char idle[8];
    char assertion[20];
    char message[4];
    char expression[12];
    char location[24];
} g_curveAndThreadDiagnostics = {
    "I_OBC:/Projects/DM/n64/Source/Engine/curve.cpp",
    "pROMCurve",
    { 4.65661287e-10f, 1.0f, 1.0f, 255.0f, 255.0f },
    "Index < MAX_CURVE_POINTS",
    { 16.0f, 255.0f },
    "audio",
    "scheduler",
    "defragger",
    "cache",
    "loader",
    "decompressor",
    "fault",
    "main",
    "idle",
    "\nASSERTION FAILED!\n",
    "%s\n",
    "expr: %s\n",
    "file: %s   line: %d\n\n",
};

const struct {
    f32 angleScales[6];
    char sourcePath[44];
    char firstBuffer[8];
    char secondBuffer[8];
    char count[12];
    char lookupSize[48];
    char lookupTable[16];
    char lookupEntry[20];
} g_engineDefinitionChecks = {
    { 1.0f, 1.0f, 180.0f, 0.0174532924f, 1.0f, 0.5f },
    "C:/Projects/DM/n64/Source/Engine/defs.cpp",
    "buf1",
    "buf2",
    "count > 0",
    "ROMLookupTableSize == sizeof(CROMLookupTable)",
    "ROMLookupTable",
    "pmeROMLookupTable",
};

const struct {
    f32 conversionScales[4];
    char sourcePath[52];
    char eventLowerBound[12];
    char eventUpperBound[24];
    f32 initialScales[3];
    char origin[8];
    char position[8];
    char player[8];
    char weapon[44];
    f32 halfScale;
    char source[8];
    char destination[8];
    char animatedSource[36];
    char animatedDestination[36];
    char hitAnimation[12];
    char nudge[8];
    f32 hitScales[5];
    char hitNode[12];
    f32 units[3];
    char playerOrigin[68];
    char flesh[64];
    char animatedOrigin[32];
    f32 impactScales[3];
    char hitInstance[24];
    f32 reactionScales[17];
    char controllerState[36];
    f32 particleScales[7];
    char particleOrigin[32];
    char playerSource[16];
    char instance[12];
} g_eventChecks = {
    { 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f },
    "TIBLE_TOC:/Projects/DM/n64/Source/Engine/events.cpp",
    "Event >= 0",
    "Event < AI_EVENT_TYPES",
    { 1.0f, 2.5f, 0.349999994f },
    "pOrigin",
    "pvPos",
    "pPlayer",
    "CGameObjectInstance__IsPlayerWeapon(pAnim)",
    0.5f,
    "pSource",
    "pDest",
    "pSource->ah.ih.m_Type == I_ANIMATED",
    "pDest->ah.ih.m_Type == I_ANIMATED",
    "pHitAnim",
    "pvNudge",
    { 10.2399998f, 256.0f, 10.0f, 10.2399998f, 1.0f },
    "ppHitNode",
    { 1.0f, 1.0f, 1.0f },
    "(pOrigin == &pPlayer->ca.ah.ih) || (pOrigin == &pPlayer->wa.ah.ih)",
    "(nMaterial == REGMAT_FLESH) || (nMaterial == REGMAT_ALIENFLESH)",
    "pOrigin->m_Type == I_ANIMATED",
    { 12.0f, 10.2399998f, 1.0f },
    "pHitAnim->ah.ih.m_pI",
    {
        1.0f, 1.0f, 0.5f, 10.2399998f, 256.0f,
        0.666666985f, 0.25f, 75.0f, 11.0f, 11.0f,
        0.666666985f, 0.25f, 0.25f, 75.0f, 11.0f,
        10.2399998f, 10.2399998f,
    },
    "pPlayer->m_ContState.m_pContState",
    {
        10.2399998f, 255.0f, 1.0f, 2.5f, 0.349999994f,
        76.7999954f, 76.7999954f,
    },
    "pOrigin->m_Type == I_PARTICLE",
    "pPlayerSource",
    "pThis->m_pI",
};

const struct {
    u32 recordWord;
    char sourcePath[44];
    char self[8];
    char nodeIndex[48];
    char radius[16];
} g_hotspotChecks = {
    0x40000,
    "C:/Projects/DM/n64/Source/Engine/ghot.cpp",
    "pThis",
    "pThis->m_nNode < CUSet__GetBlockCount(pusNodes)",
    "Radius < 256.0f",
};

/* Debug record between the dynamic light scale and source path. */
const u8 g_dynamicLightRecord[4] = { 0x94, 0x10, 0, 0x0B };
#endif
