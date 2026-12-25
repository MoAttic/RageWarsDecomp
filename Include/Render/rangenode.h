#ifndef RENDER_RANGENODE_H
#define RENDER_RANGENODE_H
#include "Common/geometry_blend_and_instance_views.h"
#include "types.h"
#include "Common/results.h"
#include "Common/sessionhandlerrow.h"
#include "Common/audio_voice_allocation.h"
#include "Engine/events_layouts.h"
struct LevelActor;
struct Player;
struct CAnimPool;
#ifndef RENDER_RANGENODE_DECLARATIONS_H
#define RENDER_RANGENODE_DECLARATIONS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/resident_event_handler.h"
#include "Common/animation_pool.h"
struct SceneEffect;

struct Blast;
typedef struct Blast Blast;

extern float k_teamClipPrimaryFlagScale;



struct Limit;

extern void Events_IgnoreEvent(int unusedActor, int unusedEvent, int unusedValue, int unusedContext, ...);

struct EventCounterParameters;
typedef struct EventCounterParameters EventCounterParameters;


struct Blast;
/**
 * Parameters of a contact handler that carries a position and two words.
 *
 * @behavior Passes the event position, radius and damage to the blast handlers by value.
 */
struct Blast {
    /** World position of the contact. @behavior Handlers MUST treat it as the event centre. */
    CVector3 position;
    /** Blast radius word. @behavior The counter handler MUST scale it to world units. */
    s32 radius;
    /** Blast damage word. @behavior The counter handler MUST use it as the full amount. */
    s32 damage;
};

extern void Events_IncrementNearbyPlayerCounter(struct LevelActor *actor, struct Player *player, s32 event, Blast blast);

struct ParamsEventsStartActorEmitter;
/**
 * Parameters of the actor emitter start event.
 *
 * @behavior The emitter start reads the clip group, angle and scale from this record.
 */
struct ParamsEventsStartActorEmitter {
    /** Clip group to start. @behavior MUST name a valid group. */
    s32 value;
    /** Angle in fixed-point halfword units. @behavior MUST be scaled to radians before use. */
    s16 angle;
    /** Clip scale byte. @behavior MUST be scaled before use. */
    u8 scale;
};



extern float k_eventUpperHeightRange;

extern float k_eventLowerHeightRange;

extern float k_teamClipSecondaryFlagScale;


struct ContextEventsStartActorEmitter;
typedef struct ContextEventsStartActorEmitter ContextEventsStartActorEmitter;

struct EventCounterParameters;
/**
 * Parameters of the team clip event.
 *
 * @behavior Passes the sound id and team number to Events_PlayTeamClip by value.
 */
struct EventCounterParameters {
    /** Halfword ahead of the value. @behavior Handlers MUST NOT read it. */
    s16 halfBeforeValue;
    /** Sound id. @behavior MUST name a positioned sound. */
    s16 value;
    /** Team number. @behavior The handler MUST compare it with the actors. */
    s32 team;
};



struct Filter;
/**
 * Actor whose category and model flags filter an effect.
 *
 * @behavior Events_SpawnFilteredActorEffect chooses its team test from it.
 */
struct Filter {
    /** Actor record. @behavior Category 0 MUST compare the team and 1 the model flags. */
    DamageActor actor;
};

extern float g_dynamicLightFalloffUnit;

struct ParamsEventsStartActorEmitter;
typedef struct ParamsEventsStartActorEmitter ParamsEventsStartActorEmitter;

struct Filter;
typedef struct Filter Filter;

struct ContextEventsStartActorEmitter;
/**
 * Context of the actor emitter start event.
 *
 * @behavior The emitter start reaches the player of the context actor through it.
 */
struct ContextEventsStartActorEmitter {
    /** Actor record of the context. @behavior Its player MUST be set when the source is a player. */
    DamageActor actor;
};

extern float g_dynamicLightDirectionScale;

extern void Events_ClearActorEventBit(void *actor, s32 targetActor, s32 eventKind, s32 context, s32 eventPositionY, s32 eventPositionZ, s32 eventParams);

extern void Events_SetActorEffectMode(struct LevelActor *actor, int unusedTarget, int unusedKind, Blast blast);

typedef CVector3 Vec3f;
struct Node75;
extern struct SceneEffect *Animpool_SpawnAnimationObject(struct CAnimPool *scene, s32 variant, struct Node75 *owner,CVector3 position, f32 scale, CVector3 direction,
                      CVector3 color, s32 *ref);

#endif

extern void Rumble_ExpandMeshMaterial(struct MeshMaterial *, struct CROMSection *);


extern void SetN64_OnWorldViewDraw(void);

extern void SetN64_StartSessionThreads(void);

#endif
