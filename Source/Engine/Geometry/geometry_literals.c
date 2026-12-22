#include "types.h"

#if defined(VERSION_EU)
/* Assertion strings and numeric constants from the embedded geometry.cpp. */

const struct {
    char sourcePath[48];
    char displayList[4];
    char info[8];
    char falseAssertion[8];
    u32 reserved;
} g_geometryChecks = {
    "C:/Projects/DM/n64/Source/Engine/geometry.cpp",
    "pDL",
    "pInfo",
    "FALSE",
    0,
};

const struct {
    f32 conversionBias;
    char validCache[16];
    char exclusiveAnimation[24];
    char model[12];
    char vertexCount[24];
    char itemCount[52];
    char allocationSize[28];
    f32 normalScales[3];
    char modelEntry[12];
    char modelData[16];
    char orientation[12];
    char lockedGeometryLimit[24];
    char player[8];
    char options[20];
    char materialNodeLimit[20];
    char sectionNodeLimit[20];
    char sectionOrientation[24];
    char validModel[12];
    char objectIndex[20];
    char modelIndex[20];
    char modelLabel[12];
    f32 dimensions[3];
    char locks[12];
} g_geometryModelChecks = {
    2147483648.0f,
    "cache_is_valid",
    "!(bAnimated && bMorph)",
    "pisModel",
    "vertIndex == nVertices",
    "CISet__GetBlockCount(pisNewModel) == nModelItems",
    "ModelOffset == AllocSize",
    { 127.0f, 127.0f, 127.0f },
    "pmeModel",
    "pmeModel->pData",
    "pmOrient",
    "max locked geometries",
    "pPlayer",
    "pPlayer->m_pOptions",
    "max material nodes",
    "max section nodes",
    "pSectionNode->pmOrient",
    "nModel >= 0",
    "simp object index",
    "simp models index",
    "simp model",
    { 80.0f, 160.0f, 80.0f },
    "ppmeLocks",
};

/* Three conversion tables are separated by address lists in the image. */
#define CONVERSION_BIAS 2147483648.0f
const f32 g_geometryConversionTable[9] = {
    CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS,
    CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS, 0.0f
};
const f32 g_geometrySecondConversionTable[5] = {
    CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS
};
const f32 g_geometryThirdConversionTable[5] = {
    CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS, CONVERSION_BIAS
};
#endif
