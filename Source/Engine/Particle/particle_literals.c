#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The embedded particle.cpp groups assertions and constants between address tables. */

const struct {
    char sourcePath[60];
    char instance[8];
    char effect[20];
    char loader[16];
    char texture[32];
    char player[8];
    char playerAnimation[64];
    char system[8];
    char wallRegion[40];
    char groundType[68];
    char ceilingType[68];
    char waterRegion[40];
    f32 collisionScales[3];
    char targetType[32];
    f32 targetConstants[7];
    char objectRange[128];
    char sourceType[40];
    f32 sourceConstants[14];
    char sourceRange[124];
    f32 targetScale;
    char target[8];
    f32 blendConstants[20];
    char instanceCollision[40];
    char staticCollision[60];
    char animatedCollision[60];
    char nodeIndex[48];
    char particle[12];
    f32 animationScales[2];
    char animation[8];
    f32 animationConstants[30];
    char model[8];
    char animationInfo[20];
    char animationType[36];
    char frame[32];
    char options[36];
    char instanceType[28];
} g_particleCollisionLiterals = {
    "'AI_OBJECT_PC:/Projects/DM/n64/Source/Engine/particle.cpp",
    "pThis",
    "pThis->m_pEffect",
    "pTextureLoader",
    "pTextureLoader->rpTextureSet",
    "pPlayer",
    "pPlayer->wa.m_AI.m_BoomerangAmmoTypeStolen <= AMMO_EXPLOSIVE",
    "pSystem",
    "collision_results.pWallCollisionRegion",
    "collision_results.nGroundCollisionType == GROUNDCOLLISION_GROUND",
    "collision_results.nGroundCollisionType == GROUNDCOLLISION_CEILING",
    "collision_results.pWaterCollisionRegion",
    { 1.0f, 1.0f, 1.0f },
    "pTarget->m_Type == I_ANIMATED",
    {
        7.0f, 102.399994f, 1.0f, 153.599991f, 102.399994f,
        1.0f, 1.0f,
    },
    "(pThis->ah.ih.m_nObjType == PARTICLE_TYPE_MP_BOOMERANG) || (pThis->ah.ih.m_nObjType == PARTICLE_TYPE_MP_BOOMERANG_SECONDARY)",
    "pThis->m_pSource->m_Type == I_ANIMATED",
    {
        30.0f, 0.5f, -40.9599991f, 51.1999969f, 5.0f,
        10.0f, 0.100000001f, 90.0f, 5.0f, 0.300000012f,
        1.0f, 30.0f, 51.1999969f, 1.0f,
    },
    "( pThis->ah.ih.m_nObjType == PARTICLE_TYPE_SCORPION_MISSILE ) || "
    "( pThis->ah.ih.m_nObjType == PARTICLE_TYPE_MULTIPLAYER1 )",
    1.0f,
    "pTarget",
    {
        0.5f, 512.0f, 512.0f, 1.0f, 0.5f,
        2.0f, 0.5f, 2.0f, 0.5f, 2.0f,
        0.300000012f, 0.699999988f, 0.300000012f, 0.699999988f, 0.300000012f,
        0.7f, 0.5f, 0.0174532924f, 1.0f, 1.0f,
    },
    "collision_results.pInstanceCollision",
    "collision_results.pInstanceCollision->m_Type == I_STATIC",
    "collision_results.pInstanceCollision->m_Type == I_ANIMATED",
    "collision_results.nInstanceCollisionNode != -1",
    "pParticle",
    { 10.2399998f, 0.5f },
    "pAnim",
    {
        4.65661287e-10f, 0.25f, 1.41421354f, 1.41421354f, 1.41421354f,
        0.5f, 1.41421354f, 1.41421354f, 1.41421354f, 0.5f,
        32.0f, 6.0f, 6.0f, 32.0f, 0.0174532924f,
        0.0666666701f, 10.2399998f, 4096.0f, 4096.0f, 4096.0f,
        4096.0f, 400.0f, 400.0f, 4096.0f, 4096.0f,
        4096.0f, 4096.0f, 400.0f, 400.0f, 0.00100000005f,
    },
    "pIns",
    "pAnim->ah.ih.m_pI",
    "pAnim->ah.ih.m_Type == I_ANIMATED",
    "pAnim->m_pmtLastFrameDrawMtxs",
    "GetApp()->m_Options.m_bMultiPlayer",
    "pIns->m_Type == I_STATIC",
};

const struct {
    f32 threshold;
    char cameraDistance[24];
    char effect[8];
    char camera[8];
    f32 viewConstants[17];
    char source[20];
    char playerCamera[20];
    char orientation[12];
    f32 orientationConstants[8];
} g_particleCameraLiterals = {
    0.00999999978f,
    "DistFromCamera >= 0.0f",
    "pEffect",
    "pCamera",
    {
        16.0f, 16.0f, 2032.0f, 1.0f, 16.0f,
        16.0f, 2032.0f, 1.0f, 16.0f, 2032.0f,
        16.0f, 2032.0f, 0.00100000005f, 1.0f, 47.5f,
        4.0f, 47.5f,
    },
    "pThis->m_pSource",
    "pPlayer->m_pCamera",
    "pmOrient",
    {
        1.0f, 1.0f, 1.0f, 1.0f, 1.57079637f,
        1.0f, 3.14159274f, 0.0f,
    },
};

