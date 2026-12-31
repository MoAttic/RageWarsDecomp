#ifndef COMMON_LEGACY_COLLISION_ACTOR_H
#define COMMON_LEGACY_COLLISION_ACTOR_H
#include "types.h"
#include "Common/vector.h"
#include "Common/box_contact.h"
struct ActorDefinitionHeader;
typedef struct Shared_CollisionActor Shared_CollisionActor;
/**
 * @behavior Actor record used by collision movement, holding type, position, room, vertical velocity, ground height, contact data, angle and status.
 * @invariant The layout is that of the first 0x104 bytes of LevelActor.
 */
struct Shared_CollisionActor {
    /** Actor kind (+0x0). */
    u8 type;
    /** Team of the actor (+0x1). */
    s8 team;
    /** Spawn delay byte (+0x2). */
    char spawnSecond;
    /** Render pass of the actor (+0x3). */
    s8 renderPass;
    /** Model index (+0x4). */
    s16 modelIndex;
    /** World x position (+0x8). */
    f32 x;
    /** World y position (+0xC). */
    f32 y;
    /** World z position (+0x10). */
    f32 z;
    /** Floor triangle under the actor, or 0 (+0x14). */
    u16 * collision;
    /** Definition of the actor type (+0x18). */
    struct ActorDefinitionHeader *definition;
    /** First word of the second position triple, moved with the sweep (+0x1C). */
    s32 room;
    /** Vertical velocity (+0x20). */
    f32 velY;
    /** Third word of the second position triple (+0x24). */
    s32 room2;
    /** Motion angles of the actor (+0x28). */
    CVector3 motionAngles;
    /** Platform actor this one rides, or 0 (+0x34). */
    void * attached;
    /** Motion state flags (+0x38). */
    u32 flags;
    /** Motion index (+0x3C). */
    s32 motionIndex;
    /** Ground height under the actor (+0x40). */
    f32 groundY;
    /** X of the floor normal (+0x44). */
    f32 contactX;
    /** Y of the floor normal (+0x48). */
    f32 contactBits;
    /** Z of the floor normal (+0x4C). */
    f32 contactZ;
    /** Model scale (+0x50). */
    CVector3 scale;
    /** Orientation quaternion, x, y, z then w (+0x5C). */
    f32 rotation[4];
    /** Heading angle (+0x6C). */
    f32 angle;
    /** Eye height above the position (+0x70). */
    f32 eyeHeight;
    /** World transform matrix (+0x74). */
    f32 transform[16];
    /** Animation matrix buffer (+0xB4). */
    void *animationMatrices;
    /** Second animation matrix buffer word (+0xB8). */
    s32 alternateAnimationMatrices;
    /** Shadow record of the actor (+0xBC). */
    void *shadow;
    u8 unreadC0[4]; /* @unread */
    /** Resource of the actor model (+0xC4). */
    s32 resource;
    /** Key of the model resource (+0xC8). */
    s32 resourceKey;
    /** Key of the animation resource (+0xCC). */
    s32 animationKey;
    /** Flags of the resource request (+0xD0). */
    s32 resourceFlags;
    /** Alignment of the resource request (+0xD4). */
    s32 resourceAlignment;
    /** Handle of the loaded resource (+0xD8). */
    s32 resourceHandle;
    /** Load state of the resource (+0xDC). */
    s32 resourceState;
    /** Window of the resource request (+0xE0). */
    s32 resourceWindow;
    /** Object type number (+0xE4). */
    u16 objectType;
    /** State byte of the actor record (+0xE6). */
    u8 stateE6;
    /** State byte of the actor record (+0xE7). */
    u8 stateE7;
    /** Low corner of the world-space box (+0xE8). */
    CVector3 boundsMin;
    /** High corner of the world-space box (+0xF4). */
    CVector3 boundsMax;
    /** Status flags of the actor (+0x100). */
    u32 status;
};



struct UnicolCurrentActorRoom;



typedef struct Shared_CollisionProbeState Shared_CollisionProbeState;
/**
 * @behavior Collision probe state holding a flag word and six result words filled by the collision sweep.
 */
