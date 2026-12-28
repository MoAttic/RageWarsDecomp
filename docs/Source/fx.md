<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontend.md) | [Up](../Home.md) | [Next](itemmenu.md)

# fx

Source: `Include/fx.h`, `Source/fx.c`

## Data

### struct DrawMatrixScratch

```c
struct DrawMatrixScratch
```

Scratch space with a seven float matrix.

Behavior:

- The effect drawing builds its matrix in the scratch after a leading gap.

### struct GameImage

```c
struct GameImage
```

Game image with its header and data.

Behavior:

- The sprite code reads the header, the two data pointers and the flags of an image through this layout.

### struct FillFade

```c
struct FillFade
```

Alpha and fade target of the menu model fill.

Behavior:

- Both values MUST be read through one base address.

## Functions

### Fx_DrawColoredRibbon

```c
void Fx_DrawColoredRibbon(RibbonWorld *pool, RibbonActor *actor, GameplayCamera *camera);
```

Draws a colored ribbon as strips between consecutive segments.

Behavior:

- A ribbon is drawn as vertex batches from each live segment to the next, until a segment is dead or the vertex pool is full.

Parameters:

- `pool`: Ribbon world with the vertex pool.
- `actor`: Ribbon actor to draw.
- `camera`: Camera used for the draw.

### Fx_SelectAnimationFrame

```c
s32 Fx_SelectAnimationFrame(RibbonActor *state, struct CROMSwoosh_t *definition, s32 *frame_count);
```

Selects a frame using clamping, looping, ping-pong or random playback.

Behavior:

- The frame is held, clamped, looped, ping-ponged or randomised, as the definition's playback mode says.

Parameters:

- `state`: Ribbon actor whose frame is wrapped.
- `definition`: Ribbon definition holding the playback mode.
- `frame_count`: Number of frames in the animation.

Returns: The frame to show.

### Fx_DetachParticleSwooshes

```c
void Fx_DetachParticleSwooshes(RibbonWorld *effectWorld, void *detachedEntity);
```

Releases the ribbon segments attached to an entity so they stop following it.

Behavior:

- Ribbons that followed the entity keep their last matrix and stop following it.

Parameters:

- `effectWorld`: Ribbon world to search.
- `detachedEntity`: Entity being detached, or -1 to detach by buffer swap.

### FX_FIND_NODE

```c
static inline RibbonActor *FX_FIND_NODE(RibbonWorld *world, Shared_Particle *actor);
```

Finds the live ribbon of a particle's owner and type.

Parameters:

- `world`: Ribbon world.
- `actor`: Particle that owns the ribbon.

Returns: The ribbon, or null when there is none.

### Fx_AttachActorRibbon

```c
void Fx_AttachActorRibbon(RibbonWorld *world, Shared_Particle *actor, s32 resourceId);
```

Starts or reuses a ribbon on an actor.

Behavior:

- An actor gets a ribbon for its resource, taken from the inactive list when it has none yet.

Parameters:

- `world`: Ribbon world.
- `actor`: Particle owner that receives the ribbon.
- `resourceId`: Linked resource that names the ribbon track.

### Render_DrawLinkedRibbon

```c
static inline void Render_DrawLinkedRibbon(RibbonWorld *pool, RibbonActor *ribbon, GameplayCamera *camera);
```

Updates a ribbon's linked transforms and points, then draws it once it has at least two points.

Parameters:

- `pool`: Ribbon world.
- `ribbon`: Ribbon to draw.
- `camera`: Camera that sees it.

### Fx_DrawLinkedGeometry

```c
void Fx_DrawLinkedGeometry(RibbonWorld *pool, GameplayCamera *camera);
```

Builds the arena's ribbon display list once and replays it afterwards: the first call opens a branch list (patched at the end to jump over the body), sets the fixed render state, then updates and draws every ribbon, those with a negative layer first and positive layers second.

Behavior:

- The ribbon display list is built on the first call and replayed afterwards, with negative layers drawn before positive ones.

Parameters:

- `pool`: Ribbon world that holds the ribbons and the cached display list.
- `camera`: Camera used for the draw.

### Fx_BuildUpAxisQuaternion

```c
CQuatern *Fx_BuildUpAxisQuaternion(CQuatern *out, u32 bx, u32 by, u32 bz);
```

Builds the quaternion that turns the up axis onto a direction.

Behavior:

- The result rotates the world up axis onto the given direction, and is the identity when they are parallel.

Parameters:

- `out`: Receives the quaternion.
- `bx`: X of the target direction.
- `by`: Y of the target direction.
- `bz`: Z of the target direction.

Returns: out.

### Fx_DrawBoundedParticleQuads

