#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Animation checks and numeric tables from the earlier European executable. */

const struct {
    f32 timing[12];
    char sourcePath[52];
    char byteLabel[4];
    char bytePointer[8];
    char pointerLabel[4];
    char bounds[12];
    f32 scales[7];
    char floatIndex[20];
    char unsignedIndex[20];
} g_bitArrayLiterals = {
    {
        1.0f, 1.0f, 0.5f, 0.0f, 30.0f,
        0.0f, 30.0f, 0.0f, 1.0f, 2.14748365e+09f,
        30.0f, 0.0f,
    },
    "C:/Projects/DM/n64/Source/Engine/Anim/BitArray.cpp",
    "B",
    "BytePtr",
    "P",
    "Min > Max",
    {
        30.0f, 0.0f, 0.5f, 0.5f, 0.5f,
        0.5f, 0.5f,
    },
    "Index < pPAF->Size",
    "Index < pPAU->Size",
};

const struct {
    char sourcePath[64];
    char positiveIndex[8];
    char blockLimit[24];
    f32 frameConstants[57];
    char compressionType[32];
    char falseAssertion[8];
    f32 scales[21];
    char minimumFrames[16];
    char maximumFrames[20];
    char infoMinimum[24];
    char infoMaximum[28];
    char allocation[40];
    f32 limits[2];
    char locked[20];
} g_animationDecodeLiterals = {
    "CT_PICKUP_MPC:/Projects/DM/n64/Source/Engine/Anim/BulkyDcmp.cpp",
    "i > 0",
    "i <= pIS->m_BlockCount",
    {
        0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
        30.0f, 0.0f, 30.0f, 0.0f, 30.0f,
        0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
        30.0f, 0.0f, 30.0f, 0.0f, 30.0f,
        0.0f, 1.0f, 32767.0f, 32767.0f, 32767.0f,
        32767.0f, 32767.0f, 32767.0f, 32767.0f, 32767.0f,
        1.0f, 30.0f, 0.0f, 30.0f, 0.0f,
        30.0f, 0.0f, 30.0f, 0.0f, 30.0f,
        0.0f, 1.0f, 0.0f, 30.0f, 0.0f,
        30.0f, 0.0f, 30.0f, 0.0f, 30.0f,
        0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
        30.0f, 0.0f,
    },
    "FALSE && \"Bad Compression Type\"",
    "FALSE",
    {
        1.0f, -2000.0f, 2000.0f, -1.0f, 1.0f,
        1.0f, 1.0f, 0.00999999978f, 1.0f, 30.0f,
        30.0f, 30.0f, 30.0f, 30.0f, 30.0f,
        15.0f, 15.0f, 15.0f, 15.0f, 15.0f,
        15.0f,
    },
    "NewFrames > 0",
    "NewFrames < 1000",
    "pInfo->nNewFrames > 0",
    "pInfo->nNewFrames < 1000",
    "CISet__GetSize(isAnimNew) <= allocSize",
    { 1000.0f, 1.0f },
    "GAS_IsLocked(pThis)",
};

const struct {
    char sourcePath[60];
    char locked[20];
    f32 rotationConstants[4];
    char unlocked[24];
    char animation[12];
    char validInstance[64];
    char animations[8];
    char validData[88];
} g_animationStateLiterals = {
    "_VIPEReqC:/Projects/DM/n64/Source/Engine/Anim/GAState.cpp",
    "GAS_IsLocked(pThis)",
    { 3.14159274f, 32767.0f, 3.14159274f, 32767.0f },
    "!GAS_IsLocked(pThis)",
    "animation",
    "((DWORD)pThis >= 0x80000000) && ((DWORD)pThis <= 0x84000000)",
    "rpAnims",
    "((DWORD)pThis->pmeAnimData >= 0x80000000) && ((DWORD)pThis->pmeAnimData <= 0x84000000)",
};

const struct {
    char sourcePath[52];
    char validBlock[16];
    f32 constants[8];
    char blockLimit[28];
} g_trackBlockLiterals = {
    "C:/Projects/DM/n64/Source/Engine/Anim/PolyTrak2.cpp",
    "T->iBlock >= 0",
    {
        3.0f, 3.0f, 2.0f, 30.0f, 0.0f,
        1.0f, 1.0f, 1.0f,
    },
    "iBlock < POLYSIZE_ENTRIES",
};
/* The alternate image continues the signed index assertion in the asset segment. */
#if defined(VERSION_EU)
const char g_signedArrayIndexCheck[20] = "Index < pPAS->Size\000F";
#elif defined(VERSION_EU_X)
const char g_signedArrayIndexCheck[4] = "Inde";
#endif
#endif
