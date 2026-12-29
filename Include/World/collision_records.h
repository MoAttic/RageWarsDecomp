#ifndef WORLD_COLLISION_RECORDS_H
#define WORLD_COLLISION_RECORDS_H
#include "types.h"

/**
 * A 112 byte block of words.
 * @behavior Snapshot code MUST copy it as a whole.
 */
struct Block70 {
    /** The words of the block. @behavior MUST be copied in order. */
    s32 w[28];
};

typedef struct Block70 Block70;

#endif