```c
void Fx_DrawBoundedParticleQuads(RibbonWorld *scene, char *view);
```

Draws the projected impact marks that lie inside the camera volume.

Behavior:

- MUST draw each mark inside g_cameraVolumeBounds and MUST move each mark outside it to the free list. SHOULD draw nothing when the mark pool is full. Appends display list commands and resets the texture caches.

Parameters:

- `scene`: ribbon world holding the ten mark cell lists
- `view`: unused; MAY be any value

### Fx_DrawRedParticleQuad

```c
void Fx_DrawRedParticleQuad(u32 matrixAddress);
```

Emits the display list that draws one red textured particle quad.

Behavior:

- The quad is drawn with the intensity mask texture under the given matrix.

Parameters:

- `matrixAddress`: Address of the matrix the quad uses.

### Fx_UpdateEffectLists

```c
void Fx_UpdateEffectLists(s32 owner);
```

Runs the per frame update of the effect lists.

Behavior:

- Attached effects and timed callbacks advance every frame the game clock is not paused.

Parameters:

- `owner`: Owner whose effects are updated.

### Fx_AllocateRibbonVertices

```c
Vtx *Fx_AllocateRibbonVertices(RibbonWorld *pool, s32 vertexCount);
```

Takes a run of vertices from the ribbon vertex pool.

Behavior:

- A caller gets a fresh vertex run, and the pool shrinks by that many.

Parameters:

- `pool`: Ribbon world with the pool.
- `vertexCount`: Number of vertices wanted.

Returns: Start of the run, or 0 when the pool has too few left.

### Fx_ResetRibbonVertexPool

```c
void Fx_ResetRibbonVertexPool(void *object);
```

Reset the object and compute its trailing-data end pointer.

Behavior:

- The vertex pool of the current buffer starts empty with 300 vertices free and no display list.

Parameters:

- `object`: Ribbon world whose vertex pool is reset.

### Fx_AllocateRibbonSegment

```c
s32 Fx_AllocateRibbonSegment(struct RibbonWorld *ribbonWorld, s32 ribbon);
```

Moves one free segment onto a ribbon.

Behavior:

- A ribbon gains a segment from the world's free list.

Parameters:

- `ribbonWorld`: Ribbon world with the free list.
- `ribbon`: Ribbon that gets the segment.

Returns: The segment, or 0 when none is free.

### Fx_FreeRibbonSegment

```c
void Fx_FreeRibbonSegment(s32 ribbonWorld, struct RibbonActor *ribbon, struct RibbonSegment *actors);
```

Returns a segment of a ribbon to the free list.

Behavior:

- The ribbon gets shorter by the segment's length, and the segment is free for reuse.

Parameters:

- `ribbonWorld`: Ribbon world.
- `ribbon`: Ribbon that loses the segment.
- `actors`: Segment to free.

### Fx_RibbonNoop

```c
void Fx_RibbonNoop(void);
```

Does nothing.

Behavior:

- Calling it has no effect.

### Fx_AddActorRibbonSamples

```c
void Fx_AddActorRibbonSamples(RibbonWorld *ribbonWorld, s32 actor, char *boneMatrices);
```

Adds a bone sample to every live ribbon of an actor.

Behavior:

- Each live ribbon of the actor grows by one scaled, range clamped segment taken from its bone.

Parameters:

- `ribbonWorld`: Ribbon world.
- `actor`: Actor that owns the ribbons.
- `boneMatrices`: Bone matrices of the actor.

### Fx_AddParticleRibbonSamples

```c
void Fx_AddParticleRibbonSamples(RibbonWorld *ribbonWorld, Shared_Particle *particle, FixedPointMatrix *packedMatrixWords);
```

Adds a sample to every live ribbon of a particle.

Behavior:

- Each live ribbon of the particle grows by one scaled, range clamped segment, with a different scale for particles that have a render model.

Parameters:

- `ribbonWorld`: Ribbon world.
- `particle`: Particle that owns the ribbons.
- `packedMatrixWords`: Packed matrix of the particle.

### Fx_DetachEffectOwner

```c
void Fx_DetachEffectOwner(RibbonWorld *owner, void *object);
```

Detaches every ribbon of an owner.

Behavior:

- Ribbons owned by the object release their reference counts and lose the owner so they can fade out.

Parameters:

- `owner`: Ribbon world.
- `object`: Owner being detached.

### Fx_ResetEffectContribution

```c
void Fx_ResetEffectContribution(Animator *contribution, s32 effectId);
```

Resets an effect contribution record.

Behavior:

- The record starts with the initial scale, the effect id, no script and no weight or color.

Parameters:

- `contribution`: Record to reset.
- `effectId`: Effect the record is for.

Note: The effect id is kept in the animator's first word, which the animator itself does not read.

