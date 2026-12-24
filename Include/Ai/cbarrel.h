#ifndef AI_CBARREL_H
#define AI_CBARREL_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/route_chase_records.h"
/**
 * The tracker of an actor that aims at targets, laid over the actor motion state.
 * @behavior Aiming updates MUST keep their lock, anchor and home state here between frames.
 */
typedef struct Tracker {
    /** Motion flags. @behavior Bit 0x80000 MUST limit anchor selection to a lock. */
    s32 flags;
    /** Nonzero while the tracker is active. @behavior A zero value MUST stop classification. */
    s32 active;
    /** Words aiming does not read. @behavior Aiming MUST NOT depend on them. */
    s32 wordsBeforeTable[9];
    /** Motion table. @behavior Aiming MUST NOT change it. */
    void *table;
    /** Motion hooks. @behavior Aiming MUST NOT change them. */
    void *hooks;
    /** Behaviour mode. @behavior Mode 11 MUST allow the direct target to win over the anchor. */
    s8 mode;
    /** Current action. @behavior Aiming MUST NOT change it. */
    s8 action;
    /** Team that owns the actor. @behavior Aiming MUST NOT change it. */
    s8 ownerTeam;
    /** Nonzero when targeting is off. @behavior Target selection MUST be skipped while set. */
    s8 targetingDisabled;
    /** Word aiming does not read. @behavior Aiming MUST NOT depend on it. */
    s32 wordBeforePathOptions;
    /** Path options. @behavior Aiming MUST NOT change them. */
    s32 pathOptions;
    /** Motion timer. @behavior Aiming MUST NOT change it. */
    f32 timer;
    /** Time elapsed in the motion. @behavior Aiming MUST NOT change it. */
    f32 elapsed;
    /** Motion position. @behavior Aiming MUST NOT change it. */
    CVector3 position;
    /** Carried displacement. @behavior Aiming MUST NOT change it. */
    CVector3 carried;
    /** Motion height. @behavior Aiming MUST NOT change it. */
    f32 motionHeight;
    /** Motion speed. @behavior Aiming MUST NOT change it. */
    f32 speed;
    /** Actor that tracks. @behavior MUST be the owner of this tracker. */
    struct LevelActor *self; /* 0x68 */
    /** Offset applied to the goal. @behavior Goal resolving MAY add it. */
    CVector3 offset; /* 0x6C */
    /** Actor locked onto. @behavior MAY be null. */
    struct LevelActor *lockedTarget; /* 0x78 */
    /** Time left on the lock. @behavior A positive value MUST count down and then release the lock. */
    f32 targetTimer; /* 0x7C */
    /** Target picked by sight. @behavior MAY be null. */
    struct LevelActor *anchor; /* 0x80 */
    /** Word aiming does not read. @behavior Aiming MUST NOT depend on it. */
    s32 wordBeforeTarget;
    /** Target given to the tracker. @behavior MAY be null. */
    struct LevelActor *target; /* 0x88 */
    /** Steering angle. @behavior Goal resolving MUST update it. */
    f32 angle; /* 0x8C */
    /** Steering height. @behavior Goal resolving MUST update it. */
    f32 height; /* 0x90 */
    /** First byte of the route cursor. @behavior Route lookups MUST take its address. */
    s8 slot; /* 0x94 */
    /** Route index. @behavior Route updates MAY change it. */
    u8 route;
    /** Start point of the route. @behavior Route updates MAY change it. */
    u16 routeStart;
    /** Destination point of the route. @behavior Route updates MAY change it. */
    u16 routeDestination;
    /** Halfword aiming does not read. @behavior Aiming MUST NOT depend on it. */
    u16 halfBeforeHomeYaw;
    /** Heading to return to. @behavior The home goal MUST turn toward it. */
    f32 homeYaw; /* 0x9C */
    /** Base position of the motion. @behavior Aiming MUST NOT change it. */
    CVector3 base;
    /** Word aiming does not read. @behavior Aiming MUST NOT depend on it. */
    s32 wordBeforeHome;
    /** Position to return to. @behavior The home goal MUST aim at it. */
    CVector3 homePos; /* 0xB0 */
    /** Room of the home position. @behavior Visibility tests MUST use it. */
    s32 homeRoom; /* 0xBC */
    /** Bytes aiming does not read. @behavior Aiming MUST NOT depend on them. */
    u8 bytesBeforeContactTeam[10];
    /** Team of the last contact. @behavior Aiming MUST NOT change it. */
    s8 contactTeam;
    /** Nonzero while an action waits. @behavior Aiming MUST NOT change it. */
    s8 actionPending;
    /** Halfword aiming does not read. @behavior Aiming MUST NOT depend on it. */
    u16 halfBeforeTeam;
    /** Team the tracker serves. @behavior Anchor selection MUST only run on the matching turn. */
    s8 team; /* 0xCE */
} Tracker;

/**
 * What a tracker knows about its target.
 * @behavior A tracker records the kind, the target, the angle and the distances to what it aims at here.
 */
typedef struct BarrelTargetInfo {
    /** What the tracker aims at. @behavior MUST select how the angle was found. */
    s32 kind;
    /** Aimed actor. @behavior MAY be null. */
    struct LevelActor *target;
    /** Turn needed to face the goal. @behavior Steering MUST apply it. */
    f32 m_DeltaAngle;
    /** Goal position. @behavior MUST be set for every kind. */
    CVector3 m_vTargetPos;
    /** Goal position relative to the actor. @behavior MUST match the goal position. */
    CVector3 m_vDeltaTargetPos;
    /** Distance to the goal. @behavior MUST be the length of the relative position. */
    f32 m_DistFrom;
    /** Goal position on the floor plane. @behavior MUST have the actor height. */
    CVector3 m_vXZTargetPos;
    /** Relative position on the floor plane. @behavior MUST ignore height. */
    CVector3 m_vXZDeltaTargetPos;
    /** Flat distance to the goal. @behavior MUST ignore height. */
    f32 m_XZDistFrom;
} BarrelTargetInfo;
extern float g_barrelClearAimClearance;
extern float g_barrelFlaggedAimProbeScale;
extern float k_barrelPrimarySoundRandomMaximum;
extern float k_barrelSecondarySoundRandomMaximum;
struct LevelActor;
struct LevelActor;
#include "Menu/teammenu.h"
#include "Common/runtime_declarations.h"
#include "Cbarrel/cbarrel_resolvetrackgoal_data.h"

extern void Barrel_ClearTargetInfo(struct LevelActor *actorView, void *trackerState, struct BarrelTargetInfo *targetInfo);

extern void Barrel_AddActorYaw(struct LevelActor *actor, f32 yawDelta);

extern void Barrel_FillWordPair(int *value, int word);

extern const f32 g_barrelFlaggedEffectRandomRanges[];

extern s32 Cbarrel_ClassifyTrackTarget(struct LevelActor *actor, struct RouteChaseBot *routeChaseBot, struct LevelActor *targetActor);

extern void Cbarrel_LockTrackerTarget(void *ownerActor, void *trackerState, struct LevelActor *target, float lockDuration);




extern const float g_goalBesideActorClearance;
extern void Barrel_FillDamagePacket(void *packet, s32 damageSource, s32 damage, f32 radius, s32 damageFlags, s32 shield);
#endif
