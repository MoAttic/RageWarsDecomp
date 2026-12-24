#ifndef RENDER_MOVINGAI_H
#define RENDER_MOVINGAI_H
#include "Common/rec.h"
#include "Common/sharedplayer.h"
typedef struct PathMotionWaypoint PathMotionWaypoint;
typedef struct Rec Rec;
typedef struct PathMotionInterpolationState PathMotionInterpolationState;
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
extern int MovingAI_GetDeviceHealth(void *ownerActor, struct Dest *deviceState);
extern void MovingAI_DisableTriggerActor(struct Trigger *trigger);
extern void MovingAI_InitializeMotionDispatch(struct LevelActor *actor, struct ActorMotionState *motionState);
extern void MovingAI_DeviceHealthNoOp(void);
extern s32 MovingAI_CanSpawnActorKind(s32 actorKind);
extern void MovingAI_EnableTriggerActor(struct Trigger *trigger);
extern void MovingAI_RequestMotionAnimation(void *a, struct ActorMotionState *b, s32 c);
#endif
