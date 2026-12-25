#ifndef COMMON_OBJ_H
#define COMMON_OBJ_H
struct Record;
struct Player;
struct LevelActor;
#include "types.h"
#include "Common/level_actor.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/aiprofile.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/actorresourceheader.h"
/**
 * Runtime state of a turret actor, from the start of its AI state.
 * @behavior Installation MUST set the handlers, and the sentry turret MUST retire when its count or timer runs out.
 */
struct TurretSetupState {
    /** AI state. @behavior Its mode table, handlers, running action and move time MUST drive the turret. */
    ActorBoneTwistState ai;
    /** Special effects handler. @behavior MUST pose the gun and rotation nodes. */
    void *specialEffects;
    /** Elevation turn speed. @behavior MUST ease toward the wanted elevation. */
    f32 speed;
    /** Track step per frame. @behavior MUST be cleared when the turret is set up. */
    f32 change;
    /** Count left on a sentry turret. @behavior Zero or less MUST retire the turret. */
    s32 remainingCount;
    /** Mounting direction. @behavior MUST point world up for a new sentry turret. */
    CVector3 aim;
    /** Seconds a sentry turret has run. @behavior Passing the state timeout MUST retire the turret. */
    f32 timer;
};

extern float k_turretInitialRange;

extern float k_turretVerticalAimLowerLimit;

struct CTurretIntelligence_t;
typedef struct CTurretIntelligence_t CTurretIntelligence;




extern float k_turretIdentityQuaternionW;


struct Result;
typedef struct Result Result;






extern float k_turretVerticalAimUpperLimit;

extern float k_turretVerticalAimUpperLimit;

struct CTurretIntelligence_t;
/**
 * Turret intelligence settings, the turret part of an actor definition.
 * @behavior Targeting, turning and track movement MUST be read from these settings.
 */
struct CTurretIntelligence_t {
    /** Settings shared by all enemies, not decoded here. @behavior MUST precede the turret settings. */
    u8 pad0[0x38];
    /** Turret flags. @behavior MUST match the turret intelligence record. */
    s32 m_dwFlags;
    /** Gun node. @behavior The pitch MUST be applied to this node. */
    s32 m_GunNode;
    /** Rotation node. @behavior -1 MUST mean that the turret has none. */
    s32 m_RotNode;
    /** Turn rate. @behavior MUST limit each turn and elevation step. */
    f32 rate;
    /** Turn range. @behavior A range below a full turn MUST clamp the heading. */
    f32 limit;
    /** Sight radius. @behavior Targets beyond it MUST be ignored. */
    f32 m_SightRadius;
    /** Sight angle. @behavior MUST match the turret intelligence record. */
    f32 m_SightAngle;
    /** Fire radius. @behavior The turret MUST NOT fire beyond it. */
    f32 range;
    /** Fire cone angle. @behavior The turret MUST fire only within half of it on either side. */
    f32 m_FireAngle;
    /** Rise of the track. @behavior MUST give the height of the track end. */
    f32 m_VertDist;
    /** Radius of the track. @behavior MUST give the flat distance to the track end. */
    f32 m_HorizDist;
    /** Heading of the track. @behavior MUST give the direction to the track end. */
    f32 m_HorizDir;
    /** Movement speed. @behavior MUST limit the track step. */
    f32 m_MoveSpeed;
    /** Starting position on the track. @behavior MUST match the turret intelligence record. */
    f32 m_StartOffset;
    /** Movement mode while the target is visible. @behavior MUST select hold, shuttle or follow. */
    u8 m_TargetVisibleMotionType;
    /** Movement mode without a visible target. @behavior MUST select hold, shuttle or follow. */
    u8 m_TargetNotVisibleMotionType;
};

/**
 * An actor definition as turrets and moving devices read it: the intelligence record head and its type settings.
 * @behavior The type settings MUST follow the common intelligence words.
 */
struct NavigationTrack {
    /** Intelligence type. @behavior MUST select the settings layout. */
    s32 kind;
    /** Intelligence flags. @behavior Bit 2 MUST be readable by instance setup. */
    u32 flags;
    /** Squared level of detail distance. @behavior MUST match the intelligence record. */
    f32 lodDistanceSquared;
    /** Definition id. @behavior MUST match the intelligence record. */
    s16 id;
    /** Model. @behavior MUST match the intelligence record. */
    u8 model;
    /** Second model. @behavior MUST match the intelligence record. */
    u8 secondModel;
    /** Shadow model. @behavior MUST match the intelligence record. */
    u8 shadowModel;
    /** Second shadow model. @behavior MUST match the intelligence record. */
    u8 secondShadowModel;
    /** Texture. @behavior MUST match the intelligence record. */
    u8 texture;
    /** Type settings. @behavior MUST be read through the layout the type selects. */
    CTurretIntelligence segment;
};


extern float k_turretStateTimeout;

extern f32 g_turretAimSine;


extern float k_turretTurnAngleScale;

struct TurretSetupState;

extern void Libsn_InstallDebuggerExceptionHooks(void);
extern int Libgultra_TrwGetSr(void);
extern void Libgultra_TrwSetSr(int sampleRate);

/**
 * A navigation actor seen as a player, a level actor or an owner record.
 * @behavior All members MUST describe the same actor.
 */
typedef union NavActor {
    /** The actor as a player. @behavior Position and heading MUST be read through it. */
    Player player;
    /** The actor as a level actor. @behavior Trackers MUST receive it. */
    LevelActor actor;
    /** The actor as a track owner. @behavior Track movement MUST receive it. */
    struct Owner owner;
} NavActor;
/**
 * A navigation vector with a fourth word.
 * @behavior Vector math MUST use only the three components.
 */
typedef struct NavVec {
    /** The vector. @behavior MUST hold the point or direction. */
    CVector3 v;
    /** Fourth word of the slot. @behavior Vector math MUST NOT read it. */
    f32 fourth;
} NavVec;


/**
 * A turret state as its mounting direction is read.
 * @behavior The direction MUST tilt world up onto the mount.
 */
struct RotationObject {
    /** The turret state. @behavior Its aim MUST hold the mounting direction. */
    struct TurretSetupState turret;
};


/**
 * @behavior Views the shared object layout that weapon event code uses and exposes its event enabled flag at offset 0xCB.
 */
struct WeaponEventSource {
    u8 padding000[0xCB];
    char eventEnabled; /* 0xCB */
};
#endif
