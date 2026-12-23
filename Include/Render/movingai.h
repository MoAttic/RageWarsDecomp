#ifndef RENDER_MOVINGAI_H
#define RENDER_MOVINGAI_H
#include "Common/rec.h"
#include "Common/sharedplayer.h"
/**
 * Motion state of a moving platform.
 * @behavior Platform motion reads and writes its animation, state, flags, timer, position, throttle, base, shake and phase through this layout.
 */
struct MovingPlatformMotionStateView {
    char pad0[0x35];
    s8 animation;
    char pad36;
    s8 state;
    char pad38[4];
    s32 flags;
    char pad40[4];
    f32 timer;
    char pad48[0xC];
    CVector3 pos;
    char pad60[4];
    f32 throttle;
    char pad68[0x34];
    f32 baseYaw;
    CVector3 base;
    char padAC[0x78];
    f32 triggerTime;
    CVector3 shake;
    char pad134[8];
    f32 phase;
};
/**
 * Interpolation state of a path follower.
 * @behavior Path motion reads and writes the next position, the path cursor, the angles, the direction blend, the speed and the pause time through this layout.
 */
struct PathMotionInterpolationState {
    char pad0[0x54];
    f32 nextPositionX;
    f32 nextPositionY;
    f32 nextPositionZ;
    char pad5C[0x34];
    u8 pathCursor;
    char pad94[0x9F];
    f32 secondaryAngle;
    f32 tertiaryAngle;
    char pad138[0x4];
    f32 previousDirectionX;
    f32 previousDirectionY;
    f32 previousDirectionZ;
    f32 directionBlend;
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    f32 initialSecondaryAngle;
    f32 initialHeading;
    f32 initialTertiaryAngle;
    f32 movementSpeed;
    f32 pauseRemaining;
};
/**
 * Record with two pointers.
 * @behavior Moving actors read two linked pointers through this layout.
 */
struct Rec {
    char pad0[0xC];
    void *a;
    void *b;
};
/**
 * Actor fields used by path motion.
 * @behavior Path motion reads and writes the actor's position, input flags and heading through this layout.
 */
struct PathMotionActorView {
    char pad0[0x8];
    TriggeredPathActorPositionWords positionX;
    f32 positionY;
    f32 positionZ;
    char pad10[0x24];
    s32 inputFlags;
    char pad38[0x30];
    f32 heading;
};
/**
 * One waypoint of a path.
 * @behavior Path motion reads the waypoint's position, heading, flags, arrival radius, blend rate, target speed, angles and pause from this record.
 */
struct PathMotionWaypoint {
    Triple pos;
    char pad8[0x4];
    f32 headingDegrees;
    WaypointFlags flags;
    char pad14[0x4];
    f32 arrivalRadius;
    f32 directionBlendRate;
    f32 targetSpeed;
    f32 secondaryAngleDegrees;
    f32 tertiaryAngleDegrees;
    f32 speedCurvePhase;
    f32 pauseDuration;
};
/**
 * Track of a moving platform.
 * @behavior Platform motion reaches the platform intelligence of the track through this layout.
 */
struct MovingPlatformTrackView {
    char prefix[20];
    struct CPlatformIntelligence segment;
};
/**
 * Actor fields used by a moving platform.
 * @behavior Platform motion reads and writes the actor's position, model, track, input flags, yaw and flags through this layout.
 */
struct MovingPlatformActorView {
    char pad0[8];
    f32 x;
    f32 y;
    f32 z;
    s32 model;
    union { char *track; struct MovingPlatformTrackView *motionTrack; };
    char pad1C[0x1C];
    u32 inputFlags;
    char pad3C[0x30];
    f32 yaw;
    char pad70[0x90];
    u32 flags;
};
extern int MovingAI_GetDeviceHealth(void *ownerActor, struct Dest *deviceState);
extern void MovingAI_DisableTriggerActor(struct Trigger *trigger);
extern void MovingAI_InitializeMotionDispatch(struct LevelActor *actor, struct ActorMotionState *motionState);
extern void MovingAI_DeviceHealthNoOp(void);
extern s32 MovingAI_CanSpawnActorKind(s32 actorKind);
extern void MovingAI_EnableTriggerActor(struct Trigger *trigger);
extern void MovingAI_RequestMotionAnimation(void *a, struct ActorMotionState *b, s32 c);
#endif
