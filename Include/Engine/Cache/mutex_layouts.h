#ifndef ENGINE_CACHE_MUTEX_LAYOUTS_H
#define ENGINE_CACHE_MUTEX_LAYOUTS_H
#include "types.h"

typedef struct Object {
    char pad0[0x1C];
    s32 depth;
} Object;
#endif
