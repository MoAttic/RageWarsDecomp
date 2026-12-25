#ifndef COMMON_ANIMATIONTRIGGERDEFINITION_H
#define COMMON_ANIMATIONTRIGGERDEFINITION_H
#include "Fx/fx_spawnimpactmark.h"
struct Shared_World;
struct ActorLinkCallbackEvent;
struct Shared_Actor;
struct Player;
#ifndef COMMON_ANIMATIONTRIGGERDEFINITION_BODY_H
#define COMMON_ANIMATIONTRIGGERDEFINITION_BODY_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/resident_event_handler.h"
#include "Common/audio_callbacks.h"
#include "Common/vector4f.h"
#include "Common/level_actor.h"
#include "Common/rec.h"
#include "Cbarrel/barrel_spawnflaggedeffects.h"
#include "Ai/player_symbols.h"
#include "Engine/trigger_links.h"
#include "Common/breakable_hits.h"
struct Shared_ReactionActor;

extern unsigned int Device_GetHitStateBit(void *object);

extern void MovingAI_ChooseTriggerDelay(void *levelActor, void *actorMotionState);


struct Damage;
typedef struct Damage Damage;

struct Cell;
typedef struct Cell Cell;



/**
 * A sound word split in halves, 0x54E0 layout.
 * @behavior The low half MUST name the sound.
 */
typedef struct {
    /** Upper half of the sound word. @behavior Sound playback MUST NOT use it. */
    s16 hi;
    /** Sound id. @behavior MUST be passed to sound playback. */
    s16 id;
} Half54E0;
/**
 * A sound word read whole or in halves, 0x54E0 layout.
 * @behavior -1 in the whole word MUST mean no sound.
 */
typedef union {
    /** Whole sound word. @behavior -1 MUST mean no sound. */
    s32 whole;
    /** Halves of the sound word. @behavior The low half MUST name the sound. */
    Half54E0 half;
} Word54E0;
struct Damage;
/**
 * Destructible settings of an actor definition: health, activation and death effects and damage stages.
 * @behavior The lowest threshold above the health share MUST select the stage.
 */
struct Damage {
    /** Damage flags. @behavior MUST decide which hits count. */
    s32 flags;
    /** Starting health. @behavior MUST match the destructible record. */
    s16 health;
    /** Collision radius. @behavior MUST match the destructible record. */
    f32 radius;
    /** Collision height. @behavior MUST match the destructible record. */
    f32 height;
    /** Idle animation. @behavior MUST match the destructible record. */
    s32 idleAnimation;
    /** Distance that activates the actor. @behavior MUST match the destructible record. */
    f32 autoGoRadius;
    /** Activation animation. @behavior MUST match the destructible record. */
    s32 goAnimation;
    /** Activation effect. @behavior -1 MUST spawn nothing. */
    s32 goParticleEffect;
    /** Activation sound. @behavior -1 MUST play nothing. */
    s32 goSoundEffect;
    /** First activation effect mask. @behavior MUST be passed to the flagged effects. */
    s32 goPickupsFlag1;
    /** Second activation effect mask. @behavior MUST be passed to the flagged effects. */
    s32 goPickupsFlag2;
    /** Death animation. @behavior Zero MUST clear the actor collision flags. */
    s32 goDeathAnimation;
    /** Death effect. @behavior -1 MUST spawn nothing. */
    s32 goDeathParticleEffect;
    /** Death sound. @behavior -1 MUST play nothing. */
    Word54E0 goDeathSoundEffect;
    /** First death effect mask. @behavior MUST be passed to the flagged effects. */
    s32 goDeathPickupsFlag1;
    /** Second death effect mask. @behavior MUST be passed to the flagged effects. */
    s32 goDeathPickupsFlag2;
    /** Totem mission duration. @behavior MUST match the destructible record. */
    s32 totemMissionDuration;
    /** Enemies attacking the totem. @behavior MUST match the destructible record. */
    s16 enemiesAttacking;
    /** Enemies to kill to save the totem. @behavior MUST match the destructible record. */
    s16 enemiesToKill;
    /** Model of each stage. @behavior MUST be applied when its stage is chosen. */
    u8 model[4];
    /** Time of each stage. @behavior MUST be applied with the model. */
    u8 time[4];
    /** Health percentage of each stage. @behavior Zero MUST disable the stage. */
    u8 threshold[4];
};

struct Health;
/**
 * Health words of an actor motion state.
 * @behavior Damage MUST NOT leave health below zero.
 */
struct Health {
    /** Motion flags. @behavior Damage handling MUST NOT change them. */
    s32 flags;
    /** Current health. @behavior Zero MUST request the destroyed state. */
    s32 health;
    /** Starting health. @behavior MUST be nonzero when a share is computed. */
    s32 maxHealth;
    u8 padBeforeModel[0x118];
    /** Model of the current stage. @behavior Damage MUST write it. */
    s32 model;
    /** Time of the current stage. @behavior Damage MUST write it. */
    s32 time;
};

struct Trigger;
extern void Device_EnableTriggerActor(struct Trigger *trigger);

