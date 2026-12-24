#ifndef ANIM_COLLISION_RAY_H
#define ANIM_COLLISION_RAY_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/resident_event_handler.h"
#include "Common/output.h"
#include "Ai/cbarrel.h"
#include "Common/rendersortrecord.h"
#include "Common/motion_step.h"
#include "Common/level_actor.h"
#include "Engine/graphics_math.h"
struct ContextB0;
struct ElementE8;
struct MatrixF;
struct Ray180;
struct CCollisionInfo2_t;
struct StaticModelAnimationDescriptor;

/**
 * Ray of a world element collision query.
 * @behavior A ray collision query reads the sweep of the moving actor and records the nearest hit in the same record.
 */
struct Ray180 {
    ActorMotion motion; /* moving actor whose sweep is the ray */
};

struct EntryC;
typedef struct EntryC EntryC;

/**
 * Placed scene object as a collision element of a model.
 * @behavior Ray tests read the element's transform, resource, bounding box and flags through this layout.
 */
struct ElementE8 {
    s8 state; /* 0x00: placement state */
    s8 type; /* 0x01: object type */
    u8 pad02[2]; /* 0x02: reset by Insthdr_ResetInstanceRenderIndices, not read by collision code */
    u16 id; /* 0x04: placement id */
    CVector3 position; /* 0x08: world position */
    void *segment; /* 0x14: segment of the object */
    struct StaticModelAnimationDescriptor *descriptor; /* 0x18: animation description */
    s32 owner; /* 0x1C: owner of the object */
    void **block; /* 0x20: cached resource block */
    Mtx fixedTransform; /* 0x28: fixed point placement matrix */
    MatrixF transform; /* 0x68: placement and attachment transform */
    s32 renderIndex; /* 0xA8: render index, -1 until drawn */
    s32 renderState[2]; /* 0xAC: words cleared during placement */
    void **resource; /* 0xB4: mesh resource, or NULL for an element without a mesh */
    Box box; /* 0xB8: world bounds */
    s32 placementFlags; /* 0xD0: flag word set at placement */
    s32 surfaceType; /* 0xD4: surface selection of the placement */
    u16 flags; /* 0xD8: element flags; 0x10 excludes the element from ray tests */
    u8 colorFrame; /* 0xDA: colour animation frame */
    u32 timer; /* 0xDC: object timer */
    s8 fade; /* 0xE0: signed distance fade */
};

struct ElementE8;
typedef struct ElementE8 ElementE8;

struct Hit8;
/**
 * A ray hit on an element.
 * @behavior A ray test reports the element it hit and the distance along the ray.
 */
struct Hit8 {
    struct ElementE8 *element; /* element the ray hit */
    f32 t; /* fraction along the ray */
};

extern float g_frontPlaneIntersectionFallbackFraction;

struct ActorCPlatformCollisionPushActorFromBox;

struct PlatformCollisionEntryOwner;
typedef struct PlatformCollisionEntryOwner PlatformCollisionEntryOwner;

/**
 * Platform actor that owns a collision shape.
 * @behavior Platform collision finds the shape in the definition of the platform actor.
 */
struct PlatformCollisionEntryOwner {
    LevelActor actor; /* the platform */
};

/**
 * Sweep of an actor traced against a platform shape.
 * @behavior The platform trace reads the moving actor, its radius, collision settings and velocity, and records the nearest hit.
 */
struct ActorCPlatformCollisionTraceShape {
    ActorMotion motion; /* sweep of the moving actor */
};

struct InputCPlatformCollisionLiftActorToSurface;
typedef struct InputCPlatformCollisionLiftActorToSurface InputCPlatformCollisionLiftActorToSurface;

struct ContextB0;
typedef struct ContextB0 ContextB0;

struct Ray180;
typedef struct Ray180 Ray180;

struct SurfaceHit;
typedef struct SurfaceHit SurfaceHit;

struct EntryC;
/**
 * Collision entry that names a resource and rectangle.
 * @behavior A collision entry points at its resource and rectangle.
 */
struct EntryC {
    void **resource; /* model resource of the entry */
    CQuatern *rect; /* ground rectangle as minimum x, minimum z, maximum x, maximum z */
    s16 gridX; /* streamed cell x of the world sector, not read by collision code */
    s16 gridZ; /* streamed cell z of the world sector, not read by collision code */
};

struct CollisionShapeDefinition;
/**
 * Definition of a collision shape.
 * @behavior Collision code reads the shape's kind, radius, half sizes, height and center from this record.
 */
struct CollisionShapeDefinition {
    s32 flags; /* 0x00: flag 0x1 extends the box down to the floor */
    u16 kind; /* 0x04: 1 for a cylinder, 2 for a box */
    f32 radius; /* 0x08: cylinder radius */
    f32 halfWidth; /* 0x0C: box width, halved when used */
    f32 height; /* 0x10: height above the center */
    f32 halfDepth; /* 0x14: box depth, halved when used */
    CVector3 center; /* 0x18: center relative to the actor */
};

struct ActorCPlatformCollisionTraceShape;
typedef struct ActorCPlatformCollisionTraceShape ActorCPlatformCollisionTraceShape;

extern float g_frontPlaneIntersectionInitialFraction;

struct ModelF0;
typedef struct ModelF0 ModelF0;

/**
 * Moving actor tested against the ceiling of its floor triangle.
 * @behavior The ceiling test reads the actor height, collision settings and floor triangle from the sweep.
 */
struct ActorB0 {
    ActorMotion motion; /* sweep of the moving actor */
};

