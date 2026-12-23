#ifndef ENGINE_CACHE_MUTEX_LAYOUTS_H
#define ENGINE_CACHE_MUTEX_LAYOUTS_H
#include "types.h"

/**
 * Minimal view of an object that carries a depth word.
 *
 * @behavior Skips 0x1C bytes and exposes the depth value at offset 0x1C.
 */
typedef struct Object {
    char pad0[0x1C];
    s32 depth;
} Object;
#endif
