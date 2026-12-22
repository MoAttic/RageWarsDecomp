#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier collision diagnostics. The region water flag check spans separate sections. */

const struct {
    char symbolFragment[12];
    f32 scales[12];
    char sourcePath[52];
    char unreachable[8];
    f32 distances[7];
} g_collisionChecks = {
    "OBJECT_PICKU",
    {
        1.02400005f, 1.02400005f, 0.0666666701f, 1.0f, 15.0f,
        1.0f, 15.0f, 0.5f, 10.2399998f, 1.0f,
        1.0f, 1.0f,
    },
    "C:/Projects/DM/n64/Source/Engine/Unicol/collide.cpp",
    "FALSE",
    {
        10.2399998f, 10.2399998f, 30.7199993f, 0.204799995f, 1.0f,
        4.09600019f, 1.04857612f,
    },
};

const struct {
    char climbable[48];
    char cliff[36];
    char water[88];
    char region[8];
} g_surfaceChecks = {
    "pPlane->m_dwMaterialFlags & MATERIAL_CLIMBABLE",
    "pPlane->m_Type == PLANE_CLIFF_TYPE",
    "(pPlane->m_Type == PLANE_WATER_TYPE) || (pPlane->m_Type == PLANE_SHALLOW_WATER_TYPE)",
    "pRegion",
};

const struct {
    char waterFlagEnd[20];
    u32 recordWord;
    f32 limits[2];
    char sourcePath[52];
} g_instanceChecks = {
    "LAG_HASWATER\000\004.eos",
    0x940F,
    { -1.0f, 1.0f },
    "C:/Projects/DM/n64/Source/Engine/Unicol/instcol.cpp",
};

const struct {
    char unreachable[6];
    char sourcePath[70];
    char boomerangSource[24];
} g_jointCollisionSource = {
    "FALSE",
    "OBJECT_PICKUP_C:/Projects/DM/n64/Source/Engine/Unicol/jointcol.cpp",
    "pPlayerBoomerangSource",
};

const struct {
    char collision[12];
    char instance[8];
    char start[8];
    char bounds[12];
    char lastFrame[32];
    char animationInfo[20];
    f32 scales[2];
    char collisionInfo[4];
    char animationInstance[12];
    char effect[24];
    char instanceInfo[24];
} g_jointCollisionChecks = {
    "pCollide",
    "pInst",
    "pvStart",
    "pMoveBounds",
    "pInst->m_pmtLastFrameDrawMtxs",
    "anim object info",
    { 1.0f, 1.5f },
    "pCI",
    "pAnimInst",
    "pParticle->m_pEffect",
    "pAnimInst->ah.ih.m_pI",
};

const char g_regionFlagsFragment[8] = ">m_wFlag";

const f32 g_collisionScales[16] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 10.24f, 1.0f,
    10.24f, 1.0f, 1.0f, 1.0f, 10.24f, 10.24f, 1.0f, 0.0f,
};
#endif