struct IntPair;

struct RayCornerBounds;
/**
 * The eight corners of a bounding box.
 * @behavior Ray tests receive the box as eight corner points.
 */
struct RayCornerBounds {
    CVector3 corners[8]; /* 0 to 3 are the top face, 4 to 7 the bottom face */
};

/**
 * Collision polygon record of one surface test.
 * @behavior A surface test fills the polygon and its normal, and the segment tests add the hit parameter and point.
 * @invariant The layout is that of the contact record inside ActorMotion, from collisionState to interpolated.
 */
struct SurfaceHit {
    s32 type; /* 0x00: surface type */
    f32 response; /* 0x04: fraction of the response the surface takes away */
    s32 kind; /* 0x08: response behaviour of a contact */
    s32 category; /* 0x0C: material of the surface */
    u32 flags; /* 0x10: surface class bits */
    s32 vertexCount; /* 0x14: number of vertices */
    CVector3 vertices[4]; /* 0x18: polygon points */
    CVector3 normal; /* 0x48: face normal */
    void *input; /* 0x54: actor or element the surface belongs to */
    s32 index; /* 0x58: part index, -1 for none */
    BoxContactTransform part; /* 0x5C: part record of the hit */
    f32 t; /* 0xCC: fraction along the segment */
    CVector3 hit; /* 0xD0: hit point */
};

struct ActorCPlatformCollisionPushActorFromBox;

struct ActorB0;
typedef struct ActorB0 ActorB0;

struct ContextB0;
/**
 * Context shared by the ray traversal callbacks.
 * @behavior Traversal callbacks read the ray, its endpoints, reach, step and current element from this context.
 */
struct ContextB0 {
    void *ray; /* Ray shared by collision traversal callbacks. */
    CVector3 *start; /* ray start */
    CVector3 *end; /* ray end */
    MatrixF matrix; /* view matrix that maps world space to trace space */
    f32 reach; /* far clip distance of the trace */
    s32 segments; /* number of swept offsets */
    f32 step; /* height between swept offsets */
    struct ElementE8 *element; /* element being traced */
    s32 kind; /* impact slot of the element */
    u32 flags; /* 0x60: flags of the current mesh */
    MatrixF transform; /* 0x64: element transform times view matrix */
    void *vertices; /* 0xA4: vertex base of the current mesh */
    s32 isKind9; /* non-zero when kind is 9 */
};

/**
 * Actor tested against a platform that pushes or lifts it.
 * @behavior Platform pushing and lifting read the position, velocity and state words of the actor and move it.
 */
struct CollisionProbe {
    LevelActor actor; /* actor being pushed; position1 is its velocity */
};

extern float g_platformCollisionHeightClearance;

/**
 * Motion record of a platform that pushes an actor out of a box.
 * @behavior Pushing reads the platform's sweep and writes its flags and contact record.
 */
struct ActorCPlatformCollisionPushActorFromBox {
    ActorMotion motion; /* sweep of the platform */
};

/**
 * Motion record of a platform that carries a rider.
 * @behavior Rider motion reads the platform owner, collision settings and sweep positions.
 */
struct ActorCPlatformCollisionProcessRiderMotion {
    ActorMotion motion; /* sweep of the platform */
};

struct ActorCPlatformCollisionProcessRiderMotion;
typedef struct ActorCPlatformCollisionProcessRiderMotion ActorCPlatformCollisionProcessRiderMotion;

struct CollisionProbe;
typedef struct CollisionProbe CollisionProbe;

/**
 * Actor that a platform lifts onto its surface.
 * @behavior Lifting reads the actor's kind, position, velocity, owner and flags and moves it up.
 */
struct InputCPlatformCollisionLiftActorToSurface {
    LevelActor actor; /* actor being lifted; position1 is its velocity */
};

struct ActorCPlatformCollisionPushActorFromBox;
typedef struct ActorCPlatformCollisionPushActorFromBox ActorCPlatformCollisionPushActorFromBox;

struct RayCornerBounds;
typedef struct RayCornerBounds RayCornerBounds;

struct CollisionShapeDefinition;
typedef struct CollisionShapeDefinition CollisionShapeDefinition;

struct ModelF0;
/**
 * Model with its collision elements.
 * @behavior Ray tests walk the element count and the elements of a model through this layout.
 */
struct ModelF0 {
    s32 size; /* bytes per element record, not read by collision code */
    s32 count; /* number of elements */
    ElementE8 elements[1]; /* element records */
};

struct Hit8;
typedef struct Hit8 Hit8;

/**
 * One collision vertex.
 * @behavior Collision code reads the vertex position, clip flags and compressed position pointer from this record.
 */
typedef struct CollisionVertex {
    f32 x; /* 0x00: x in trace space */
    f32 y; /* 0x04: y in trace space */
    f32 z; /* 0x08: z in trace space */
    u8 pad0C[0xC]; /* 0x0C: not read or written by collision code */
    u32 clipFlags; /* 0x18: clip planes the vertex is outside of */
    s16 *position; /* 0x1C: compressed model position */
} CollisionVertex;

extern void PolyCol_TraceMeshDisplayList(struct ContextB0 *context, void *resource);

extern void CPolyCollision_SwapSortedHits();
extern void CPolyCollision_CompareSortedHits();
extern void Graphu64_ComputeViewMatrix(struct MatrixF *, CVector3 *, CVector3 *, CVector3 *);

extern void CPlane_ResetContact(void *contactStorage);
#endif
