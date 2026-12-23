#ifndef COMMON_MEMORY_STREAM_BUFFER_H
#define COMMON_MEMORY_STREAM_BUFFER_H
#include "types.h"

struct MemoryStreamBuffer;


struct MemoryStreamBuffer;
typedef struct MemoryStreamBuffer MemoryStreamBuffer;


/**
 * @behavior In-memory stream buffer with a data pointer, byte cursor, size, open state and ready flag.
 */
struct MemoryStreamBuffer {
    u8 *data;
    s32 cursor;
    s32 size;
    s32 opened;
    s32 ready;
};
extern struct MemoryStreamBuffer g_stdioResourceStream;


extern int g_stdioFormattedLength;



extern int g_stdioArgumentWriteCallback;


extern int g_stdioScratchCallback;



extern int g_stdioWriteCallback;




extern int g_stdioResourceOpenCount;
#endif
