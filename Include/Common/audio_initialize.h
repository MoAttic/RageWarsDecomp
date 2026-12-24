#ifndef COMMON_AUDIO_INITIALIZE_H
#define COMMON_AUDIO_INITIALIZE_H
#include "types.h"
#include "Common/packed_callback_symbols.h"
/**
 * @behavior Audio task submitted to the RSP. Holds the type and flags plus address and size pairs for boot, code, data, stack, output, command list and yield buffers.
 */
typedef struct AudioTask {
    u32 type, flags;
    void *boot; u32 bootSize;
    void *code; u32 codeSize;
    void *codeData; u32 codeDataSize;
    void *stack; u32 stackSize;
    void *output; u32 outputSize;
    void *commands; u32 commandSize;
    void *yield; u32 yieldSize;
} AudioTask;
/**
 * @behavior Work item for one audio frame. Holds the sample buffer, the audio task, the reply message queue and the message pointer.
 */
typedef struct AudioWork {
    s16 *samples;
    u8 padBeforeTask[0x14]; AudioTask task;
    OSMesgQueue *queue;
    struct AudioWork *message;
    u8 padAfterMessage[0x10];
} AudioWork;
/**
 * @behavior Entry of the audio buffer cache. Holds next and previous links, a state word and the buffer pointer at offset 0x10.
 */
typedef struct AudioCacheEntry {
    struct AudioCacheEntry *next, *prev;
    u32 state;
    u8 padBeforeBuffer[4];
    void *buffer; /* +0x10: 80256880 allocator stores, entries stride 0x14. */
} AudioCacheEntry;
#include "Common/runtime_declarations.h"
#endif
