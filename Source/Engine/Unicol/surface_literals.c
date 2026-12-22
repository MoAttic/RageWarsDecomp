#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Path finding, plane and polygon checks preserved in the earlier European builds. */

const struct {
    char sourcePath[56];
    char self[8];
    char collisionInfo[4];
    char trackGround[44];
    char useCollision[64];
} g_pathChecks = {
    "C:/Projects/DM/n64/Source/Engine/Unicol/PathFind.cpp",
    "pThis",
    "pCI",
    "pCI->dwFlags & COLLISIONFLAG_TRACKGROUND",
    "CGameObjectInstance__UseCollision((CGameObjectInstance*)pThis)",
};

const struct {
    char symbolFragment[4];
    f32 unit;
    char sourcePath[52];
    char minimumPoints[24];
    f32 units[4];
    char quad[24];
} g_planeChecks = {
    "PICK",
    1.0f,
    "C:/Projects/DM/n64/Source/Engine/Unicol/plane.cpp",
    "pPlane->m_nPoints >= 3",
    { 1.0f, 1.0f, 1.0f, 1.0f },
    "pPlane->m_nPoints == 4",
};

const struct {
    f32 limits[6];
    char sourcePath[56];
    f32 scales[7];
    char collision[12];
    char platform[12];
    char instance[8];
    char plane[8];
    char rising[28];
} g_platformChecks = {
    { 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 0.0f },
    "C:/Projects/DM/n64/Source/Engine/Unicol/PLTFMCOL.CPP",
    {
        4.65661287e-10f, 0.5f, 0.5f, 0.5f, 0.5f,
        2.0f, 2.0f,
    },
    "pCollide",
    "pPlatform",
    "pInst",
    "pPlane",
    "pCollide->m_vDelta.y > 0",
};

const struct {
    f32 scale;
    char sourcePath[56];
    char blockCount[40];
    char sortCount[36];
    f32 unit;
    char staticInstance[32];
    char vertexCount[28];
    char position[24];
    char cacheRange[36];
    char left[64];
    char right[64];
    char top[60];
    char bottom[68];
    char nearClip[64];
    char farClip[60];
    f32 factors[3];
    char endMarker[4];
} g_polygonChecks = {
    0.40959999f,
    "PICKC:/Projects/DM/n64/Source/Engine/Unicol/polycol.cpp",
    "CISet__GetBlockCount(pisGridSection)",
    "nPolyColSorts < MAX_POLY_COL_SORTS",
    1.0f,
    "pInst->ih.m_Type == I_STATIC",
    "nVerts <= VERTEX_CACHE_SIZE",
    "pos < VERTEX_CACHE_SIZE",
    "(nVerts + pos) <= VERTEX_CACHE_SIZE",
    "(dwCheckClip & CLIP_LEFT) == (pVertCache->dwClip & CLIP_LEFT)",
    "(dwCheckClip & CLIP_RIGHT) == (pVertCache->dwClip & CLIP_RIGHT)",
    "(dwCheckClip & CLIP_TOP) == (pVertCache->dwClip & CLIP_TOP)",
    "(dwCheckClip & CLIP_BOTTOM) == (pVertCache->dwClip & CLIP_BOTTOM)",
    "(dwCheckClip & CLIP_NEAR) == (pVertCache->dwClip & CLIP_NEAR)",
    "(dwCheckClip & CLIP_FAR) == (pVertCache->dwClip & CLIP_FAR)",
    { 0.699999988f, 0.699999988f, 0.100000001f },
    "eos",
};

const struct {
    u32 recordWords[2];
    char sourcePath[52];
    char self[8];
    char results[20];
    char closestInstance[36];
    char platform[12];
} g_unicolChecks = {
    { 0x94, 0xF000A00 },
    "C:/Projects/DM/n64/Source/Engine/Unicol/unicol.cpp",
    "pThis",
    "p_collision_results",
    "Collide.m_ClosestPlane.m_pInstance",
    "pPlatform",
};

const f32 g_planeScales[14] = {
    6.28318548f, 16.0f, 100.0f, 100.0f, 100.0f, 100.0f, 4.0f,
    4.0f, 4.0f, 4.0f, 1.0f, 4.0f, 1.0f, 4.0f,
};
#endif

#if defined(VERSION_EU_X)
const char g_pathNodeLimitFragment[8] = "MAX_NODE";
#endif
