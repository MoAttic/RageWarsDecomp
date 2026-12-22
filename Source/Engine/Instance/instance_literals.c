#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier build embeds these read only pools at separate addresses.
 * Each string occupies its original word aligned slot. */
const f32 g_animatedInstanceScales[9] = { 0.5f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 0.349999994f, 0.349999994f, 203.333252f };

const struct {
    f32 unit;
    char sourcePath[56];
    char cacheValid[16];
    f32 cacheScales[2];
    char regionSet[12];
} g_animatedInstanceLiterals = {
    1.0f,
    "C:/Projects/DM/n64/Source/Engine/Instance/ainsthdr.cpp",
    "cache_is_valid",
    { 0.800000012f, 0.800000012f },
    "pRegionSet",
};

const struct {
    f32 conversionFactors[17];
    char sourcePath[68];
    char validInstance[72];
    char instanceInfo[20];
    char validIntel[76];
} g_objectInstanceChecks = {
    {
        127.0f, 127.0f, 127.0f, 1.0f, 0.5f,
        0.0174532924f, 3.0f, 6.28318548f, 6.28318548f, 0.0174532924f,
        0.0174532924f, 1.0f, 1.0f, 0.200000003f, 10.2399998f,
        4.0f, 0.200000003f,
    },
    "_BACKPACK4AeC:/Projects/DM/n64/Source/Engine/Instance/gobjinst.cpp",
    "((u32)(pThis) & 0x80000000) && (((u32)(pThis) & (~0x80000000)) > 0x400)",
    "pThis->ah.ih.m_pI",
    "((u32)(pIntel) & 0x80000000) && (((u32)(pIntel) & (~0x80000000)) > 0x400)",
};

const struct {
    f32 angleLimits[2];
    char animationType[52];
    char animationRange[48];
    char aiAnimationType[56];
    char instance[8];
    char localBounds[16];
    char orientationCallback[44];
    f32 orientationScales[2];
    char validAnimation[12];
    char objectIndex[20];
    char modelsIndex[20];
    char resetInfo[48];
    char hasAnimations[20];
    char advanceInfo[48];
    f32 advanceScales[9];
    char animationCount[16];
    char animationsIndex[20];
    f32 eventScales[2];
    char eventRange[36];
    char nodes[12];
    char firstNode[24];
    char lastNode[52];
    char outputPosition[12];
    char outputRegion[12];
    f32 frameConstants[25];
    char frameLowerBound[16];
    char frameUpperBound[16];
    f32 modelConstants[32];
    char model[12];
    char objectInfo[12];
    char nodeLimit[32];
    char player[8];
    f32 matrixConstants[25];
    char matrixStack[60];
    char instanceInfo[16];
    char romObjectInfo[16];
    char camera[8];
    char displayList[8];
    char drawInfo[44];
    char activeCameraCount[40];
    char displayListLimit[28];
    char drawCallback[24];
    char drawMatrices[24];
    char modelHandle[16];
    f32 lightingConstants[3];
    char light[8];
    char litVertices[16];
    char shadowModel[24];
    f32 nodeConstants[41];
    char outputNode[12];
    char nodeCount[8];
    f32 nodeLimits[2];
    char nodeBlockCount[32];
    f32 objectScale;
    char objectName[64];
    f32 modelScale;
    char modelIndex[20];
} g_objectInstanceLiterals = {
    { 3.14159274f, 32767.0f },
    "CGameObjectInstance__GetAnimType: anim object info",
    "nAnimIndex < CUSet__GetBlockCount(pusAnimTypes)",
    "CGameObjectInstance__LookupAIAnimType: anim object info",
    "pThis",
    "pLocalBounds",
    "pThis->m_AI.m_pfCalculateOrientationMatrix",
    { 2.0f, 2.0f },
    "nAnim >= 0",
    "anim object index",
    "anim models index",
    "CGameObjectInstance__Reset: anim object info",
    "pThis->m_nAnims > 0",
    "CGameObjectInstance__Advance: anim object info",
    {
        1.0f, 0.125f, 1.0f, 1.0f, 0.125f,
        0.0375000015f, 1.0f, 1.0f, 0.0375000015f,
    },
    "pThis->m_nAnims",
    "animations index",
    { -2.0f, 3.0f },
    "pEvent->m_nEvent < AI_EVENT_TYPES",
    "pusNodes",
    "pEvent->m_nNode >= 0",
    "pEvent->m_nNode <= CISet__GetBlockCount(pusNodes)",
    "pvOutPos",
    "ppOutRegion",
    {
        1.57079637f, 1.57079637f, 1.57079637f, 1.57079637f, 2.0f,
        2.0f, 3.14159274f, 2.0f, 3.14159274f, 2.0f,
        3.14159274f, 2.0f, 3.14159274f, 2.0f, 1.0f,
        1.0f, 2.0f, 0.0174532924f, 0.5f, 2.0f,
        0.0174532924f, 1.0f, 2.0f, 2.0f, 1.0f,
    },
    "whichframe >= 0",
    "whichframe < 25",
    {
        0.5f, 0.300000012f, -2.0f, 1.0f, 0.5f,
        1.0f, 0.5f, 1.0f, 0.5f, 0.5f,
        0.699999988f, 32767.0f, 32767.0f, 32767.0f, 32767.0f,
        32767.0f, 32767.0f, 32767.0f, 32767.0f, 2.14748365e+09f,
        2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f,
        2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f,
        2.14748365e+09f, 1.0f,
    },
    "pisModel",
    "pObjectInfo",
    "nTotalNodes <= MAX_NODE_COUNT",
    "pPlayer",
    {
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        1.5f, 65536.0f, 65536.0f, 65536.0f, 65536.0f,
        65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f,
        65536.0f, 65536.0f, 65536.0f, 65536.0f, 0.970000029f,
        0.0299999993f, 1.52587891e-05f, 0.5f, 65536.0f, 0.5f,
    },
    "CGameObjectInstance__CalculateMatrixStack: anim object info",
    "pisObjectInfo",
    "pROMObjectInfo",
    "pCamera",
    "pDList",
    "CGameObjectInstance__Draw: anim object info",
    "GetCameraPool()->m_ActiveList.Size > 1",
    "pThis->m_pDList < pDList",
    "pThis->m_AI.m_pfDraw",
    "pThis->m_pmtDrawMtxs",
    "pInfo->pmeModel",
    { 2.0f, 10.0f, 10.0f },
    "pLight",
    "lit vertices",
    "pInfo->pmeShadowModel",
    {
        512.0f, 512.0f, 0.00787401572f, 0.00787401572f, 0.00787401572f,
        442.0f, -0.400000006f, -1.0f, -1.0f, 56.0f,
        128.0f, 255.0f, 1.0f, 0.150000006f, 0.150000006f,
        0.150000006f, -0.150000006f, 0.899999976f, 0.00300000003f, 1.0f,
        0.100000001f, 0.100000001f, 0.100000001f, 0.100000001f, 15.3599997f,
        0.5f, 0.699999988f, 1.22070312f, 200.0f, 255.0f,
        1.22070312f, 200.0f, 1.22070312f, 200.0f, 255.0f,
        1.22070312f, 200.0f, 2.14748365e+09f, 0.5f, 2.14748365e+09f,
        1.0f,
    },
    "pOutputNode",
    "nNodes",
    { 3.40282347e+38f, 1.0f },
    "CUSet__GetBlockCount(pusNodes)",
    3.0f,
    "CGameObjectInstance__GetUnitScaleMultiplier: anim object info",
    1.0f,
    "anim model index",
};

