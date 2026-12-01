#if defined(VERSION_US_REV1)





































































































































































#include "Game/builddirectionmatrix.h"


#include "Graphu64/graphu64_getangledistance.h"






























s32 g_weaponHandMirrorX = 0;

s32 g_weaponHandMirrorY = 0;

s32 g_weaponHandMirrorZ = 0;

s32 g_weaponHandMirrorZeroTail[2] = { 0, 0 };

f32 k_PlayeraiInitializeplayerhealthNegativeOffset = -3.0f;

f32 g_playerTargetFacingEaseRate = 0.35f;

f32 g_playerReactionReserveApproachRate = 0.00625f;

u32 g_playerReactionReserveApproachRateLinkerFill[2] = {
    0xFFFFFFFF, 0xFFFF0000,
};

f32 k_PlayeraiInitializeplayerhealthUnit = 1.0f;

struct WeaponAnimationChoice g_weaponAnimationChoicesA[5] = {
    { 20210, 10 }, { 20220, 10 }, { 20230, 10 }, { 20240, 10 }, { -1, 0 },
};

struct WeaponAnimationChoice g_weaponAnimationChoicesB[5] = {
    { 20550, 10 }, { 20551, 10 }, { 20552, 10 }, { 20553, 10 }, { -1, 0 },
};

struct WeaponAnimationChoice g_weaponAnimationChoicesC[5] = {
    { 20510, 10 }, { 20520, 10 }, { 20530, 10 }, { 20540, 10 }, { -1, 0 },
};
#endif
