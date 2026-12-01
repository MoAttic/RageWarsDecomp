#if defined(VERSION_US_REV1)





























































#include "Common/aiprofile.h"

























struct {
    s32 g_collisionMovementCount;
    s32 g_collisionPeakMovementCount;
    s32 g_collisionSweepCount;
    s32 g_collisionPeakSweepCount;
    s32 g_cinemaLastUpdatedFrame;
    u8 retainedFloatWords[12];
} g_gameObjectMoveToXzKeepHeightRetainedWords __attribute__((aligned(4))) = {
    0,
    0,
    0,
    0,
    -1,
    { 0x3f, 0xc7, 0x4f, 0x67, 0x3f, 0xc7, 0x2f, 0x5e, 0x3f, 0xc7, 0xf, 0x55 }
};

struct {
    u8 retainedFloatWord[4];
} g_weaponSlotNearQuarterTurnRadians __attribute__((aligned(4))) = {
    { 0x3F, 0xC8, 0x0F, 0x9A }
};
#endif
