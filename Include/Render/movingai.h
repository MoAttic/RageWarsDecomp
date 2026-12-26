#ifndef RENDER_MOVINGAI_H
#define RENDER_MOVINGAI_H
#include "Common/rec.h"
#include "Common/sharedplayer.h"
#include "Common/vector.h"
typedef struct PathMotionWaypoint PathMotionWaypoint;
typedef struct Rec Rec;
typedef struct PathMotionInterpolationState PathMotionInterpolationState;
struct GameplayCamera;
struct Node75;
/**
 * The motion state of a path follower with its path interpolation words laid over it.
 * @behavior Path motion keeps the next position in motion.carried, the path cursor in motion.routeMode, the two
 * extra angles in motion.yaw and motion.pitch and its direction blend, speed and pause in the overlay at 0x140.
 */
struct PathMotionInterpolationState {
    union {
        ActorMotionState motion; /**< The follower's motion state. */
        struct {
            u8 pad0[0x140];
            CVector3 previousDirection; /**< Direction of travel on the previous step. */
            f32 directionBlend; /**< Blend from the previous direction to the new one, 0 to 1. */
            CVector3 direction; /**< Direction of travel. */
            f32 initialSecondaryAngle; /**< Secondary angle when the segment began. */
            f32 initialHeading; /**< Heading when the segment began. */
            f32 initialTertiaryAngle; /**< Tertiary angle when the segment began. */
            f32 movementSpeed; /**< Current speed along the path. */
            f32 pauseRemaining; /**< Time left to wait at a waypoint. */
        };
    };
};
/**
 * The per actor draw context handed to a draw callback.
 * @behavior The animated variant draw stores the variant model in first and second before drawing its shadow.
 */
struct Rec {
    s32 visible; /**< Nonzero when the actor is visible. */
    s32 hasSecond; /**< Nonzero when a second model variant is loaded. */
    struct GameplayCamera *camera; /**< Camera being drawn. */
    void *first; /**< Model variant to draw. */
    void *second; /**< Second model variant to draw. */
    f32 *offset; /**< Three component draw offset. */
};
/**
 * One 0x38 byte record of section 1 of a platform route.
 * @behavior Path motion reads the waypoint's position, heading, flags, arrival radius, blend rate, target speed,
 * angles and pause from this record. Route tracking reads its position, room, heading and flags, and the nearest
 * frame search compares its position.
 */
struct PathMotionWaypoint {
    CVector3 pos; /**< World position. */
    struct Node75 *room; /**< Ground polygon of the room the point lies in. */
    f32 headingDegrees; /**< Heading to face, in degrees. */
    WaypointFlags flags; /**< Which values the segment applies. */
    char pad18[0x4];
    f32 arrivalRadius; /**< Distance at which the point counts as reached. */
    f32 directionBlendRate; /**< Direction blend added per step. */
    f32 targetSpeed; /**< Speed to reach on the segment. */
    f32 secondaryAngleDegrees; /**< Secondary angle to reach, in degrees. */
    f32 tertiaryAngleDegrees; /**< Tertiary angle to reach, in degrees. */
    f32 speedCurvePhase; /**< Phase of the speed easing curve. */
    f32 pauseDuration; /**< Time to wait at the point. */
};
typedef char PathMotionWaypointSizeCheck[(sizeof(struct PathMotionWaypoint) == 0x38) ? 1 : -1];
/**
 * Section 1 of a platform route.
 *
 * @behavior Holds the byte stride of one waypoint, the number of waypoints, and the first waypoint.
 */
typedef struct PathMotionWaypointSet {
    s32 stride;
    s32 count;
    PathMotionWaypoint waypoints[1];
} PathMotionWaypointSet;
extern int MovingAI_GetDeviceHealth(void *ownerActor, struct Dest *deviceState);
extern void MovingAI_DisableTriggerActor(struct Trigger *trigger);
extern void MovingAI_InitializeMotionDispatch(struct LevelActor *actor, struct ActorMotionState *motionState);
extern void MovingAI_DeviceHealthNoOp(void);
extern s32 MovingAI_CanSpawnActorKind(s32 actorKind);
extern void MovingAI_EnableTriggerActor(struct Trigger *trigger);
extern void MovingAI_RequestMotionAnimation(void *a, struct ActorMotionState *b, s32 c);
#endif
