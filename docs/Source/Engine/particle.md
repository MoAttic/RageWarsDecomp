<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mattable.md) | [Up](../../Home.md) | [Next](ppdecom.md)

# particle

Source: `Include/Engine/particle.h`, `Source/Engine/particle.c`

## Data

### struct ParticleAttachmentState

```c
struct ParticleAttachmentState
```

Collision state of the actor a particle is attached to.

Behavior:

- Holds the current actor, the scene vector that starts at offset 8, the draw frame selector at offset 0x14, the mode byte, and the point, material, space and typed hit results with their positions, the surface hit kind, the direction and the hit point.

### struct ParticleActionPair

```c
struct ParticleActionPair
```

Effect action arguments.

Behavior:

- Holds the pair either as two words or as two signed halfword controls followed by a word. Effect arguments use the same two-word ABI.

### struct EmitterActionTable

```c
struct EmitterActionTable
```

Per-surface action table of an emitter model.

Behavior:

- Holds, for each of 14 surface kinds, the action parameters and the animation, effect and sound numbers.

### struct EmitterModel

```c
struct EmitterModel
```

Model of a particle emitter.

Behavior:

- Holds the pointer to the emitter's per-surface action table.

### struct ParticleEmitter

```c
struct ParticleEmitter
```

Particle emitter actor of type 1054.

Behavior:

- Holds the emitter type, position, flags, model, owner, reference counters, effect, animation, link state and the next emitter of the list.

### struct EmitterWorld

```c
struct EmitterWorld
```

Effect world that lists the particle emitters.

Behavior:

- Holds the free and active emitter lists and the pointer to the emitter actors.

### struct ParticleContactState

```c
struct ParticleContactState
```

Shared scratch record of the last particle contact.

Behavior:

- Holds where the contact happened, a second point that is the far end of a trail, and the surface normal.

## Functions

### particleCameraScale

```c
static inline f32 particleCameraScale(struct Shared_Particle *particle, f32 distFromCamera, struct GameplayCamera *camera);
```

Returns the size scale of a particle seen through a camera. A descriptor with flag 4 scales with distance, ramping between PARTICLE_DEPTH_RAMP_START and PARTICLE_DEPTH_RAMP_END (others use 1), then the result is corrected for the camera's vertical field of view against the 47.5 degree default.

Parameters:

- `particle`: Particle whose descriptor supplies the scaling.
- `distFromCamera`: Distance from the camera, at least 0.
- `camera`: Camera supplying the vertical field of view.

Returns: Scale factor for the particle's size. Particle_CameraScale is the out-of-line copy and Particle_BuildMatrix inlines it, as the release build did. What pins the text: the original's debug build. Its read-only data survives in the eu and eu-x ROMs (eu rom 0x14EF58, eu-x 0x143F58): this function's assert strings "DistFromCamera >= 0.0f", "pEffect" and "pCamera", in that order, then its float pool, one word per float literal the -O0 code loads: 16 16 2032 1 | 16 16 2032 1 | 16 2032 16 2032 | 0.001 | 1 | 47.5 4 47.5. This text compiled at -O0 gives exactly those bytes, strings included: the three asserts on entry, the clamp (MAX before the division, MIN with 1 outside, each macro evaluating its operand twice), a second statement that evaluates (distance - 16) / 2032 twice, the 0.001 factor, the else 1, and the field-of-view tail with its division by 4. The release units are built with -ffast-math (config.toml): only that flag turns these divisions into the ROM's reciprocal multiplies (1/2032, 0.25, 1/47.5) and its scale * (1/47.5) * (...) order. The second farness line has no reader: farness is not read after the lerp, and the release build deletes it after register allocation; its compare keeping the distance live until then is why the distance sits in $f5. Nothing in either build read it: the release keeps no trace of its value, its debug build adds no string or literal after it (so no assert or trace used it), its 2032 appears nowhere else in any ROM (no shared macro), and writing it into the distance instead (where the entry assert would cover it) makes gcc copy the argument where Particle_BuildMatrix inlines this function, which the ROM does not do.

Note: Retail dead code: the second farness assignment is never read, and the release build deletes it.

### Particle_FinishActorEffects

```c
void Particle_FinishActorEffects(Shared_Particle *actor);
```

No docblock yet.

### offset_x

