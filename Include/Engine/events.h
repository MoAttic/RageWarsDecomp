#ifndef ENGINE_EVENTS_H
#define ENGINE_EVENTS_H
struct Clip;
struct ParamsEventsStartActorEmitter;
struct EventCounterParameters;
#include "Common/small_records.h"
extern float k_eventEmitterAngleConstants;
#include "Engine/Instance/gobjinst.h"
#include "Common/globals.h"
#include "Common/runtime_declarations.h"
#include "types.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/actorresourceheader.h"
#include "Common/particle_lighting.h"
#include "Menu/Items/Scene/scene_registeractorinscenelists.h"
typedef struct Spawn Spawn;



/**
 * Effect id and scale pair.
 *
 * @behavior Holds the id of an effect and the scale it plays at.
 */
struct Extra {
    s32 id; /* effect id */
    f32 scale; /* play scale */
};
typedef struct Extra Extra;

/**
 * Model node that covers a hit, used as the shield of an actor.
 *
 * @behavior The node's damage scaler multiplies the damage taken, and its material type selects the reflect
 *    response, 4 or 5.
 */
struct Shield {
    ModelBoneRecord node; /* model node found nearest to the hit */
};
typedef struct Shield Shield;


struct Shield;
struct ActorEmitterSource;
struct BoxContactActor;
struct ContextEventsStartActorEmitter;
struct Filter;
struct LevelActor;
struct Player;
struct Shared_ReactionActor;
struct Target;

/**
 * Head of an instance record.
 *
 * @behavior Holds the instance category, its model and texture selectors and its 16-bit object type.
 */
struct Target {
    u8 kind; /* instance category */
    s8 model; /* model variant */
    s8 shadowModel; /* shadow model variant */
    s8 texture; /* texture variant */
    u16 type; /* object type */
};

struct Vec4s;

typedef struct Vec4s Vec4s;

extern float k_clipEventLowFlagScale;

struct ResourceManagerState;

struct Triple;

extern float k_damageSpecialScale;

struct Player;

struct Body;

struct Character;

struct Controller;

struct Controls;

struct Ctrl;

struct Held;

struct Mode;

struct Model;

struct Mount;

struct Profile;

struct Record;

struct Settings;

struct Shared_Body;

struct Shared_Hud;

struct Shared_Model;

struct Shared_Profile;

struct Shared_StateInfo;

struct Shared_Voice;

struct StateInfo;

struct TeamInfo;

struct GameplayCamera;

struct GameplayCamera;

extern float k_clipEventDefaultScale;

struct BoxContactActor;

struct s_CEventValueFormat7a;

typedef struct s_CEventValueFormat7a CEventValueFormat7a;

extern float k_damageDefaultScale;

extern float k_playerEventClipHeightAndAngle;

extern float k_damageEuropeanFalloffScale;

extern float k_clipEventHighFlagScale;

extern float k_weaponHitHeightScale;

typedef struct Target Target;


extern void Weapon_SpawnTargetPlayerFireEffect(void *aiTarget, s32 behaviorFlags, s32 effect);

/**
 * Event position as passed by the fire within height range event.
 *
 * @behavior Holds the x and z words and the height float of the event position.
 */
struct TripleEventsFireWithinHeightRange {
    s32 x; /* x word of the position */
    f32 y; /* height of the position */
    s32 z; /* z word of the position */
};



/**
 * Request to spawn an effect.
 *
 * @behavior Holds the spawn position, the effect kind and the effect size.
 */
struct Spawn {
    CVector3 position; /* spawn position */
    s32 kind; /* effect kind */
    f32 size; /* effect size */
};


/**
 * Damage packet passed by value to the area-hit callbacks.
 *
 * @behavior Holds the hit radius, the damage amount and a control word whose low byte is the impulse.
 */
typedef struct Shared_DamageParameters {
    u16 radius; /* hit radius */
    u16 damage; /* damage amount */
    union {
        s32 control; /* whole control word */
        s8 impulse; /* knockback strength, the first byte of control */
    };
} Shared_DamageParameters;

extern void Events_DispatchCallback(void *actor, void *source, s32 event, CVector3 position, struct ResourceManagerState state);

extern void Events_ForwardCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams);

/**
 * Four signed 16-bit values.
 *
 * @behavior Holds the x, y, z and w of an event value.
 */
struct Vec4s {
    s16 x; /* first value */
    s16 y; /* second value */
    s16 z; /* third value */
    s16 w; /* fourth value */
};

/**
 * Event value that starts a camera fade.
 *
 * @behavior Holds the fade step, the fade red and the fade blue with four more bytes of fade settings.
 */
struct s_CEventValueFormat7a {
    u8 a; /* first fade setting */
    u8 b; /* second fade setting */
    u8 c; /* third fade setting */
    u8 m_FadeStep; /* fade step */
    u8 m_FadeRed; /* fade red */
    u8 f; /* sixth fade setting */
    u8 m_FadeBlue; /* fade blue */
};

