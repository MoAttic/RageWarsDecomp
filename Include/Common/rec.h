#ifndef COMMON_REC_H
#define COMMON_REC_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/runtime_declarations.h"
#include "Common/actorresourceheader.h"

struct Dest;
struct Trigger;
struct Rec;
struct LevelActor;
struct PathMotionInterpolationState;
struct PathMotionWaypoint;
struct TriggeredMotionSoundOption;
struct CCollisionInfo2_t;

extern float k_deviceInitialCharge;

/**
 * @behavior Reads the same position word of a triggered path actor either as a leading byte or as a float coordinate.
 */
typedef union TriggeredPathActorPositionWords {
    /** Leading byte of the word. @behavior MUST alias coordinate. */
    u8 firstByte;
    /** The word as a coordinate. @behavior MUST alias firstByte. */
    f32 coordinate;
} TriggeredPathActorPositionWords;

/**
 * @behavior Reads the flag value of a path waypoint either as a halfword or as a full word.
 */
typedef union WaypointFlags {
    /** Flags as a halfword. @behavior MUST alias word. */
    u16 half;
    /** Flags as a word. @behavior MUST alias half. */
    s32 word;
} WaypointFlags;

/**
 * Entry of an AI mode.
 * @behavior The entry and update callbacks and the collision settings MUST describe the mode.
 */
typedef struct InteractionModeInfo {
    /** Mode id. @behavior MUST match the mode table. */
    s32 id;
    /** Entry callback. @behavior MAY be null. */
    void *enter;
    /** Update callback, run once per step. @behavior MAY be null. */
    void (*update)(void *, void *);
    /** Collision settings of the mode. @behavior MAY be null. */
    struct CCollisionInfo2_t *collisionInfo;
    u8 pad10[0xC]; /* bytes with no known use */
    /** Interaction flags. @behavior Interaction tests MUST read them. */
    s32 flags;
} InteractionModeInfo;

/**
 * Platform intelligence settings, the type settings of a platform or door definition.
 * @behavior Motion, events and sounds of a moving device MUST be read from these settings.
 */
typedef struct CPlatformIntelligence {
    /** Device flags. @behavior Device setup and activation MUST test them. */
    s32 flags; /* 0x00 */
    /** Nonzero for circular movement. @behavior Motion MUST then add the radius and heading offset. */
    u16 radial; /* 0x04 */
    u8 pad6[6];
    /** First event mask. @behavior Event spawning MUST pass it on. */
    s32 eventMask; /* 0x0C */
    /** Second event mask. @behavior Event spawning MUST pass it on. */
    s32 secondaryEventMask; /* 0x10 */
    u8 pad14[2];
    /** Nonzero when the device has a sound. @behavior Activation MUST test it. */
    s16 soundEnabled; /* 0x16 */
    /** Sound of the device. @behavior Playback MUST use it. */
    s16 soundIndex; /* 0x18 */
    u8 pad1A[0xA];
    /** Motion behaviour flags. @behavior Platform stages MUST follow them. */
    s32 transitionFlags; /* 0x24 */
    /** Bob mode. @behavior Motion MUST select the bob curve by it. */
    u8 bobMode; /* 0x28 */
    /** Nonzero for linear movement. @behavior Motion MUST then skip easing. */
    u8 linear; /* 0x29 */
    /** Yaw mode. @behavior Motion MUST select how the platform turns. */
    u8 yawMode; /* 0x2A */
    /** Height the device rises. @behavior Motion MUST add it over the travel. */
    f32 rise; /* 0x2C */
    /** Radius of circular movement. @behavior Used when radial is set. */
    f32 radius; /* 0x30 */
    /** Heading of the movement. @behavior Used when radial is set. */
    f32 heading; /* 0x34 */
    /** Time of a transition. @behavior Opening and closing MUST take this long. */
    f32 transitionTime; /* 0x38 */
    /** Turn over the travel. @behavior Motion MUST add it to the start heading. */
    f32 yaw; /* 0x3C */
    /** Motion speed. @behavior Setup MUST seed the motion from it. */
    f32 speed; /* 0x40 */
    /** Bob height. @behavior Bobbing MUST scale by it. */
    f32 bob; /* 0x44 */
    /** Progress step scale. @behavior Progress MUST advance by it. */
    f32 progressScale; /* 0x48 */
    /** Time before opening. @behavior The state timer MUST reach it. */
    f32 openThreshold; /* 0x4C */
    /** Time before closing. @behavior The state timer MUST reach it. */
    f32 closeThreshold; /* 0x50 */
    /** Delay after a trigger. @behavior Motion MUST NOT start before it. */
    f32 triggerDelay; /* 0x54 */
    /** Displacement of the travel. @behavior Motion MUST cover it. */
    f32 displacement; /* 0x58 */
    /** Duration of the travel. @behavior A moving stage MUST last this long. */
    f32 duration; /* 0x5C */
} CPlatformIntelligence;