### Fx_SetAnimatorScript

```c
void Fx_SetAnimatorScript(void *animator, int scriptAddress);
```

Points an animator at a script.

Behavior:

- The animator restarts at the beginning of the script, and loops back to it.

Parameters:

- `animator`: Animator to set.
- `scriptAddress`: Address of the script.

### Fx_ApplyEffectContribution

```c
void Fx_ApplyEffectContribution(Animator *effectContribution);
```

Copies an effect contribution into the menu model fill color.

Behavior:

- The menu model fill takes the contribution's color when it has weight, and black otherwise, plus its weight and scale.

Parameters:

- `effectContribution`: Contribution to apply.

### Fx_AccumulateEffectComponents

```c
void Fx_AccumulateEffectComponents(struct EffectColorContribution *contribution);
```

Adds an animator color onto the menu model fill color.

Behavior:

- MUST add red, green, blue and alpha only when the alpha is nonzero, and MUST always add the scalar value to the fifth fill channel. Writes g_menuModelFillColor.

Parameters:

- `contribution`: animator to add; MUST NOT be null

### Fx_ClampScalarRange

```c
void Fx_ClampScalarRange(f32 *scalarPointer);
```

Clamps a scalar to the range from zero to the contribution scale limit.

Behavior:

- A negative scalar becomes zero, and one above the limit becomes the limit.

Parameters:

- `scalarPointer`: Scalar to clamp in place.

### Fx_AddTimedCallback

```c
void Fx_AddTimedCallback(s32 ownerAddress, s32 callbackContextAddress, s32 callbackAddress, s32 remainingCalls, f32 interval);
```

Schedules a repeating callback on an effect owner.

Behavior:

- A timer is taken from the owner's free timers and set to call the function repeatedly, and nothing happens when none is free.

Parameters:

- `ownerAddress`: Ribbon world that holds the timers.
- `callbackContextAddress`: Function that is called.
- `callbackAddress`: Data the callback receives.
- `remainingCalls`: Number of times it is called.
- `interval`: Seconds between calls.

### Fx_SpawnImpactMark

```c
ProjectedMark *Fx_SpawnImpactMark(RibbonWorld *scene, CVector3 position, CVector3 normal, s32 surface, void *owner);
```

Places an impact mark on a surface cell.

Behavior:

- One mark per frame is placed, oriented to the normal and nudged off the surface, reusing the oldest mark when the free list is empty.

Parameters:

- `scene`: Ribbon world that holds the mark pools.
- `position`: Position of the impact.
- `normal`: Surface normal at the impact.
- `surface`: Index of the surface cell list that takes the mark.
- `owner`: Owner id stored on the mark.

Returns: The mark, or 0 when the frame's mark limit was already used.

### Fx_RecycleOwnerParticles

```c
void Fx_RecycleOwnerParticles(RibbonWorld *particlePool, void *ownerId);
```

Frees every projected mark of an owner.

Behavior:

- Marks owned by the id move back to the free list from all ten surface cells.

Parameters:

- `particlePool`: Ribbon world that holds the mark pools.
- `ownerId`: Owner whose marks are freed.

### Fx_UpdateAttachedEffects

```c
void Fx_UpdateAttachedEffects(RibbonWorld *owner);
```

Advances every attached ribbon effect by one frame.

Behavior:

- Ribbons whose lifetime ended release their owner reference and are retired, and the rest keep running.

Parameters:

- `owner`: Ribbon world to update.

### Fx_UpdateTimedCallbacks

```c
void Fx_UpdateTimedCallbacks(void *owner);
```

Counts down the timed callbacks of an effect owner and fires the due ones.

Behavior:

- A timer calls its function whenever its countdown runs out, restarts by its interval, and is retired once its calls are used up.

Parameters:

- `owner`: Ribbon world that holds the timers.

### Fx_ResolveEntryResource

```c
void Fx_ResolveEntryResource(void *callbackContext, void *itemEntry, void *actor);
```

Looks up the texture resource of a menu item entry.

Behavior:

- An entry with a resource id has its texture located, and the actor's render layer follows it.

Parameters:

- `callbackContext`: Context of the callback, unused.
- `itemEntry`: Item entry whose resource id is resolved.
- `actor`: Actor that takes the render layer, or 0.

### Fx_DetachEffectObject

```c
void Fx_DetachEffectObject(RibbonActor *state);
```

Detaches an effect from the object it follows.

Behavior:

- The owner's ribbon reference count goes down, the ribbon forgets its owner and lives at least its minimum lifetime.

Parameters:

- `state`: Ribbon actor to detach.

### Fx_ConfigureSpriteImage

```c
void Fx_ConfigureSpriteImage(GameImage *image, GameImage *texture, GameSprite *GameSprite);
```

