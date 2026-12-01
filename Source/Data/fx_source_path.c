#if defined(VERSION_EU)

























































































































#include "Menu/g_menuplayerscissorrects.h"


typedef struct FillFade {
    f32 alpha;
    f32 target;
} FillFade;

char g_fxSourcePath[36] = "C:/Projects/DM/n64/Source/fx.cpp";

char g_fxAssertThisNotNull[8] = "pThis";

char g_fxAssertInfoNotNull[8] = "pInfo";

char g_fxAssertInfoPointsNotNull[16] = "pInfo->pPoints";

char g_fxAssertInfoPointCountNonZero[16] = "pInfo->nPoints";

char g_fxAssertInfoStartHotPointsNotNull[24] = "pInfo->StartHotPoints";

char g_fxAssertInfoEndHotPointsNotNull[20] = "pInfo->EndHotPoints";

float g_fxSwooshHotPointConstants[7] = { 32.0f, 100.0f, 32.0f, 100.0f, 32.0f, 1.0f, 1.0f };

char g_fxAssertStartHotPointNotNull[16] = "pStartHotPoint";

char g_fxAssertStartHotPointOnSwooshNode[56] = "pStartHotPoint->m_nNode == pThis->m_pROMSwoosh->m_nNode";

char g_fxAssertEndHotPointNotNull[16] = "pEndHotPoint";

char g_fxAssertEndHotPointOnSwooshNode[56] = "pEndHotPoint->m_nNode == pThis->m_pROMSwoosh->m_nNode";

float g_fxSwooshEdgeConstants[28] = { 3.14159274f, 2.0f, 0.5f, 3.14159274f, 2.0f, 0.5f, 1.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 3.14159274f, 2.0f, 0.5f, 3.14159274f, 2.0f, 0.5f, 1.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 1.0f, -3.0f };

char g_fxAssertEdgeANotNull[8] = "EdgeA";

char g_fxAssertEdgeBNotNull[8] = "EdgeB";

char g_fxAssertCameraNotNull[8] = "pCamera";

char g_fxAssertEdgesApart[68] = "!CVector3__IsEqual(&EdgeA->m_vTranslation, &EdgeB->m_vTranslation)";

float g_fxEdgeSideSigns[3] = { 1.0f, -1.0f, -1.0f };

char g_fxAssertPrevEdgeNotNull[12] = "pPrevEdge";

char g_fxAssertEdgeNotNull[8] = "pEdge";

float g_fxSwooshStretchConstants[2] = { 0.00999999978f, 29.257143f };

char g_fxAssertSwooshTextureStretched[68] = "pSwoosh->m_pROMSwoosh->m_TextureType == SWOOSH_TEXTURE_TYPE_STRETCH";

char g_fxAssertRomSwooshNotNull[12] = "pROMSwoosh";

char g_fxAssertSwooshTextureSetValid[28] = "pSwoosh->m_nTextureSet >= 0";

char g_fxAssertSwooshHasEdgePair[40] = "CSwoosh__EdgeListLength(pSwoosh) >= 2";

char g_fxAssertUnreachable[8] = "FALSE";

char g_fxAssertEdge1NotNull[8] = "pEdge1";

char g_fxAssertEdge2NotNull[8] = "pEdge2";

char g_fxAssertMeTextureNotNull[12] = "pmeTexture";

float g_fxTextureUnitScale[1] = { 1.0f };
#endif

#if defined(VERSION_EU_X)

























































































































#include "Menu/g_menuplayerscissorrects.h"


typedef struct FillFade {
    f32 alpha;
    f32 target;
} FillFade;

char g_fxSourcePath[36] = "C:/Projects/DM/n64/Source/fx.cpp";

char g_fxAssertThisNotNull[8] = "pThis";

char g_fxAssertInfoNotNull[8] = "pInfo";

char g_fxAssertInfoPointsNotNull[16] = "pInfo->pPoints";

char g_fxAssertInfoPointCountNonZero[16] = "pInfo->nPoints";

char g_fxAssertInfoStartHotPointsNotNull[24] = "pInfo->StartHotPoints";

char g_fxAssertInfoEndHotPointsNotNull[20] = "pInfo->EndHotPoints";

float g_fxSwooshHotPointConstants[7] = { 32.0f, 100.0f, 32.0f, 100.0f, 32.0f, 1.0f, 1.0f };

char g_fxAssertStartHotPointNotNull[16] = "pStartHotPoint";

char g_fxAssertStartHotPointOnSwooshNode[56] = "pStartHotPoint->m_nNode == pThis->m_pROMSwoosh->m_nNode";

char g_fxAssertEndHotPointNotNull[16] = "pEndHotPoint";

char g_fxAssertEndHotPointOnSwooshNode[56] = "pEndHotPoint->m_nNode == pThis->m_pROMSwoosh->m_nNode";

float g_fxSwooshEdgeConstants[28] = { 3.14159274f, 2.0f, 0.5f, 3.14159274f, 2.0f, 0.5f, 1.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 3.14159274f, 2.0f, 0.5f, 3.14159274f, 2.0f, 0.5f, 1.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 1.0f, -3.0f };

char g_fxAssertEdgeANotNull[8] = "EdgeA";

char g_fxAssertEdgeBNotNull[8] = "EdgeB";

char g_fxAssertCameraNotNull[8] = "pCamera";

char g_fxAssertEdgesApart[68] = "!CVector3__IsEqual(&EdgeA->m_vTranslation, &EdgeB->m_vTranslation)";

float g_fxEdgeSideSigns[3] = { 1.0f, -1.0f, -1.0f };

char g_fxAssertPrevEdgeNotNull[12] = "pPrevEdge";

char g_fxAssertEdgeNotNull[8] = "pEdge";

float g_fxSwooshStretchConstants[2] = { 0.00999999978f, 29.257143f };

char g_fxAssertSwooshTextureStretched[68] = "pSwoosh->m_pROMSwoosh->m_TextureType == SWOOSH_TEXTURE_TYPE_STRETCH";

char g_fxAssertRomSwooshNotNull[12] = "pROMSwoosh";

char g_fxAssertSwooshTextureSetValid[28] = "pSwoosh->m_nTextureSet >= 0";

char g_fxAssertSwooshHasEdgePair[40] = "CSwoosh__EdgeListLength(pSwoosh) >= 2";

char g_fxAssertUnreachable[8] = "FALSE";

char g_fxAssertEdge1NotNull[8] = "pEdge1";

char g_fxAssertEdge2NotNull[8] = "pEdge2";

char g_fxAssertMeTextureNotNull[12] = "pmeTexture";

float g_fxTextureUnitScale[1] = { 1.0f };
#endif
