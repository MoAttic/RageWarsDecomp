#include "types.h"

#if defined(VERSION_EU)
const char g_skyLayerLimitText[32] = "nBelow < MAX_ACTIVE_SKY_LAYERS\000T";

const struct {
    char sourcePath[48];
    char type[40];
    char flags[48];
    char index[20];
    char info[20];
} g_dynamicAnimationChecks = {
    "C:/Projects/DM/n64/Source/Engine/animpool.cpp",
    "pDynAnim->a.ah.ih.m_Type == I_ANIMATED",
    "pDynAnim->a.m_dwFlags & ANIM_INSTANCE_DYNAMIC",
    "anim object index", "anim object info"
};

const char g_animationInstanceLabel[4] = "pI";
const char g_animationTypeCheck[36] = "pThis->a.ah.ih.m_Type == I_ANIMATED";
const char g_animationFlagCheck[44] = "pThis->a.m_dwFlags & ANIM_INSTANCE_DYNAMIC\000J";
const char g_simplePoolDestinationCheck[40] = "pDest != CUSet__GetBasePtr(pThis)\000equ\004.e";
const char g_simplePoolTextFragment[4] = "_PIC";
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const struct {
    char sourcePath[48];
    char capacity[24];
    f32 distances[2];
    char activeTail[24];
    char freeHead[20];
    char unallocated[36];
    char instance[8];
    char allocated[36];
    f32 constants[18];
    char textStart[4];
} g_simplePoolChecks = {
    "C:/Projects/DM/n64/Source/Engine/simppool.cpp",
    "SIMPLES_MAX_COUNT >= 1", { 122.879997f, 122.879997f },
    "pThis->m_pActiveTail", "pThis->m_pFreeHead",
    "!CDynamicSimple__IsAllocated(pDyn)", "pDyn", "CDynamicSimple__IsAllocated(pDyn)",
    {
        10.2399998f, 1.0f, 81.9199982f, 81.9199982f, 81.9199982f, 81.9199982f,
        81.9199982f, 81.9199982f, 0.5f, 7.5f, 255.0f, 7.5f,
        81.9199982f, 81.9199982f, 81.9199982f, 81.9199982f, 81.9199982f, 81.9199982f
    },
    "JECT"
};

/* The intervening "_PIC" slot continues the text run into this group. */
const struct {
    char textEnd[4];
    f32 vector[3];
    char suffix[4];
    f32 constants[11];
} g_simplePoolConstants = {
    "KUP_", { -0.667424023f, 0.953462005f, -0.57207799f }, "OUND",
    { 1.0f, 45.0f, 255.0f, 255.0f, 255.0f, 255.0f, 10.0f, 0.0174532924f, 0.4f, 0.7f, 0.75f }
};
#endif
