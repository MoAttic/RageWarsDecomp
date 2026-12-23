<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Cinema/sequence.md) | [Up](../../../Home.md) | [Next](insthdr.md)

# gobjinst

Source: `Include/Engine/Instance/gobjinst.h`, `Source/Engine/Instance/gobjinst.c`

## Data

### struct BoneTwistAxis

```c
struct BoneTwistAxis
```

Twist axis of a bone.

Behavior:

- Holds the twist axis vector at offset 0x18.

### struct SpawnedEffectMotionView

```c
struct SpawnedEffectMotionView
```

Motion bounds of a spawned effect actor.

Behavior:

- Holds the collision radius and height of the effect at offset 0x150.

### struct MenuPanelRoot

```c
struct MenuPanelRoot
```

Root record of a menu panel.

Behavior:

- Holds the panel resource and its size, the selected entry and its resource, and the window.

### struct AttachmentEventTableView

```c
struct AttachmentEventTableView
```

Table of attachment events.

Behavior:

- Holds the number of entries and the first byte of the entry data.

### struct ActorAnimationEventTable

```c
struct ActorAnimationEventTable
```

Animation event table of an actor.

Behavior:

- Holds the byte size of one record and the number of records, followed by the variable-stride model and event records.

### struct Table

```c
struct Table
```

Table of packed vertex deltas.

Behavior:

- Holds the delta count and the packed delta words that follow.

### struct HorizontalMovementSurfaceView

```c
struct HorizontalMovementSurfaceView
```

Surface record that pushes an actor sideways.

Behavior:

- Holds the surface flags, the push strength and the push direction as three signed bytes.

### struct ActorHorizontalMovementView

```c
struct ActorHorizontalMovementView
```

Actor fields that horizontal movement reads and writes.

Behavior:

- Holds the actor kind, vertical speed, current position, flag word and yaw.

### struct ActorInstanceHeader

```c
struct ActorInstanceHeader
```

Header of an actor instance.

Behavior:

- Holds two leading words, the actor position and the remaining words of the header.

### struct LitModelResourceHeader

```c
struct LitModelResourceHeader
```

Head of a lit-model resource.

Behavior:

- Layout 1 stores the model object and its vertex color block elsewhere in the resource, at offsets measured from the head. Any other layout stores the model object inline, starting at the second offset word.

### struct Shared_PoseJointRef

```c
struct Shared_PoseJointRef
```

No docblock yet.

### struct Shared_PoseDefaultFrame

```c
struct Shared_PoseDefaultFrame
```

No docblock yet.

### struct Shared_PoseTrack

```c
struct Shared_PoseTrack
```

No docblock yet.

### struct Shared_PoseFlags

```c
struct Shared_PoseFlags
```

No docblock yet.

### struct DrawContext

```c
struct DrawContext
```

No docblock yet.

## Functions

### LitModel_Object

```c
static inline char *LitModel_Object(struct LitModelResourceHeader *header);
```

Returns the model object of a layout 1 lit model resource.

Parameters:

- `header`: Lit model resource header.

Returns: Pointer to the model object.

### LitModel_VertexColors

```c
static inline char *LitModel_VertexColors(struct LitModelResourceHeader *header);
```

Returns the vertex colour block of a layout 1 lit model resource.

Parameters:

- `header`: Lit model resource header.

Returns: Pointer to the vertex colour block.

### currentEnabled

```c
static inline s32 currentEnabled(ActorHorizontalMovementView *actor);
```

No docblock yet.

### GameObject_ApplyMaterialCurrents

```c
void GameObject_ApplyMaterialCurrents(ActorHorizontalMovementView *actor, HorizontalMovementSurfaceView *material, CVector3 *movement, s32 applyDirectionalCurrent);
```

No docblock yet.

### GameObject_ResetActorMotion

```c
void GameObject_ResetActorMotion(void *levelActor);
```

No docblock yet.

### GameObject_MoveToXZKeepHeight

```c
void GameObject_MoveToXZKeepHeight(Shared_ParticleInstance *actor, f32 x, f32 z);
```

No docblock yet.

### body_setup

```c
static inline void *body_setup(char *obj);
```

No docblock yet.

### Gobjinst_ProbeActorMovement

```c
s32 Gobjinst_ProbeActorMovement(struct ActorInstanceHeader *actorState, CVector3 position, char **out);
```

No docblock yet.

### Gobjinst_HasClearPathToActor

```c
s32 Gobjinst_HasClearPathToActor(struct ActorInstanceHeader *from, struct ActorInstanceHeader *to);
```

No docblock yet.

### Gobjinst_HasClearInstancePath

