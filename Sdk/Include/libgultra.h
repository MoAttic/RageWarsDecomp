#ifndef LIBGULTRA_H
#define LIBGULTRA_H

#include "types.h"
extern int Libultra_SendDebugLinkIdentification(void);

extern s32 Libultra_ReceiveDebugLinkMemory(void);

extern s32 Libultra_SendDebugLinkMemory(void);


extern u32 Libultra_ExchangeDebugLinkStrings(u8 *firstString, u8 *secondString);

extern int Libultra_SubmitDebugLinkBlock(void * stream, int elementBytes, int elementCount, int requestCode);

extern u32 Libultra_ExchangeDebugLinkWords(u32 firstWord, u32 secondWord, u32 thirdWord);

extern u32 Libultra_ExchangeDebugLinkWord(u32 requestWord);

extern s32 Libultra_SendDebugLinkString(u8 *text);

#include "Common/runtime_declarations.h"
#include "Common/sequence_timing.h"


#include "Common/sound_player_parameter_events.h"
extern void _handleEvent(ALSndPlayer * sndp, union ALSndpEvent * event);

extern s32 _sndpVoiceHandler(void *node);

extern s32 readVarLen(ALSeq *);
extern const float g_sequenceMicrosecondScale;
extern s32 readVarLen(struct ALSeq_s *sequence);


#include "Common/alparam_s.h"
extern void init_lpfilter(AudioLowPassFilter *lp);

extern int __osDpDeviceBusy(void);

#include <Pr/abi.h>

extern s32 g_serialDmaAssertText;
extern const char s_sirawdmaText[14];
#include "types.h"
#include "Common/cartridgereadworker.h"
extern s32 __osAiDeviceBusy(void);
struct ListLink;
#include <Pr/libaudio.h>
extern void Seqplayer_ReleaseSequenceVoice(ALSeqPlayer *voicePool, void *voice);
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
extern int __osSpDeviceBusy(void);

#endif
