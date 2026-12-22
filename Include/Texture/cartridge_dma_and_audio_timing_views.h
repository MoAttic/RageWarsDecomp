#ifndef TEXTURE_CARTRIDGE_DMA_AND_AUDIO_TIMING_VIEWS_H
#define TEXTURE_CARTRIDGE_DMA_AND_AUDIO_TIMING_VIEWS_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/cartridgereadworker.h"
#include "Common/sky_layers.h"

typedef struct AudioInitializeTiming { u32 frequency, frameTime, samples; } AudioInitializeTiming;
struct Chunk {
    u32 source; /* cartridge device address */
    void *destination;
    s32 length;
    void *queue;
    s32 value;
};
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
struct SoundVoiceGroupRecord {
    s16 exclusiveKey;
    s16 priority;
    s16 reservedHalf;
    u16 flags;
};
struct Window;
/* The audio DMA state (libultra dmaNew pattern): the in-use and free cartridge read windows. */
struct AudioDmaState {
    u8 initialized;
    unsigned char padding_1[3];
    struct Window *firstUsed;
    struct Window *firstFree;
};
extern struct AudioDmaState g_audioDmaState;
typedef struct CacheCountdownEntry { struct CacheCountdownEntry *next; char pad4[4]; u16 state; } CacheCountdownEntry;

extern void Audiomgr_InitHeap(void);

void Textload_LoadTextureFrameTiles(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode);
#endif