```c
s32 Gobjinst_HasClearInstancePath(struct ActorInstanceHeader *actorState, CVector3 position, UnicolMotionSettings *collisionSettings);
```

No docblock yet.

### Gobjinst_ReadActorMotionIndex

```c
void Gobjinst_ReadActorMotionIndex(void *record);
```

Thin wrapper around InstHdr_GetActorMotionIndex, discarding its result.

### Gobjinst_InitializeActor

```c
void Gobjinst_InitializeActor(char *obj, s32 model, s32 kind, s32 surfaceType, void *info, s32 effect, s32 owner, f32 heading, CVector3 pos, s32 flags, CVector3 extent, CVector3 offset, s32 trailingUnused);
```

No docblock yet.

### Gobjinst_ChooseAnimationVariant

```c
s32 Gobjinst_ChooseAnimationVariant(LevelActor *owner, s32 animationKind, s32 excludedEntry);
```

No docblock yet.

### Gobjinst_LoadModel

```c
void Gobjinst_LoadModel(void *actorStorage, s32 *modelDirectory, s32 directoryBank, s32 extra);
```

No docblock yet.

### Gobjinst_UpdateActorRootDisplacement

```c
void Gobjinst_UpdateActorRootDisplacement(Actor36 *actor);
```

No docblock yet.

### Gobjinst_UpdateActorGroundRotation

```c
void Gobjinst_UpdateActorGroundRotation(ActorModelLoadState *actor);
```

No docblock yet.

### Gobjinst_MoveActorWithContactCallback

```c
void Gobjinst_MoveActorWithContactCallback(char *actor, CVector3 *destination);
```

No docblock yet.

### Gobjinst_AdvanceActorRootMotion

```c
void Gobjinst_AdvanceActorRootMotion(void *actor);
```

No docblock yet.

### Gobjinst_DispatchAnimationIntervalEvents

```c
void Gobjinst_DispatchAnimationIntervalEvents(char *obj, void *anim, f32 from, f32 to);
```

No docblock yet.

### Gobjinst_BuildActorAimQuaternion

```c
CQuatern Gobjinst_BuildActorAimQuaternion(char *actor);
```

No docblock yet.

### Gobjinst_BuildAssistedAimQuaternion

```c
CQuatern Gobjinst_BuildAssistedAimQuaternion(char *actor, CVector3 point, CQuatern *assist, f32 cone);
```

No docblock yet.

### Gobjinst_ApplyImpactBoneTwist

```c
void Gobjinst_ApplyImpactBoneTwist(char *actor, ActorBoneTwistState *twistState, char *boneMatrix, CVector3 impactPosition, CVector3 impactDirection, s32 hitBoneIndex);
```

No docblock yet.

### Gobjinst_ApplyTimedMatrixWobble

```c
void Gobjinst_ApplyTimedMatrixWobble(s32 time, s32 flags, f32 *matrix);
```

No docblock yet.

### randVec

```c
static inline CVector3 randVec(void);
```

No docblock yet.

### twistPart

```c
static inline void twistPart(Shared_PosePart *part, PoseMatrix cur, s32 n, s32 i);
```

No docblock yet.

### trackPos

```c
static inline void trackPos(Shared_PoseTrack *t, s32 i, CVector3 *out);
```

No docblock yet.

### trackRot

```c
static inline void trackRot(Shared_PoseTrack *t, s32 i, CQuatern *out, s32 slerp);
```

No docblock yet.

### quatToMtx

```c
static inline void quatToMtx(PoseMatrix m, CQuatern *q, CVector3 *t);
```

No docblock yet.

### packMtx

```c
static inline void packMtx(u32 *out, PoseMatrix m);
```

No docblock yet.

### Gobjinst_BuildActorPose

```c
s32 Gobjinst_BuildActorPose(Shared_PoseActor *actor, void *modelPack, s32 model);
```

No docblock yet.

### Gobjinst_DrawVisibleCachedActor

```c
void Gobjinst_DrawVisibleCachedActor(SceneObject *object, struct GameplayCamera *camera);
```

No docblock yet.

### Gobjinst_SpawnViewEffectForModel

```c
static inline void Gobjinst_SpawnViewEffectForModel(LevelActor *actor, Lookup *lookup);
```

No docblock yet.

### spawn

```c
static inline void spawn(LevelActor *actor);
```

No docblock yet.

### Gobjinst_DrawActorModelWithViewEffects

```c
void Gobjinst_DrawActorModelWithViewEffects(LevelActor *actor, void *context, Lookup *lookup);
```

No docblock yet.

