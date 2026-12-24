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

/**
 * Limit record of a collision segment.
 * @behavior The projection MUST fade the segment by one minus the limit.
 */
struct CollisionSegmentLimit {
    /** Words the projection does not read. @behavior Readers MUST NOT depend on them. */
    s32 unusedBeforeValue[4];
    /** Fade limit. @behavior A limit above one MUST remove the motion. */
    f32 value;
};

typedef struct CollisionSegmentLimit CollisionSegmentLimit;

#endif
