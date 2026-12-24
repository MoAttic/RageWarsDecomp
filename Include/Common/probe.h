#ifndef COMMON_PROBE_H
#define COMMON_PROBE_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/resident_event_handler.h"



extern float g_actorBoneAimSourceY;

extern float g_actorBoneAimAngleScale;





extern float g_actorAffineMatrixHomogeneousUnit;


struct Probe;
typedef struct Probe Probe;

struct SoundRequest;
/**
 * @behavior Describes a positional sound request with its kind, world position, owner and flags.
 */
struct SoundRequest {
    s32 kind;
    CVector3 position;
    char pad[0x148];
    s32 owner;
    s32 flags;
};

extern float g_actorBoneAimUpY;







struct ActorDirectionTiltInput;
typedef struct ActorDirectionTiltInput ActorDirectionTiltInput;

struct ActorDirectionTiltInput;
/**
 * @behavior Carries an actor state byte and its direction vector as the input for the direction tilt calculation.
 */
struct ActorDirectionTiltInput {
    u8 state;
    u8 pad[0x43];
    CVector3 direction;
};


struct Probe;
/**
 * @behavior Describes a collision probe ray with its start position and direction vector.
 */
struct Probe {
    char pad0[0x18];
    CVector3 start;
    char pad24[0x24];
    CVector3 dir;
    char pad54[0x8C];
};

struct SoundRequest;
typedef struct SoundRequest SoundRequest;


/**
 * @behavior Describes an actor collision resource with its kind, flags, radius, class specific heights and collision extent.
 */
typedef struct {
    s32 kind;
    u8 pad4[0x10];
    s32 flags14; /* 0x14 */
    f32 radius; /* 0x18: scalar-radius resource kinds */
    f32 standardHeight;
    f32 baseOffset;
    u8 pad24[4];
    f32 bodyRadius;
    f32 shadowRadius; /* 0x2C */
    f32 bodyHeight; /* 0x30: class-specific height */
    f32 inactiveHeight; /* 0x34 */
    u8 pad38[4];
    f32 territoryRadius; /* 0x3C */
    u8 pad40[0xC];
    s32 flags4C; /* 0x4C */
    f32 typeOneValue; /* 0x50 */
    u8 pad54[0x98];
    f32 valueEC;
    f32 collisionExtent; /* +0xF0: 8024E464 returns this for kind 11 collision queries. */
    f32 playerHeight; /* 0xF4: player descriptor height */
    f32 kind11InactiveHeight; /* 0xF8: InstHdr_GetInactiveActorHeight returns it for kind 11 */
} Resource_u1;

/**
 * @behavior Describes a kind 2 collision resource with a collision mode halfword followed by the height, width and depth of its shape.
 */
typedef struct CollisionShapeResource {
    s32 kind;
    u8 pad4[0x14];
    u16 mode; /* 0x18 */
    u8 pad1A[2];
    f32 height; /* 0x1C */
    f32 width; /* 0x20 */
    u8 pad24[4];
    f32 depth; /* 0x28 */
} CollisionShapeResource;
/**
 * @behavior Overlays an actor state record to expose the height delta at offset 0x6F4 and the active flag at offset 0x80C.
 */
typedef struct {
    u8 pad0[0x6F4];
    f32 heightDelta; /* 0x6F4: AiProfile.heightDelta */
    u8 pad6F8[0x80C - 0x6F8];
    s32 active; /* 0x80C */
} State_u1;
/**
 * @behavior Overlays an actor record to expose its kind, position, yaw, flags, active flag, collision resource and state pointer.
 */
typedef struct {
    u8 kind;
    u8 pad1[7];
    CVector3 position;
    u32 reservedWord;
    Resource_u1 *resource;
    u8 pad1C[0x50];
    f32 yaw;
    u8 pad70[0x90];
    u32 flags;
    u8 pad104[0x174 - 0x104];
    s32 active; /* 0x174 */
    u8 pad178[0x1D8 - 0x178];
    State_u1 *state;
} Actor_u1;
extern f32 g_activePlayerActorRadius;
extern f32 g_collisionShapeRadiusScale;
#endif