### Gobjinst_DrawActorPartsWithViewEffects

```c
void Gobjinst_DrawActorPartsWithViewEffects(LevelActor *actor, PlayerControllerView *player, s32 animationContext, Draw *params);
```

No docblock yet.

### spawn_blend_effect

```c
static inline void spawn_blend_effect(TintedPlayerRenderActor *actor);
```

No docblock yet.

### Gobjinst_DrawBlendPartsWithViewEffects

```c
void Gobjinst_DrawBlendPartsWithViewEffects(TintedPlayerRenderActor *actor, s32 drawView, s32 animationContext, Lookup *params);
```

No docblock yet.

### spawn_gobjinst_drawteammaskedmodel

```c
static inline void spawn_gobjinst_drawteammaskedmodel(LevelActor *actor);
```

No docblock yet.

### Gobjinst_DrawTeamMaskedModel

```c
void Gobjinst_DrawTeamMaskedModel(LevelActor *actor, s32 unusedShadowContext, Lookup *params);
```

No docblock yet.

### GameObject_DrawActorShadow

```c
void GameObject_DrawActorShadow(char *obj, s32 shadowContext, char *info);
```

No docblock yet.

### GameObject_DrawBlobShadow

```c
void GameObject_DrawBlobShadow(struct LevelActor *actor, CVector3 *offset, s32 raised);
```

No docblock yet.

### Gobjinst_FindNearestBoneBounds

```c
s32 Gobjinst_FindNearestBoneBounds(char *obj, CVector3 point, Box70 *out);
```

No docblock yet.

### Gobjinst_DispatchActorTypeUpdate

```c
void Gobjinst_DispatchActorTypeUpdate(char *actor);
```

No docblock yet.

### Gobjinst_InitializePlacedActor

```c
void Gobjinst_InitializePlacedActor(void *actorStorage, LevelPlacedActorRecord *placement, s32 mode, s32 index);
```

Initializes an actor from its level placement record: resolves the actor definition and model records, scales the amount, looks up the saved state bit and hands everything to Gobjinst_InitializeActor.

Parameters:

- `actorStorage`: Storage the actor is built in.
- `placement`: Level placement record.
- `mode`: Initialization mode.
- `index`: Placement index.

Note: Retail bug: the saved state bit lookup reads actor->flags from the actor storage before Gobjinst_InitializeActor has written it.

### Gobjinst_UpdateModelBounds

```c
void Gobjinst_UpdateModelBounds(void *actorStorage, int model);
```

No docblock yet.

### Gobjinst_BuildActorTransform

```c
void Gobjinst_BuildActorTransform(void *levelActor);
```

No docblock yet.

### Gobjinst_NoOperation

```c
void Gobjinst_NoOperation(void);
```

No docblock yet.

### Gobjinst_QueueAnimation

```c
void Gobjinst_QueueAnimation(void *actorStorage, unsigned int animationIndex);
```

No docblock yet.

### Gobjinst_RestartAnimation

```c
void Gobjinst_RestartAnimation(void *actorAnimationState);
```

No docblock yet.

### Gobjinst_RequestAnimationKind

```c
s32 Gobjinst_RequestAnimationKind(void *a, s32 c, s32 flag);
```

No docblock yet.

### Gobjinst_RequestAnimationIndex

```c
s32 Gobjinst_RequestAnimationIndex(void *levelActor, s32 animationIndex, s32 allowDuringBlend);
```

No docblock yet.

### Gobjinst_ChooseAvailableAnimationKind

```c
s32 Gobjinst_ChooseAvailableAnimationKind(void *actor, s16 *callback, s32 excludedAnimation);
```

No docblock yet.

### Gobjinst_BuildAnimatedPose

```c
s32 Gobjinst_BuildAnimatedPose(void *actorStorage, s32 resourceRequestMode);
```

No docblock yet.

### Gobjinst_RotatePoseMatrixBuffers

```c
void Gobjinst_RotatePoseMatrixBuffers(void *actorRenderState);
```

No docblock yet.

### Gobjinst_DrawMaskedModel

```c
void Gobjinst_DrawMaskedModel(void *actor, void *unusedShadowContext, void *renderSettings);
```

No docblock yet.

### Gobjinst_DrawMaskedModelWithLighting

```c
void Gobjinst_DrawMaskedModelWithLighting(void *actor, void *unusedShadowContext, void *renderSettings, Block24 *lighting);
```

No docblock yet.

### Gobjinst_DrawModelWithProjection

```c
void Gobjinst_DrawModelWithProjection(void *actor, Camera *camera, f32 *transform, u8 layer);
```

No docblock yet.

