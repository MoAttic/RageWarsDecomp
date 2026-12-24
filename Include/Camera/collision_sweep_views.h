#ifndef CAMERA_COLLISION_SWEEP_VIEWS_H
#define CAMERA_COLLISION_SWEEP_VIEWS_H
#include "types.h"
#include "Common/legacy_collision_actor.h"
#include "Common/group.h"
#include "Common/legacy_collision_actor.h"
#include "Common/motion_step.h"
#include "Common/sharedplayer.h"
typedef struct VectorPair VectorPair;
typedef struct Group Group;
typedef struct CollisionSweepWork CollisionSweepWork;
typedef struct UnicolMotionSettings UnicolMotionSettings;
struct ActorMotion;
/**
 * How an actor's motion reacts to the ground and to other actors.
 * @behavior A moving actor collides with the ground and with instances as these flags and behaviors say.
 */
struct UnicolMotionSettings {
    s32 flags; /* motion and collision flags */
    u8 ground_behavior; /* how the actor reacts to the ground */
    u8 instance_behavior; /* how the actor reacts to other instances */
    s32 w[5]; /* remaining settings words, saved and restored whole */
};
/**
 * A group of actors with a lead and its members.
 * @behavior A collision sweep walks the members of a group starting from its lead.
 */
struct Group {
    void *lead; /* first actor of the group */
    char pad4[0x24];
    char members[1]; /* start of the member message pools */
};
/**
 * Two vectors, the start and the end of a sweep.
 * @behavior A collision sweep moves a point from the first vector to the second.
 */
struct VectorPair {
    CVector3 first; /* sweep start */
    CVector3 second; /* sweep end */
    char pad[8]; /* stack space no code reads; the sweep frames depend on its size */
};
/**
 * Scratch space of one collision sweep.
 * @behavior A collision sweep keeps its working data here while it runs.
 */
struct CollisionSweepWork {
    char data[440]; /* working storage of the sweep */
};
struct Range;
extern s32 CCollision_TraceActorMotion(struct ActorMotion *object);
extern void CCollision_SetSweepRange(struct Range *range, f32 low, f32 mid, f32 high, f32 extra);

extern s32 CCollision_SweepUniformExtent(char *actorStorage, CVector3 startPosition, CVector3 endPosition, struct CCollisionInfo2_t *sweepSurfaceSettings, f32 sweepExtent);
#endif
