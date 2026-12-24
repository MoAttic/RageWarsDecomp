#if defined(VERSION_EU_X)

#include "Engine/Cache/cache.h"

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
    { 0x3f, 0xc6, 0xcf, 0x43, 0x3f, 0xc6, 0xaf, 0x3a, 0x3f, 0xc6, 0x8f, 0x30 }
};
#endif

#if defined(VERSION_US)

#include "Engine/Cache/cache.h"

struct {
    s32 g_collisionMovementCount;
    s32 g_collisionPeakMovementCount;
    s32 g_collisionSweepCount;
    s32 g_collisionPeakSweepCount;
    s32 g_cinemaLastUpdatedFrame;
    u8 retainedParticleTagText[12];
} g_gameObjectMoveToXzKeepHeightRetainedWords __attribute__((aligned(4))) = {
    0,
    0,
    0,
    0,
    -1,
    { 0x50, 0x41, 0x52, 0x54, 0x49, 0x43, 0x4c, 0x45, 0x5f, 0x49, 0x4d, 0x50 }
};
#endif
