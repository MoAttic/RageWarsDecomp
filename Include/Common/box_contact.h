#ifndef COMMON_BOX_CONTACT_H
#define COMMON_BOX_CONTACT_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/ccollisioninfo2_t.h"
#include "Common/level_actor.h"
struct BoxContactActor;
struct BoxContactBone;
struct Shared_Particle;
/**
 * @behavior Stores a fixed point 4x4 bone matrix as a table of integer halves followed by a table of fraction halves.
 */
typedef struct BoxContactBone {
    s16 whole[4][4]; /**< Integer halves of the matrix elements; row 3 is the bone position. */
    u16 fraction[4][4]; /**< Fraction halves of the matrix elements. */
} BoxContactBone;
/**
 * A level actor as the box contact tests receive it.
 *
 * @behavior The tests read its kind, scale, transform, bone matrices, bounds, part mask and linked actor.
 * @invariant Starts at the first byte of a LevelActor.
 */
typedef struct BoxContactActor {
    LevelActor base; /**< The actor record; base.alternateAnimationMatrices addresses the BoxContactBone array. */
} BoxContactActor;
/**
 * @behavior Describes one collision part of a model with its eight box corners, a sphere radius, node data and the part mask it belongs to.
 * @invariant The layout is that of ModelBoneRecord.
 */
typedef struct BoxContactTransform {
    CVector3 corners[8]; /**< Corners of the part box in bone space. */
    f32 radius; /**< Radius of the sphere around the bone that encloses the part. */
    s8 parent; /**< Parent node index, -1 for a root. */
    u8 flags; /**< Node symbol bits. */
    u8 materialType; /**< Surface material of the node; selects the impact response. */
    f32 damageScaler; /**< Damage multiplier of a hit on the part. */
    u32 mask; /**< Bits tested against the actor's part mask. */
} BoxContactTransform;
/**
 * @behavior Records one contact result with its surface type, response, polygon, struck actor and the part transform that was hit.
 * @invariant The layout is that of the Polygon record inside ActorMotion.
 */
typedef struct BoxContactPolygon {
    s32 type; /**< Surface type. */
    f32 response; /**< Fraction of the response the surface takes away. */
    s32 kind; /**< Response behaviour of the contact. */
    s32 category; /**< Material of the surface. */
    s32 flags; /**< Surface class bits. */
    s32 vertexCount; /**< Number of polygon points in use. */
    CVector3 vertices[4]; /**< Points of the contacted polygon. */
    CVector3 normal; /**< Face normal. */
    struct BoxContactActor *actor; /**< Struck actor, MAY be null. */
    s32 index; /**< Struck part index, -1 for none. */
    BoxContactTransform transform; /**< Part record of the hit. */
    f32 t; /**< Fraction along the segment at the hit. */
    CVector3 hit; /**< Hit point. */
} BoxContactPolygon;
/**
 * @behavior Heads the part list of an animated shape with the byte stride of each part and the part count, followed by the part records.
 */
typedef struct BoxContactPartTable {
    s32 stride; /**< Byte distance between part records. */
    s32 count; /**< Number of part records. */
    u8 records[0]; /**< Variable-stride BoxContactTransform records follow the two-word header. */
} BoxContactPartTable;
/**
 * A moving sweep as the box contact tests see it.
 *
 * @behavior Holds the sweep settings, start, end, direction, bounds and slack, plus the nearest polygon hit found so far.
 * @invariant The layout is that of ActorMotion up to and including its contact record, which nearest covers.
 */
typedef struct BoxContactRay {
    struct Shared_Particle *projectile; /**< Moving actor; a particle when its kind byte is 2. */
    s32 actorFlags; /**< Non-zero when a zero distance must still be traced. */
    f32 sweepExtentFirst; /**< Reach of the actor. */
    f32 radius; /**< Horizontal radius of the body. */
    f32 height; /**< Height of the body. */
    f32 bottom; /**< Base offset of the body. */
    f32 sweepExtentLast; /**< Larger of reach and height plus a margin. */
    f32 scaledSweepReach; /**< Body height scaled by a margin. */
    s32 candidate; /**< Non-zero to slide along a wall behind the actor. */
    s32 grounded; /**< Non-zero while the body follows the ground. */
    s32 candidateIndex; /**< Non-zero to apply gravity. */
    s32 orientationActive; /**< Non-zero to integrate and respond to velocity. */
    s32 horizontalTicks; /**< Responses left before horizontal velocity stops. */
    s32 verticalTicks; /**< Responses left before vertical velocity stops. */
    s32 transitionActive; /**< Non-zero to toggle material flags on passing through. */
    u32 motionFlags; /**< Motion flags of the actor. */
    CCollisionInfo2_t *material; /**< Collision response settings of the sweep. */
    CVector3 start; /**< Sweep start. */
    CVector3 end; /**< Sweep end. */
    CVector3 direction; /**< End minus start. */
    CVector3 retreatDirection; /**< Direction scaled to the retreat distance. */
    CVector3 actorVelocity; /**< Velocity of the actor in units per second. */
    f32 slack; /**< Length of direction; scales a hit fraction into the slack comparison. */
    Box bounds; /**< Box around the start and end points. */
    f32 horizontalBounds[4]; /**< Minimum x, minimum z, maximum x, maximum z. */
    void *floorPolygon; /**< Triangle under the actor, MAY be null. */
    BoxContactPolygon nearest; /**< Nearest polygon hit. */
} BoxContactRay;
/**
 * @behavior Selects the visual effect spawned on contact with a kind, flags, a mode and a red, green and blue tint.
 */
typedef struct ContactEffectStyle {
    s16 kind; /**< Effect number. */
    s16 flags; /**< Effect option bits. */
    s8 mode; /**< Spawn mode. */
    s8 red; /**< Red tint. */
    s8 green; /**< Green tint. */
    s8 blue; /**< Blue tint. */
} __attribute__((aligned(4))) ContactEffectStyle;
#endif
