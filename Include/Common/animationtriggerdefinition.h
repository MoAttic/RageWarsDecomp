#ifndef COMMON_ANIMATIONTRIGGERDEFINITION_H
#define COMMON_ANIMATIONTRIGGERDEFINITION_H
#include "Fx/fx_spawnimpactmark.h"
struct Shared_World;
struct ActorLinkCallbackEvent;
struct Shared_Actor;
struct SharedPlayer;
#ifndef COMMON_ANIMATIONTRIGGERDEFINITION_BODY_H
#define COMMON_ANIMATIONTRIGGERDEFINITION_BODY_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/resident_event_handler.h"
#include "Common/audio_callbacks.h"
#include "Common/vector4f.h"
#include "Cbarrel/barrel_spawnflaggedeffects.h"
#include "Link/link_dispatchmatchingtriggers.h"
/**
 * @behavior Animation trigger definition. Holds flags, an enabled word, animation ids and minimum and maximum delay bounds, where movement definitions carry event masks instead.
 */
typedef struct AnimationTriggerDefinition {
    s32 flags;
    s32 enabled;
    s16 reserved8;
    s16 animation;
    f32 delayMinimum;
    f32 delayMaximum;
    s16 firstAnimation;
    s16 secondAnimation;
} AnimationTriggerDefinition;
/**
 * @behavior Resource record wrapping an animation trigger definition. Holds the resource kind followed by the embedded trigger.
 */
typedef struct AnimationTriggerResource {
    s32 kind;
    u8 reserved4[0x10];
    AnimationTriggerDefinition trigger;
} AnimationTriggerResource;


extern unsigned int Device_GetHitStateBit(void *object);

extern void MovingAI_ChooseTriggerDelay(void *levelActor, void *actorMotionState);


struct ActionInfo;
/**
 * @behavior Action information block. Holds a flag word and the action duration as a 16 bit value.
 */
struct ActionInfo {
    s32 flags;
    char pad4[4];
    s16 duration;
};

struct ActorTriggerRangeView;
typedef struct ActorTriggerRangeView ActorTriggerRangeView;

struct Damage;
typedef struct Damage Damage;

struct Cell;
typedef struct Cell Cell;



struct Damage;
/**
 * @behavior Damage settings of an actor. Holds flags plus the model, time and threshold byte quads.
 */
struct Damage {
    s32 flags;
    u8 pad4[0x44];
    u8 model[4];
    u8 time[4];
    u8 threshold[4];
};

struct Health;
/**
 * @behavior Health state of an actor. Holds the current and maximum health plus the model and time values.
 */
