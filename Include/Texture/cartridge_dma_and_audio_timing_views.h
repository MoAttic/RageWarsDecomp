#ifndef TEXTURE_CARTRIDGE_DMA_AND_AUDIO_TIMING_VIEWS_H
#define TEXTURE_CARTRIDGE_DMA_AND_AUDIO_TIMING_VIEWS_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/cartridgereadworker.h"
#include "Common/sky_layers.h"
typedef struct AudioDmaState AudioDmaState;
typedef struct SoundVoiceGroupRecord SoundVoiceGroupRecord;
typedef struct CartridgeReadRequest CartridgeReadRequest;
typedef struct Chunk Chunk;

/**
 * Timing of the audio initialization.
 * @behavior Audio setup reads the frequency, frame time and sample count from this record.
 */
typedef struct AudioInitializeTiming { u32 frequency, frameTime, samples; } AudioInitializeTiming;
/**
 * One cartridge read chunk.
 * @behavior The loader reads the source address, destination, length, queue and value of a chunk from this record.
 */
struct Chunk {
    u32 source; /* cartridge device address */
    void *destination;
    s32 length;
    void *queue;
    s32 value;
};
/**
 * Queued cartridge read.
 * @behavior The cartridge reader reads the device address, buffer, size, reply and links of a request from this record.
 */
struct CartridgeReadRequest {
    u32 devAddr;
    void *buffer;
    s32 size;
    void *replyQueue;
    void *replyMsg;
    s32 active; /* 0x14 */
    void *next;
    void *prev;
};
/**
 * Voice group of a sound.
 * @behavior The voice allocator reads the exclusive key, priority and flags of a group from this record.
 */
struct SoundVoiceGroupRecord {
    s16 exclusiveKey;
    s16 priority;
    s16 reservedHalf;
    u16 flags;
};
struct Window;
/**
 * The audio DMA state (libultra dmaNew pattern): the in-use and free cartridge read windows.
 * @behavior The audio DMA code keeps the lists of used and free read windows in this record.
 */
struct AudioDmaState {
    u8 initialized;
    unsigned char padding_1[3];
    struct Window *firstUsed;
    struct Window *firstFree;
};
extern struct AudioDmaState g_audioDmaState;
/**
 * Cache entry with a countdown.
 * @behavior The cache walks the entries by their next link and reads their state.
 */
typedef struct CacheCountdownEntry { struct CacheCountdownEntry *next; char pad4[4]; u16 state; } CacheCountdownEntry;

extern void Audiomgr_InitHeap(void);

void Textload_LoadTextureFrameTiles(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode);
#endif
