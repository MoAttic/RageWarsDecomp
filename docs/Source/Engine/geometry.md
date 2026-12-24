<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gdynlight.md) | [Up](../../Home.md) | [Next](ghot.md)

# geometry

Source: `Include/Engine/geometry.h`, `Source/Engine/geometry.c`

## Data

### struct TreeNode

```c
struct TreeNode
```

Node of a search tree keyed by a word.

Behavior:

- Holds a key, twelve bytes of node data and four links.

### struct ModelMaterial

```c
struct ModelMaterial
```

Minimal view of a model material.

Behavior:

- Exposes the flag word and a flag byte at offset 6.

## Functions

### Geometry_SetCombineMode

```c
void Geometry_SetCombineMode(u32 mode);
```

Selects one of the preset color combiner settings, skipping the command when it is already current.

Behavior:

- When mode differs from the cached g_geometryPreviousModePreset, stores it and appends that preset's set-combine command at g_displayListCursor. A mode above 41 is cached but emits nothing.

Parameters:

- `mode`: Combiner preset number, 0 to 41.

Note: Preset 30 falls through and also emits preset 31, which therefore takes effect.

### Geometry_SetModePreset

```c
s32 Geometry_SetModePreset(s32 tailEnum);
```

Selects one of the preset RDP render modes, skipping the command when it is already current.

Behavior:

- When tailEnum differs from the cached g_geometryPreviousCombineMode, stores it and appends the set-render-mode command of that preset; several presets depend on the antialiasing setting and the current fog render modes. A number above 30 is cached but emits nothing.

Parameters:

- `tailEnum`: Render preset number, 0 to 30.

Returns: 0 when the preset was already current, otherwise 1.

Note: The two cache globals are named the other way round: this function caches in the combine-mode global.

### Geometry_DrawIntensityMask

```c
void Geometry_DrawIntensityMask(void *matrix, s32 pass, u32 alpha);
```

Draws the textured intensity mask used for effects such as ground shadows.

Behavior:

- Appends commands that load the 16 by 16 mask texture, set a white primitive color with the alpha, load the matrix and call the default or alternate mask display list. Invalidates the cached combine and render presets and the texture cache.

Parameters:

- `matrix`: Fixed-point model matrix; MUST stay valid until the frame is rendered.
- `pass`: Non-zero selects the alternate material display list.
- `alpha`: Opacity of the mask, 0 to 255.

### Geometry_SetupMaterial

```c
s32 Geometry_SetupMaterial(struct Shared_GfxMaterial *mat, s32 pass);
```

Sets all the graphics state a mesh material needs and reports whether the mesh should be drawn.

Behavior:

- Loads the material's texture frame when it has one and textures are allowed, chooses combine preset, colors, render preset and geometry mode from the material flags, view effect, color overrides and model fill state, and unlocks the texture variation. An animated material updates cachedTextureIndex.

Parameters:

- `mat`: Material to apply.
- `pass`: Texture frame selector: -1 animates by the game loop count, -2 picks random frames on the same timing, otherwise the frame number.

Returns: 0 when the material is invisible (flag 0x100 with zero alpha) or its texture is not available, otherwise 1.

### Geometry_SetupIntensityPass

```c
void Geometry_SetupIntensityPass(void);
```

Prepares the graphics state for the deferred intensity-textured pass.

Behavior:

- Resets the texture cache, loads the 32 by 32 intensity texture, turns texturing on without a palette, adds the effect geometry mode bits and selects render preset 29. Appends to the display list.

### Geometry_ExpandModelCommands

```c
void Geometry_ExpandModelCommands(s32 cacheContext, struct CacheResourceNode **res, s32 extra, s32 sentinel);
```

Pointer hazard: When the block allocation fails, the handle is still replaced with null, which drops the original data.

Converts a packed model resource into one whose parts carry ready-to-run display lists.

Behavior:

- Unpacks the resource, allocates a larger block, copies sections 0 and 1, expands each part's material and packed triangle, vertex, matrix and texture-coordinate commands into display commands, optionally copies sections 3 to 5 or appends an end marker section, then replaces the resource's block with the new one.

Parameters:

- `cacheContext`: Not read.
- `res`: Cache resource handle to convert.
- `extra`: Non-zero keeps three further sections (six in all).
- `sentinel`: Non-zero appends a section holding the words -1 and 0 (four in all). MUST NOT be combined with extra.

