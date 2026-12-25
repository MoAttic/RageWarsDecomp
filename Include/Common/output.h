#ifndef COMMON_OUTPUT_H
#define COMMON_OUTPUT_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/motion_step.h"
#include "World/collision_records.h"
#include "Sched/sky_postscreenmessage.h"
typedef struct Instance Instance;
struct LevelActor;
struct CCollisionResults;
typedef struct CCollisionResults CCollisionResults;

struct Shared_World;

struct Polygon;
typedef struct Polygon Polygon;

extern float g_collisionSegmentPolygonSlackFactor;

/**
 * Collision polygon record of one surface test.
 *
 * @behavior Holds one candidate polygon with its surface response, up to four vertices and the hit found on it.
 * @invariant The layout is that of the contact record inside ActorMotion, from collisionState to interpolated.
 */
struct Polygon {
    /** Surface type. @behavior 1 is ground, 2 ceiling, 3 and 4 walls, 5 and 6 water surfaces. */
    s32 type;
    /** Fraction of the response the surface takes away. @behavior Copied from the collision settings. */
    f32 response; /* 0x04 */
    /** Response behaviour of a contact. @behavior Kind 7 contacts MUST be crossed only in front of the start. */
    s32 kind;
    /** Material of the surface. @behavior Set from the material of the traced element. */
    s32 category; /* 0x0C */
    /** Surface class bits. @behavior Copied from the flags of the traced mesh. */
    u32 flags; /* 0x10 */
    /** Number of vertices. @behavior MUST NOT exceed four. */
    s32 vertexCount; /* 0x14 */
    /** Polygon points. @behavior Only the first vertexCount entries are used. */
    CVector3 vertices[4]; /* 0x18 */
    /** Face normal. @behavior Segment tests hit only the side it points to. */
    CVector3 normal; /* 0x48 */
    /** Actor or element the surface belongs to. @behavior MAY be null. */
    void *input; /* 0x54 */
    /** Part index, -1 for none. @behavior Identifies the struck part of an actor. */
    s32 index; /* 0x58 */
    /** Part record of the hit. @behavior Copied with the rest of the record into the nearest hit. */
    BoxContactTransform part; /* 0x5C */
    /** Fraction along the segment. @behavior A nearer hit MUST have a smaller value. */
    f32 t; /* 0xCC */
    /** Hit point. @behavior Lies on the unshifted segment at fraction t. */
    CVector3 hit; /* 0xD0 */
};

struct Ray;
typedef struct Ray Ray;

/**
 * Ray of a segment against box or rectangle test.
 *
 * @behavior Gives the box tests the start, end and velocity of a moving actor's sweep and its nearest hit fraction.
 */
struct Ray {
    /** Sweep of the moving actor. @behavior The tests MUST NOT change it. */
    ActorMotion motion;
};

struct ActorMotion;
struct MotionContactResult;

typedef struct Polygon PolygonCCollisionTestRayCylinder;
typedef struct Polygon PolygonCCollisionTestSegmentPolygon;

struct CapsuleSweep;
struct CCollisionInfo2_t;
/**
 * The sweep of a moving actor as the polygon tests see it.
 *
 * @behavior Holds the sweep extents, settings, end points and the nearest polygon hit found so far.
 * @invariant The layout is that of ActorMotion up to its contact record, which nearest covers.
 */
