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
#include "Common/level_actor.h"

extern float g_actorBlendedViewEffectTuning;


struct ActorModelLoadState;
typedef struct ActorModelLoadState ActorModelLoadState;



extern float g_actorPartsViewEffectTuning;





extern int g_actorRootMotionSampleCount;

struct SineTable;
/**
 * Sine lookup table.
 * @behavior Samples MUST be indexed modulo the table size.
 */
struct SineTable {
    f32 count; /* number of samples, as a float */
    f32 value[120]; /* samples */
};



extern float g_actorRootMotionBlendCoefficients;






struct ActorModelLoadState;
/**
 * Actor whose ground rotation is updated after its model loads.
 * @behavior The ground polygon MUST be set before the rotation follows it.
 */
struct ActorModelLoadState {
    struct LevelActor actor; /* the whole actor record */
};

struct Lookup;
/**
 * Model draw settings.
 * @behavior The model MUST be drawn only when drawModel is nonzero.
 */
struct Lookup {
    s32 drawModel; /* nonzero draws the model */
    s32 drawShadow; /* nonzero draws the shadow */
    s32 cameraMatrices; /* address of the camera's matrix block */
    void **value; /* model resource handle */
};




struct LevelPlacedActorRecord;



struct Lookup;
typedef struct Lookup Lookup;



struct TypeEntry;
typedef struct TypeEntry TypeEntry;








struct SineTable;
typedef struct SineTable SineTable;

extern float g_actorBlendedViewEffectScale;


struct TypeEntry;
/**
 * Operations of one actor type.
 * @behavior The callback MUST be checked for null before it is called.
 */
struct TypeEntry {
    void *data; /* type data */
    void (*callback)(void *, void *); /* per step update */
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
 * Player actor drawn with a tint.
 * @behavior Lighting MUST be selected by the current lighting buffer index.
 */
struct TintedPlayerRenderActor {
    struct LevelActor actor; /* the whole actor record */
};

struct TintedPlayerRenderActor;
typedef struct TintedPlayerRenderActor TintedPlayerRenderActor;

typedef void (*ActorBoneBoundsCallback)(void *, void *);
extern void Graphu64_TransformBoundingBox(f32 m[4][4], struct ModelBoundingBox *box, struct ModelBoundingBox *out);

extern void Gobjinst_AdvanceActorRootMotion(void *);
extern void Scene_UpdateMovementTriggers(struct Shared_World *, struct LevelActor *, CVector3 *, CVector3 *);
extern u8 s_actorModelAllocationTag[];

/**
 * Options passed with an actor render submission.
 * @behavior Each switch MUST be tested before its part is drawn.
 */
typedef struct ActorRenderSettings {
    s32 drawModel; /* nonzero draws the model */
    s32 drawShadow; /* nonzero draws the shadow */
    s32 cameraMatrices; /* address of the camera's matrix block */
    s32 view; /* model resource of the normal draw */
    s32 shadowModel; /* model resource of the projected draw */
    CVector3 *shadowOffset; /* offset of the blob shadow from the actor */
} ActorRenderSettings;
#endif