extern void Events_RequestActorPosition(s32 source, void *target, s32 kind, CVector3 position, struct IntPair positionParams);

extern void Events_ConsumeEventArgument(int source, int target, int kind, int eventArgument);

extern void Events_PreserveEventArgument(int source, int target, int kind, int eventArgument);
extern void Events_RunSecondNodeOperation(s32 actor, s32 unusedTarget, s32 unusedKind, CVector3 position);
extern void Events_SetActorEventBit(void *sourceActor, s32 targetActor, s32 eventKind, s32 eventPositionBase, s32 eventPositionY, s32 eventPositionZ, s32 eventParams);
extern void Events_SpawnActorEffect(void *actor, int target, int kind, struct Triple input, int event);

extern void Events_StartCameraFadeAtPoint(s32 source, s32 target, s32 kind, Triple testPoint, CEventValueFormat7a fadeParams);
extern void Events_StopClipEvent(s32 source, s32 target, s32 kind, s32 eventPositionWord, s32 positionYWord, s32 positionZWord, s32 eventParams);
extern void Events_SpawnActorEffect(void *actor, int target, int kind, Triple input, int event);
extern void Events_ApplyFlag100RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_ApplyFlag100RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_ApplyFlag200RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_ApplyFlag200RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_ApplyFlag400RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_ApplyDirectDamage(unsigned char *source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_ApplyRadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_ApplyRadialDamageWithKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_SetActorLoopingSound(void *sourceActor, struct LevelActor *object, s32 third, struct IntPair pair, s32 fifth, s32 sixth);
extern void Events_StopActorLoopingSound(void *sourceActor, struct LevelActor *object, s32 third, struct IntPair pair);
extern void Events_DeactivateActor(struct LevelActor *object, s32 second, s32 third, struct IntPair pair);
extern void Events_ApplyFlag400RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params);
extern void Events_StartActorEmitter(struct ActorEmitterSource *sourceActor, struct ContextEventsStartActorEmitter *targetContext, s32 eventKind, Triple emitterPosition, struct ParamsEventsStartActorEmitter emitterParams);
extern void Events_SpawnFilteredActorEffect(void *actor, struct Filter *filter, s32 unusedEventKind, Triple position, struct IntPair effectParams);
extern void Events_StartEnabledCameraEmitter(s32 sourceActor, s32 targetActor, s32 eventKind, Triple t, Vec4s v);
extern void Events_StartDisabledCameraEmitter(s32 sourceActor, s32 targetActor, s32 eventKind, Triple t, Vec4s v);
extern void Events_PostGameplayMessage(void *owner, struct LevelActor *actor, s32 event, Triple position, ResourceManagerState params);
extern void Events_SpawnAttachedEffect(struct LevelActor *source, void *hostObject, s32 eventKind, Spawn spawn);
extern s32 Events_SpawnPositionedEffect(s32 sourceActor, struct LevelActor *targetActor, s32 eventKind, Triple eventPosition, Extra effectParams);
extern void Events_PlayClipEvent(s32 unusedSource, struct BoxContactActor *targetActor, s32 unusedEventKind, CVector3 soundPosition, struct Clip clipParams);
extern void Events_RunActorNodeOperation(s32 actor, s32 unusedTarget, s32 unusedKind, CVector3 position);
extern void Events_FireWithinHeightRange(struct LevelActor *sourceActor, s32 target, s32 kind, struct TripleEventsFireWithinHeightRange eventPosition, struct IntPair params);
extern void Events_PlayTeamEffect(struct LevelActor *actor, struct LevelActor *source, s32 eventKind, CVector3 position, struct EventCounterParameters params);

extern f32 Events_GetActorSizeScale(u8 *other);
extern void Events_ApplyDamageEvent(struct Shared_ReactionActor *source, struct Shared_ReactionActor *target, s32 kind, CVector3 position, Shared_DamageParameters params, s32 falloff, s32 knockback, s32 flags);
extern void Events_UpdateNodeAtPosition(void *actor, CVector3 input, s32 enableNodeFlag);
extern char g_actorParticleEffectSystem[];
extern const f32 k_damageEventScaleConstants[16];
extern f32 k_damageRadiusScale;
extern f32 k_eventEmitterAndClipScaleConstants;
extern f32 k_positionedSoundAlternateGain;
extern f32 k_positionedSoundDefaultGain;
extern s32 g_damageShieldSelection;
extern struct Shield g_damageFallbackShield;
struct CCollisionResults;
extern struct CCollisionResults *g_collisionCurrentActor;
extern f32 k_playerEventClipScale[2];
extern void Events_PlayTeamClip(struct LevelActor *, struct LevelActor *, s32, CVector3, struct EventCounterParameters);

struct Shared_World;
#endif