struct CapsuleSweep {
    /** Moving actor. @behavior MAY be null. */
    void *actor; /* 0x00 */
    /** Non-zero when a zero distance must still be traced. @behavior Set before the trace. */
    s32 actorFlags; /* 0x04 */
    /** First sweep extent. @behavior Mesh traces space their offsets by it. */
    f32 sweepExtentFirst; /* 0x08 */
    /** Horizontal radius of the body. @behavior Zero radius and extent select the plain segment test. */
    f32 radius; /* 0x0C */
    /** Height of the body. @behavior Mesh traces spread their offsets over it. */
    f32 height; /* 0x10 */
    /** Base offset of the body. @behavior Set with the sweep range. */
    f32 bottom; /* 0x14 */
    /** Larger of reach and height plus a margin. @behavior World traces grow their bounds by it. */
    f32 sweepExtentLast; /* 0x18 */
    /** Body height scaled by a margin. @behavior Water and ceiling tests raise triangles by it. */
    f32 scaledSweepReach; /* 0x1C */
    /** Non-zero to slide along a wall behind the actor. @behavior Set by the movement solver. */
    s32 candidate; /* 0x20 */
    /** Non-zero while the body follows the ground. @behavior Set by the movement solver. */
    s32 grounded; /* 0x24 */
    /** Non-zero to apply gravity. @behavior Set by the movement solver. */
    s32 candidateIndex; /* 0x28 */
    /** Non-zero to integrate and respond to velocity. @behavior Set by the movement solver. */
    s32 orientationActive; /* 0x2C */
    /** Responses left before horizontal velocity stops. @behavior Counted down per response. */
    s32 horizontalTicks; /* 0x30 */
    /** Responses left before vertical velocity stops. @behavior Counted down per response. */
    s32 verticalTicks; /* 0x34 */
    /** Non-zero to toggle material flags on passing through. @behavior Set by the movement solver. */
    s32 transitionActive; /* 0x38 */
    /** Motion flags. @behavior Wall polygons take their type from them. */
    u32 flags; /* 0x3C */
    /** Collision response settings. @behavior MUST be valid while tracing. */
    struct CCollisionInfo2_t *surface; /* 0x40 */
    /** Sweep start. @behavior Segment tests start here. */
    CVector3 start; /* 0x44 */
    /** Sweep end. @behavior Segment tests end here. */
    CVector3 end; /* 0x50 */
    /** End minus start. @behavior Box tests step along it. */
    CVector3 velocity; /* 0x5C */
    /** Velocity scaled to the retreat distance. @behavior Set with the sweep. */
    CVector3 direction; /* 0x68 */
    /** Velocity of the actor in units per second. @behavior Ground projection scales it by friction. */
    CVector3 orientation; /* 0x74 */
    /** Length of velocity. @behavior Scales a hit fraction into the slack comparison. */
    f32 distance; /* 0x80 */
    /** Low corner of the start and end points. @behavior World traces cull by it. */
    CVector3 boundsMin; /* 0x84 */
    /** High corner of the start and end points. @behavior World traces cull by it. */
    CVector3 boundsMax; /* 0x90 */
    /** Minimum x, minimum z, maximum x, maximum z. @behavior World traces cull rectangles by it. */
    f32 horizontalBounds[4]; /* 0x9C */
    /** Triangle under the actor. @behavior MAY be null. */
    void *floorPolygon; /* 0xAC */
    /** Nearest polygon hit. @behavior A test MUST replace it only with a nearer hit. */
    Polygon nearest; /* 0xB0 */
};

typedef struct CapsuleSweep RayCCollisionTestRayCylinder;

struct Input;
/**
 * Trace state whose contact the collision result is filled from.
 *
 * @behavior Gives contact publication the contact record of a finished sweep.
 */
struct Input {
    /** Sweep and contact of the moving actor. @behavior Contact fields MUST be read after the trace. */
    ActorMotion motion;
};

struct CapsuleSweep;
typedef struct CapsuleSweep CapsuleSweep;


struct Shared_World;

extern float g_collisionSlackThreshold;

extern float g_collisionContactSlackFactor;


struct Polygon;


struct CapsuleSweep;


struct Range;
/**
 * Sweep extents at the start of a moving actor's sweep.
 *
 * @behavior The sweep range setup stores the actor's dimensions here.
 * @invariant The layout is that of the first words of ActorMotion.
 */
struct Range {
    /** Moving actor. @behavior The setup MUST NOT change it. */
    void *actor; /* 0x00 */
    /** Trace request word. @behavior The setup MUST NOT change it. */
    s32 actorFlags; /* 0x04 */
    /** Actor reach. @behavior Stored as the first sweep extent. */
    f32 low; /* 0x08 */
    /** Raw bits of the actor radius. @behavior Stored without conversion. */
    s32 count; /* 0x0C */
    /** Actor height. @behavior Stored as given. */
    f32 high; /* 0x10 */
    /** Base offset. @behavior Stored as given. */
    f32 extra; /* 0x14 */
    /** Last sweep extent. @behavior Set to the larger of reach and height plus a margin. */
    f32 limit; /* 0x18 */
};

