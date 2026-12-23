#ifndef WORLD_COLLISION_RECORDS_H
#define WORLD_COLLISION_RECORDS_H
#include "types.h"

/**
 * A 112 byte block of words.
 * @behavior Collision code copies the block as 28 words.
 */
struct Block70 {
    s32 w[28];
};

typedef struct Block70 Block70;

/**
 * Limit value of a collision segment.
 * @behavior Collision code reads the limit value through this layout.
 */
struct CollisionSegmentLimit {
    char pad[0x10];
    f32 value;
};

typedef struct CollisionSegmentLimit CollisionSegmentLimit;

#endif