struct Health {
    u8 pad0[4];
    s32 health;
    s32 maxHealth;
    u8 padC[0x118];
    s32 model;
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
 * @behavior Hit record holding the damage amount at offset 0x4 and the hit flags at offset 0xC.
 */
struct Hit {
    u8 pad0[4];
    s32 damage;
    u8 pad8[4];
    u32 flags;
};

struct ActorTriggerRangeView;
/**
 * @behavior View of a trigger actor for range checks. Exposes the always flag, flags, range, x and y coordinates, level values and the alternate range.
 */
struct ActorTriggerRangeView {
    char pad0[0xE6];
    signed char always;
    char padE7[0x100 - 0xE7];
    int flags;
    float range;
    short x;
    short y;
    short level;
    char pad10E[0x12C - 0x10E];
    short altLevel;
    char pad12E[0x134 - 0x12E];
    float altRange;
};


struct Damageable;
typedef struct Damageable Damageable;

struct ActorLinkCallbackEvent;
typedef struct ActorLinkCallbackEvent ActorLinkCallbackEvent;

struct BreakableHitContext;
struct BreakableHitStateView;
extern void DamageAI_ClearCollisionFlagsOnHit(struct BreakableHitContext *breakableHitContext, struct BreakableHitStateView *hitState);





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
 * @behavior Timed action state. Holds the start delay at offset 0x64, plus the timer and duration counters.
 */
struct Action {
    char pad0[0x64];
    f32 delay;
    char pad68[0x124 - 0x68];
    s32 timer;
    s32 duration;
};

struct ActionInfo;
typedef struct ActionInfo ActionInfo;

struct CallbackHolder;
struct ActorLinkCallbackEvent;
/**
 * @behavior Holder of an actor link callback. Stores the callback function pointer at offset 0x8.
 */
struct CallbackHolder {
    char pad0[8];
    void (*callback)(void *actor, struct ActorLinkCallbackEvent *linkEvent);
};

/**
 * @behavior Event passed to an actor link callback. Exposes the callback holder pointer at offset 0x30.
 */
struct ActorLinkCallbackEvent {
    char pad0[0x30];
    struct CallbackHolder *holder;
};


struct Descriptor;
/**
 * @behavior Actor descriptor view exposing the embedded damage settings at offset 0x14.
 */
struct Descriptor {
    u8 pad0[0x14];
    Damage damage;
};
struct Damageable;
struct Descriptor;
/**
 * @behavior View of a damageable actor. Exposes the damage stage byte and the descriptor pointer at offset 0x18.
 */
struct Damageable {
    u8 pad0;
    u8 stage;
    u8 pad2[0x16];
    struct Descriptor *desc;
};

extern void Device_ClearCollisionFlagsOnHit(void *levelActor, void *hitState);

struct Cell;
/**
 * @behavior View of a map cell. Exposes the position byte at offset 0xCA and the signed open flag after it.
 */
struct Cell {
    char pad0[0xCA];
    unsigned char pos;
    signed char open;
};

struct Access_s32_40;
/**
 * @behavior Accessor view of a 32 bit integer field located at offset 0x40.
 */
struct Access_s32_40 {
    unsigned char padding_0[64];
    int field;
};

extern int Device_IsHitStateBitClear(struct Hit *hitRecord);

struct Hit;
typedef struct Hit Hit;

extern int DamageAI_GetDefinitionValue(void *object);



struct ActorTriggerDescriptorView;
typedef struct ActorTriggerDescriptorView ActorTriggerDescriptorView;

struct LevelActor;
extern void DamageAI_InitializeDispatch(struct LevelActor *source, void *dest);

extern int DamageAI_GetActivationMode(void *actor);

struct ActorActionDescriptor;
/**
 * @behavior Actor descriptor view exposing the embedded action information at offset 0x14.
 */
struct ActorActionDescriptor {
    char pad0[0x14];
    ActionInfo info;
};
struct ActorTriggerDescriptorView;
struct ActorActionDescriptor;
/**
 * @behavior View of a trigger actor. Exposes the action descriptor pointer, the model index and the flag word at offset 0x100.
 */
struct ActorTriggerDescriptorView {
    char pad0[0x18];
    struct ActorActionDescriptor *desc;
    char pad1C[0xE4 - 0x1C];
    u16 model;
    char padE6[0x100 - 0xE6];
    s32 flags;
};


/**
 * @behavior Pair of 16 bit values holding a high half and a sound id for the 0x5324 spawn effect layout.
 */
typedef struct {
    s16 hi;
    s16 id;
} Half5324;
/**
 * @behavior Overlays a whole 32 bit word on its high and sound id halves for the 0x5324 spawn effect layout.
 */
typedef union {
    s32 whole;
    Half5324 half;
} Word5324;
/**
 * @behavior Spawn effect record of the 0x5324 layout. Holds the sound, activation mode, spawn effect kind, sound id word and two effect masks.
 */
typedef struct {
    char pad0[0x10];
    s32 sound; /* full descriptor +0x24 */
    char pad14[4];
    s32 activationMode;
    s32 spawnEffectKind;
    Word5324 soundIdWord;
    s32 primaryEffectMask;
    s32 secondaryEffectMask;
} Rec5324;
/**
 * @behavior Holder of the 0x5324 spawn effect record, which sits at offset 0x14.
 */
typedef struct {
    char pad0[0x14];
    Rec5324 r;
} Hold5324;
/**
 * @behavior Position of the 0x5324 spawn object, readable as a vector or as a triple.
 */
typedef union {
    CVector3 v;
    Triple t;
} Pos5324;
/**
 * @behavior Spawn object of the 0x5324 layout. Holds the position, the holder pointer at offset 0x18 and the flag word at offset 0x108.
 */
typedef struct {
    char pad0[0x8];
    Pos5324 pos;
    char pad14[0x4];
    Hold5324 *holder;
    char pad1C[0xE4];
    s32 flags;
} Obj5324;
struct Shared_World;

extern void Barrel_SpawnActorEffect(void *, s32, Triple, s32);
struct Player;

struct Shared_World;

/**
 * @behavior Pair of 16 bit values holding a high half and a sound id for the 0x54E0 spawn effect layout.
 */
typedef struct {
    s16 hi;
    s16 id;
} Half54E0;
/**
 * @behavior Overlays a whole 32 bit word on its high and sound id halves for the 0x54E0 spawn effect layout.
 */
typedef union {
    s32 whole;
    Half54E0 half;
} Word54E0;
/**
 * @behavior Spawn effect record of the 0x54E0 layout. Holds the activation mode, spawn effect kind, sound id word and two effect masks.
 */
typedef struct {
    char pad0[0x2C];
    s32 activationMode;
    s32 spawnEffectKind;
    Word54E0 soundIdWord;
    s32 primaryEffectMask;
    s32 secondaryEffectMask;
} Rec54E0;
/**
 * @behavior Holder of the 0x54E0 spawn effect record, which sits at offset 0x14.
 */
typedef struct {
    char pad0[0x14];
    Rec54E0 r;
} Hold54E0;
/**
 * @behavior Position of the 0x54E0 spawn object, readable as a vector or as a triple.
 */
typedef union {
    CVector3 v;
    Triple t;
} Pos54E0;
/**
 * @behavior Spawn object of the 0x54E0 layout. Holds the position, the holder pointer at offset 0x18 and the flag word at offset 0x108.
 */
typedef struct {
    char pad0[0x8];
    Pos54E0 pos;
    char pad14[0x4];
    Hold54E0 *holder;
    char pad1C[0xE4];
    s32 flags;
} Obj54E0;


/**
 * @behavior Definition of a spawned object. Holds flags, kind, id, selector, initial velocity and spawn count.
 */
typedef struct { u32 flags; s32 kind; u8 reservedBeforeId[0xC]; s16 id, selector; CVector3 velocity; s16 count; } SpawnDefinition;
/**
 * @behavior Dispatch wrapper of a spawn definition, which sits at offset 0x14 after a header.
 */
typedef struct { u8 header[0x14]; SpawnDefinition spawn; } SpawnDispatchDefinition;
/**
 * @behavior Actor that dispatches spawns. Holds the position, world and definition pointers, the state word and the link to the next actor.
 */
typedef struct SpawnDispatchActor {
    u8 header[8]; Triple position; void *world; s32 *definition;
    u8 reservedBeforeState[0x184]; s32 state; u8 reservedBeforeNext[0x148];
    struct SpawnDispatchActor *next;
} SpawnDispatchActor;
/**
 * @behavior Object created by a spawn dispatch. Holds the position, world, dispatch definition, rotation, motion quaternion and scale.
 */
typedef struct {
    u8 header[8]; CVector3 position; void *world; SpawnDispatchDefinition *definition;
    CVector3 rotation; u8 reservedBeforeMotion[0x34]; CQuatern motion; f32 scale;
} SpawnDispatchObject;
/**
 * @behavior Owner of a spawn dispatch. Holds the callback table, update, draw and hit handlers, the spawn id and the remaining spawn count.
 */
typedef struct {
    u8 header[0x2C];
    void *callbacks;
    u8 reservedBeforeUpdate[0x108 - 0x30];
    void *update;
    void *draw;
    void *hit;
    u8 reservedBeforeSpawn[0x10];
    s32 spawn, remaining;
} SpawnDispatchOwner;
/**
 * @behavior Configuration of a spawn dispatch. Exposes the enabled byte at offset 0x1D.
 */
typedef struct { u8 header[0x1D]; u8 enabled; } SpawnDispatchConfig;
extern s32 Player_IsAmmoPickupBelowCapacity(void *context, s32 pickupType);
extern int Playerai_IsHealthBelowThreshold(struct SharedPlayer *object, s32 choiceId);

#endif
#include "Engine/actor_state_bits.h"
#include "Engine/Audio/T2SoundElement.h"
#endif