### Gobjinst_GetActorOffsetPositionAndModel

```c
void Gobjinst_GetActorOffsetPositionAndModel(char *actor, CVector3 offset, void *positionOut, s32 *modelOut);
```

No docblock yet.

### Gobjinst_TransformVectorByActorAim

```c
CVector3 *Gobjinst_TransformVectorByActorAim(CVector3 *outVector, void *actor, CVector3 localVector);
```

No docblock yet.

### Gobjinst_TestActorTriangleVerticalClearance

```c
s32 Gobjinst_TestActorTriangleVerticalClearance(Shared_CollisionActor *actor);
```

No docblock yet.

### Gobjinst_GetActorOffsetDefault

```c
float Gobjinst_GetActorOffsetDefault(void);
```

Return the global float at g_actorDefaultOffsetValue.

### Gobjinst_UpdateActorController

```c
void Gobjinst_UpdateActorController(LevelActor *base);
```

Updates the actor controller of a barrel-style actor, passing the actor and its behaviour flags.

### Gobjinst_SetAttachmentEffectBitTwo

```c
void Gobjinst_SetAttachmentEffectBitTwo(void *object, int enabled);
```

Set or clear the attachment effect flag (bit two of the effect flags).

### Gobjinst_GetModelRenderMode

```c
s32 Gobjinst_GetModelRenderMode(void *typedActor);
```

No docblock yet.

### Gobjinst_GetRootMeanSquareScale

```c
f32 Gobjinst_GetRootMeanSquareScale(void *target);
```

No docblock yet.

### Gobjinst_GetModelParticleScale

```c
f32 Gobjinst_GetModelParticleScale(void *actor);
```

No docblock yet.

### Gobjinst_RequestAnimatedModelVariant

```c
void **Gobjinst_RequestAnimatedModelVariant(MenuPanelRoot *actor, s32 variantIndex);
```

No docblock yet.

### Gobjinst_EuropeExtendedNoOperation

```c
void Gobjinst_EuropeExtendedNoOperation(void);
```

No docblock yet.

### Gobjinst_EuropeExtendedAlternateNoOperation

```c
void Gobjinst_EuropeExtendedAlternateNoOperation(void);
```

No docblock yet.

### Gobjinst_EuropeNoOperation

```c
void Gobjinst_EuropeNoOperation(void);
```

No docblock yet.

### Gobjinst_EuropeAlternateNoOperation

```c
void Gobjinst_EuropeAlternateNoOperation(void);
```

No docblock yet.

### Gobjinst_NoOperationAnimationHookUs

```c
void Gobjinst_NoOperationAnimationHookUs(void);
```

No docblock yet.

### Gobjinst_NoOperationAnimationHook

```c
void Gobjinst_NoOperationAnimationHook(void);
```

No docblock yet.

### Gobjinst_NoOperationAnimationHookAlternateUs

```c
void Gobjinst_NoOperationAnimationHookAlternateUs(void);
```

Perform no operation.

### Gobjinst_GetAnimationRootOffset

```c
void *Gobjinst_GetAnimationRootOffset(Triple *outOffset, void *actor, CGameAnimateState_t *anim);
```

No docblock yet.

### Gobjinst_SpawnStandingAnimationEffects

```c
void Gobjinst_SpawnStandingAnimationEffects(char *obj, void *anim);
```

No docblock yet.

### Gobjinst_GetAnimationSectionDelta

```c
s32 Gobjinst_GetAnimationSectionDelta(LevelActor *actor, s32 deltaIndex);
```

No docblock yet.

### Gobjinst_ReturnUnusedAnimationStatus

```c
int Gobjinst_ReturnUnusedAnimationStatus(void);
```

No docblock yet.

### Gobjinst_ApplyHorizontalAnimationRootOffset

```c
void Gobjinst_ApplyHorizontalAnimationRootOffset(LevelActor *actor, CGameAnimateState_t *animation);
```

No docblock yet.

### Gobjinst_SpawnAnimatedModelViewEffect

```c
void Gobjinst_SpawnAnimatedModelViewEffect(LevelActor *actor, ResourceLookupPointerView *lookup);
```

No docblock yet.

### Gobjinst_DispatchAttachmentEffects

```c
void Gobjinst_DispatchAttachmentEffects(void *actor, void *modelPack, s32 attachmentMaskIndex, s32 boneMatrices);
```

No docblock yet.

### Gobjinst_GetActorTypeEntry

```c
void *Gobjinst_GetActorTypeEntry(char *actorStorage);
```

No docblock yet.

### Gobjinst_ApplyBoneTwistImpulse

