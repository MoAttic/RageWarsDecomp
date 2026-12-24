#ifndef COMMON_CARTRIDGEREADWORKER_H
#define COMMON_CARTRIDGEREADWORKER_H
#include "types.h"
#include "Common/vector.h"
/**
 * @behavior Holds one playing sound voice with its sound handle and keys, stereo levels, attenuation, priority, position, envelope and release flags.
 */
struct Voice {
    s32 soundHandleIndex;
    s32 sound;
    s32 primaryKey;
    s32 secondaryKey;
    s32 key;
    s32 resetWord;
    s32 left; /* +0x18 */
    s32 right; /* +0x1C */
    u8 padBeforeAttenuation[0xC];
    f32 attenuation; /* probe 20261019T020116365530Z */
    f32 baseAttenuation;
    f32 reservedFloat34;
    s16 priority;
    s16 channel;
    s32 unusedAfterChannel;
    s32 clearedBeforePosition;
    CVector3 position; /* +0x44; probe 20261019T012703451174Z */
    s32 flag;
    s8 distanceMode;
    u8 padAfterDistanceMode[3];
    s32 clearedAfterDistanceMode;
    s32 clearedBeforeEnvelope;
    u8 padBeforeEnvelope[0x14];
    u16 envelope[3];
    s16 envelopeFrames; /* +0x7A; probe 20261019T012704137584Z */
    u32 envelopeExtra;
    f32 envelopeValue, envelopeStep;
    u8 padBeforePending[0x18];
    s32 pending;
    s32 flags;
    s32 soundId;
    s32 releasePending;
    struct GameAudioContext *context; /* +0xB0; probe 20261019T012703451174Z */
    s32 reservedWordB4;
    f32 reservedFloat;
    s32 reservedWordBC, fixedPosition, musicGainScalingEnabled;
    f32 volumeScale;
};
typedef struct Voice Voice;
struct GameAudioContext;
/**
 * @behavior Pool of seventeen voices that starts with the audio context which owns them.
 */
struct VoicePool {
    struct GameAudioContext *context;
    Voice voices[17];
};
typedef struct VoicePool VoicePool;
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
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include <Pr/os_internal_reg.h>
#include <Pr/os_internal_si.h>
#include "Common/sound_player_parameter_events.h"
#include "Common/albank_s.h"
#include "Common/runtime_declarations.h"
#include "Common/vector.h"
#include "Common/resident_event_handler.h"
struct Chunk;

struct CartridgeReadWorker;
/**
 * @behavior Holds the cartridge read thread with its request and completion message queues, its stack and the available and pending request lists.
 */
struct CartridgeReadWorker {
    u8 reserved[0x230];
    OSMesgQueue requestQueueStorage; /* +0x230 */
    OSMesg requestMessages[512]; /* +0x248 */
    OSMesgQueue completionQueueStorage; /* +0xA48 */
    OSMesg completionMessage; /* +0xA60 */
    u32 unusedBeforeStack;
    u8 stack[0x400]; /* osCreateThread stack top is &stack[sizeof(stack)] */
    u8 requests[0x5068 - 0xE68];
    IntrusiveList available; /* 0x5068 */
    IntrusiveList pending; /* 0x507C */
};






struct SoundVoiceGroupRecord;

struct Chunk;



extern int g_audioCommandBufferIndex;


extern int g_audioCacheEntryAllocCount;

struct CartridgeReadRequest;




struct Chunk;
struct Queue;

extern u32 Sound_GetSampleDmaWindowAddress(s32 offset, s32 length);

struct Window;
typedef struct Window Window;


extern int g_audioSampleRomBase;

struct Chunk;

struct SoundVoiceGroupRecord;

struct Window;
/**
 * @behavior Describes one audio sample DMA window as a linked list node with a ROM base address, the frame it was used and its buffer.
 */
struct Window {
    struct Window *next;
    struct Window *prev;
    u32 base;
    u32 frame;
    s32 buffer;
};

struct GameAudioContext;
struct Voice;




extern int g_cartridgeReadWorkerPriority;

struct Voice;



struct CartridgeReadWorker;
typedef struct CartridgeReadWorker CartridgeReadWorker;

extern struct Window *g_audioDmaUsedWindowHead[];
extern u32 g_audioTaskFrameIndex;
extern u32 g_audioDmaPendingReadCount;


struct AudioDmaState;

struct CacheEntry;
/**
 * @behavior Holds one audio cache entry as a linked list node with a lookup key, a state, a size and 128 bytes of cached data.
 */
struct CacheEntry {
    struct CacheEntry *next;
    void *key;
    u16 state;
    u16 size;
    s32 padC;
    char data[128];
};


struct AudioDmaState;

struct CartridgeReadRequest;


struct CacheEntry;
typedef struct CacheEntry CacheEntry;



#include "Common/packed_callback_symbols.h"
#include "Common/packed_callback_symbols.h"
extern u32 g_audioWorkerEventCount;
#endif
