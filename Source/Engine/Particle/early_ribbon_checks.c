#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier ribbon and particle renderer retains diagnostics beside its two mode switches. */

const struct {
    char path[36];
    char self[8];
    char info[8];
    char points[16];
    char count[16];
    char startPoints[24];
    char endPoints[20];
    f32 scales[7];
    char start[16];
    char startNode[56];
    char end[16];
    char endNode[56];
    f32 rotations[28];
    char firstEdge[8];
    char secondEdge[8];
    char camera[8];
    char differentPositions[68];
    f32 direction[3];
    char previous[12];
    char current[8];
    f32 interpolation[2];
    char stretch[68];
    char ribbon[12];
    char textureSet[28];
    char edgeCount[40];
    char assertion[8];
    char edgeOne[8];
    char edgeTwo[8];
    char texture[12];
    f32 unit;
} g_earlyRibbonChecks = {
    "C:/Projects/DM/n64/Source/fx.cpp",
    "pThis",
    "pInfo",
    "pInfo->pPoints",
    "pInfo->nPoints",
    "pInfo->StartHotPoints",
    "pInfo->EndHotPoints",
    {
        32.0f, 100.0f, 32.0f, 100.0f, 32.0f,
        1.0f, 1.0f,
    },
    "pStartHotPoint",
    "pStartHotPoint->m_nNode == pThis->m_pROMSwoosh->m_nNode",
    "pEndHotPoint",
    "pEndHotPoint->m_nNode == pThis->m_pROMSwoosh->m_nNode",
    {
        3.14159274f, 2.0f, 0.5f, 3.14159274f, 2.0f,
        0.5f, 1.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f,
        2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 3.14159274f, 2.0f,
        0.5f, 3.14159274f, 2.0f, 0.5f, 1.0f,
        2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f,
        2.14748365e+09f, 1.0f, -3.0f,
    },
    "EdgeA",
    "EdgeB",
    "pCamera",
    "!CVector3__IsEqual(&EdgeA->m_vTranslation, &EdgeB->m_vTranslation)",
    { 1.0f, -1.0f, -1.0f },
    "pPrevEdge",
    "pEdge",
    { 0.00999999978f, 29.257143f },
    "pSwoosh->m_pROMSwoosh->m_TextureType == SWOOSH_TEXTURE_TYPE_STRETCH",
    "pROMSwoosh",
    "pSwoosh->m_nTextureSet >= 0",
    "CSwoosh__EdgeListLength(pSwoosh) >= 2",
    "FALSE",
    "pEdge1",
    "pEdge2",
    "pmeTexture",
    1.0f,
};

const struct {
    char verticesFree[24];
    char node[40];
    f32 scales[3];
    char particleType[40];
    char particle[12];
    char hotPoint[16];
    char endPoint[16];
    char cameraCount[40];
    char displayList[28];
    f32 color[3];
} g_earlyParticleChecks = {
    "pThis->m_VtxsFree >= 0",
    "pSwoosh->m_pROMSwoosh->m_nNode != -1",
    { 1.52587887e-07f, 0.00999999978f, 29.257143f },
    "pParticle->ah.ih.m_Type == I_PARTICLE",
    "pParticle",
    "pROMHotPoint",
    "pROMEndHotPoint",
    "GetCameraPool()->m_ActiveList.Size > 1",
    "pThis->m_pDList < pDList",
    { 255.0f, 1.0f, 1.0f },
};

extern const u32 g_earlyFrameClampEndpoint[];
extern const u32 g_earlyFrameClampLast[];
extern const u32 g_earlyFrameLoop[];
extern const u32 g_earlyFramePingPong[];
extern const u32 g_earlyFrameRandom[];
extern const u32 g_earlyFrameCachedRandom[];

const u32 *const g_earlyFrameDispatch[6] = {
    g_earlyFrameClampEndpoint, g_earlyFrameClampLast,
    g_earlyFrameLoop, g_earlyFramePingPong,
    g_earlyFrameRandom, g_earlyFrameCachedRandom,
};

extern const u32 g_earlyAnimatorStop[];
extern const u32 g_earlyAnimatorWait[];
extern const u32 g_earlyAnimatorRandomWait[];
extern const u32 g_earlyAnimatorSetValue[];
extern const u32 g_earlyAnimatorBlendValue[];
extern const u32 g_earlyAnimatorSetColor[];
extern const u32 g_earlyAnimatorBlendColor[];
extern const u32 g_earlyAnimatorSkip[];
extern const u32 g_earlyAnimatorLoop[];

const u32 *const g_earlyAnimatorDispatch[9] = {
    g_earlyAnimatorStop, g_earlyAnimatorWait,
    g_earlyAnimatorRandomWait, g_earlyAnimatorSetValue,
    g_earlyAnimatorBlendValue, g_earlyAnimatorSetColor,
    g_earlyAnimatorBlendColor, g_earlyAnimatorSkip,
    g_earlyAnimatorLoop,
};
#endif
