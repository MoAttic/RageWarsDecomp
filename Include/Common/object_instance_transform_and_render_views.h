#ifndef COMMON_OBJECT_INSTANCE_TRANSFORM_AND_RENDER_VIEWS_H
#define COMMON_OBJECT_INSTANCE_TRANSFORM_AND_RENDER_VIEWS_H
#include "types.h"
#include "Common/small_records.h"
#include "Common/level_input.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/runtime_declarations.h"
#include "Common/particle_lighting.h"
#include "Common/resident_event_handler.h"
#include "Common/material_tree.h"
#include "Common/localdecoderange.h"

extern float g_actorBlendedViewEffectTuning;


struct ActorModelLoadState;
typedef struct ActorModelLoadState ActorModelLoadState;



extern float g_actorPartsViewEffectTuning;



struct ActorAnimationResetState;
/**
 * @behavior Views an actor and exposes its flags, animation time and the pending and changed animation bytes that a reset clears.
 */
struct ActorAnimationResetState {
    unsigned char padding_0[256];
    s32 flags;
    s32 animationTime;
    unsigned char padding_108[6];
    s8 animationPending;
    s8 animationChanged;
};

extern int g_actorRootMotionSampleCount;

struct SineTable;
/**
 * @behavior Holds a sine lookup table with an entry count and 120 sampled values.
 */
struct SineTable {
    f32 count;
    f32 value[120];
};



extern float g_actorRootMotionBlendCoefficients;


struct Box70;
/**
 * @behavior Holds the eight corner points of a bounding box followed by a mask word, 0x70 bytes in total.
 */
struct Box70 {
    CVector3 corners[8];
    char pad60[0xC];
    s32 mask;
};

struct ActorPoseBufferState;
/**
 * @behavior Views an actor and exposes its current and previous pose matrix buffers, two cleared words and its flags.
 */
struct ActorPoseBufferState {
    unsigned char padding_0[180];
    s32 poseMatrices;
    s32 previousPoseMatrices;
    s32 clearedWordFirst;
    s32 clearedWordSecond;
    unsigned char padding_C4[60];
    s32 flags;
};

struct ActorModelLoadState;
/**
 * @behavior Views an actor while its model loads and exposes the model header pointer, a four float rotation and the flags.
 */
struct ActorModelLoadState {
    char pad[0x14];
    u16 *modelHeader;
    char pad18[0x5C - 0x18];
    f32 rotation[4]; /* 0x5C */
    char pad6C[0x100 - 0x6C];
    u32 flags;
};

struct Lookup;
/**
 * @behavior Holds the draw model and draw shadow switches of an actor lookup entry together with its resource pointer.
 */
struct Lookup {
    s32 drawModel;
    s32 drawShadow;
    u32 pad8;
    void **value;
};




struct LevelPlacedActorRecord;



struct Lookup;
typedef struct Lookup Lookup;


struct Box70;
typedef struct Box70 Box70;

struct ActorPoseBufferState;
typedef struct ActorPoseBufferState ActorPoseBufferState;

struct TypeEntry;
typedef struct TypeEntry TypeEntry;




struct ActorAnimationResetState;
typedef struct ActorAnimationResetState ActorAnimationResetState;




struct SineTable;
typedef struct SineTable SineTable;

extern float g_actorBlendedViewEffectScale;


struct TypeEntry;
/**
 * @behavior Pairs a data pointer with the callback that is invoked for that actor type entry.
 */
struct TypeEntry {
    void *data;
    void (*callback)(void *, void *);
};
/* The operation record of each actor kind that has one. */
extern struct TypeEntry g_triggeredActorOperations;
extern struct TypeEntry g_spawnActorOperations;
extern struct TypeEntry g_turretActorOperations;
extern struct TypeEntry g_actionActorOperations;
extern struct TypeEntry g_damageActorOperations;
extern struct TypeEntry g_movingActorOperations;
extern struct TypeEntry g_breakableActorOperations;

struct LevelPlacedActorRecord;









extern const float g_actorGroundRotationUnitW;
extern const float g_actorGroundRotationBlendRates[2];





struct TintedPlayerRenderActor;
/**
 * @behavior Views a player actor drawn with a tint and exposes its render variant, positions, rotation, pose matrices and four blend part blocks.
 */
struct TintedPlayerRenderActor {
    char pad0[3];
    s8 renderVariant;
    u32 pad4;
    CVector3 position0;
    u32 pad14[2];
    CVector3 position1;
    u32 pad28[13];
    CQuatern rotation;
    char pad6C[0xB4 - 0x6C];
    s32 poseMatrices;
    char padB8[0x140 - 0xB8];
    struct Shared_ParticleLighting blocks[4];
};

struct TintedPlayerRenderActor;
typedef struct TintedPlayerRenderActor TintedPlayerRenderActor;

typedef void (*ActorBoneBoundsCallback)(void *, void *);
extern void Graphu64_TransformBoundingBox(f32 m[4][4], struct ModelBoundingBox *box, struct ModelBoundingBox *out);

extern void Gobjinst_AdvanceActorRootMotion(void *);
extern void Scene_UpdateMovementTriggers(struct Shared_World *, struct LevelActor *, CVector3 *, CVector3 *);
extern u8 s_actorModelAllocationTag[];
/**
 * @behavior Views an actor and exposes its position, scale, heading, matrix, bounding box, current and previous animation tracks, blend values and update callback.
 */
typedef struct Actor36 {
    u8 pad0[8];
    CVector3 position;
    u8 pad14[4];
    s32 *kind;
    u8 pad1C[0x34];
    f32 scaleX;
    u8 pad54[4];
    f32 scaleZ;
    u8 pad5C[0x10];
    f32 heading;
    u8 pad70[4];
    f32 matrix[4][4];
    u8 padB4[0x10];
    s32 size;
    s32 animationKey;
    u8 padCC[4];
    s32 alignment;
    u8 padD4[0x10];
    u16 ownerId;
    s8 animationCount;
    u8 padE7;
    ModelBoundingBox box;
    u32 flags;
    struct Anim currentTrack;
    struct Anim previousTrack;
    s16 blendFrames;
    u8 pad12E[2];
    f32 blend;
    f32 blendTime;
    u8 blendStart;
    u8 blendEnd;
    u8 pad13A[0x36];
    u8 state[84];
    CVector3 displacement;
    u8 pad1D0[0xBC];
    void (*update)(void *, void *);
} Actor36;


/**
 * @behavior Holds the options passed with an actor render submission: draw model and shadow switches, the view and the blob shadow offset.
 */
typedef struct ActorRenderSettings {
    s32 drawModel;
    s32 drawShadow;
    s32 unusedAfterDrawShadow;
    s32 view;
    s32 unusedAfterView;
    CVector3 *shadowOffset; /* 0x14: offset of the blob shadow from the actor */
} ActorRenderSettings;
#endif
