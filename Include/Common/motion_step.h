#ifndef COMMON_MOTION_STEP_H
#define COMMON_MOTION_STEP_H
#include "types.h"
#include "Common/ccollisioninfo2_t.h"
#include "Common/sharedplayer.h"
#include "Common/box_contact.h"
struct CCollisionInfo2_t;
/**
 * Contact words at the start of the contact record of a moving object.
 * @behavior Contact result that begins at ActorMotion.collisionState, also passed by the collision resolver to the contact flag helpers.
 */
typedef struct MotionContactResult {
    s32 state; /* 0x00: surface type of the contact, 0 when there is none */
    f32 damping; /* 0x04: fraction of the response the surface takes away */
    s32 mode; /* 0x08: response behaviour: 1 or 8 stop, 2 slide, 3 bounce, 4 keep speed, 5 blend, 6 resolve, 7 pass */
    s32 material; /* 0x0C: material of the contacted surface; 7 and 8 set motion material flags */
    s32 flags; /* 0x10: surface class bits of the contact */
} MotionContactResult;
/**
 * State of one swept movement of an actor.
 * @behavior Movement solver state of one actor, with its sweep extents, start and end points, velocity, contact record, bounds and interpolated position.
 * @invariant The words from collisionState to interpolated form one collision polygon record that the segment tests write.
 */
typedef struct ActorMotion {
    void *actor; /* 0x00: moving actor, or NULL */
    s32 actorFlags; /* 0x04: non-zero when a zero distance must still be traced */
    f32 sweepExtentFirst; /* 0x08: first sweep extent; the reach of the actor */
    f32 radius; /* 0x0C: horizontal radius of the body */
    f32 height; /* 0x10: height of the body */
    f32 bottom; /* 0x14: base offset of the body */
    f32 sweepExtentLast; /* 0x18: larger of reach and height plus a margin */
    f32 scaledSweepReach; /* 0x1C: body height scaled by a margin, used by ceiling and floor tests */
    s32 candidate; /* 0x20: non-zero to slide along a wall found behind the actor */
    s32 grounded; /* 0x24: non-zero while the body follows the ground and may step up */
    s32 candidateIndex; /* 0x28: non-zero to apply gravity */
    s32 orientationActive; /* 0x2C: non-zero to integrate and respond to velocity */
    s32 horizontalTicks; /* 0x30: responses left before horizontal velocity stops */
    s32 verticalTicks; /* 0x34: responses left before vertical velocity stops */
    s32 transitionActive; /* 0x38: non-zero to toggle material flags when passing through */
    u32 flags; /* 0x3C: motion flags of the actor */
    struct CCollisionInfo2_t *surface; /* 0x40: collision response settings of the sweep */
    CVector3 start; /* 0x44: sweep start */
    CVector3 end; /* 0x50: sweep end */
    CVector3 velocity; /* 0x5C: end minus start */
    CVector3 direction; /* 0x68: velocity scaled to the retreat distance */
    CVector3 orientation; /* 0x74: velocity of the actor in units per second */
    f32 distance; /* 0x80: length of velocity */
    CVector3 boundsMin; /* 0x84: low corner of the start and end points */
    CVector3 boundsMax; /* 0x90: high corner of the start and end points */
    f32 horizontalBounds[4]; /* 0x9C: minimum x, minimum z, maximum x, maximum z */
    void *floorPolygon; /* 0xAC: triangle under the actor, or NULL */
    s32 collisionState; /* 0xB0: surface type of the nearest contact, 0 when there is none */
    f32 damping; /* 0xB4: fraction of the response the surface takes away */
    s32 mode; /* 0xB8: response behaviour of the contact */
    s32 material; /* 0xBC: material of the contacted surface */
    s32 contactFlags; /* 0xC0: surface class bits of the contact */
    s32 contactCount; /* 0xC4: number of contact points */
    CVector3 contacts[4]; /* 0xC8: points of the contacted polygon */
    CVector3 normal; /* 0xF8: normal of the contact */
    struct LevelActor *specialCandidate; /* 0x104: contacted actor, skipped as a special candidate */
    s32 contactIndex; /* 0x108: part index of the contacted actor, -1 for none */
    BoxContactTransform contactPart; /* 0x10C: part record of the contacted actor */
    f32 blend; /* 0x17C: fraction of the sweep at the nearest contact */
    CVector3 interpolated; /* 0x180: point of the nearest contact */
    CVector3 rememberedNormal; /* 0x18C: contact normal stored to recognise a repeated face */
    CVector3 position; /* 0x198: position after the response */
    CVector3 projectedOrientation; /* 0x1A4: velocity after the response */
} ActorMotion;
#endif