```c
static inline f32 offset_x(Shared_Particle *actor);
```

No docblock yet.

### offset_y

```c
static inline f32 offset_y(Shared_Particle *actor);
```

No docblock yet.

### Particle_SpawnChildEffect

```c
void Particle_SpawnChildEffect(Shared_Particle *actor, s32 model, s32 spawnMode, s32 flags);
```

No docblock yet.

### Particle_UpdateSineMotion

```c
void Particle_UpdateSineMotion(Shared_Particle *particle, f32 amplitudeScale);
```

No docblock yet.

### makeImpulse

```c
static inline void makeImpulse(CVector3 *input,f32 scale,CVector3 *out);
```

No docblock yet.

### addImpulse

```c
static inline void addImpulse(CVector3 *v,CVector3 *impulse);
```

No docblock yet.

### Particle_SteerSoundTrackingParticle

```c
void Particle_SteerSoundTrackingParticle(void *particle);
```

No docblock yet.

### Particle_SteerHoming

```c
void Particle_SteerHoming(Shared_Particle *particle);
```

No docblock yet.

### Particle_SteerToward

```c
void Particle_SteerToward(Shared_Particle *particle, CVector3 *goal);
```

No docblock yet.

### is_group_a

```c
static inline s32 is_group_a(Shared_Particle *actor);
```

No docblock yet.

### is_group_b

```c
static inline s32 is_group_b(Shared_Particle *actor);
```

No docblock yet.

### is_group_c

```c
static inline s32 is_group_c(Shared_Particle *actor);
```

No docblock yet.

### Particle_UpdateTargetedAcceleration

```c
void Particle_UpdateTargetedAcceleration(Shared_Particle *particle);
```

No docblock yet.

### Particle_UpdateTypedMotion

```c
void Particle_UpdateTypedMotion(Shared_Particle *particle);
```

No docblock yet.

### Particle_DispatchOwnerContactLinks

```c
void Particle_DispatchOwnerContactLinks(Shared_Particle *actor);
```

No docblock yet.

### Particle_GetPlayerTargetDistanceSquared

```c
static inline f32 Particle_GetPlayerTargetDistanceSquared(Shared_Particle *particle, SharedPlayer *player);
```

No docblock yet.

### Particle_Update

```c
void Particle_Update(Shared_Particle *particle);
```

No docblock yet.

### Particle_HandleInitialMaterialContact

```c
void Particle_HandleInitialMaterialContact(Shared_Particle *particle);
```

No docblock yet.

### Particle_HandleTypedContact

```c
void Particle_HandleTypedContact(Shared_Particle *particle);
```

No docblock yet.

### Particle_HandleSelectedSurfaceContact

```c
void Particle_HandleSelectedSurfaceContact(Shared_Particle *particle);
```

No docblock yet.

### Particle_HandleMaterialContact

```c
void Particle_HandleMaterialContact(Shared_Particle *particle);
```

No docblock yet.

### attachParticle

```c
static __inline__ void attachParticle(Shared_Particle *particle, f32 *transform, s32 action);
```

No docblock yet.

### Particle_DispatchSurfaceContact

```c
static inline void Particle_DispatchSurfaceContact(Shared_Particle *actor);
```

No docblock yet.

### Particle_HitTarget

```c
void Particle_HitTarget(void *particle);
```

No docblock yet.

### Particle_ApplyImpactResponse

```c
void Particle_ApplyImpactResponse(Shared_Particle *particle);
```

No docblock yet.

### Particle_ParentTransform

```c
f32 *Particle_ParentTransform(Shared_Particle *particle, GameplayCamera *camera);
```

No docblock yet.

### Particle_Attach

```c
void Particle_Attach(Shared_Particle *particle, CVector3 *outPosition, CVector3 *outDirection);
```

No docblock yet.

### Particle_BuildMatrix

```c
void Particle_BuildMatrix(Shared_Particle *particle, FixedPointMatrix *out, GameplayCamera *camera, f32 depth);
```

No docblock yet.

### Particle_DrawGroundShadow

```c
void Particle_DrawGroundShadow(Shared_Particle *actor, GameplayCamera *view);
```

No docblock yet.

### Particle_DrawModel

```c
void Particle_DrawModel(Shared_Particle *particle, GameplayCamera *view);
```

