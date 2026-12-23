<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontend.md) | [Up](../Home.md) | [Next](itemmenu.md)

# fx

Source: `Include/fx.h`, `Source/fx.c`

## Data

### struct DrawMatrixScratch

```c
struct DrawMatrixScratch
```

No docblock yet.

### struct GameImage

```c
struct GameImage
```

No docblock yet.

### struct FillFade

```c
struct FillFade
```

No docblock yet.

## Functions

### Fx_DrawColoredRibbon

```c
void Fx_DrawColoredRibbon(RibbonWorld *pool, RibbonActor *actor, GameplayCamera *camera);
```

No docblock yet.

### Fx_SelectAnimationFrame

```c
s32 Fx_SelectAnimationFrame(RibbonActor *state, struct CROMSwoosh_t *definition, s32 *frame_count);
```

No docblock yet.

### Fx_DetachParticleSwooshes

```c
void Fx_DetachParticleSwooshes(RibbonWorld *effectWorld, void *detachedEntity);
```

No docblock yet.

### FX_FIND_NODE

```c
static inline RibbonActor *FX_FIND_NODE(RibbonWorld *world, Shared_Particle *actor);
```

No docblock yet.

### Fx_AttachActorRibbon

```c
void Fx_AttachActorRibbon(RibbonWorld *world, Shared_Particle *actor, s32 resourceId);
```

No docblock yet.

### Render_DrawLinkedRibbon

```c
static inline void Render_DrawLinkedRibbon(RibbonWorld *pool, RibbonActor *ribbon, GameplayCamera *camera);
```

No docblock yet.

### Fx_DrawLinkedGeometry

```c
void Fx_DrawLinkedGeometry(RibbonWorld *pool, GameplayCamera *camera);
```

No docblock yet.

### Fx_BuildUpAxisQuaternion

```c
CQuatern *Fx_BuildUpAxisQuaternion(CQuatern *out, u32 bx, u32 by, u32 bz);
```

No docblock yet.

### Fx_DrawBoundedParticleQuads

```c
void Fx_DrawBoundedParticleQuads(RibbonWorld *scene, char *view);
```

No docblock yet.

### Fx_DrawRedParticleQuad

```c
void Fx_DrawRedParticleQuad(u32 matrixAddress);
```

No docblock yet.

### Fx_UpdateEffectLists

```c
void Fx_UpdateEffectLists(s32 owner);
```

No docblock yet.

### Fx_AllocateRibbonVertices

```c
Vtx *Fx_AllocateRibbonVertices(RibbonWorld *pool, s32 vertexCount);
```

No docblock yet.

### Fx_ResetRibbonVertexPool

```c
void Fx_ResetRibbonVertexPool(void *object);
```

Reset the object and compute its trailing-data end pointer.

### Fx_AllocateRibbonSegment

```c
s32 Fx_AllocateRibbonSegment(struct RibbonWorld *ribbonWorld, s32 ribbon);
```

No docblock yet.

### Fx_FreeRibbonSegment

```c
void Fx_FreeRibbonSegment(s32 ribbonWorld, struct RibbonActor *ribbon, struct RibbonSegment *actors);
```

No docblock yet.

### Fx_RibbonNoop

```c
void Fx_RibbonNoop(void);
```

No docblock yet.

### Fx_AddActorRibbonSamples

```c
void Fx_AddActorRibbonSamples(RibbonWorld *ribbonWorld, s32 actor, char *boneMatrices);
```

No docblock yet.

### Fx_AddParticleRibbonSamples

```c
void Fx_AddParticleRibbonSamples(RibbonWorld *ribbonWorld, Shared_Particle *particle, FixedPointMatrix *packedMatrixWords);
```

No docblock yet.

### Fx_DetachEffectOwner

```c
void Fx_DetachEffectOwner(RibbonWorld *owner, int object);
```

No docblock yet.

### Fx_ResetEffectContribution

```c
void Fx_ResetEffectContribution(EffectContribution *contribution, s32 effectId);
```

No docblock yet.

### Fx_SetAnimatorScript

```c
void Fx_SetAnimatorScript(void *animator, int scriptAddress);
```

No docblock yet.

