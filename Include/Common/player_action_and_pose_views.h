#ifndef COMMON_PLAYER_ACTION_AND_POSE_VIEWS_H
#define COMMON_PLAYER_ACTION_AND_POSE_VIEWS_H
struct Actor126;
struct Object126;
struct Player;
#ifndef PLAYER_ACTION_AND_POSE_DECLARATIONS_H
#define PLAYER_ACTION_AND_POSE_DECLARATIONS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/actor_definition.h"
#include "Common/aiprofile.h"
#include "Common/level_actor.h"

extern f32 Playerai_EvaluateCubicComplement(f32 curveInput);

struct Player;
extern s32 Playerai_IsSpeedAboveThreshold(struct Player *actor);


struct Config;



struct Shared_PoseContext;
extern void Playerai_ApplyRangedPitchToMatrix(void *matrix, struct Shared_PoseContext *poseEvent);

struct Object126;
typedef struct Object126 Object126;



extern int Playerai_IsStateFifteen(struct Player *player);

extern float Playerai_SumActivePlayerDistances(void * roundContext, float * point);

struct Player;

extern float g_playerBodyFlagStatePitchOffset;

extern void Playerai_EmptyHandlerAfterInitializeStateBlendToZero_de(void);


extern float g_playerWeaponChargeBlendCutoff;

extern u8 Playerai_GetImpactSoundEnabled(s32 soundContext, s32 actorType);

struct Actor126;
typedef struct Actor126 Actor126;

extern float g_playerForceMarkerBasisScale;



extern void Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait(void *);

extern float g_sceneMinimumActorHeight;

struct PlayerRangedPitchLimits;
typedef struct PlayerRangedPitchLimits PlayerRangedPitchLimits;

extern void Playerai_ResetPlayerWeaponLock(void *lockedPlayerState);

extern float g_playerOffsetMarkerScale;

struct Player;



struct Player;
extern void Playerai_InitializeStateBlendToZero(struct Player *player);


struct PlayerRangedPitchLimits;
/**
 * @behavior Overlays a pitch limit record to expose its first and last event indices and the pitch divisor.
 */
struct PlayerRangedPitchLimits {
    ActorDefinitionHeader header;
    s8 firstEventIndex;
    s8 lastEventIndex;
    s8 pitchDivisor;
};

extern float g_playerForceMarkerTilt;








extern void Playerai_EmptyImpactSoundHook(void);

extern f32 g_playerCrouchClearanceMinimum;
extern f32 g_playerCrouchClearanceMaximum;

extern void Playerai_ClearPlayerWeaponLock(void *lockedPlayerState);

extern void Playerai_InitializeStateBlendTarget(struct Player *player);



struct Actor126;
/**
 * @behavior Overlays an actor record to expose its flags, a value at offset 0x1D4, its state halfword at 652 and an offset value at 0x728.
 */
struct Actor126 {
    struct Player player;
};




extern float g_playerActionBlendMinimumRise;





extern float k_playeraiForceMarkerActorOffset;

extern s32 Playerai_IsStateThreeLowerAnimationGroup(struct Player *player);

extern void Playerai_ApplyLinkedProjectileStatus(void * linkedActor, int statusArg, int projectileEvent);

struct Object126;
/**
 * @behavior Overlays a positioned object to expose its x and y coordinates and its angle.
 */
struct Object126 {
    LevelActor actor;
};

extern void Playerai_OffsetActorForForceMarker(struct Actor126 *actor, struct Object126 *positionedObject);




struct LevelActor;
extern s32 Playerai_HasLinkedWorldFlagSix(struct LevelActor *object);

extern float g_playerStateBlendTarget;



extern void Playerai_ReleaseMarkerSlot(void *ownerActor, s32 *markerSlot);



extern s32 Playerai_IsStateThreeUpperAnimationGroup(struct Player *player);

extern void Playerai_UpdateActionTransitionBlend(struct Player *actor);

extern float g_playerWeaponChargeBlendTarget;


extern void Playerai_UpdateWeaponEffectBlend(void *player);

#endif
#endif