No docblock yet.

### Particle_IsSpriteOccluded

```c
static inline s32 Particle_IsSpriteOccluded(Shared_Particle *particle, GameplayCamera *view);
```

No docblock yet.

### Particle_GetSpriteViewMode

```c
static inline s32 Particle_GetSpriteViewMode(Shared_Particle *particle);
```

No docblock yet.

### Particle_GetNonnegativeScaledSpriteSize

```c
static inline s32 Particle_GetNonnegativeScaledSpriteSize(f32 value, f32 div);
```

No docblock yet.

### Particle_DrawSprite

```c
void Particle_DrawSprite(Shared_Particle *particle, GameplayCamera *view);
```

No docblock yet.

### Particle_RecycleReleasedEffects

```c
void Particle_RecycleReleasedEffects(EffectSystem *recycleSystem);
```

No docblock yet.

### effect_spawn_random_count

```c
static inline s32 effect_spawn_random_count(s32 range);
```

No docblock yet.

### effect_spawn_find_owned

```c
static inline Shared_Particle *effect_spawn_find_owned(IntrusiveList *list, void *ownerId, Shared_ParticleDesc *entry);
```

No docblock yet.

### effect_spawn_allocate

```c
static inline Shared_Particle *effect_spawn_allocate(EffectSystem *sys, u8 index);
```

No docblock yet.

### effect_spawn_aim

```c
static inline void effect_spawn_aim(Shared_Particle *effect, EffectTarget *aimTarget, CVector3 *vel, s32 sourceType);
```

No docblock yet.

### Particle_SpawnEffectGroup

```c
s32 Particle_SpawnEffectGroup(EffectSystem *sys, void *source, void *owner, s32 *refCount, s32 followTarget, s32 kind, CVector3 inheritedVelocity, CQuatern rotation, CVector3 pos, CVector3 *aim, s32 requestedMode, s32 spawnFlags);
```

No docblock yet.

### Particle_MarkCrowdedActor

```c
void Particle_MarkCrowdedActor(s32 particleContext, Shared_Particle *actor, Shared_Particle **others, s32 count);
```

No docblock yet.

### Particle_Free

```c
static __inline__ void Particle_Free(EffectSystem *world, Shared_Particle *p);
```

No docblock yet.

### Particle_UpdateSystem

```c
void Particle_UpdateSystem(EffectSystem *world);
```

No docblock yet.

### Particle_DrawRenderList

```c
void Particle_DrawRenderList(EffectSystem *world, GameplayCamera *view);
```

Draws every particle in the world's group list: culls each against the view clip bounds and frustum, builds missing matrices, draws the model or sprite plus ground shadow and queues ribbon samples.

Parameters:

- `world`: The effect system whose group list is drawn.
- `view`: The gameplay camera that supplies the clip bounds and planes.

### Particle_ReleaseOwnerEmitters

```c
void Particle_ReleaseOwnerEmitters(EffectSystem *world, s32 owner);
```

No docblock yet.

### Particle_RetireOwnedActors

```c
void Particle_RetireOwnedActors(EffectSystem *world, void *owner);
```

No docblock yet.

### Particle_HasKindOneEntry

```c
s32 Particle_HasKindOneEntry(Shared_ParticleInstance *obj);
```

No docblock yet.

### Particle_HasKindZeroEntry

```c
s32 Particle_HasKindZeroEntry(Shared_ParticleInstance *obj);
```

No docblock yet.

### Particle_HasKindTwoEntry

```c
s32 Particle_HasKindTwoEntry(Shared_ParticleInstance *obj);
```

No docblock yet.

### Particle_HandlePlayerContact

```c
void Particle_HandlePlayerContact(Shared_Particle *particle, Player *player);
```

No docblock yet.

### Particle_EncodeRenderLayer

```c
void Particle_EncodeRenderLayer(Shared_Particle *actor, s32 *renderFlags);
```

No docblock yet.

### Particle_GetLastSpawnedEffect

```c
int Particle_GetLastSpawnedEffect(struct EffectSystem *effectSystem);
```

Return the word.

### Particle_ReleaseOwnerListOneEffects

```c
void Particle_ReleaseOwnerListOneEffects(struct EffectSystem *effectSystem, s32 ownerAddress);
```

No docblock yet.