const struct {
    f32 drawConstants[47];
    char flags[48];
    char objectIndex[24];
    char modelsIndex[24];
    char model[16];
    char cameraRange[24];
    char cameraIndex[24];
    char falseAssertion[8];
    f32 modelConstants[28];
} g_particleModelLiterals = {
    {
        5.11999989f, 5.11999989f, 5.11999989f, 5.11999989f, 5.11999989f,
        1.02400005f, 5.11999989f, 5.11999989f, 5.11999989f, 5.11999989f,
        255.0f, 0.0341796875f, 10.2399998f, 10.2399998f, 127.0f,
        5.0f, 0.0174532924f, 360.0f, 3.0f, 0.0174532924f,
        0.25f, 360.0f, 7.0f, 0.0174532924f, 10.2399998f,
        102400.0f, 0.785398185f, 0.785398185f, 0.305175781f, 200.0f,
        255.0f, 0.305175781f, 200.0f, 0.305175781f, 200.0f,
        255.0f, 255.0f, 0.305175781f, 200.0f, 10.2399998f,
        0.75f, 8.0f, 0.100000001f, 0.100000001f, 0.100000001f,
        0.100000001f, 2.14748365e+09f,
    },
    "pThis->m_dwFlags & PARTICLE_ORIENT_MTX_SETUP",
    "simp part object index",
    "simp part models index",
    "simp part model",
    "pCamera->m_Index >= 0",
    "pCamera->m_Index <= 3",
    "FALSE",
    {
        128.0f, 255.0f, 128.0f, 128.0f, 128.0f,
        255.0f, 1.0f, 1.0f, 255.0f, 255.0f,
        2.14748365e+09f, 255.0f, 255.0f, 2.14748365e+09f, 255.0f,
        255.0f, 2.14748365e+09f, 255.0f, 255.0f, 2.14748365e+09f,
        255.0f, 255.0f, 2.14748365e+09f, 255.0f, 255.0f,
        2.14748365e+09f, 0.0666666701f, 0.0f,
    },
};

const struct {
    f32 limits[21];
    char maximum[28];
    char priority[36];
    char detached[36];
    char freeParticle[48];
    char outsideDrawList[48];
    char allocated[44];
    char activeList[28];
    char effect[24];
    char priorityLists[500];
    char sourceId[12];
    char priorityRange[56];
    char parent[8];
    char effectCount[48];
    char playerCheck[32];
    f32 sourceConstants[2];
} g_particlePriorityLiterals = {
    {
        255.0f, 1.0f, 1.0f, 1.0f, -9.99999975e-05f,
        9.99999975e-05f, 10.0f, 1.0f, 10.0f, 5.0f,
        1.0f, 5.0f, 2.0f, 2.0f, 2.0f,
        2.0f, 2.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f,
        1.0f,
    },
    "PARTICLES_MAX_COUNT >= 1",
    "Priority < PARTICLE_PRIORITY_COUNT",
    "pParticle->m_pActiveList == NULL",
    "!(pParticle->m_dwFlags & PARTICLE_ALLOCATED)",
    "!(pParticle->m_dwFlags & PARTICLE_IN_DRAW_LIST)",
    "pParticle->m_dwFlags & PARTICLE_ALLOCATED",
    "pParticle->m_pActiveList",
    "pParticle->m_pEffect",
    "( (pParticle->m_pActiveList == &pThis->m_ActiveList[0]) && (CROMParticleEffect__GetPriority(pParticle->m_pEffect) == 0) ) || "
    "( (pParticle->m_pActiveList == &pThis->m_ActiveList[1]) && (CROMParticleEffect__GetPriority(pParticle->m_pEffect) == 1) ) || "
    "( (pParticle->m_pActiveList == &pThis->m_ActiveList[2]) && (CROMParticleEffect__GetPriority(pParticle->m_pEffect) == 2) ) || "
    "( (pParticle->m_pActiveList == &pThis->m_ActiveList[3]) && (CROMParticleEffect__GetPriority(pParticle->m_pEffect) == 3) )",
    "dwSourceID",
    "(Priority >= 0) && (Priority < PARTICLE_PRIORITY_COUNT)",
    "pParent",
    "nEffects == CUSet__GetBlockCount(pusParticles)",
    "CInstanceHdr__IsPlayer(pParent)",
    { 262144.0f, 262144.0f },
};

const struct {
    f32 scales[12];
    char objectIndex[56];
    f32 conversion;
    char activeLimit[40];
    char modelLimit[36];
    f32 modelScales[7];
    char player[12];
    char position[8];
    char system[16];
    char distance[8];
    f32 distanceConstants[4];
    char source[24];
    char sourceType[44];
} g_particleSourceLiterals = {
    {
        2.85714293f, 0.09765625f, 6.28318548f, 6.28318548f, 15.0f,
        6.28318548f, 6.28318548f, 15.0f, 255.0f, 65536.0f,
        65536.0f, 262144.0f,
    },
    "pPfm->ah.ih.m_nObjType == PARTICLE_TYPE_PFM_EXPLOSION",
    65536.0f,
    "nActiveParticles <= PARTICLES_MAX_COUNT",
    "nPfmParticles < PARTICLES_MAX_COUNT",
    {
        0.25f, 0.25f, 255.0f, 1.41421354f, 1.41421354f,
        1.41421354f, 0.5f,
    },
    "pihPlayer",
    "pPos",
    "pParticleSystem",
    "pDist",
    { 10000000.0f, 10.2399998f, 1.0f, 45.0f },
    "pParticle->m_pSource",
    "pParticle->m_pSource->m_Type == I_ANIMATED",
};
#endif
