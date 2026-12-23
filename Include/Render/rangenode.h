#ifndef RENDER_RANGENODE_H
#define RENDER_RANGENODE_H
#include "Common/geometry_blend_and_instance_views.h"
#include "types.h"
#include "Common/results.h"
#include "Common/sessionhandlerrow.h"
#include "Common/audio_voice_allocation.h"
struct EventCounterActorView;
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

struct EventCounterPlayerView;
/**
 * Player fields used by the event counter.
 * @behavior The event counter reads the player's position and alive flag through this layout.
 */
struct EventCounterPlayerView {
    char pad0[8];
    CVector3 pos;
    char pad14[0x16D4 - 0x14];
    s32 alive;
};

struct EventCounterActorView;
struct EventCounterPlayerView;
/**
 * Actor fields used by the event counter.
 * @behavior The event counter reads the actor's kind, flags and owner through this layout.
 */
struct EventCounterActorView {
    u8 kind;
    char pad1[0x100 - 1];
    s32 flags;
    char pad104[0x1D8 - 0x104];
    struct EventCounterPlayerView *owner;
};

struct Limit;

extern void Events_IgnoreEvent(int unusedActor, int unusedEvent, int unusedValue, int unusedContext, ...);

struct EventCounterParameters;
typedef struct EventCounterParameters EventCounterParameters;

struct EventCounterActorView;
typedef struct EventCounterActorView EventCounterActorView;

struct Blast;
/**
 * Blast radius and damage.
 * @behavior Blast code reads the radius and the damage through this layout.
 */
struct Blast {
    char pad0[0xC];
    s32 radius;
    s32 damage;
};

extern void Events_IncrementNearbyPlayerCounter(struct EventCounterActorView *actor, struct Player *player, s32 event, Blast blast);

struct ParamsEventsStartActorEmitter;
/**
 * Parameters of the actor emitter start event.
 * @behavior The emitter start reads the value, angle and scale from this record.
 */
struct ParamsEventsStartActorEmitter {
    s32 value;
    s16 angle;
    u8 scale;
    u8 pad;
};

struct EventMaskActorView;
typedef struct EventMaskActorView EventMaskActorView;

struct EventCounterPlayerView;
typedef struct EventCounterPlayerView EventCounterPlayerView;

extern float k_eventUpperHeightRange;

extern float k_eventLowerHeightRange;

extern float k_teamClipSecondaryFlagScale;


struct ContextEventsStartActorEmitter;
typedef struct ContextEventsStartActorEmitter ContextEventsStartActorEmitter;

struct EventCounterParameters;
/**
 * Parameters of the event counter.
 * @behavior The event counter reads the half value, the value and the team from this record.
 */
struct EventCounterParameters {
    s16 halfBeforeValue;
    s16 value;
    s32 team;
};


struct Kind;
/**
 * Kind value and team.
 * @behavior Event code reads the value and the team of a kind through this layout.
 */
struct Kind {
    s32 value;
    u8 pad4[0xA];
    s8 team;
};
struct Kind;
struct EventMaskActorView;
/**
 * Actor fields used by the event mask.
 * @behavior The event mask reads the actor's type, kind, value and mask through this layout.
 */
struct EventMaskActorView {
    u8 type;
    u8 pad1[0x17];
    struct Kind *kind;
    u8 pad1C[0xB4];
    s32 value;
    u8 padD4[0xA8];
    u32 mask;
};

struct Filter;
/**
 * Filter with a type and a mask.
 * @behavior Event code reads the type and the mask of the filter through this layout.
 */
struct Filter {
    u8 type;
    u8 pad[0x17B];
    s32 mask;
};

extern float g_dynamicLightFalloffUnit;

struct ParamsEventsStartActorEmitter;
typedef struct ParamsEventsStartActorEmitter ParamsEventsStartActorEmitter;

struct Filter;
typedef struct Filter Filter;

struct Inner;
/**
 * Inner object that holds a resource.
 * @behavior The emitter start reaches the resource of the inner object through this layout.
 */
struct Inner {
    char pad[0x698];
    char *resource;
};
struct ContextEventsStartActorEmitter;
struct Inner;
/**
 * Context of the actor emitter start event.
 * @behavior The emitter start reaches the inner object through this layout.
 */
struct ContextEventsStartActorEmitter {
    char pad[0x1D8];
    struct Inner *inner;
};

extern float g_dynamicLightDirectionScale;

extern void Events_ClearActorEventBit(void *actor, s32 targetActor, s32 eventKind, s32 context, s32 eventPositionY, s32 eventPositionZ, s32 eventParams);

extern void Events_SetActorEffectMode(struct LevelActor *actor, int unusedTarget, int unusedKind, Blast blast);

typedef CVector3 Vec3f;
extern struct SceneEffect *Animpool_SpawnAnimationObject(struct CAnimPool *scene, s32 variant, s32 owner, CVector3 position, f32 scale, CVector3 direction,
                      CVector3 color, s32 *ref);

#endif

extern void Rumble_ExpandMeshMaterial(struct MeshMaterial *, struct CROMSection *);


extern void SetN64_OnWorldViewDraw(void);

extern void SetN64_StartSessionThreads(void);

#endif