### Particle_CountOwnerListOneEffects

```c
s32 Particle_CountOwnerListOneEffects(struct EffectSystem *effectSystem, s32 ownerAddress);
```

No docblock yet.

### Particle_ReleaseOwnerListTwoEffects

```c
void Particle_ReleaseOwnerListTwoEffects(struct EffectSystem *effectSystem, s32 ownerAddress);
```

No docblock yet.

### Particle_GetEffectResource

```c
int Particle_GetEffectResource(void *particle);
```

No docblock yet.

### Particle_GetRenderLayer

```c
s32 Particle_GetRenderLayer(void *particle);
```

No docblock yet.

### Particle_InitializeObjectLinks

```c
void Particle_InitializeObjectLinks(void *particleStorage);
```

No docblock yet.

### Particle_ReleaseObjectAndSound

```c
void Particle_ReleaseObjectAndSound(void *object);
```

No docblock yet.

### Particle_SpawnAtSharedContactPoint

```c
void Particle_SpawnAtSharedContactPoint(Shared_Particle *source, s32 kind);
```

Spawns an effect group at the shared primary contact point, facing along the source velocity or the zero vector when the source description sets flag 0x10.

Parameters:

- `source`: The particle that owns the spawned effect.
- `kind`: The effect kind to spawn.

### Particle_SpawnWithModeMinusThree

```c
void Particle_SpawnWithModeMinusThree(Shared_Particle *source, s32 kind);
```

No docblock yet.

### Particle_SpawnWithModeMinusTwo

```c
void Particle_SpawnWithModeMinusTwo(Shared_Particle *source, s32 kind);
```

No docblock yet.

### Particle_SpawnWithModeMinusFive

```c
void Particle_SpawnWithModeMinusFive(Shared_Particle *source, s32 kind);
```

No docblock yet.

### Particle_InitializeAttachmentsAndSound

```c
void Particle_InitializeAttachmentsAndSound(Shared_Particle *actor, Shared_ParticleDesc *parameters);
```

No docblock yet.

### Particle_ReleaseAttachments

```c
void Particle_ReleaseAttachments(Shared_Particle *particle);
```

No docblock yet.

### Particle_ApplyDirectionalAcceleration

```c
void Particle_ApplyDirectionalAcceleration(Shared_Particle *particle);
```

No docblock yet.

### Particle_FlagKind86ModeTwo

```c
void Particle_FlagKind86ModeTwo(void *particle, s32 mode);
```

No docblock yet.

### Particle_CaptureSharedTrailState

```c
void Particle_CaptureSharedTrailState(void *particle);
```

No docblock yet.

### Particle_AttachToCurrentTarget

```c
void Particle_AttachToCurrentTarget(void *particle, f32 *attachmentMatrix, s32 attachmentMode);
```

No docblock yet.

### Particle_MapEventTenToZero

```c
s32 Particle_MapEventTenToZero(s32 eventId);
```

Return eventId, but treat the sentinel value 0xA as 0.

### Particle_DispatchActorContactEvents

```c
void Particle_DispatchActorContactEvents(Shared_Particle *actor);
```

No docblock yet.

### Particle_DispatchSpatialContactEvents

```c
void Particle_DispatchSpatialContactEvents(Shared_Particle *particle);
```

No docblock yet.

### Particle_DispatchParticleContactEvents

```c
void Particle_DispatchParticleContactEvents(Shared_Particle *particle);
```

No docblock yet.

### Particle_HasSurfaceFlag

```c
int Particle_HasSurfaceFlag(Shared_Particle *particle);
```

No docblock yet.

### Particle_ReturnZero

```c
int Particle_ReturnZero(void);
```

No docblock yet.

### Particle_CameraScale

```c
f32 Particle_CameraScale(Shared_Particle *particle, f32 distFromCamera, GameplayCamera *camera);
```

No docblock yet.

### Particle_UpdateMatrix

```c
void Particle_UpdateMatrix(Shared_Particle *particle);
```

No docblock yet.

### Particle_SpawnInterpolatedTrail

```c
void Particle_SpawnInterpolatedTrail(Shared_Particle *actor);
```

No docblock yet.

### Particle_PlayAttachedSound

```c
void Particle_PlayAttachedSound(void *soundParticle, s32 soundId);
```

No docblock yet.

