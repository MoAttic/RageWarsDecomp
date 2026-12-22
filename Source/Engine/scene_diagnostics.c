#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier European scene diagnostics and constants. */

const struct {
    f32 frameInterval;
    char sourcePath[52];
    char requested[36];
    f32 scales[5];
    char playing[20];
    f32 distance;
    char overlayCount[52];
    char stringLength[44];
} g_cinemaChecks = {
    0.0666666701f,
    "C:/Projects/DM/n64/Source/Engine/Cinema/cinema.cpp",
    "pCinPlayer->RequestedCinema == -1",
    { 0.0666666701f, -0.5f, 1.0f, 47.5f, 1.0f },
    "pCinPlayer->Playing",
    10.2399998f,
    "pCinPlayer->m_nOverlayTextCount < CIN_MAXSTRINGS",
    "x_strlen(apString) < CIN_MAXSTRINGLENGTH",
};

const struct {
    f32 conversionScales[8];
    char sourcePath[48];
    char corner[36];
    char neighbor[20];
    f32 edgeScales[17];
    char self[8];
    char edgeIndex[32];
} g_regionChecks = {
    {
        62914560.0f, 2.14748365e+09f, 62914560.0f, 2.14748365e+09f, 62914560.0f,
        2.14748365e+09f, 62914560.0f, 2.14748365e+09f,
    },
    "C:/Projects/DM/n64/Source/Engine/gregion.cpp",
    "pSource->m_Corners[i] < nCorners",
    "neighbor < nRegions",
    {
        -1.0f, -1.0f, 3.0f, 1.0f, 1.0f,
        -14336.0f, 3.0f, 1.0f, 1.0f, 1.0f,
        2.0f, 2.0f, 1.0f, 1.0f, 1.0f,
        2.0f, 2.0f,
    },
    "pThis",
    "(nEdge >= 0) && (nEdge <= 2)",
};

const struct {
    f32 initialScales[21];
    char sourcePath[60];
    char labels[2][4];
    f32 lightScales[63];
    char outNormal[12];
    char outIntensity[16];
    char indexMin[12];
    char indexMax[12];
    char unreachable[8];
    char magnitudeMin[12];
    char magnitudeMax[12];
    f32 normalScales[13];
    char color[12];
    f32 signedUnits[2];
    char light[8];
    f32 colorScales[9];
    char overlapCount[32];
    char grid[8];
    char gridSet[8];
    char lightCount[24];
    f32 vertexScales[31];
    char model[12];
    char bounds[8];
    char orientation[8];
    char vertexCount[28];
    char vertexLabel[16];
} g_lightingChecks = {
    {
        85.0f, 85.0f, 85.0f, 85.0f, 85.0f,
        85.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 100.0f,
        2.14748365e+09f, 100.0f, 2.14748365e+09f, 100.0f, 2.14748365e+09f,
        100.0f, 2.14748365e+09f, 100.0f, 2.14748365e+09f, 100.0f,
        2.14748365e+09f,
    },
    "_SPECIAL_BL_C:/Projects/DM/n64/Source/Engine/lighting.cpp",
    { "G", "R" },
    {
        5000.0f, 2.14748365e+09f, 10.2399998f, 5000.0f, 2.14748365e+09f,
        10.2399998f, 5000.0f, 2.14748365e+09f, 10.2399998f, 20.0f,
        2.14748365e+09f, 20.0f, 2.14748365e+09f, 20.0f, 2.14748365e+09f,
        -1.0f, 20.0f, 2.14748365e+09f, 20.0f, 2.14748365e+09f,
        20.0f, 2.14748365e+09f, 0.00999999978f, 0.00999999978f, 0.00999999978f,
        0.00999999978f, 0.00999999978f, 0.00999999978f, 5000.0f, 2.14748365e+09f,
        10.2399998f, 5000.0f, 2.14748365e+09f, 10.2399998f, 5000.0f,
        2.14748365e+09f, 10.2399998f, 2.14748365e+09f, 2.14748365e+09f, 0.0f,
        30.0f, 0.0f, 20.0f, 2.14748365e+09f, 255.0f,
        0.0f, 30.0f, 0.0f, 20.0f, 2.14748365e+09f,
        255.0f, 0.0f, 30.0f, 0.0f, 20.0f,
        2.14748365e+09f, 255.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,
    },
    "pOutNormal",
    "pOutIntensity",
    "index >=0",
    "index < 65",
    "FALSE",
    "Mag >= 0.0f",
    "Mag <= 1.0f",
    {
        1.0f, -1.0f, 1.0f, -1.0f, 1.0f,
        -1.0f, 1.0f, 64.0f, 64.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
    },
    "pvOutColor",
    { 1.0f, -1.0f },
    "pLight",
    {
        0.600000024f, 0.300000012f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f,
        0.100000001f, 56.0f, 0.219607845f, 255.0f,
    },
    "nOverlappingGrids <= MAX_GRID",
    "pGrid",
    "pisGrid",
    "nHitLights < MAX_LIGHTS",
    {
        0.0f, 30.0f, 0.0f, 255.0f, 1.0f,
        1.0f, 0.0f, 30.0f, 0.0f, 255.0f,
        255.0f, 5.0f, 255.0f, 255.0f, 5.0f,
        1.0f, 255.0f, 255.0f, 5.0f, 255.0f,
        255.0f, 5.0f, 1.0f, 255.0f, 255.0f,
        5.0f, 255.0f, 255.0f, 5.0f, 1.0f,
        255.0f,
    },
    "pisModel",
    "pBounds",
    "pOrient",
    "nVerts < MAX_OBJECT_VERTS",
    "Lit Vertices",
};

const struct {
#if defined(VERSION_EU_X)
    char streamCountEnd[4];
#endif
    f32 unit;
    char sourcePath[44];
    char point[8];
    char swapPath[28];
} g_volumeChecks = {
#if defined(VERSION_EU_X)
    ">0\0M",
#endif
    1.0f,
    "C:/Projects/DM/n64/Source/Engine/volume.cpp",
    "pvPoint",
    "AMMO_MPLdebug/swapfile.bin",
};

const f32 g_cinemaScales[9] = {
    -0.45f, -0.7071f, 204.799988f, 204.799988f, 1.0f,
    51.1999969f, 1.024f, 51.1999969f, 51.1999969f,
};
#endif

#if defined(VERSION_EU)
const char g_cinemaCollisionFragment[12] = "pCollide\0T_P";
const u8 g_regionRecord[4] = { 0x96, 0x66, 0, 0 };
const char g_volumeCountCheck[40] = "pThis->m_visStreamingInstanceCount-->0\0M";
#endif
