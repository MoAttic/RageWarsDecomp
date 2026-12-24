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
/**
 * Trigger settings of an actor: flags, animation ids and delay bounds.
 * @behavior Delays MUST be rolled between the two bounds.
 */
typedef struct AnimationTriggerDefinition {
    /** Trigger flags. @behavior MUST select the trigger conditions. */
    s32 flags;
    /** Spawn kind switch. @behavior Zero MUST require both animation ids. */
    s32 enabled;
    /** Halfword no trigger code reads. @behavior Readers MUST NOT depend on it. */
    s16 unusedAfterEnabled;
    /** Live spawn limit. @behavior Spawning MUST stop at this count. */
    s16 animation;
    /** Shortest delay. @behavior MUST NOT exceed the longest delay. */
    f32 delayMinimum;
    /** Longest delay. @behavior The delay MUST be rolled below it. */
    f32 delayMaximum;
    /** First animation id. @behavior -1 MUST block a spawn of kind 0. */
    s16 firstAnimation;
    /** Second animation id. @behavior -1 MUST block a spawn of kind 0. */
    s16 secondAnimation;
} AnimationTriggerDefinition;
/**
 * An actor definition that wraps an animation trigger.
 * @behavior The trigger MUST follow the common definition words.
 */
typedef struct {
    /** Definition kind. @behavior MUST select the handler. */
    s32 kind;
    /** Words trigger handling does not read. @behavior Trigger handling MUST NOT depend on them. */
    s32 wordsBeforeTrigger[4];
    /** Embedded trigger. @behavior Delays and animation ids MUST be read from it. */
    AnimationTriggerDefinition trigger;
} AnimationTriggerResource;


extern unsigned int Device_GetHitStateBit(void *object);

extern void MovingAI_ChooseTriggerDelay(void *levelActor, void *actorMotionState);


struct ActionInfo;
/**
 * Action settings of an actor definition.
 * @behavior Timed actions MUST start from these settings.
 */
struct ActionInfo {
    /** Action flags. @behavior Bit 0x10 MUST be tested before a delay starts. */
    s32 flags;
    /** Word action setup does not read. @behavior Action setup MUST NOT depend on it. */
    s32 wordAfterFlags;
    /** Action duration. @behavior MUST seed the action counter. */
    s16 duration;
};

struct Damage;
typedef struct Damage Damage;

struct Cell;
typedef struct Cell Cell;



struct Damage;
/**
 * Damage stages of an actor definition.
 * @behavior The lowest threshold above the health share MUST select the stage.
 */