extern void Action_RaiseMotionSpeed(void *ownerActor, char *object, float value);

struct CallbackHolder;
typedef struct CallbackHolder CallbackHolder;

extern int DamageAI_GetActivationSound(void *owner);

struct Access_s32_40;
typedef struct Access_s32_40 Access_s32_40;

struct Hit;
/**
 * A hit delivered to an actor.
 * @behavior Handlers MUST test the flags before applying damage.
 */
struct Hit {
    /** Damage source actor. @behavior MUST match the damage request. */
    struct Shared_ReactionActor *source;
    /** Damage amount. @behavior MUST be subtracted from health. */
    s32 damage;
    /** Damage radius. @behavior MUST match the damage request. */
    f32 radius;
    /** Hit flags. @behavior Bit 0x200 MUST select the hit class. */
    u32 flags;
};

struct Damageable;
typedef struct Damageable Damageable;

struct ActorLinkCallbackEvent;
typedef struct ActorLinkCallbackEvent ActorLinkCallbackEvent;

struct BreakableHitContext;
struct ActorMotionState;
extern void DamageAI_ClearCollisionFlagsOnHit(struct BreakableHitContext *breakableHitContext, struct ActorMotionState *hitState);





extern float k_spawnActionMaximumDelay;

extern void Device_DrawSpawnedModel(void *levelActor, void *spawnDispatchOwner, void *modelLookup);

extern void SpawnAI_InitializeActorDispatch(void *levelActor, void *actorMotionState);

extern float k_triggerDelayPercentScale;

struct Health;
typedef struct Health Health;




struct Action;
typedef struct Action Action;



struct Action;
/**
 * The motion state as a timed action uses it.
 * @behavior Setup MUST seed the delay, counter and duration.
 */
struct Action {
    /** The motion state. @behavior Its speed word MUST hold the delay. */
    ActorMotionState motion;
};

struct CallbackHolder;
/**
 * The motion hooks as the state callback dispatch sees them.
 * @behavior A null callback MUST be skipped.
 */
struct CallbackHolder {
    /** The hooks. @behavior The step callback MUST receive the actor and state. */
    InteractionModeInfo hooks;
};

struct ActorLinkCallbackEvent;
/**
 * The motion state as the state callback dispatch sees it.
 * @behavior A null hook record MUST be skipped.
 */
struct ActorLinkCallbackEvent {
    /** The motion state. @behavior Its hooks MUST hold the state callback. */
    ActorMotionState motion;
};


struct Descriptor;
/**
 * An actor definition as damage handling reads it.
 * @behavior The destructible settings MUST follow the intelligence head.
 */
struct Descriptor {
    /** Intelligence record head. @behavior MUST precede the type settings. */
    IntelligenceHead head;
    /** Destructible settings. @behavior MUST drive stage selection. */
    Damage damage;
};
struct Damageable;
/**
 * A level actor that takes damage.
 * @behavior Its team byte MUST receive the model stage.
 */
struct Damageable {
    /** The actor. @behavior Its definition MUST hold damage settings. */
    LevelActor actor;
};

extern void Device_ClearCollisionFlagsOnHit(void *levelActor, void *hitState);

struct Cell;
/**
 * The motion state as trigger range tests see it.
 * @behavior The test MUST read the contact team and pending action.
 */
struct Cell {
    /** The motion state. @behavior Its contact team MUST be compared with the actor teams. */
    ActorMotionState motion;
};

extern int Device_IsHitStateBitClear(struct Hit *hitRecord);

struct Hit;
typedef struct Hit Hit;

extern int DamageAI_GetDefinitionValue(void *object);




struct LevelActor;
extern void DamageAI_InitializeDispatch(struct LevelActor *source, void *dest);

extern int DamageAI_GetActivationMode(void *actor);

/**
 * A sound word split in halves, 0x5324 layout.
 * @behavior The low half MUST name the sound.
 */
typedef struct {
    /** Upper half of the sound word. @behavior Sound playback MUST NOT use it. */
    s16 hi;
    /** Sound id. @behavior MUST be passed to sound playback. */
    s16 id;
} Half5324;
/**
 * A sound word read whole or in halves, 0x5324 layout.
 * @behavior -1 in the whole word MUST mean no sound.
 */
typedef union {
    /** Whole sound word. @behavior -1 MUST mean no sound. */
    s32 whole;
    /** Halves of the sound word. @behavior The low half MUST name the sound. */
    Half5324 half;
} Word5324;
/**
 * Activation settings: the head of the destructible settings.
 * @behavior Activation MUST follow these settings.
 */