### Fx_ApplyEffectContribution

```c
void Fx_ApplyEffectContribution(EffectContribution *effectContribution);
```

No docblock yet.

### Fx_AccumulateEffectComponents

```c
void Fx_AccumulateEffectComponents(struct EffectColorContribution *contribution);
```

No docblock yet.

### Fx_ClampScalarRange

```c
void Fx_ClampScalarRange(f32 *scalarPointer);
```

No docblock yet.

### Fx_AddTimedCallback

```c
void Fx_AddTimedCallback(s32 ownerAddress, s32 callbackContextAddress, s32 callbackAddress, s32 remainingCalls, f32 interval);
```

No docblock yet.

### Fx_SpawnImpactMark

```c
ProjectedMark *Fx_SpawnImpactMark(RibbonWorld *scene, CVector3 position, CVector3 normal, s32 surface, s32 owner);
```

No docblock yet.

### Fx_RecycleOwnerParticles

```c
void Fx_RecycleOwnerParticles(RibbonWorld *particlePool, s32 ownerId);
```

No docblock yet.

### Fx_UpdateAttachedEffects

```c
void Fx_UpdateAttachedEffects(RibbonWorld *owner);
```

No docblock yet.

### Fx_UpdateTimedCallbacks

```c
void Fx_UpdateTimedCallbacks(void *owner);
```

No docblock yet.

### Fx_ResolveEntryResource

```c
void Fx_ResolveEntryResource(void *callbackContext, void *itemEntry, void *actor);
```

No docblock yet.

### Fx_DetachEffectObject

```c
void Fx_DetachEffectObject(RibbonActor *state);
```

No docblock yet.

### Fx_ConfigureSpriteImage

```c
void Fx_ConfigureSpriteImage(GameImage *image, GameImage *texture, GameSprite *GameSprite);
```

No docblock yet.

### Fx_UpdateChildTransform

```c
void Fx_UpdateChildTransform(RibbonActor *parentNode, void *childNode);
```

No docblock yet.

### Fx_UpdateNodeFractions

```c
void Fx_UpdateNodeFractions(void *ribbonState);
```

No docblock yet.

### Fx_DrawEffectGeometry

```c
void Fx_DrawEffectGeometry(s32 pool, void *ribbon, s32 camera);
```

No docblock yet.

### Fx_AppendAttachedTransform

```c
void Fx_AppendAttachedTransform(void *ribbonOwner, void *attachmentState, void *particle, s32 sourceMatrix);
```

No docblock yet.

### Fx_FindAttachedEffect

```c
void *Fx_FindAttachedEffect(RibbonWorld *owner, s32 particleAddress, s32 contextId);
```

No docblock yet.

### Fx_DrawEffectPasses

```c
void Fx_DrawEffectPasses(void *pool, void *camera);
```

No docblock yet.

### Fx_UpdateAnimatorScript

```c
void Fx_UpdateAnimatorScript(Animator *a);
```

No docblock yet.

### Fx_UpdateFillMode

```c
void Fx_UpdateFillMode(void);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../Include/Ai/Weapon/weapon.md), [effectcontribution](../Include/Common/effectcontribution.md), [game_session](../Include/Common/game_session.md), [hud_effects](../Include/Common/hud_effects.md), [trigger_and_float_value_operations](../Include/Common/trigger_and_float_value_operations.md), [weapon_marker_and_profile_views](../Include/Common/weapon_marker_and_profile_views.md), [eu_screen_message_setup](../Include/Fx/eu_screen_message_setup.md), [sky_postscaledscreenmessage_data](../Include/Fx/sky_postscaledscreenmessage_data.md), [us_screen_message_data](../Include/Fx/us_screen_message_data.md), [animation_frame_and_ribbon_views](../Include/Render/animation_frame_and_ribbon_views.md), [engine_data_source](../Include/System/engine_data_source.md), [timed_effect_and_item_menu_views](../Include/System/timed_effect_and_item_menu_views.md), [archive_image_records](../Include/Texture/archive_image_records.md), [data_overlay_layouts](../Include/data_overlay_layouts.md), [types](../Include/types.md)
- Used By: [smp](Ui/smp.md)
- Related Blobs: none