```c
void Gobjinst_ApplyBoneTwistImpulse(s32 operationContext, BoneTwistSourceView *source, BodyGobjinstApplyBoneTwistImpulse *body, s32 owner, s32 kind);
```

No docblock yet.

### Gobjinst_InterpolatePoseTranslation

```c
void Gobjinst_InterpolatePoseTranslation(void *outVector, f32 t, void *a, void *b);
```

Lerp a 3-component vector: out = a + t * (b - a).

### Gobjinst_InterpolatePoseRotation

```c
void Gobjinst_InterpolatePoseRotation(void *cQuatern, f32 t, void *a, void *b);
```

Lerp a 4-component vector: out = a + t * (b - a).

### Gobjinst_SampleBoneTranslation

```c
void Gobjinst_SampleBoneTranslation(void *poseTrack, s32 boneIndex, void *outTranslation);
```

No docblock yet.

### Gobjinst_SampleBoneRotation

```c
void Gobjinst_SampleBoneRotation(void *poseTrack, s32 boneIndex, CQuatern *outRotation);
```

No docblock yet.

### Gobjinst_SampleInterpolatedBoneRotation

```c
void Gobjinst_SampleInterpolatedBoneRotation(BoneRotationTrackView *animation, s32 boneIndex, CQuatern *rotationOut);
```

No docblock yet.

### Gobjinst_FloatToUnsignedFlaggedWord

```c
static inline s32 Gobjinst_FloatToUnsignedFlaggedWord(f32 value, f32 threshold);
```

No docblock yet.

### Gobjinst_PackAffineMatrixWords

```c
void Gobjinst_PackAffineMatrixWords(f32 *src, FixedPointMatrix *dst);
```

No docblock yet.

### GameObject_BuildQuaternionTranslationMatrix

```c
void GameObject_BuildQuaternionTranslationMatrix(f32 *m, f32 *q, f32 *t);
```

No docblock yet.

### GameObject_BuildLitActorResource

```c
void GameObject_BuildLitActorResource(void *levelActor, int **resourcePair);
```

No docblock yet.

### InstHdr_CanActorReceiveInteraction

```c
s32 InstHdr_CanActorReceiveInteraction(InteractionActor *actor);
```

Tells whether an actor can take part in an interaction, by the kind of its descriptor: some kinds always can, others test the descriptor flags, the actor flags or the flags of the attached link, and local play can refuse kind 11.

Parameters:

- `actor`: Actor whose interaction descriptor is read.

Returns: Nonzero when the interaction is allowed, else 0.

### Gobjinst_GetActorHeight

```c
f32 Gobjinst_GetActorHeight(Actor_u1 *actor);
```

No docblock yet.

### Gobjinst_GetActorRadius

```c
f32 Gobjinst_GetActorRadius(Actor_u1 *actor);
```

No docblock yet.

### Gobjinst_BuildTargetAimOrientation

```c
CQuatern Gobjinst_BuildTargetAimOrientation(char *actor, CVector3 point);
```

No docblock yet.

### Gobjinst_BuildActorDirectionTilt

```c
CQuatern Gobjinst_BuildActorDirectionTilt(ActorDirectionTiltInput *input);
```

No docblock yet.

---

## Related

- Uses: [collision_sweep_views](../../../Include/Camera/collision_sweep_views.md), [actorresourceheader](../../../Include/Common/actorresourceheader.md), [animation_pool](../../../Include/Common/animation_pool.md), [game_player_and_menu_state](../../../Include/Common/game_player_and_menu_state.md), [gameplay_round_rules](../../../Include/Common/gameplay_round_rules.md), [level_actor](../../../Include/Common/level_actor.md), [object_instance_transform_and_render_views](../../../Include/Common/object_instance_transform_and_render_views.md), [output](../../../Include/Common/output.md), [probe](../../../Include/Common/probe.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [vector](../../../Include/Common/vector.md), [gobjinst_layouts](../../../Include/Engine/Instance/gobjinst_layouts.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md), [player_controller_reset_views](../../../Include/Render/player_controller_reset_views.md), [contact_effect](../../../Include/System/contact_effect.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md), [compressed_motion](../Anim/compressed_motion.md), [Source/Engine/Cache/cache](../Cache/cache.md), [defs](../defs.md), [events](../events.md), [ghot](../ghot.md), [gregion](../gregion.md), [Source/Engine/session](../session.md)
- Used By: [frontend_address_symbols](../../../Include/Frontend/frontend_address_symbols.md), [frontend_symbols](../../../Include/frontend_symbols.md), [events](../events.md), [particle](../particle.md)
- Related Blobs: none
