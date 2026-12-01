#if defined(VERSION_EU)

























































































































#include "Menu/g_menuplayerscissorrects.h"


typedef struct FillFade {
    f32 alpha;
    f32 target;
} FillFade;

char g_fxAssertFreeVertsNonNegative[24] = "pThis->m_VtxsFree >= 0";

char g_fxAssertSwooshNodeSet[40] = "pSwoosh->m_pROMSwoosh->m_nNode != -1";

float g_fxSwooshNodeConstants[3] = { 1.52587887e-07f, 0.00999999978f, 29.257143f };

char g_fxAssertParticleType[40] = "pParticle->ah.ih.m_Type == I_PARTICLE";

char g_fxAssertParticleNotNull[12] = "pParticle";

char g_fxAssertRomHotPointNotNull[16] = "pROMHotPoint";

char g_fxAssertRomEndHotPointNotNull[16] = "pROMEndHotPoint";

char g_fxAssertSeveralCamerasActive[40] = "GetCameraPool()->m_ActiveList.Size > 1";

char g_fxAssertDisplayListGrows[28] = "pThis->m_pDList < pDList";

float g_fxDisplayListColorScale[3] = { 255.0f, 1.0f, 1.0f };
#endif

#if defined(VERSION_EU_X)

























































































































#include "Menu/g_menuplayerscissorrects.h"


typedef struct FillFade {
    f32 alpha;
    f32 target;
} FillFade;

char g_fxAssertFreeVertsNonNegative[24] = "pThis->m_VtxsFree >= 0";

char g_fxAssertSwooshNodeSet[40] = "pSwoosh->m_pROMSwoosh->m_nNode != -1";

float g_fxSwooshNodeConstants[3] = { 1.52587887e-07f, 0.00999999978f, 29.257143f };

char g_fxAssertParticleType[40] = "pParticle->ah.ih.m_Type == I_PARTICLE";

char g_fxAssertParticleNotNull[12] = "pParticle";

char g_fxAssertRomHotPointNotNull[16] = "pROMHotPoint";

char g_fxAssertRomEndHotPointNotNull[16] = "pROMEndHotPoint";

char g_fxAssertSeveralCamerasActive[40] = "GetCameraPool()->m_ActiveList.Size > 1";

char g_fxAssertDisplayListGrows[28] = "pThis->m_pDList < pDList";

float g_fxDisplayListColorScale[3] = { 255.0f, 1.0f, 1.0f };
#endif