const struct {
    f32 drawScales[10];
    char sourcePath[56];
    char instanceInfo[20];
    char cameraCount[40];
    char displayListLimit[28];
    char instanceModel[12];
    f32 modelConstants[16];
    char validModel[12];
    char objectIndex[20];
    char modelsIndex[20];
    char model[12];
} g_simpleInstanceLiterals = {
    {
        1.0f, 10.2399998f, 3.14159274f, 127.0f, 0.349999994f,
        0.5f, 0.0666666701f, 0.75f, 0.466666669f, 0.349999994f,
    },
    "C:/Projects/DM/n64/Source/Engine/Instance/simpinst.cpp",
    "pThis->ah.ih.m_pI",
    "GetCameraPool()->m_ActiveList.Size > 1",
    "pThis->m_pDList < pDList",
    "pisModel",
    {
        1.0f, 2.0f, 10.0f, 10.0f, 0.5f,
        0.5f, 0.100000001f, 0.5f, 0.5f, 0.100000001f,
        0.5f, 0.5f, 0.100000001f, 0.5f, 0.5f,
        0.100000001f,
    },
    "nModel >= 0",
    "simp object index",
    "simp models index",
    "simp model",
};

const struct {
    char sourcePath[56];
    char instanceInfo[16];
    char falseAssertion[8];
    f32 lightConstants[40];
    char litVertices[16];
    char camera[8];
    f32 conversionBias;
    char instance[8];
    char staticInfo[28];
    char staticType[40];
    f32 colorLimits[2];
    char multiplayer[32];
    char hasEvents[44];
    char objectIndex[20];
    char events[16];
    char eventCount[8];
    char validModel[12];
    char modelsIndex[20];
    char model[12];
    char validTexture[16];
    char locks[12];
    char gridSection[24];
} g_staticInstanceLiterals = {
    "C:/Projects/DM/n64/Source/Engine/Instance/statinst.cpp",
    "pThis->ih.m_pI",
    "FALSE",
    {
        2.14748365e+09f, 5.11999989f, 1.57079637f, 3.14159274f, 4.71238899f,
        102.399994f, 102.399994f, 102.399994f, 102.399994f, 102.399994f,
        102.399994f, 10.2399998f, 0.5f, 10.2399998f, 0.5f,
        10.2399998f, 0.5f, 10.2399998f, 0.5f, 10.2399998f,
        0.5f, 10.2399998f, 0.5f, 2.14748365e+09f, 0.00787401572f,
        0.00787401572f, 0.00787401572f, 0.00787401572f, 102.399994f, 102.399994f,
        102.399994f, 102.399994f, 102.399994f, 102.399994f, 0.5f,
        0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    },
    "lit vertices",
    "pCamera",
    2.14748365e+09f,
    "pThis",
    "pStaticInstance->ih.m_pI",
    "pStaticInstance->ih.m_Type == I_STATIC",
    { 255.0f, 255.0f },
    "GetOptions()->m_bMultiPlayer",
    "pThis->m_wFlags & STATIC_INSTANCE_HASEVENTS",
    "stat object index",
    "static events",
    "nEvents",
    "nModel >= 0",
    "stat models index",
    "stat model",
    "nTexture != -1",
    "ppmeLocks",
    "pThis->m_pmeGridSection",
};

#if defined(VERSION_EU)
const char g_animatedInstanceTextSuffix[4] = "_MPL";
#endif
#endif
