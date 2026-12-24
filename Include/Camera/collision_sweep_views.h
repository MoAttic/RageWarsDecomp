#ifndef CAMERA_COLLISION_SWEEP_VIEWS_H
#define CAMERA_COLLISION_SWEEP_VIEWS_H
#include "types.h"
#include "Common/legacy_collision_actor.h"
#include "Common/group.h"
#include "Common/legacy_collision_actor.h"
#include "Common/motion_step.h"
#include "Common/sharedplayer.h"
typedef struct Access_s8_E6 Access_s8_E6;
typedef struct UnicolCurrentActorRoom UnicolCurrentActorRoom;
typedef struct VectorPair VectorPair;
typedef struct Group Group;
typedef struct CollisionSweepWork CollisionSweepWork;
typedef struct Access_s32_D0 Access_s32_D0;
typedef struct Access_s32_C4 Access_s32_C4;
typedef struct UnicolMotionSettings UnicolMotionSettings;
struct ActorMotion;
/**
 * How an actor's motion reacts to the ground and to other actors.
 * @behavior A moving actor collides with the ground and with instances as these flags and behaviors say.
 */
struct UnicolMotionSettings {
    s32 flags;
    u8 ground_behavior;
    u8 instance_behavior;
    u8 pad[2];
    s32 w[5];
};
/**
 * A word at offset 0xC4 of a collision actor.
 * @behavior A collision sweep reads that word through this layout.
 */
struct Access_s32_C4 {
    char pad[0xC4];
    s32 field;
};
/**
 * A word at offset 0xD0 of a collision actor.
 * @behavior A collision sweep reads that word through this layout.
 */
struct Access_s32_D0 {
    char pad[0xD0];
    s32 field;
};
/**
 * A group of actors with a lead and its members.
 * @behavior A collision sweep walks the members of a group starting from its lead.
 */
struct Group {
    void *lead;
    char pad4[0x24];
    char members[1];
};
/**
 * Two vectors, the start and the end of a sweep.
 * @behavior A collision sweep moves a point from the first vector to the second.
 */
struct VectorPair {
    CVector3 first;
    CVector3 second;
    char pad[8];
};
/**
 * Scratch space of one collision sweep.
 * @behavior A collision sweep keeps its working data here while it runs.
 */
struct CollisionSweepWork {
    char data[440];
};
/**
 * The room position of the actor being moved.
 * @behavior A collision sweep reads the room position of the current actor through this layout.
 */
struct UnicolCurrentActorRoom {
    u8 pad[216]; /* +0x0: src/Unicol_MoveActorWithCollision_CollisionSweepViews.c */
    s32 x; /* +0xD8: src/Unicol_MoveActorWithCollision_CollisionSweepViews.c */
    f32 y; /* +0xDC: src/Unicol_MoveActorWithCollision_CollisionSweepViews.c */
    s32 z; /* +0xE0: src/Unicol_MoveActorWithCollision_CollisionSweepViews.c */
};
/**
 * A byte at offset 0xE6 of a collision actor.
 * @behavior A collision sweep reads that byte through this layout.
 */
struct Access_s8_E6 {
    char pad[0xE6];
    s8 field;
};
struct Range;
extern s32 CCollision_TraceActorMotion(struct ActorMotion *object);
extern void CCollision_SetSweepRange(struct Range *range, f32 low, f32 mid, f32 high, f32 extra);

extern s32 CCollision_SweepUniformExtent(char *actorStorage, CVector3 startPosition, CVector3 endPosition, struct CCollisionInfo2_t *sweepSurfaceSettings, f32 sweepExtent);
#endif