### Geometry_ApplyMaterialLighting

```c
s32 Geometry_ApplyMaterialLighting(void *model, void *lights, ModelMaterial *material);
```

Loads the lights a model needs, with a highlight light for marked materials under the view effect.

Behavior:

- Under the view effect a material with flag 0x8000 gets a directional light pointing from the model toward the first player, written into g_geometryMaterialLightDirection and loaded with its ambient light. Otherwise a non-null lights block is loaded as one directional and one ambient light.

Parameters:

- `model`: Packed fixed-point model matrix; read only for the highlight.
- `lights`: Light block with the ambient light at offset 0 and the diffuse light at offset 8, or null to keep the current lights.
- `material`: Material of the model's first part.

Returns: 1 when the view-effect highlight was set, otherwise 0.

### Geometry_DrawActorModelParts

```c
void Geometry_DrawActorModelParts(void **resource, struct Player *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

Draws a player model, choosing the parts that match the owner's current state.

Behavior:

- Returns when fewer than 3000 display commands remain. Marks the resource in use, sets the matrix and vertex segment, lights from the first part and draws each part whose material accepts. Part groups (mode bits 0x38) depend on shield, capture-the-flag bonus and glow state; character 18 outside the frag tag bonus draws only its variant's group plus the shield and bonus groups.

Parameters:

- `resource`: Model resource handle.
- `owner`: Player that owns the model.
- `matrix`: Model matrix, or matrix array when segment is set.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Lighting block, may be null.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

### Geometry_DrawVisibleOwnerParts

```c
void Geometry_DrawVisibleOwnerParts(void **resource, struct Owner104 *owner, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

Draws the parts of a model that the owner's part flags enable.

Behavior:

- Returns when fewer than 3000 display commands remain. Otherwise marks the resource in use and, per part, checks the material's low flag bits against the owner flags (0x100, 0x8 or 0x2, 0x80 or 0x20) before setting the material and calling its list.

Parameters:

- `resource`: Model resource handle.
- `owner`: Record whose flags select the parts.
- `matrix`: Address of the model matrix or matrix array.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Address of the lighting block, or 0.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

### find_node

```c
static inline NodeGeometryGroupModelInstances *find_node(NodeGeometryGroupModelInstances *n, u32 key);
```

Searches a material group tree for a key.

Behavior:

- Walks the binary tree by key without changing it.

Parameters:

- `n`: Root of the tree, may be null.
- `key`: Key to find.

Returns: The node with the key, the node a new key would hang from, or null for an empty tree.

### Geometry_GroupModelInstances

```c
void Geometry_GroupModelInstances(void);
```

Files the queued instances of the current model under one draw group per material.

Behavior:

- When instances are queued, finds or creates a group for each material of the batch resource (keyed by material id and pass) in the opaque or translucent tree and ordered list, appends one draw item per queued instance, and clears the queue count.

Note: At most 120 groups and 500 items exist per batch; materials after the group limit and items after the item limit are silently not drawn.

### Geometry_DrawMaterialGroups

```c
void Geometry_DrawMaterialGroups(void);
```

Emits the display commands for every grouped model instance, opaque first and translucent last.

Behavior:

- For each group whose material accepts, draws its items with their lighting, matrix, vertex segment, texture scale and list. Opaque groups with material flag 0x4000 are then redrawn in an intensity pass before the translucent groups.

Note: Deferring a group rewrites its next link, so the opaque list is consumed and MUST be rebuilt before another draw.

### Geometry_QueueModelById

```c
void Geometry_QueueModelById(s32 modelIndex, void *matrix, void *lights, s32 textures, s32 pass, s32 direct);
```

Queues one variant of a model type, looked up by index, for the batched draw.

Behavior:

- Requests the model index, the variant list and then the model. When the model or pass changes or 32 instances are queued, it groups the queue and locks the new resource into the batch. Appends an unsegmented instance using section 0 as vertices and unlocks its own request.

Parameters:

- `modelIndex`: Key of the model type.
- `matrix`: Model matrix; MUST stay valid until the batch is flushed.
- `lights`: Lighting block; MUST stay valid until the batch is flushed.
- `textures`: Variant number, taken modulo the variant count; not a texture pointer.
- `pass`: Texture frame selector stored for the batch.
- `direct`: Passed to Cache_RequestResource as its direct flag for the model request.

Note: With 256 resources already locked in the batch the instance is dropped.

### Geometry_DrawResourceModel

```c
void Geometry_DrawResourceModel(s32 alpha, s32 resource, void *matrix, s32 segment, void *unusedLighting, s32 textureAddress, s32 unusedMode);
```

Draws a model as a flat black translucent decal with a chosen opacity.

Behavior:

- Returns when fewer than 3000 display commands remain. Marks the resource in use, sets the matrix and vertex segment, sets a primitive-only black combine, decal render mode and geometry mode, and calls every part's list. Invalidates the cached combine and render presets.

Parameters:

- `alpha`: Opacity, low 8 bits used.
- `resource`: Address of the model resource handle.
- `matrix`: Model matrix, or matrix array when segment is set.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `unusedLighting`: Not read.
- `textureAddress`: Segment 2 base, or 0 for the model's section 0.
- `unusedMode`: Not read.

### Geometry_DrawSharedMaterialModel

```c
void Geometry_DrawSharedMaterialModel(void **resource, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

Draws every part of a model with the shared tinted material as currently configured.

Behavior:

- Returns when fewer than 3000 display commands remain or the material is rejected. Sets a fixed render mode and combine preset 2, the matrix, optional lights and vertex segment, marks the resource in use and calls every part's list.

Parameters:

- `resource`: Model resource handle.
- `matrix`: Address of the model matrix or matrix array.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Address of the lighting block, or 0.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

Note: The render mode is set directly, so the cached render preset no longer matches the RDP.

### Geometry_DrawOwnerFilteredPass

```c
void Geometry_DrawOwnerFilteredPass(void **resource, struct Player *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

Draws an extra pass over a player model with the shared override material, as a fill effect.

Behavior:

- Advances the random generator, permanently sets flag 0x20 on g_geometryOverrideMaterial and sets model fill mode 1. With room for 3000 commands and an accepted material it calls each part's list, skipping parts with all 0x38 mode bits unless the owner has flag 0x400.

Parameters:

- `resource`: Model resource handle.
- `owner`: Player that owns the model.
- `matrix`: Model matrix, or matrix array when segment is set.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Lighting block, may be null.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

Note: The fill mode is left set; the caller MUST set the fill color beforehand and reset g_menuModelFillEnabled afterwards.

### Geometry_DrawCharacterEffectParts

```c
void Geometry_DrawCharacterEffectParts(void **resource, struct Player *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

Original bug: The low command-buffer early return leaves model fill mode 3 set for later draws.

Draws the state-dependent parts of a player model washed in the default tint.

Behavior:

- Does nothing for a null matrix. Sets the shared material flags and tint fill mode 3, then, with command room and an accepted material, sets the matrix, lights and vertex segment and draws the parts chosen by shield, bonus, glow or character 18 variant with their own materials. Clears the fill mode at the end.

Parameters:

- `resource`: Model resource handle.
- `owner`: Player that owns the model.
- `matrix`: Model matrix, or matrix array when segment is set.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Lighting block, may be null.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

### Geometry_DrawModelWithSharedMaterial

```c
void Geometry_DrawModelWithSharedMaterial(void **resource, void *matrix, s32 segment, void *lights, void *textures, s32 pass);
```

Draws a whole model with the shared material set to a fixed bronze-like pair of colors.

Behavior:

- Does nothing for a null matrix. Advances the random generator, writes the shared material's colors and flags and the fill alpha, sets fill mode 1, then, with command room and an accepted material, draws every part under it.

Parameters:

- `resource`: Model resource handle.
- `matrix`: Model matrix, or matrix array when segment is set.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Lighting block, may be null.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

Note: The fill mode is left set; the caller MUST reset g_menuModelFillEnabled.

### Geometry_DrawTintedModelParts

```c
void Geometry_DrawTintedModelParts(void **resource, void *ownerPlayer, void *matrix, s32 segment, void *lights, void *textures, s32 pass, u8 r, u8 g, u8 b, u8 a);
```

Original bug: The low command-buffer early return leaves model fill mode 3 set for later draws.

Draws the parts of a model that carry all the 0x38 group bits in a chosen tint.

Behavior:

- Sets fill mode 3, the fill color and the shared material's flags and fog alpha, then, with command room and an accepted material, sets the matrix, segment and lights, and draws the matching parts with their own materials, clearing the fill mode afterwards.

Parameters:

- `resource`: Model resource handle.
- `ownerPlayer`: Not read.
- `matrix`: Model matrix, or matrix array when segment is set.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Lighting block, may be null.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Frame selector; (pass + 1) modulo 18 is used.
- `r`: Tint red, 0 to 255.
- `g`: Tint green, 0 to 255.
- `b`: Tint blue, 0 to 255.
- `a`: Tint alpha, 0 to 255.

### Geometry_ExpandBasicModel

```c
void Geometry_ExpandBasicModel(s32 cacheContext, s32 modelResource);
```

Cache load callback that expands a model with the three basic sections.

Behavior:

- Calls Geometry_ExpandModelCommands with neither extra sections nor end marker.

Parameters:

- `cacheContext`: Passed through; not used.
- `modelResource`: Address of the resource handle to convert.

### Geometry_ExpandModelWithSentinel

```c
void Geometry_ExpandModelWithSentinel(s32 cacheContext, s32 modelResource);
```

Cache load callback that expands a model and appends an end marker section.

Behavior:

- Calls Geometry_ExpandModelCommands with the end marker requested.

Parameters:

- `cacheContext`: Passed through; not used.
- `modelResource`: Address of the resource handle to convert.

### Geometry_ExpandExtendedModel

```c
void Geometry_ExpandExtendedModel(s32 cacheContext, s32 modelResource);
```

Cache load callback that expands a model while keeping its three extra sections.

Behavior:

- Calls Geometry_ExpandModelCommands with the extra sections kept.

Parameters:

- `cacheContext`: Passed through; not used.
- `modelResource`: Address of the resource handle to convert.

### Geometry_AlternateNoOperation

```c
void Geometry_AlternateNoOperation(void);
```

Placeholder for an empty function of the original.

Behavior:

- Returns at once and touches no state.

### Geometry_NoOperation

```c
void Geometry_NoOperation(void);
```

Second placeholder for an empty function of the original.

Behavior:

- Returns at once and touches no state.

### Geometry_InitializeModelRenderState

```c
void Geometry_InitializeModelRenderState(void);
```

Resets the material caches and prepares the shared model scale matrix.

Behavior:

- Invalidates the cached presets and writes a uniform scale of g_geometryInitialScale into g_geometryInitialScaleMatrix in fixed point.

### Geometry_SelectEffectModes

```c
void Geometry_SelectEffectModes(void);
```

Picks the fog-dependent geometry and render modes for the current frame.

Behavior:

- With fog enabled or the view effect on, sets the fog geometry bit and fog render modes; otherwise clears the bit and sets pass-through render modes. Writes the three mode globals only.

### Geometry_InvalidateMaterialKeys

```c
void Geometry_InvalidateMaterialKeys(void);
```

Forgets the cached combine and render presets so the next selection is emitted.

Behavior:

- Sets both cache globals to -1.

### Geometry_SetColorDither

```c
void Geometry_SetColorDither(s32 ditherMode);
```

Selects the color dither mode, forced to noise under the view effect.

Behavior:

- Appends a set-color-dither command.

Parameters:

- `ditherMode`: Dither field value in its command bit position.

### Geometry_BeginModelBatch

```c
void Geometry_BeginModelBatch(void);
```

Starts a new batch of model instances to be grouped by material.

Behavior:

- Clears the batch resource, the queued, group, item and locked-resource counts and both group lists and trees.

### Geometry_FlushModelBatch

```c
void Geometry_FlushModelBatch(void);
```

Draws everything queued in the batch and releases its models.

Behavior:

- Groups the remaining instances, draws all groups, then marks each locked model in use and unlocks it.

Note: The counts are not reset here; Geometry_BeginModelBatch MUST precede the next batch.

### Geometry_DrawModelResource

```c
void Geometry_DrawModelResource(void **resource, void *matrix, s32 segment, void *lights, void *textures, s32 pass);
```

Draws every part of a model with each part's own material.

Behavior:

- Returns when fewer than 3000 display commands remain. Marks the resource in use, sets the matrix and vertex segment, lights from the first part and calls the list of each part whose material accepts.

Parameters:

- `resource`: Model resource handle.
- `matrix`: Model matrix, or matrix array when segment is set.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Lighting block, may be null.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

### Geometry_QueueModelInstance

```c
void Geometry_QueueModelInstance(void **a, void *b, s32 c, void *d, void *e, s32 f);
```

Queues one instance of a loaded model for the batched draw.

Behavior:

- When the model or pass changes or 32 instances are queued, groups the queue and locks the new resource into the batch. Appends the instance with its matrix, lights and vertex base.

Parameters:

- `a`: Model resource handle.
- `b`: Model matrix or matrix array; MUST stay valid until the batch is flushed.
- `c`: Non-zero when b is bound to segment 1.
- `d`: Lighting block, may be null.
- `e`: Segment 2 base, or null for the model's section 0.
- `f`: Texture frame selector stored for the batch.

Note: With 256 resources already locked in the batch the instance is dropped.

### Geometry_DrawBlendParts

```c
void Geometry_DrawBlendParts(void **resource, s32 drawView, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

Draws only the parts of a model that carry all the 0x38 group bits.

Behavior:

- Returns when fewer than 3000 display commands remain. Marks the resource in use, sets the matrix and vertex segment, lights from the first part and calls the list of each matching part whose material accepts.

Parameters:

- `resource`: Model resource handle.
- `drawView`: Not read.
- `matrix`: Address of the model matrix or matrix array.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Address of the lighting block, or 0.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

### Geometry_QueueDirectModel

```c
void Geometry_QueueDirectModel(s32 model, void *matrix, void *lights, s32 textures, s32 pass);
```

Queues a model by index with the direct request flag set.

Behavior:

- Calls Geometry_QueueModelById with direct 1.

Parameters:

- `model`: Key of the model type.
- `matrix`: Model matrix; MUST stay valid until the batch is flushed.
- `lights`: Lighting block.
- `textures`: Variant number.
- `pass`: Texture frame selector.

### Geometry_QueueDeferredModel

```c
void Geometry_QueueDeferredModel(s32 modelIndex, void *matrix, void *lights, s32 textures, s32 pass);
```

Queues a model by index without the direct request flag.

Behavior:

- Calls Geometry_QueueModelById with direct 0.

Parameters:

- `modelIndex`: Key of the model type.
- `matrix`: Model matrix; MUST stay valid until the batch is flushed.
- `lights`: Lighting block.
- `textures`: Variant number.
- `pass`: Texture frame selector.

### Geometry_DrawWithMaterialOverride

```c
void Geometry_DrawWithMaterialOverride(void *shared, s32 mode, void **resource, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

Draws every part of a model with one caller-supplied material.

Behavior:

- Returns when fewer than 3000 display commands remain or the material is rejected. Sets the matrix, an optional render preset and the vertex segment, marks the resource in use, lights from the first part and calls every part's list.

Parameters:

- `shared`: Material applied to all parts.
- `mode`: Render preset for Geometry_SetModePreset, or -1 to keep the material's.
- `resource`: Model resource handle.
- `matrix`: Address of the model matrix or matrix array.
- `segment`: Non-zero binds matrix to segment 1 instead of loading it.
- `lights`: Address of the lighting block, or 0.
- `textures`: Segment 2 base, or null for the model's section 0.
- `pass`: Texture frame selector for Geometry_SetupMaterial.

### Geometry_UnlockMaterialResources

```c
void Geometry_UnlockMaterialResources(void **modelResource);
```

Loads every texture a model's materials use and leaves them unlocked.

Behavior:

- For each material with a texture, requests variation -1 synchronously, which waits for the load, then unlocks that request.

Parameters:

- `modelResource`: Loaded model resource handle.

### Geometry_RefreshMaterialResources

```c
void Geometry_RefreshMaterialResources(void **resource);
```

Marks the textures of a model's materials as recently used.

Behavior:

- Calls Cache_TouchResourceByKey for each material that has a texture.

Parameters:

- `resource`: Loaded model resource handle.

### Geometry_CollectMaterialResources

```c
s32 *Geometry_CollectMaterialResources(void **modelResource, s32 variation, s32 *resourcesOut);
```

Loads and locks the textures of a model and lists their handles.

Behavior:

- Requests the variation of every textured material synchronously and writes each non-null handle to the output array.

Invariants:

- The caller MUST unlock every handle written.

Parameters:

- `modelResource`: Loaded model resource handle.
- `variation`: Texture variation passed to the request.
- `resourcesOut`: Output array; MUST have room for one entry per material.

Returns: One past the last handle written.

### Geometry_SetViewEffect

```c
void Geometry_SetViewEffect(int viewEffect);
```

Switches the monochrome view effect used while drawing.

Behavior:

- Writes g_geometryViewEffect.

Parameters:

- `viewEffect`: Non-zero enables the effect.

### Geometry_GetViewEffect

```c
int Geometry_GetViewEffect(void);
```

Reports whether the monochrome view effect is on.

Behavior:

- Reads g_geometryViewEffect without changing it.

Returns: The stored value, 0 when off.

### Geometry_SetPrimitiveColorOverride

```c
void Geometry_SetPrimitiveColorOverride(unsigned char first, unsigned char second, unsigned char third, unsigned char fourth);
```

Sets the color that replaces the primitive color of untextured materials.

Behavior:

- Writes the override enable flag and three channel globals.

Parameters:

- `first`: Non-zero enables the override.
- `second`: Red.
- `third`: Blue.
- `fourth`: Green.

Note: The last two arguments are ordered blue then green.

### Geometry_SetPrimitiveAlphaOverride

```c
void Geometry_SetPrimitiveAlphaOverride(int enabled, int alpha);
```

Sets the alpha that replaces the primitive alpha of untextured materials.

Behavior:

- Writes the override enable flag and alpha globals, truncated to bytes.

Parameters:

- `enabled`: Non-zero enables the override.
- `alpha`: Alpha, 0 to 255.

### Geometry_LoadRenderMicrocode

```c
void Geometry_LoadRenderMicrocode(void);
```

Switches the frame's display list to the primary graphics microcode.

Behavior:

- Appends a full sync, a microcode load and calls to the two camera view setup lists.

### Geometry_SwitchRenderMicrocode

```c
void Geometry_SwitchRenderMicrocode(void);
```

Switches the frame's display list to the alternate graphics microcode.

Behavior:

- Appends a full sync, a load of the alternate microcode and calls to the two camera view setup lists.

### Geometry_ResetDisplayListState

```c
void Geometry_ResetDisplayListState(int *state);
```

Returns a two-word display list state to its empty value.

Behavior:

- Writes -1 to the first word and 0 to the second.

Parameters:

- `state`: Two consecutive words to initialize.

### Geometry_ClearMaterialGroups

```c
void Geometry_ClearMaterialGroups(void);
```

Empties the opaque and translucent material group lists and trees.

Behavior:

- Sets the four head and root pointers to null; group storage counts are not changed.

### Geometry_FindMaterialNodeOrParent

```c
void *Geometry_FindMaterialNodeOrParent(MaterialTreeNode **root, u32 materialKey);
```

Searches a material tree for a key and reports where a missing key belongs.

Behavior:

- Walks the binary tree by key without changing it.

Parameters:

- `root`: Address of the tree root pointer.
- `materialKey`: Key to find.

Returns: The node with the key, the node a new key would hang from, or null for an empty tree.

### Geometry_InsertMaterialNode

```c
void Geometry_InsertMaterialNode(TreeNode **root, TreeNode **emptyRoot, TreeNode *node, TreeNode *current);
```

Links a new node into a keyed binary tree and its key-ordered list.

Behavior:

- With a parent, attaches node as its left or right child by key and splices it into the list beside the parent, moving the list head when it precedes it. With no parent, node becomes both tree root and list head.

Parameters:

- `root`: Address of the ordered list head.
- `emptyRoot`: Address of the tree root; written only for an empty tree.
- `node`: Node to insert; its key MUST be set and unused in the tree.
- `current`: Parent found by Geometry_FindMaterialNodeOrParent, or null for an empty tree.

### Geometry_ExpandBasicModel

```c
void Geometry_ExpandBasicModel(s32 cacheContext, s32 modelResource);
```

No docblock yet.

### Geometry_ExpandModelWithSentinel

```c
void Geometry_ExpandModelWithSentinel(s32 cacheContext, s32 modelResource);
```

No docblock yet.

### Geometry_ExpandExtendedModel

```c
void Geometry_ExpandExtendedModel(s32 cacheContext, s32 modelResource);
```

No docblock yet.

### Geometry_AlternateNoOperation

```c
void Geometry_AlternateNoOperation(void);
```

No docblock yet.

### Geometry_NoOperation

```c
void Geometry_NoOperation(void);
```

No docblock yet.

### Geometry_InitializeModelRenderState

```c
void Geometry_InitializeModelRenderState(void);
```

No docblock yet.

### Geometry_SelectEffectModes

```c
void Geometry_SelectEffectModes(void);
```

No docblock yet.

### Geometry_InvalidateMaterialKeys

```c
void Geometry_InvalidateMaterialKeys(void);
```

Reset two global indices to minus one.

### Geometry_SetColorDither

```c
void Geometry_SetColorDither(s32 ditherMode);
```

No docblock yet.

### Geometry_BeginModelBatch

```c
void Geometry_BeginModelBatch(void);
```

No docblock yet.

### Geometry_FlushModelBatch

```c
void Geometry_FlushModelBatch(void);
```

No docblock yet.

### Geometry_DrawModelResource

```c
void Geometry_DrawModelResource(void **resource, void *matrix, s32 segment, void *lights, void *textures, s32 pass);
```

No docblock yet.

### Geometry_QueueModelInstance

```c
void Geometry_QueueModelInstance(void **a, void *b, s32 c, void *d, void *e, s32 f);
```

No docblock yet.

### Geometry_DrawBlendParts

```c
void Geometry_DrawBlendParts(void **resource, s32 drawView, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

No docblock yet.

### Geometry_QueueDirectModel

```c
void Geometry_QueueDirectModel(s32 model, void *matrix, void *lights, s32 textures, s32 pass);
```

No docblock yet.

### Geometry_QueueDeferredModel

```c
void Geometry_QueueDeferredModel(s32 modelIndex, void *matrix, void *lights, s32 textures, s32 pass);
```

No docblock yet.

### Geometry_DrawWithMaterialOverride

```c
void Geometry_DrawWithMaterialOverride(void *shared, s32 mode, void **resource, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

No docblock yet.

### Geometry_UnlockMaterialResources

```c
void Geometry_UnlockMaterialResources(void **modelResource);
```

No docblock yet.

### Geometry_RefreshMaterialResources

```c
void Geometry_RefreshMaterialResources(void **resource);
```

No docblock yet.

### Geometry_CollectMaterialResources

```c
s32 *Geometry_CollectMaterialResources(void **modelResource, s32 variation, s32 *resourcesOut);
```

No docblock yet.

### Geometry_SetViewEffect

```c
void Geometry_SetViewEffect(int viewEffect);
```

No docblock yet.

### Geometry_GetViewEffect

```c
int Geometry_GetViewEffect(void);
```

Return the global word at g_geometryViewEffect.

### Geometry_SetPrimitiveColorOverride

```c
void Geometry_SetPrimitiveColorOverride(unsigned char first, unsigned char second, unsigned char third, unsigned char fourth);
```

Store four bytes in the global color-like value.

### Geometry_SetPrimitiveAlphaOverride

```c
void Geometry_SetPrimitiveAlphaOverride(int enabled, int alpha);
```

No docblock yet.

### Geometry_LoadRenderMicrocode

```c
void Geometry_LoadRenderMicrocode(void);
```

No docblock yet.

### Geometry_SwitchRenderMicrocode

```c
void Geometry_SwitchRenderMicrocode(void);
```

No docblock yet.

### Geometry_ResetDisplayListState

```c
void Geometry_ResetDisplayListState(int *state);
```

Initialize the two-word state to minus one and zero.

### Geometry_ClearMaterialGroups

```c
void Geometry_ClearMaterialGroups(void);
```

Clear four related global state words.

### Geometry_FindMaterialNodeOrParent

```c
void *Geometry_FindMaterialNodeOrParent(MaterialTreeNode **root, u32 materialKey);
```

No docblock yet.

### Geometry_InsertMaterialNode

```c
void Geometry_InsertMaterialNode(TreeNode **root, TreeNode **emptyRoot, TreeNode *node, TreeNode *current);
```

Insert a node adjacent to the supplied node in an intrusive ordered tree.

---

## Related

- Uses: [effectcontribution](../../Include/Common/effectcontribution.md), [geometry_blend_and_instance_views](../../Include/Common/geometry_blend_and_instance_views.md), [packedmeshmaterial](../../Include/Common/packedmeshmaterial.md), [rendercounters](../../Include/Common/rendercounters.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [self](../../Include/Common/self.md), [shared_gameslot](../../Include/Common/shared_gameslot.md), [Include/Engine/cache](../../Include/Engine/cache.md), [geometry_layouts](../../Include/Engine/geometry_layouts.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [contact_effect](../../Include/System/contact_effect.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [types](../../Include/types.md), [events](events.md), [Source/Engine/session](session.md), [textload](textload.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [particle](particle.md)
- Related Blobs: none
