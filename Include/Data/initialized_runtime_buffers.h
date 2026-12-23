#ifndef DATA_INITIALIZED_RUNTIME_BUFFERS_H
#define DATA_INITIALIZED_RUNTIME_BUFFERS_H
#include "types.h"

/**
 * These ROM images occupy memory reused for runtime buffers. The word view retains the linker's original address relocations; the other view describes the byte names or 64-bit-aligned OS/RSP storage used after initialization.
 * @behavior The yield buffer is read as initialized words at startup and as 64 bit RSP storage afterwards.
 */
typedef union GraphicsTaskYieldBufferImage {
    u32 initialized[1280];
    u64 yield[640];
} GraphicsTaskYieldBufferImage;

/**
 * ROM image of the audio worker stack.
 * @behavior The audio worker stack is read as initialized words at startup and as 64 bit stack storage afterwards.
 */
typedef union AudioWorkerStackImage {
    u32 initialized[2560];
    u64 stack[1280];
} AudioWorkerStackImage;

#endif
