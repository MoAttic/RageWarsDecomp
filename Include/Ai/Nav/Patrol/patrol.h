#ifndef AI_NAV_PATROL_PATROL_H
#define AI_NAV_PATROL_PATROL_H
#include "types.h"
#include "Common/small_records.h"

struct Clip;
/**
 * A patrol path clip with its mode and frame count.
 * @behavior A patrol walks the frames of a clip, and the mode tells whether it loops or turns around.
 */
struct Clip {
    s16 mode;
    s16 frames;
};
typedef struct Clip Clip;

struct PatrolActor;
extern void Nav_UpdatePatrolRoute(struct PatrolActor *actor);
#endif