/**
 * Intelligence record of a moving device.
 * @behavior The platform settings MUST follow the common intelligence head.
 */
typedef struct ActorMotionResource {
    /** Common intelligence head. @behavior Its kind MUST select the settings layout. */
    IntelligenceHead head; /* 0x00 */
    /** Platform settings. @behavior Device motion MUST read them. */
    CPlatformIntelligence motion; /* 0x14 */
} ActorMotionResource;

/**
 * AI state of a moving device: the actor AI state followed by the device words.
 * @behavior Setup MUST clear the device words before the first update.
 */
typedef struct ActorMotionState {
    /** Actor AI state. @behavior Device modes, timers and handlers MUST live here. */
    ActorBoneTwistState ai; /* 0x000 */
    /** Special effects handler. @behavior MAY be null. */
    void *specialEffects; /* 0x120 */
    union {
        /** Animation word of the device. @behavior MUST alias triggerTime. */
        s32 animation;
        /** Time the trigger has been held. @behavior Motion MUST wait for the trigger delay. */
        f32 triggerTime;
    }; /* 0x124 */
    union {
        struct {
            /** Uses left. @behavior Zero MUST stop further use. */
            s32 remainingCount;
            /** Set once a flag or frag tag marker was taken. @behavior The pickup MUST NOT fire while it is set. */
            s32 taken;
            /** Word cleared by setup; only shake reads it. @behavior Setup MUST clear it. */
            s32 clearedShakeWord;
        };
        /** Shake offset. @behavior A shaking platform MUST add it to its position. */
        CVector3 shake;
    }; /* 0x128 */
    /** Yaw of the motion. @behavior Setup MUST clear it. */
    f32 yaw; /* 0x134 */
    /** Pitch of the motion. @behavior Setup MUST clear it. */
    f32 pitch; /* 0x138 */
    /** Motion progress. @behavior Motion MUST advance it. */
    f32 progress; /* 0x13C */
    /** Words cleared by setup; no reader is known. @behavior Setup MUST clear them. */
    s32 clearedWords[4]; /* 0x140 */
    u8 pad150[0x18];
    /** Word cleared by setup; no reader is known. @behavior Setup MUST clear it. */
    s32 clearedWord168; /* 0x168 */
    /** Time the device has been open. @behavior Closing MUST wait for it. */
    s32 openTimer; /* 0x16C */
} ActorMotionState;

/**
 * AI state of a weapon actor: the common actor AI state followed by the weapon words.
 * @behavior Weapon modes, timers and handlers MUST live in ai; a weapon switch MUST reset the weapon words.
 * @invariant pad140 holds a word no weapon code reads.
 */
typedef struct WeaponFireState {
    /** Actor AI state. @behavior Its mode table, running mode and timers MUST drive the weapon. */
    ActorBoneTwistState ai; /* 0x000 */
    /** Animation count of the weapon. @behavior Equipping MUST take it from the weapon table. */
    s32 animationCount; /* 0x120 */
    /** Spin added each step. @behavior Equipping MUST clear it. */
    f32 spinStep; /* 0x124 */
    /** Spin of the weapon part. @behavior The weapon MUST advance it. */
    f32 spin; /* 0x128 */
    /** Charge the weapon starts with. @behavior Fire state setup MUST set it. */
    f32 initialCharge; /* 0x12C */
    /** Time left before another shot may start. @behavior A positive value MUST refuse firing and count down. */
    f32 charge; /* 0x130 */
    /** Rest pitch of the weapon. @behavior The weapon MUST ease back to it. */
    f32 restPitch; /* 0x134 */
    /** Reset word of the weapon state. @behavior A weapon switch MUST clear it. */
    s32 resetState; /* 0x138 */
    /** Fire mode. @behavior 1 MUST mean the primary mode and 2 the alternate one. */
    s32 mode; /* 0x13C */
    u8 pad140[4];
    /** Rounds left in the weapon. @behavior Weapons with a magazine MUST refuse to fire at zero. */
    s32 rounds; /* 0x144 */
    /** Cooldown of the weapon. @behavior A positive value MUST count down each frame. */
    f32 cooldown; /* 0x148 */
    /** Set while a marker trigger is held. @behavior A release MUST clear it. */
    s32 triggered; /* 0x14C */
    /** Alternate marker state. @behavior It MUST toggle between triggers. */
    s32 alternate; /* 0x150 */
} WeaponFireState;
#endif
