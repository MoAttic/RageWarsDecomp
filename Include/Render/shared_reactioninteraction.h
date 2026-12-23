#ifndef RENDER_SHARED_REACTIONINTERACTION_H
#define RENDER_SHARED_REACTIONINTERACTION_H
#include "types.h"
/**
 * One reaction to a hit.
 * @behavior Reaction code reads the source object, damage, magnitude, damage flags and shield from this record.
 */
struct Shared_ReactionInteraction {
    void* sourceObject;
    s32 damage;
    f32 magnitude;
    s32 damageFlags;
    s32 shield;
};
typedef struct Shared_ReactionInteraction Shared_ReactionInteraction;
#endif
