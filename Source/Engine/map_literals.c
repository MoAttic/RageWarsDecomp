#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier map, matrix table and visibility diagnostics. */

const struct {
    u32 recordWord;
    f32 squaredScales[3];
    f32 extents[4];
    f32 scales[4];
    char sourcePath[44];
    char regionCount[44];
    char connectionStart[28];
    char connectionEnd[32];
} g_mapChecks = {
    0x94,
    { 167772.141f, 167772.141f, 167772.141f },
    { 153.599991f, 153.599991f, 153.599991f, 153.599991f },
    { 7.5f, 1.0f, 1.0f, 3.75f },
    "C:/Projects/DM/n64/Source/Engine/map.cpp",
    "cRegion == CUSet__GetBlockCount(pusRegions)",
    "Connections[i]-cVertex >=0",
    "Connections[i]-cVertex < nLoad",
};

const struct {
    f32 scales[37];
    char sourcePath[48];
    char self[8];
    char matrices[12];
    char count[8];
    char evenCount[20];
    char positiveCount[12];
    char maximum[24];
} g_matrixTableChecks = {
    {
        2.14748365e+09f, 255.0f, 255.0f, 40.0f, 40.0f,
        25.0f, 40.0f, 25.0f, 40.0f, 25.0f,
        40.0f, 25.0f, 40.0f, 2.14748365e+09f, 2.14748365e+09f,
        2.14748365e+09f, 255.0f, 15.0f, -15.0f, 40.0f,
        40.0f, 0.400000006f, 15.0f, 0.400000006f, 15.0f,
        0.400000006f, 15.0f, 0.400000006f, 15.0f, 2.14748365e+09f,
        2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f,
        2.14748365e+09f, 2.14748365e+09f,
    },
    "C:/Projects/DM/n64/Source/Engine/mattable.cpp",
    "pThis",
    "Matrices",
    "nTotal",
    "(nTotal & 1) == 0",
    "nTotal > 0",
    "max allocated matrices",
};

const f32 g_matrixTableLimits[22] = {
    -200.0f, 200.0f, 32.0f, 4.0f, 4.0f, 0.1f, 0.1f,
    32000.0f, -32000.0f, 32000.0f, 32000.0f, -32000.0f,
    32000.0f, -32000.0f, 32000.0f, 32000.0f, -32000.0f,
    3.14159274f, 16.0f, 10.24f, 4.0f, 0.0f,
};

const f32 g_matrixTableScales[3] = { 2147483648.0f, 10.24f, 4.0f };

const struct {
    char sourcePath[48];
    char blockCount[16];
    char instanceIndex[24];
} g_visibilityChecks = {
    "C:/Projects/DM/n64/Source/Engine/visdata.cpp",
    "dwBlockCount!=0",
    "instanceNum<dwBitData",
};
#endif
