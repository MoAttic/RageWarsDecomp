#ifndef DATA_OVERLAYS_WEAPONSLOT_GAMECORE_WRITEPERIPHERALHANDLEWORD_RECORD_H
#define DATA_OVERLAYS_WEAPONSLOT_GAMECORE_WRITEPERIPHERALHANDLEWORD_RECORD_H
#include "types.h"
#include "Common/osviscale.h"
#if defined(VERSION_DE)
extern s32 g_peripheralAccessQueueInitialized;
#endif
#if defined(VERSION_US)
extern char g_createDataTextFragment_us[28];
#endif
#if defined(VERSION_EU)
extern char g_createDataTextFragment_eu[28];
#endif
#if defined(VERSION_DE)
extern float g_createDataUnitRangeWords_de[7];
extern __OSViContext g_viDataZeroWords[2];
#endif
#if !(defined(VERSION_US_REV1)) && defined(VERSION_DE)
extern __OSViContext * g_osViGetCurrentFramebufferPointers[4];
#endif
#if defined(VERSION_US)
extern s32 g_audioClockRate;
extern s32 g_audioAbortdisktransferDataConstantWords;
extern void * __osActiveQueue_CreatemesgqueueData[1];
#endif
#endif
