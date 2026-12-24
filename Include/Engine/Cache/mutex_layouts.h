#ifndef ENGINE_CACHE_MUTEX_LAYOUTS_H
#define ENGINE_CACHE_MUTEX_LAYOUTS_H
#include "types.h"

/**
 * A recursive style lock made of a message queue, its slot and a depth count.
 *
 * @behavior A task that finds depth above one MUST wait for a message on the queue.
 */
typedef struct Object {
    /** Queue on which waiters block. */
    OSMesgQueue queue;
    /** Single message backing store of the queue. */
    OSMesg message;
    /** Number of holders and waiters. */
    s32 depth;
} Object;
#endif