Fills a GameSprite descriptor from an image: its pixel data and format, its two palette or data words, its scaled width and height, and when a second image is given the texture extents from its size shifts and the derived scale and step.

Behavior:

- A sprite gets its pixel data, size and, when a texture is given, its extents and step.

Parameters:

- `image`: Image that supplies pixels and format.
- `texture`: Second image that supplies texture extents, or 0.
- `GameSprite`: Sprite descriptor that is filled.

### Fx_UpdateChildTransform

```c
void Fx_UpdateChildTransform(RibbonActor *parentNode, void *childNode);
```

Updates one ribbon segment from the particle it follows.

Behavior:

- A segment follows its entity's scaled and range clamped matrix, and is released when the entity is gone.

Parameters:

- `parentNode`: Ribbon the segment belongs to.
- `childNode`: Segment to update.

### Fx_UpdateNodeFractions

```c
void Fx_UpdateNodeFractions(void *ribbonState);
```

Sets the length fraction of each segment of a ribbon.

Behavior:

- Each segment records how far along the ribbon it starts, as a share of the total length.

Parameters:

- `ribbonState`: Ribbon whose segments are updated.

### Fx_DrawEffectGeometry

```c
void Fx_DrawEffectGeometry(s32 pool, void *ribbon, s32 camera);
```

Updates and draws one ribbon.

Behavior:

- A ribbon with two points or more is drawn textured or colored by its layer, after its linked nodes and matrices are refreshed.

Parameters:

- `pool`: Ribbon world.
- `ribbon`: Ribbon to draw.
- `camera`: Camera used for the draw.

### Fx_AppendAttachedTransform

```c
void Fx_AppendAttachedTransform(void *ribbonOwner, void *attachmentState, void *particle, s32 sourceMatrix);
```

Adds a transform sample to a ribbon that follows a particle.

Behavior:

- A ribbon that follows this particle and is still alive grows by one scaled, clamped segment.

Parameters:

- `ribbonOwner`: Ribbon world.
- `attachmentState`: Ribbon to extend.
- `particle`: Particle the ribbon must follow.
- `sourceMatrix`: Packed matrix of the particle.

### Fx_FindAttachedEffect

```c
void *Fx_FindAttachedEffect(RibbonWorld *owner, s32 particleAddress, s32 contextId);
```

Finds the ribbon of a particle and context.

Behavior:

- A caller gets the active ribbon that follows the particle for that context.

Parameters:

- `owner`: Ribbon world to search.
- `particleAddress`: Object the ribbon follows.
- `contextId`: Context id of the ribbon.

Returns: The ribbon, or 0 when none matches.

### Fx_DrawEffectPasses

```c
void Fx_DrawEffectPasses(void *pool, void *camera);
```

Draws every ribbon of a world in layer order.

Behavior:

- Ribbons on negative layers draw first and those on positive layers after, each after its transforms are updated.

Parameters:

- `pool`: Ribbon world.
- `camera`: Camera used for the draw.

### Fx_UpdateAnimatorScript

```c
void Fx_UpdateAnimatorScript(Animator *a);
```

Steps an animator through its script.

Behavior:

- The animator waits, interpolates or jumps by its current mode and reads the next script command when its time is up.

Parameters:

- `a`: Animator to advance.

### Fx_UpdateFillMode

```c
void Fx_UpdateFillMode(void);
```

Clamps the menu model fill values and picks its blend mode.

Behavior:

- Fill channels stay between 0 and 255, and the fill mode follows whether the fade target and alpha are set.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../Include/Ai/Weapon/weapon.md), [effectcontribution](../Include/Common/effectcontribution.md), [game_session](../Include/Common/game_session.md), [hud_effects](../Include/Common/hud_effects.md), [trigger_and_float_value_operations](../Include/Common/trigger_and_float_value_operations.md), [weapon_marker_and_profile_views](../Include/Common/weapon_marker_and_profile_views.md), [eu_screen_message_setup](../Include/Fx/eu_screen_message_setup.md), [sky_postscaledscreenmessage_data](../Include/Fx/sky_postscaledscreenmessage_data.md), [us_screen_message_data](../Include/Fx/us_screen_message_data.md), [animation_frame_and_ribbon_views](../Include/Render/animation_frame_and_ribbon_views.md), [engine_data_source](../Include/System/engine_data_source.md), [timed_effect_and_item_menu_views](../Include/System/timed_effect_and_item_menu_views.md), [archive_image_records](../Include/Texture/archive_image_records.md), [data_overlay_layouts](../Include/data_overlay_layouts.md), [types](../Include/types.md)
- Used By: [smp](Ui/smp.md)
- Related Blobs: none
