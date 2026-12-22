#include "types.h"

#if defined(VERSION_EU)
/* The lookup table diagnostic is split across several sections of the earlier European build. */

const struct {
    char lookupDataEnd[4];
    u32 recordWords[3];
    char sourcePath[48];
    char romLight[12];
} g_lightChecks = {
    "Data",
    { 0x966600, 0x400, 0 },
    " AI_C:/Projects/DM/n64/Source/Engine/dlight.cpp",
    "pROMLight",
};

const struct {
    u32 prefix;
    char sourcePath[48];
    char self[8];
    char light[8];
    f32 unit;
    char romDynamicLight[20];
    char activeLink[60];
    char accumulatedDirection[12];
    char accumulatedAlpha[12];
    char romLight[12];
} g_dynamicLightChecks = {
    0,
    "C:/Projects/DM/n64/Source/Engine/gdynlight.cpp",
    "pThis",
    "pLight",
    1.0f,
    "pROMDynamicLight",
    "CList__EntryInList(&pThis->m_ActiveList, (void *)pLight)",
    "pvAccumDir",
    "pAccumAlpha",
    "pROMLight",
};

/* Middle of pmeROMLookupTable->pData. */
const char g_lightLookupFragment[4] = "OMLo";
const f32 g_dynamicLightScales[3] = { 1.0f, 2.5f, 0.35f };

/* Preserve the two words before the next debug record. */
const u8 g_dynamicLightRecordPrefix[8] = {
    0x41, 0x23, 0xD7, 0x0A, 0xA4, 0x06, 0, 0,
};
#endif
