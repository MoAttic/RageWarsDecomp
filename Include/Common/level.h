#ifndef COMMON_LEVEL_H
#define COMMON_LEVEL_H
#include "types.h"
#include "Common/world.h"

typedef struct Level Level;

/**
 * World record whose trigger tables are dispatched.
 * @behavior Both record arrays MUST be walked by their matching counts.
 */
struct Level {
    /** The world record. @behavior Both record arrays and their counts MUST be read from it. */
    Shared_World world;
};

extern s32 Level_ToggleGameFlagOne(void);

#endif