struct LevelActor;
struct CCollisionResults;
struct Node75;
/**
 * Results of a collision move.
 *
 * @behavior Contact publication records the struck actors, contact points, flags and values here.
 */
struct CCollisionResults {
    /** First contacted actor. @behavior Null when no instance was hit. */
    struct LevelActor *instance0;
    /** Ground polygon of the first contacted actor. @behavior Null when there is none. */
    struct Node75 *instanceValue4;
    /** Contact point of the first actor. @behavior Valid while instance0 is set. */
    CVector3 vec8;
    /** Part index of the first actor, -1 for none. @behavior Selects a bone matrix. */
    s32 value;
    /** Part record of the struck actor. @behavior Written for part contacts. */
    BoxContactTransform block18;
    /** Secondary contacted actor. @behavior Null when there is none. */
    struct LevelActor *instance88;
    /** Ground polygon of the secondary actor. @behavior Set with instance88. */
    struct Node75 *instanceValue8C;
    /** Contact point of the secondary actor. @behavior Valid while instance88 is set. */
    CVector3 vec90;
    /** Flags of the contact record at 0xA0. @behavior Zero when there is none. */
    s32 contactFlags9C;
    /** Point of the material contact. @behavior Valid while contactFlags9C is set. */
    CVector3 materialContactPoint; /* 0xA0 */
    u8 padAC[4];
    /** Flags of the contact record at 0xB4. @behavior Zero when there is none. */
    s32 contactFlagsB0;
    /** Flags of the floor contact record at 0xB4. @behavior A particle MUST lie on the floor while they are set. */
    s32 contactFlagsB4; /* 0xB4 */
    /** Point of the floor contact. @behavior Valid while contactFlagsB4 is set. */
    CVector3 floorContactPoint; /* 0xB8 */
    /** Ground polygon of the third contact. @behavior Null when there is none. */
    struct Node75 *instanceValueC4;
    /** Third contact point. @behavior Valid while instanceValueC4 is set. */
    CVector3 vecC8;
    /** Material of the third contact. @behavior Set with vecC8. */
    s32 contactAuxValue;
    /** Velocity of the moving particle. @behavior Written by the particle update and read by its hit code. */
    CVector3 particleVelocity; /* 0xD8 */
    /** Point of the last contact. @behavior Written by every publication. */
    CVector3 vecE4; /* 0xE4 */
    /** Normal of the last contact. @behavior Written by every publication. */
    CVector3 vecF0; /* 0xF0 */
    /** Surface type of the last contact. @behavior Zero when there was none. */
    s32 typeFC;
    /** Surface class bits of the last contact. @behavior Written by every publication. */
    s32 contactValue;
};


struct Reusable;

struct CollisionSegmentSurface;
typedef struct CollisionSegmentSurface CollisionSegmentSurface;


struct CollisionSegmentSurface;
/**
 * A moving actor's sweep as the ground projection sees it.
 *
 * @behavior The projection moves the sweep end along the ground and damps the actor's velocity.
 */
struct CollisionSegmentSurface {
    /** Sweep of the moving actor. @behavior Its end point and velocity are modified. */
    ActorMotion motion;
};

struct Input;
typedef struct Input Input;

extern float g_collisionCylinderRangeMargin;



struct Reusable;


struct CapsuleSweep;

extern f32 g_collisionBounceOrientationDampingBase;
extern f32 g_collisionBounceRemainingFractionBase;
extern f32 g_collisionSlideOrientationDampingBase;
extern f32 g_collisionSlideRemainingFractionBase;
extern f32 g_collisionPreservedSlideFractionBase;
extern f32 g_collisionBlendedSlideDampingBase;
extern f32 g_collisionBlendedSlideFractionBase;
extern f32 g_collisionSurfaceGravityScale;
extern CVector3 Graphu64_ProjectVectorPreservingLength(CVector3 *,CVector3 *);
#endif
