#ifndef COMMON_SELF_H
#define COMMON_SELF_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/navigation_node_and_route_views.h"
extern float g_wheelNegativeAngleWrap;



struct Self;
struct BrainNavUpdateVisiblePursuit;
/**
 * @behavior Partial player actor view that exposes position, flags, yaw, slot and strafe, plus the brain pointer used for navigation.
 */
struct Self {
    char pad0[8];
    CVector3 pos;
    char pad14[0x24];
    s32 flags;
    char pad3C[0x30];
    f32 yaw;
    char pad70[0x168];
    struct Self *self;
    char pad1DC[0x3F8];
    s32 slot;
    char pad5D8[0xCC];
    f32 strafe;
    char pad6A8[0xDAC];
    struct BrainNavUpdateVisiblePursuit *brain;
};

/**
 * @behavior Partial bot brain view for visible pursuit that holds the route, route nodes, target, clearance values and visibility counters.
 */
struct BrainNavUpdateVisiblePursuit {
    struct Self *player;
    s32 route;
    char pad8[8];
    s32 node;
    s32 routeNodes[4]; /* 0x14 */
    char pad24[0x40];
    struct Self *target;
    struct Player *routeObject; /* 0x68 */
    char pad6C[0x50];
    s32 routeState; /* 0xBC */
    char padC0[0x130];
    f32 clearance[8]; /* 0x1F0 */
    char pad210[0x20];
    s32 combat;
    char pad234[0xA4];
    s32 timer;
    s32 pattern;
    char pad2E0[0x38];
    s32 frames;
    s32 visible;
};


struct CloseAttackActor;


struct CloseAttackBrain;
typedef struct CloseAttackBrain CloseAttackBrain;


extern float g_wheelMinimumSectorAngle;

struct CloseAttackActor;
typedef struct CloseAttackActor CloseAttackActor;

struct CloseAttackActor;
struct CloseAttackBrain;
/**
 * @behavior Partial player actor view for close attack logic that exposes position, yaw, slot, strafe, forward, buttons and brain.
 */
struct CloseAttackActor {
    char pad0[8];
    CVector3 pos;
    char pad14[0x24];
    s32 flags;
    char pad3C[0x30];
    f32 yaw;
    char pad70[0x168];
    struct CloseAttackActor *self;
    char pad1DC[0x3F8];
    s32 slot;
    char pad5D8[0xCC];
    f32 strafe;
    f32 forward;
    s32 w6AC;
    s32 buttons;
    char pad6B4[0xDA0];
    struct CloseAttackBrain *brain;
};

/**
 * @behavior Partial bot brain view for close attack logic that holds route data, target, combat state, attack pattern and fire timer.
 */
struct CloseAttackBrain {
    struct CloseAttackActor *player;
    s32 route;
    s32 w8;
    s32 destination;
    s32 node;
    s32 routeNodes[4]; /* 0x14 */
    char pad24[0x40];
    struct CloseAttackActor *target;
    struct Player *routeObject; /* 0x68 */
    char pad6C[0x50];
    s32 routeState; /* 0xBC */
    char padC0[0x130];
    f32 clearance[8]; /* 0x1F0 */
    char pad210[0x10];
    s32 state; /* 0x220 */
    char pad224[0xC];
    s32 combat;
    char pad234[0xA4];
    s32 timer;
    s32 pattern;
    s32 distance;
    char pad2E4[0x18];
    s32 reset2FC; /* 0x2FC: reset after route initialization */
    char pad300[0x18];
    s32 frames;
    s32 visible;
    s32 fireTimer;
};


struct BrainNavUpdateVisiblePursuit;
typedef struct BrainNavUpdateVisiblePursuit BrainNavUpdateVisiblePursuit;




struct WheelProbeState;
/**
 * @behavior State of the wheel probe that holds an active flag, a timer, two sets of eight probe values, a level and a ready flag.
 */
struct WheelProbeState {
    s32 active;
    char pad4[0x1CC - 4];
    s32 timer;
    f32 first[8];
    f32 second[8];
    f32 level;
    char pad214[0x288 - 0x214];
    s32 ready;
};

struct SweepHit;
/**
 * @behavior Result of a sweep test that exposes the hit position at offset 0xE4 and the kind of surface hit.
 */
struct SweepHit {
    char pad0[0xE4];
    CVector3 pos;
    char padF0[0xC];
    s32 kind;
};


struct WheelProbeClipState;
/**
 * @behavior Clip playback state of the wheel probe that holds the clip pointer and the current frame.
 */
struct WheelProbeClipState {
    void *clip;
    char pad4[0x1C8];
    int frame;
};

struct WheelProbeClipState;
typedef struct WheelProbeClipState WheelProbeClipState;



extern float g_wheelSectorConversionLimits;


extern float g_wheelPositiveAngleWrap;

extern float g_wheelMaximumSectorAngle;


struct Shared_Actor;







struct SweepHit;
typedef struct SweepHit SweepHit;




extern float g_wheelAngleToSectorScale;


struct Self;
typedef struct Self Self;


extern float g_wheelSectorAngleOffset;

struct LevelActor;







extern float g_behaviorInitialPlayerLevel;

extern float g_behaviorInitialPlayerDistance;






extern s32 Graphu64_NextRandom(void);

extern s32 Portal_CollectIncidentLinks(CNavData *, s32, s32 *, s32 *);
#endif
