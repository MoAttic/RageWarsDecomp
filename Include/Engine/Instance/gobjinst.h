#ifndef ENGINE_INSTANCE_GOBJINST_H
#define ENGINE_INSTANCE_GOBJINST_H
#include "Render/player_controller_reset_views.h"
#include "Gobjinst/gameobject_getactorheight.h"
#include "Ai/ai_shared_symbols.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/object_instance_transform_and_render_views.h"
#include "Common/actorresourceheader.h"
#include "Common/probe.h"
#include "Common/level_actor.h"
#include "Common/shared_particleinstance.h"
#include "Common/vector.h"

/**
 * Actor seen by the animated model request.
 * @behavior A variant change MUST relocate the model section before it is requested.
 */
struct MenuPanelRoot {
    struct LevelActor actor; /* the whole actor record */
};
typedef struct MenuPanelRoot MenuPanelRoot;


typedef struct ActorAnimationEventTable ActorAnimationEventTable;
/**
 * Animation event table of an actor.
 *
 * @behavior Records MUST be indexed with entrySize, not with the size of a C type.
 */
struct ActorAnimationEventTable {
    int entrySize; /* byte size of one record */
    int entryCount; /* number of records */
    u8 records[0]; /* Variable-stride model/event records follow the two-word header. */
};

/**
 * Table of packed vertex deltas.
 *
 * @behavior Readers MUST NOT index past count.
 */
struct Table {
    s32 entrySize; /* byte size of one delta word */
    s32 count; /* number of delta words */
    s32 deltas[1]; /* packed vertex deltas */
};
typedef struct Table Table;


struct CollisionQuery;
struct LitModelResourceHeader;
struct FixedPointMatrix;
struct WeightedTable;


extern char g_actorDefinitionTable[];

extern void Gobjinst_MoveActorWithContactCallback(char *, CVector3 *);

extern void Gobjinst_RestartAnimation(void *actorAnimationState);

extern void Gobjinst_NoOperation(void);

extern s32 Gobjinst_GetAnimationSectionDelta(struct LevelActor *actor, s32 deltaIndex);

extern void Gobjinst_NoOperationAnimationHook(void);

extern void Gobjinst_NoOperationAnimationHookUs(void);

extern void Gobjinst_NoOperationAnimationHookAlternateUs(void);

extern float g_boneTwistImpulseCurve[];

extern void GameObject_BuildQuaternionTranslationMatrix(f32 *m, f32 *q, f32 *t);

extern void Gobjinst_InterpolatePoseTranslation(void *outVector, f32 t, void *a, void *b);

extern void Gobjinst_PackAffineMatrixWords(f32 *src, struct FixedPointMatrix *dst);

extern void Gobjinst_SampleBoneTranslation(void *poseTrack, s32 boneIndex, void *outTranslation);

extern void Gobjinst_SampleBoneRotation(void *poseTrack, s32 boneIndex, CQuatern *outRotation);

extern void Gobjinst_InterpolatePoseRotation(void *cQuatern, f32 t, void *a, void *b);
struct LevelActor;
struct CVector3_t;
void GameObject_DrawBlobShadow(struct LevelActor *actor, struct CVector3_t *offset, s32 raised);
/**
 * Header of an actor instance.
 *
 * @behavior Movement probes MUST restore the header they save.
 */
struct ActorInstanceHeader {
    s32 w[2]; /* kind and variant bytes, object type */
    CVector3 position; /* world position */
    s32 remaining[15]; /* rest of the record, saved and restored whole */
};
s32 Gobjinst_ProbeActorMovement(struct ActorInstanceHeader *actorState, struct CVector3_t position, char **out);
extern struct CollisionQuery g_portalModeCollisionQuery;
extern struct CollisionQuery g_portalNoModelFlagCollisionQuery;
extern struct CollisionQuery g_portalAlternateCollisionQuery;
extern int Insthdr_GetModelCollisionFlag1(void *actorStorage);
extern s32 Insthdr_IsInactiveOrCollisionOption4(void *actor);
extern int Insthdr_GetModelCollisionFlag8(void *actorStorage);
struct CCollisionResults;
extern struct CCollisionResults g_currentActorInstance;
extern int InstHdr_GetActorMotionIndex(void *record);
extern void *g_actorTypeOperations[];
extern void g_Gobjinst_DrawTeamMaskedModelAddress();
extern void Gastate_ResetAnimationReference(void *record);
extern void Gobjinst_QueueAnimation(void *actorStorage, unsigned int animationIndex);

extern void Lists_ClearWeightedTable(struct WeightedTable *);
struct Node75;
void Gobjinst_InitializeActor(char *obj, s32 model, s32 kind, s32 surfaceType, void *info, s32 effect, struct Node75 *owner,f32 heading, CVector3 pos, s32 flags, CVector3 extent, CVector3 offset, s32 trailingUnused);
/**
 * Head of a lit-model resource.
 *
 * @behavior Layout 1 stores the model object and its vertex color block elsewhere in the resource, at offsets measured from the head. Any other layout stores the model object inline, starting at the second offset word.
 */
typedef struct LitModelResourceHeader {
    s32 layout; /* 1 stores the object and colors by offset */
    s32 objectOffset; /* byte offset of the model object */
    s32 vertexColorOffset; /* byte offset of the vertex colors */
} LitModelResourceHeader;

/**
 * Returns the model object of a layout 1 lit model resource.
 * @param header Lit model resource header.
 * @return Pointer to the model object.
 */
static inline char *LitModel_Object(struct LitModelResourceHeader *header) {
    return (char *)header + header->objectOffset;
}

/**
 * Returns the vertex colour block of a layout 1 lit model resource.
 * @param header Lit model resource header.
 * @return Pointer to the vertex colour block.
 */
static inline char *LitModel_VertexColors(struct LitModelResourceHeader *header) {
    return (char *)header + header->vertexColorOffset;
}

struct GameplayCamera;
extern s32 Gobjinst_RequestAnimationKind(void *a, s32 c, s32 flag);
extern s32 Gobjinst_ChooseAvailableAnimationKind(void *actor, s16 *callback, s32 excludedAnimation);
extern void Gobjinst_ReadActorMotionIndex(void *record);
struct SceneObject;
extern void Gobjinst_DrawVisibleCachedActor(struct SceneObject *object, struct GameplayCamera *camera);
#include "Common/actorresourceheader.h"
struct SceneObject;
extern void Gobjinst_ApplyImpactBoneTwist(char *actor, ActorBoneTwistState *twistState, char *boneMatrix, CVector3 impactPosition, CVector3 impactDirection, s32 hitBoneIndex);
extern s32 Gobjinst_FindNearestBoneBounds(char *obj, CVector3 point, ModelBoneRecord *out);
extern f32 Gobjinst_GetRootMeanSquareScale(void *target);
struct SceneObject;
extern void Gobjinst_DispatchActorTypeUpdate(char *actor);
extern void Gobjinst_RotatePoseMatrixBuffers(void *actorRenderState);
extern void Gobjinst_UpdateActorRootDisplacement(struct SceneObject *actor);
extern void GameObject_DrawActorShadow(char *obj, s32 shadowContext, char *info);
#endif