typedef struct {
    /** Destructible flags. @behavior MUST match the destructible record. */
    s32 flags;
    /** Starting health. @behavior MUST match the destructible record. */
    s16 health;
    /** Collision radius. @behavior MUST match the destructible record. */
    f32 radius;
    /** Collision height. @behavior MUST match the destructible record. */
    f32 height;
    /** Activation sound. @behavior Zero MUST select the default sound. */
    s32 sound;
    /** Distance that activates the actor. @behavior MUST match the destructible record. */
    f32 autoGoRadius;
    /** Activation mode. @behavior Zero MUST clear the actor collision flags. */
    s32 activationMode;
    /** Effect kind to spawn. @behavior -1 MUST spawn nothing. */
    s32 spawnEffectKind;
    /** Sound id word. @behavior -1 MUST play nothing. */
    Word5324 soundIdWord;
    /** First effect mask. @behavior MUST be passed to the flagged effects. */
    s32 primaryEffectMask;
    /** Second effect mask. @behavior MUST be passed to the flagged effects. */
    s32 secondaryEffectMask;
} Rec5324;
/**
 * An actor definition that carries the activation settings.
 * @behavior The settings MUST follow the intelligence head.
 */
typedef struct {
    /** Intelligence record head. @behavior MUST precede the type settings. */
    IntelligenceHead head;
    /** Activation settings. @behavior MUST be read through the definition. */
    Rec5324 r;
} Hold5324;
/**
 * An actor definition as its value word is read.
 * @behavior The reader MUST NOT modify the definition.
 */
struct Access_s32_40 {
    /** Intelligence record head. @behavior MUST precede the type settings. */
    IntelligenceHead head;
    /** Activation settings. @behavior MUST precede the value. */
    Rec5324 go;
    /** Death animation word. @behavior MUST be returned unchanged. */
    int field;
};
/**
 * An actor position as a vector or three words, 0x5324 layout.
 * @behavior Both members MUST describe the same point.
 */
typedef union {
    /** Position as a vector. @behavior Sounds MUST use it. */
    CVector3 v;
    /** Position as three words. @behavior Effects MUST receive it by value. */
    Triple t;
} Pos5324;
/**
 * A level actor as the 0x5324 activation reads it.
 * @behavior Activation MUST update the actor flags.
 */
typedef struct {
    /** Actor kind. @behavior Activation MUST NOT change it. */
    u8 kind;
    /** Actor team. @behavior Activation MUST NOT change it. */
    s8 team;
    /** Second spawn selector. @behavior Activation MUST NOT change it. */
    char spawnSecond;
    /** Render pass. @behavior Activation MUST NOT change it. */
    s8 renderPass;
    /** Model index. @behavior Activation MUST NOT change it. */
    s16 modelIndex;
    /** Actor position. @behavior Sounds and effects MUST use it. */
    Pos5324 pos;
    /** Model word. @behavior Activation MUST NOT change it. */
    s32 model;
    /** Actor definition. @behavior MUST be non null. */
    Hold5324 *holder;
    u8 padBeforeFlags[0xe4];
    /** Actor flags. @behavior Activation MUST clear the collision bits it names. */
    s32 flags;
} Obj5324;
struct Shared_World;

extern void Barrel_SpawnActorEffect(void *, s32, Triple, s32);
struct Player;

struct Shared_World;

/**
 * Generator settings of a spawner: what it creates, how many and how often.
 * @behavior Delays MUST be rolled between the two intervals and live spawns MUST stop at the limit.
 */
typedef struct {
    /** Generator flags. @behavior MUST select the trigger conditions and pickup tables. */
    u32 flags;
    /** Generator type. @behavior MUST select model, particle or pickup. */
    s32 kind;
    /** Spawn budget. @behavior MUST seed the remaining spawn count. */
    s16 finiteTotal;
    /** Live spawn limit. @behavior Spawning MUST stop at this count. */
    s16 maxActive;
    /** Shortest delay. @behavior MUST NOT exceed the longest delay. */
    f32 intervalMinimum;
    /** Longest delay. @behavior The delay MUST be rolled below it. */
    f32 intervalMaximum;
    /** Spawned object. @behavior -1 MUST block a spawn of type 0. */
    s16 id;
    /** Spawned variation. @behavior -1 MUST block a spawn of type 0. */
    s16 selector;
    /** Initial velocity. @behavior Scene effects MUST start with it. */
    CVector3 velocity;
    /** Effect group id. @behavior Particle spawns MUST use it. */
    s16 count;
} SpawnDefinition;
/**
 * A spawner definition with its generator settings.
 * @behavior The settings MUST follow the intelligence head.
 */
struct ActorActionDescriptor {
    /** Intelligence record head. @behavior MUST precede the type settings. */
    IntelligenceHead head;
    /** Generator settings. @behavior MUST drive spawning. */
    SpawnDefinition info;
};

/**
 * The motion state as spawners and damageable actors install their handlers.
 * @behavior Installation MUST set every handler.
 */
typedef struct {
    /** The motion state. @behavior Its animation word MUST hold the live spawn count. */
    ActorMotionState motion;
} SpawnDispatchOwner;
extern s32 Player_IsAmmoPickupBelowCapacity(void *context, s32 pickupType);
extern int Playerai_IsHealthBelowThreshold(struct Player *object, s32 choiceId);

#endif
#include "Engine/actor_state_bits.h"
#include "Engine/Audio/T2SoundElement.h"
typedef struct ActorActionDescriptor ActorActionDescriptor;
typedef struct Descriptor Descriptor;
#endif