### Particle_StopSound

```c
void Particle_StopSound(void *a);
```

No docblock yet.

### Particle_AllocPoolNode

```c
Shared_Particle *Particle_AllocPoolNode(EffectSystem *owner, s32 index);
```

No docblock yet.

### Particle_Release

```c
void Particle_Release(EffectSystem *owner, Shared_Particle *releasedEffect);
```

No docblock yet.

### Particle_ReleaseFirstHandle

```c
void Particle_ReleaseFirstHandle(char *obj, unsigned char count);
```

No docblock yet.

### Particle_FindOwnerEntry

```c
void *Particle_FindOwnerEntry(EffectSystem *effectSystem, s32 ownerId, Shared_ParticleDesc *effectEntry);
```

No docblock yet.

### Particle_InsertEntryGroup

```c
void Particle_InsertEntryGroup(EffectSystem *effectSystem, Shared_Particle *particleEffect);
```

No docblock yet.

### Particle_RandomInclusiveCount

```c
s32 Particle_RandomInclusiveCount(s32 maximumCount);
```

No docblock yet.

### Particle_AdvanceRandomWhenNonzero

```c
void Particle_AdvanceRandomWhenNonzero(f32 advanceCondition);
```

No docblock yet.

### Particle_GetConditionalFirstValue

```c
float Particle_GetConditionalFirstValue(Shared_Particle *effect);
```

Return offset 0x180 only when the nested state word is zero.

### Particle_GetConditionalSecondValue

```c
f32 Particle_GetConditionalSecondValue(Shared_Particle *effect);
```

No docblock yet.

### Particle_IsKind2Or86Or273Or294

```c
s32 Particle_IsKind2Or86Or273Or294(Shared_Particle *effect);
```

No docblock yet.

### Particle_IsKind5To7Or9Or17Or19Or26Or257Or272

```c
s32 Particle_IsKind5To7Or9Or17Or19Or26Or257Or272(Shared_Particle *effect);
```

No docblock yet.

### Particle_IsKind8Or13Or18

```c
s32 Particle_IsKind8Or13Or18(Shared_Particle *effect);
```

No docblock yet.

### Particle_UpdateForcesAndMotion

```c
void Particle_UpdateForcesAndMotion(Shared_Particle *effect);
```

No docblock yet.

### Particle_CheckNearbyPlayerContacts

```c
void Particle_CheckNearbyPlayerContacts(Shared_Particle *particle);
```

No docblock yet.

### Particle_HasClearMotionPath

```c
s32 Particle_HasClearMotionPath(struct ActorInstanceHeader *particle, GameplayCamera *messageId);
```

No docblock yet.

### Particle_MarkNearbyObjects

```c
void Particle_MarkNearbyObjects(s32 particleContext, Shared_Particle *center, Shared_Particle **objects, s32 count);
```

No docblock yet.

### nearby

```c
static inline void nearby(s32 particleContext, Shared_Particle *center, Shared_Particle **objects, s32 count);
```

No docblock yet.

### Particle_UpdateNearbyObjectFlags

```c
void Particle_UpdateNearbyObjectFlags(int context,Shared_Particle **objects,int count);
```

No docblock yet.

### Particle_AverageOwnerEffectPositions

```c
void Particle_AverageOwnerEffectPositions(EffectSystem *effectSystem, s32 ownerId, CVector3 *averagePositionOut);
```

No docblock yet.

### Particle_FindNearestForeignEffectDistance

```c
void Particle_FindNearestForeignEffectDistance(EffectSystem *effectSystem, LevelActor *actor, f32 *distanceOut);
```

No docblock yet.

---

## Related

- Uses: [animation_frame](../../Include/Anim/animation_frame.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [objb](../../Include/Common/objb.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [shared_particleinstance](../../Include/Common/shared_particleinstance.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector](../../Include/Common/vector.md), [batch_symbols](../../Include/Menu/Items/Batch/batch_symbols.md), [rangenode](../../Include/Render/rangenode.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md), [contact_effect](../../Include/System/contact_effect.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [types](../../Include/types.md), [gobjinst](Instance/gobjinst.md), [polycol](Unicol/polycol.md), [defs](defs.md), [events](events.md), [geometry](geometry.md), [graphics_math](graphics_math.md), [gregion](gregion.md), [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
