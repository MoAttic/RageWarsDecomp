#ifndef LIBULTRA_H
#define LIBULTRA_H
#include "types.h"
#include "Common/player_pool_and_inode_cache_views.h"
extern char Action_ClearBreakableState_Address[];
struct ALVoiceState_s *__mapVoice(ALSeqPlayer *sequencePlayer, u8 noteKey, u8 noteVelocity, u8 midiChannel);
s32 _allocatePVoice(void *synth, void **selectedVoice, s16 requestedPriority);
extern void __assert(const char *exp, const char *filename, s32 line);
u32 __osContRamRead(s32 completionQueue, s32 channel, u16 blockAddress, u8 *outputData);
u32 __osContRamWrite(s32 completionQueue, s32 channel, u16 blockAddress, u8 *inputData, s32 forceWrite);
extern s32 osPiGetCmdQueue(void);
/**
 * Reads one word from the cartridge bus without the PI manager.
 * @behavior MUST wait until the peripheral interface is idle.
 * @param deviceOffset offset from the cartridge base
 * @param outputWord receives the word
 * @return 0
 */
extern s32 osPiRawReadIo(s32 deviceOffset, s32 *outputWord);
extern int __osSiDeviceBusy(void);
void __osDequeueThread(void **listHead, void *node);
extern s32 corrupted_init(OSPfs*pfs, __OSInodeCache*cache);
s32 __osPfsGetStatus(void *queue, int channel);
extern char Turret_Anim_ACTIVATE_Address[];
#endif