struct Shared_CollisionProbeState {
    /** Collision response flags (+0x0). */
    u32 flags;
    /** Instance, wall and ground behaviour bytes (+0x4). */
    s32 w1;
    /** Gravity acceleration bits (+0x8). */
    s32 w2;
    /** Bounce energy return bits (+0xC). */
    s32 w3;
    /** Ground friction bits (+0x10). */
    s32 w4;
    /** Air friction bits (+0x14). */
    s32 w5;
    /** Water friction bits (+0x18). */
    s32 w6;
};



typedef struct Shared_CollisionSurface Shared_CollisionSurface;
/**
 * @behavior Collision surface record holding the surface identifier and its flag half word.
 */
struct Shared_CollisionSurface {
    /** Surface identifier (+0x0). */
    u16 id;
    /** Surface flag bits (+0x2). */
    u16 flags;
};



typedef struct Shared_CollisionMoveFrame Shared_CollisionMoveFrame;
/**
 * @behavior Working frame of one collision move, holding the actor, sweep reach, start and target points, hit data, probe words and the resulting position.
 * @invariant The first 0x1B0 bytes have the layout of ActorMotion and the ground record at 0x1B0 that of SurfaceHit.
 */
struct Shared_CollisionMoveFrame {
    /** Moving actor (+0x0). */
    void * actor;
    /** Non-zero when a zero distance must still be traced (+0x4). */
    s32 motionContinuation;
    /** First sweep extent, the reach of the actor (+0x8). */
    f32 sweepExtentFirst;
    /** Horizontal radius of the body (+0xC). */
    f32 radius;
    /** Height of the body (+0x10). */
    f32 sweepReach;
    /** Base offset of the body (+0x14). */
    f32 bottom;
    /** Larger of reach and height plus a margin (+0x18). */
    f32 sweepExtentLast;
    /** Body height scaled by a margin (+0x1C). */
    f32 scaledSweepReach;
    /** Non-zero to slide along a wall behind the actor (+0x20). */
    s32 motionSettingsBit1;
    /** Non-zero while the body follows the ground (+0x24). */
    s32 groundFollowEnabled;
    /** Non-zero to apply gravity (+0x28). */
    s32 actorFlagsBit2Clear;
    /** Non-zero to integrate and respond to velocity (+0x2C). */
    s32 traceEnabled;
    /** Responses left before horizontal velocity stops (+0x30). */
    s32 horizontalResponseTicks;
    /** Responses left before vertical velocity stops (+0x34). */
    s32 verticalResponseTicks;
    /** Non-zero to toggle material flags on passing through (+0x38). */
    s32 motionSettingsBit19;
    /** Motion flags of the actor (+0x3C). */
    u32 motionFlags;
    /** Collision response settings of the sweep (+0x40). */
    u32 * motionSettings;
    /** Sweep start x (+0x44). */
    f32 startX;
    /** Sweep start y (+0x48). */
    f32 startY;
    /** Sweep start z (+0x4C). */
    f32 startZ;
    /** Sweep end x (+0x50). */
    f32 targetX;
    /** Sweep end y (+0x54). */
    f32 targetY;
    /** Sweep end z (+0x58). */
    f32 targetZ;
    /** End minus start (+0x5C). */
    CVector3 velocity;
    /** Velocity scaled to the retreat distance (+0x68). */
    CVector3 direction;
    /** X of the actor velocity in units per second (+0x74). */
    s32 room;
    /** Y of the actor velocity (+0x78). */
    f32 velY;
    /** Z of the actor velocity (+0x7C). */
    s32 room2;
    /** Length of velocity (+0x80). */
    f32 distance;
    /** Low corner of the start and end points (+0x84). */
    CVector3 boundsMin;
    /** High corner of the start and end points (+0x90). */
    CVector3 boundsMax;
    /** Minimum x, minimum z, maximum x and maximum z (+0x9C). */
    f32 horizontalBounds[4];
    /** Triangle under the actor, or 0 (+0xAC). */
    u16 * surface;
    /** Surface type of the nearest contact, 0 for none (+0xB0). */
    s32 hitType;
    /** Fraction of the response the surface takes away (+0xB4). */
    f32 damping;
    /** Response behaviour of the contact (+0xB8). */
    s32 probeHitType;
    /** Material of the contacted surface (+0xBC). */
    s32 material;
    /** Surface class bits of the contact (+0xC0). */
    s32 contactFlags;
    /** Number of contact points (+0xC4). */
    s32 contactCount;
    /** Points of the contacted polygon (+0xC8). */
    CVector3 contacts[4];
    /** X of the contact normal (+0xF8). */
    f32 contactX;
    /** Y of the contact normal (+0xFC). */
    s32 contactBits;
    /** Z of the contact normal (+0x100). */
    f32 contactZ;
    /** Contacted actor (+0x104). */
    struct Shared_CollisionActor * hitActor;
    /** Part index of the contacted actor, -1 for none (+0x108). */
    s32 contactIndex;
    /** Part record of the contacted actor (+0x10C). */
    BoxContactTransform contactPart;
    /** Fraction of the sweep at the nearest contact (+0x17C). */
    f32 blend;
    /** X of the nearest contact point (+0x180). */
    f32 resultX;
    /** Y of the nearest contact point (+0x184). */
    f32 resultY;
    /** Z of the nearest contact point (+0x188). */
    f32 resultZ;
    /** Contact normal stored to recognise a repeated face (+0x18C). */
    CVector3 rememberedNormal;
    /** X of the position after the response (+0x198). */
    f32 resultTargetX;
    /** Y of the position after the response (+0x19C). */
    f32 resultTargetY;
    /** Z of the position after the response (+0x1A0). */
    f32 resultTargetZ;
    /** X of the velocity after the response (+0x1A4). */
    s32 resultRoom;
    /** Y of the velocity after the response (+0x1A8). */
    f32 resultVelY;
    /** Z of the velocity after the response (+0x1AC). */
    f32 resultRoom2;
    /** Surface type of the ground polygon record, whose first word starts it (+0x1B0). */
    s32 segmentProjection;
    /** Response fraction of the ground polygon (+0x1B4). */
    f32 groundResponse;
    /** Response behaviour of the ground polygon (+0x1B8). */
    s32 groundKind;
    /** Material of the ground polygon (+0x1BC). */
    s32 groundCategory;
    /** Surface class bits of the ground polygon (+0x1C0). */
    u32 groundSurfaceFlags;
    /** Number of ground polygon vertices (+0x1C4). */
    s32 groundVertexCount;
    /** X of the first ground vertex (+0x1C8). */
    f32 groundProbeX;
    /** Y of the first ground vertex (+0x1CC). */
    f32 groundProbeY;
    /** Z of the first ground vertex (+0x1D0). */
    f32 groundProbeZ;
    /** Other three ground polygon vertices (+0x1D4). */
    CVector3 groundVertices[3];
    /** X of the ground normal (+0x1F8). */
    f32 previousContactX;
    /** Y of the ground normal (+0x1FC). */
    s32 previousContactBits;
    /** Z of the ground normal (+0x200). */
    f32 previousContactZ;
    /** Actor or element the ground belongs to (+0x204). */
    void *groundInput;
    /** Part index of the ground, -1 for none (+0x208). */
    s32 groundIndex;
    /** Part record of the ground (+0x20C). */
    BoxContactTransform groundPart;
    /** Fraction along the segment of the ground hit (+0x27C). */
    f32 groundTime;
    /** Point of the ground hit (+0x280). */
    CVector3 groundHit;
    u8 unread28C[4]; /* @unread */
    /** Collision response flags of the probe settings (+0x290). */
    u32 probeFlags;
    /** Behaviour bytes of the probe settings (+0x294). */
    s32 probeWord1;
    /** Gravity bits of the probe settings (+0x298). */
    s32 probeWord2;
    /** Bounce bits of the probe settings (+0x29C). */
    s32 probeWord3;
    /** Ground friction bits of the probe settings (+0x2A0). */
    s32 probeWord4;
    /** Air friction bits of the probe settings (+0x2A4). */
    s32 probeWord5;
    /** Water friction bits of the probe settings (+0x2A8). */
    s32 probeWord6;
    u8 unread2AC[4]; /* @unread */
    /** Heading of the actor during the move (+0x2B0). */
    f32 heading;
};



typedef Shared_CollisionActor UnicolActor;
extern s32 Unicol_MoveActorWithCollision(UnicolActor *actor, CVector3 position, u32 *motionSettings);
typedef struct UnicolCurrentActorRoom UnicolCurrentActor;
typedef Shared_CollisionProbeState CollisionProbeState;
extern CollisionProbeState g_playerCollisionProbe;
typedef Shared_CollisionSurface UnicolSurfaceRecord;
#endif
