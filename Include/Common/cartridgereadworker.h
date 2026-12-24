#ifndef COMMON_CARTRIDGEREADWORKER_H
#define COMMON_CARTRIDGEREADWORKER_H
#include "types.h"
#include "Common/vector.h"
/**
 * Pitch ramp of a voice.
 *
 * @behavior Holds the packed start pitch, ramp pitch and target pitch, the step count and start delay, and the current
 *    ramp value with its step per frame.
 * @invariant The three u16 pitches are the high halves of floats; readers MUST expand them before use.
 */
typedef struct VoicePitchSweep {
    u16 heading; /* starting pitch in cents */
    u16 pitch; /* pitch the ramp starts from */
    u16 target; /* pitch the ramp ends at */
    s16 steps; /* frames of the ramp */
    s16 delay; /* frames before the ramp starts */
    f32 value; /* current ramp pitch */
    f32 step; /* change per frame */
} VoicePitchSweep;
/**
 * Volume ramp of a voice.
 *
 * @behavior Holds the packed start, ramp and target levels, the frame counts and the current level with its step.
 * @invariant The three u16 levels are the high halves of floats; readers MUST expand them before use.
 */
typedef struct VoiceGainSweep {
    u16 levels[3]; /* start, ramp start and target levels */
    s16 frames; /* frames of the ramp */
    u32 delayWord; /* start delay in the high half */
    f32 value; /* current level */
    f32 step; /* change per frame */
} VoiceGainSweep;
/**
 * Pan ramp of a voice.
 *
 * @behavior Holds the sweeping flag, the packed levels of the pan envelope, the frame counts and the current pan with
 *    its step.
 */
typedef struct VoicePanSweep {
    s32 active; /* nonzero while the pan sweeps */
    u16 levels[3]; /* key, start and end pans */
    s16 frames; /* frames of the sweep */
    s16 delay; /* frames before the sweep starts */
    f32 value; /* current pan */
    f32 step; /* change per frame */
} VoicePanSweep;
/**
 * One sound voice, playing or queued.
 *
 * @behavior Holds the sound handle slot and keys, the volume mix, position, attenuation curve, the pitch, volume and
 *    pan ramps, the state flags, the owning context and the volume scale.
 */
struct Voice {
    s32 soundHandleIndex; /* slot of the context handle table, -1 without one */
    s32 sound; /* play id shared by the records of one sound */
    s32 primaryKey; /* -1 marks a free record */
    s32 secondaryKey; /* serial of the voice */
    s32 key; /* frame the voice was started in */
    s32 delayFrames; /* frames left before a queued sound starts */
    s32 left; /* +0x18 */
    s32 right; /* +0x1C */
    s16 fxMix; /* effect send before the context offset */
    u16 unusedAfterFxMix; /* alignment half no code reads */
    f32 pitch; /* playback pitch ratio */
    s16 pan; /* 0 left, 64 center, 127 right */
    u16 unusedAfterPan; /* alignment half no code reads */
    f32 attenuation; /* probe 20261019T020116365530Z */
    f32 baseAttenuation; /* attenuation at start */
    f32 reservedFloat34; /* pitch factor, 1 until the pitch motion changes it */
    s16 priority; /* voice priority, higher survives stealing */
    s16 channel; /* exclusive key of the sound group */
    s16 variant; /* sound variant */
    u16 unusedAfterVariant; /* high half no code reads */
    s32 clearedBeforePosition; /* handle of a queued voice, -1 otherwise */
    CVector3 position; /* +0x44; probe 20261019T012703451174Z */
    s32 flag; /* address of a followed position, 0 for none */
    s8 distanceMode; /* attenuation curve, 0 to 2 */
    s32 clearedAfterDistanceMode; /* first pitch motion rate, cleared on reset */
    s32 clearedBeforeEnvelope; /* second pitch motion rate, cleared on reset */
    VoicePitchSweep pitchSweep; /* +0x60 */
    u16 envelope[3]; /* packed start, ramp start and target levels */
    s16 envelopeFrames; /* +0x7A; probe 20261019T012704137584Z */
    u32 envelopeExtra; /* start delay in the high half */
    f32 envelopeValue, envelopeStep; /* current volume ramp level and its change per frame */
    VoicePanSweep panSweep; /* +0x88 */
    s32 pending; /* frames left before the voice starts */
    s32 flags; /* state and sound flags */
    s32 soundId; /* sound id */
    s32 releasePending; /* nonzero releases the voice */
    struct GameAudioContext *context; /* +0xB0; probe 20261019T012703451174Z */
    s32 reservedWordB4; /* owner key of the sound */
    f32 reservedFloat; /* second pitch factor, the sound volume alpha at start */
    s32 reservedWordBC, fixedPosition, musicGainScalingEnabled; /* follow track flag, mix value for queued voices */
    f32 volumeScale; /* per sound volume scale */
};
typedef struct Voice Voice;
struct GameAudioContext;
/**
 * Voice pool of an audio context.
 *
 * @behavior Starts with the context that owns it, followed by 16 playing voices and one spare record.
 */
struct VoicePool {
    struct GameAudioContext *context; /* owning context */
    Voice voices[17]; /* 16 slots and the spare spatial record */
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
 * Cartridge read worker.
 *
 * @behavior Holds the cartridge read thread with its request and completion message queues, its stack and the
 *    available and pending request lists.
 */
struct CartridgeReadWorker {
    OSThread thread; /* worker thread */
    OSMesgQueue requestQueueStorage; /* +0x230, incoming read requests */
    OSMesg requestMessages[512]; /* +0x248, storage of the request queue */
    OSMesgQueue completionQueueStorage; /* +0xA48, PI transfer completions */
    OSMesg completionMessage; /* +0xA60, storage of the completion queue */
    u32 unusedBeforeStack; /* word no code reads */
    u8 stack[0x400]; /* osCreateThread stack top is &stack[sizeof(stack)] */
    u8 requests[0x5068 - 0xE68]; /* 528 read request slots of 32 bytes */
    IntrusiveList available; /* 0x5068, free request slots */
    IntrusiveList pending; /* 0x507C, request slots in flight */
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
 * Audio sample DMA window.
 *
 * @behavior Describes one window as a linked list node with a ROM base address, the frame it was used and its buffer.
 */
struct Window {
    struct Window *next; /* next window of the list */
    struct Window *prev; /* previous window of the list */
    u32 base; /* ROM address of the buffered range */
    u32 frame; /* audio frame of the last use */
    s32 buffer; /* address of the 0x300 byte buffer */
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
 * Cached copy of an audio block.
 *
 * @behavior Holds one entry as a linked list node with a lookup key, a countdown, a size and 128 bytes of cached data.
 */
struct CacheEntry {
    struct CacheEntry *next; /* next entry of the list */
    void *key; /* address of the source block */
    u16 state; /* frames the entry stays in use, 0 when idle */
    u16 size; /* bytes copied */
    s32 unusedBeforeData; /* word no code reads */
    char data[128]; /* copy of the block */
};


struct AudioDmaState;

struct CartridgeReadRequest;


struct CacheEntry;
typedef struct CacheEntry CacheEntry;



#include "Common/packed_callback_symbols.h"
#include "Common/packed_callback_symbols.h"
extern u32 g_audioWorkerEventCount;
#endif