struct Damage {
    /** Damage flags. @behavior MUST decide which hits count. */
    s32 flags;
    /** Words damage handling does not read. @behavior Damage handling MUST NOT depend on them. */
    s32 wordsBeforeModel[17];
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
    /** Words damage handling does not read. @behavior Damage handling MUST NOT depend on them. */
    s32 wordsBeforeModel[70];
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
    /** Word hit handling does not read. @behavior Hit handling MUST NOT depend on it. */
    s32 wordBeforeDamage;
    /** Damage amount. @behavior MUST be subtracted from health. */
    s32 damage;
    /** Word hit handling does not read. @behavior Hit handling MUST NOT depend on it. */
    s32 wordBeforeFlags;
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

struct ActionInfo;
typedef struct ActionInfo ActionInfo;

struct CallbackHolder;
/**
 * The motion hooks as the state callback dispatch sees them.
 * @behavior A null callback MUST be skipped.
 */
struct CallbackHolder {
    /** The hooks. @behavior The step callback MUST receive the actor and state. */
    ActorMotionHooks hooks;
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
 * @behavior The damage settings MUST follow the common words.
 */
struct Descriptor {
    /** Words damage handling does not read. @behavior Damage handling MUST NOT depend on them. */
    s32 wordsBeforeDamage[5];
    /** Damage settings. @behavior MUST drive stage selection. */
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

struct Access_s32_40;
/**
 * An actor definition as its value word is read.
 * @behavior The reader MUST NOT modify the definition.
 */
struct Access_s32_40 {
    /** Words the value lookup does not read. @behavior The value lookup MUST NOT depend on them. */
    s32 wordsBeforeField[16];
    /** The value. @behavior MUST be returned unchanged. */
    int field;
};

extern int Device_IsHitStateBitClear(struct Hit *hitRecord);

struct Hit;
typedef struct Hit Hit;

extern int DamageAI_GetDefinitionValue(void *object);




struct LevelActor;
extern void DamageAI_InitializeDispatch(struct LevelActor *source, void *dest);

extern int DamageAI_GetActivationMode(void *actor);

struct ActorActionDescriptor;
/**
 * An actor definition as timed action setup reads it.
 * @behavior Settings MUST follow the common words.
 */
struct ActorActionDescriptor {
    /** Words action setup does not read. @behavior Action setup MUST NOT depend on them. */
    s32 wordsBeforeInfo[5];
    /** Action settings. @behavior MUST seed the action. */
    ActionInfo info;
};
struct ActorActionDescriptor;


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
 * Activation settings in the 0x5324 layout.
 * @behavior Activation MUST follow these settings.
 */
typedef struct {
    /** Words activation does not read. @behavior Activation MUST NOT depend on them. */
    s32 wordsBeforeSound[4];
    /** Activation sound. @behavior Zero MUST select the default sound. */
    s32 sound;
    /** Word activation does not read. @behavior Activation MUST NOT depend on it. */
    s32 wordAfterSound;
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
 * An actor definition that carries the 0x5324 settings.
 * @behavior The settings MUST follow the common words.
 */
typedef struct {
    /** Words activation does not read. @behavior Activation MUST NOT depend on them. */
    s32 wordsBeforeRecord[5];
    /** Activation settings. @behavior MUST be read through the definition. */
    Rec5324 r;
} Hold5324;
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
    /** Words activation does not read. @behavior Activation MUST NOT depend on them. */
    s32 wordsBeforePosition[2];
    /** Actor position. @behavior Sounds and effects MUST use it. */
    Pos5324 pos;
    /** Word activation does not read. @behavior Activation MUST NOT depend on it. */
    s32 wordAfterPosition;
    /** Actor definition. @behavior MUST be non null. */
    Hold5324 *holder;
    /** Words activation does not read. @behavior Activation MUST NOT depend on them. */
    s32 wordsBeforeFlags[57];
    /** Actor flags. @behavior Activation MUST clear the collision bits it names. */
    s32 flags;
} Obj5324;
struct Shared_World;

extern void Barrel_SpawnActorEffect(void *, s32, Triple, s32);
struct Player;

struct Shared_World;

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
/**
 * Activation settings in the 0x54E0 layout.
 * @behavior Activation MUST follow these settings.
 */
typedef struct {
    /** Words activation does not read. @behavior Activation MUST NOT depend on them. */
    s32 wordsBeforeMode[11];
    /** Activation mode. @behavior Zero MUST clear the actor collision flags. */
    s32 activationMode;
    /** Effect kind to spawn. @behavior -1 MUST spawn nothing. */
    s32 spawnEffectKind;
    /** Sound id word. @behavior -1 MUST play nothing. */
    Word54E0 soundIdWord;
    /** First effect mask. @behavior MUST be passed to the flagged effects. */
    s32 primaryEffectMask;
    /** Second effect mask. @behavior MUST be passed to the flagged effects. */
    s32 secondaryEffectMask;
} Rec54E0;
/**
 * An actor definition that carries the 0x54E0 settings.
 * @behavior The settings MUST follow the common words.
 */
typedef struct {
    /** Words activation does not read. @behavior Activation MUST NOT depend on them. */
    s32 wordsBeforeRecord[5];
    /** Activation settings. @behavior MUST be read through the definition. */
    Rec54E0 r;
} Hold54E0;
/**
 * An actor position as a vector or three words, 0x54E0 layout.
 * @behavior Both members MUST describe the same point.
 */
typedef union {
    /** Position as a vector. @behavior Sounds MUST use it. */
    CVector3 v;
    /** Position as three words. @behavior Effects MUST receive it by value. */
    Triple t;
} Pos54E0;
/**
 * A level actor as the 0x54E0 activation reads it.
 * @behavior Activation MUST update the actor flags.
 */
typedef struct {
    /** Words activation does not read. @behavior Activation MUST NOT depend on them. */
    s32 wordsBeforePosition[2];
    /** Actor position. @behavior Sounds and effects MUST use it. */
    Pos54E0 pos;
    /** Word activation does not read. @behavior Activation MUST NOT depend on it. */
    s32 wordAfterPosition;
    /** Actor definition. @behavior MUST be non null. */
    Hold54E0 *holder;
    /** Words activation does not read. @behavior Activation MUST NOT depend on them. */
    s32 wordsBeforeFlags[57];
    /** Actor flags. @behavior Activation MUST clear the collision bits it names. */
    s32 flags;
} Obj54E0;


/**
 * What a spawner creates.
 * @behavior The kind MUST select the spawn path.
 */
typedef struct {
    /** Spawn flags. @behavior MUST select the pickup tables. */
    u32 flags;
    /** Spawn kind. @behavior MUST select model, particle or pickup. */
    s32 kind;
    /** Words spawning does not read. @behavior Spawning MUST NOT depend on them. */
    s32 wordsBeforeId[3];
    /** Spawned id and definition selector. @behavior MUST name existing resources. */
    s16 id, selector;
    /** Initial velocity. @behavior Scene effects MUST start with it. */
    CVector3 velocity;
    /** Effect group id. @behavior Particle spawns MUST use it. */
    s16 count;
} SpawnDefinition;
/**
 * A spawner definition with its spawn settings.
 * @behavior The settings MUST follow the header.
 */
typedef struct {
    /** Common definition bytes. @behavior Spawning MUST NOT depend on them. */
    u8 header[0x14];
    /** Spawn settings. @behavior MUST drive the dispatch. */
    SpawnDefinition spawn;
} SpawnDispatchDefinition;
/**
 * A spawned level actor and its list link.
 * @behavior A new spawn MUST clear the state word.
 */
typedef struct SpawnDispatchActor {
    /** Kind, team and model selectors. @behavior Spawning MUST NOT depend on them. */
    u8 header[8];
    /** Position. @behavior Effects MUST spawn here. */
    Triple position;
    /** Room the actor is in. @behavior MAY be null. */
    void *world;
    /** Actor definition, led by its kind. @behavior MUST be non null. */
    s32 *definition;
    /** Words spawning does not read. @behavior Spawning MUST NOT depend on them. */
    s32 wordsBeforeState[97];
    /** State word. @behavior MUST be cleared on a new spawn. */
    s32 state;
    /** Words spawning does not read. @behavior Spawning MUST NOT depend on them. */
    s32 wordsBeforeNext[82];
    /** Next spawned actor. @behavior Null MUST end the list. */
    struct SpawnDispatchActor *next;
} SpawnDispatchActor;
/**
 * A spawner level actor.
 * @behavior Spawns MUST start at its position.
 */
typedef struct {
    /** Kind, team and model selectors. @behavior Spawning MUST NOT depend on them. */
    u8 header[8];
    /** Position. @behavior Spawns MUST start here. */
    CVector3 position;
    /** Room the actor is in. @behavior A set room MUST raise spawns to its floor. */
    void *world;
    /** Spawner definition. @behavior MUST be non null. */
    SpawnDispatchDefinition *definition;
    /** Second position used as spawn rotation. @behavior Models MUST take it. */
    CVector3 rotation;
    /** Motion angles. @behavior Spawning MUST NOT change them. */
    CVector3 motionAngles;
    /** Attached object. @behavior Spawning MUST NOT change it. */
    void *attached;
    /** Motion state word. @behavior Spawning MUST NOT change it. */
    s32 motionState;
    /** Motion index. @behavior Spawning MUST NOT change it. */
    s32 motionIndex;
    /** Floor height. @behavior Spawning MUST NOT change it. */
    f32 floorHeight;
    /** Floor direction. @behavior Spawning MUST NOT change it. */
    CVector3 floorDirection;
    /** Model scale. @behavior Spawning MUST NOT change it. */
    CVector3 modelScale;
    /** Rotation quaternion. @behavior Particle groups MUST take it. */
    CQuatern motion;
    /** Heading used as effect scale. @behavior Scene effects MUST take it. */
    f32 scale;
} SpawnDispatchObject;
/**
 * The motion state as spawners and damageable actors install their handlers.
 * @behavior Installation MUST set every handler.
 */
typedef struct {
    /** The motion state. @behavior Its animation word MUST hold the live spawn count. */
    ActorMotionState motion;
} SpawnDispatchOwner;
/**
 * Game settings as spawn dispatch reads them.
 * @behavior Dispatch MUST test the pickup switch.
 */
typedef struct {
    /** Common settings bytes. @behavior Readers MUST NOT depend on them. */
    u8 header[0x1D];
    /** Pickup table switch. @behavior A nonzero switch MUST use the fixed pickup tables. */
    u8 enabled;
} SpawnDispatchConfig;
extern s32 Player_IsAmmoPickupBelowCapacity(void *context, s32 pickupType);
extern int Playerai_IsHealthBelowThreshold(struct Player *object, s32 choiceId);

#endif
#include "Engine/actor_state_bits.h"
#include "Engine/Audio/T2SoundElement.h"
typedef struct ActorActionDescriptor ActorActionDescriptor;
typedef struct Descriptor Descriptor;
#endif
