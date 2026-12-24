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

Selects the color combiner mode.

Behavior:

- Does nothing when the mode is already set. Otherwise it stores it and emits the combine command that the mode number selects.

Parameters:

- `mode`: Combiner mode, 0 to 41.

### Geometry_SetModePreset

```c
s32 Geometry_SetModePreset(s32 tailEnum);
```

Selects the render mode preset.

Behavior:

- Returns 0 when the preset is already set. Otherwise it stores it and emits the render mode and the related state commands of the preset, 0 to 30.

Parameters:

- `tailEnum`: Preset number.

Returns: 0 when nothing changed.

### Geometry_DrawIntensityMask

```c
void Geometry_DrawIntensityMask(void *matrix, s32 pass, u32 alpha);
```

Draws an intensity mask model.

Behavior:

- Loads the intensity texture, sets the tile, sets the primitive color with the alpha and loads the matrix. It calls the default or the alternate material display list by the pass and resets the cached modes and the texture cache.

Parameters:

- `matrix`: Model matrix.
- `pass`: Nonzero for the alternate list.
- `alpha`: Alpha of the mask.

### Geometry_SetupMaterial

```c
s32 Geometry_SetupMaterial(struct Shared_GfxMaterial *mat, s32 pass);
```

Sets the graphics state for a material.

Behavior:

- Selects the combiner and render mode, textures, colors, fog and geometry mode from the material's flags and the view effect. It returns 0 when the material should not be drawn in this pass.

Parameters:

- `mat`: Material.
- `pass`: Draw pass.

Returns: Nonzero when the mesh should be drawn.

### Geometry_SetupIntensityPass

```c
void Geometry_SetupIntensityPass(void);
```

Sets the graphics state for the intensity pass.

Behavior:

- Resets the texture cache, loads the intensity texture, sets the tiles, the texture state, the geometry mode and render preset 29.

### Geometry_ExpandModelCommands

```c
void Geometry_ExpandModelCommands(s32 cacheContext, struct CacheResourceNode **res, s32 extra, s32 sentinel);
```

Expands a model resource's display commands.

Behavior:

- Builds a new resource block from the model sections, rewriting its display lists with the segment and texture references resolved and appending the sentinel entry. It then replaces the resource block.

Parameters:

- `cacheContext`: Unused context word.
- `res`: Resource handle.
- `extra`: Extra size.
- `sentinel`: Sentinel value.

### Geometry_ApplyMaterialLighting

```c
s32 Geometry_ApplyMaterialLighting(void *model, void *lights, ModelMaterial *material);
```

Applies the lighting of a material.

Behavior:

- For a view effect material with flag 0x8000 it builds a light direction toward the first player and sets a light and an ambient light. Otherwise it loads the given lights into the light slots.

Parameters:

- `model`: Model matrix.
- `lights`: Light block, may be null.
- `material`: Material.

Returns: Nonzero when it set the lights.

### Geometry_DrawActorModelParts

```c
void Geometry_DrawActorModelParts(void **resource, struct Player *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

Draws the parts of an actor model.

Behavior:

- Returns when fewer than 3000 display commands remain. Otherwise it walks the model's parts, skips the ones hidden by the owner's state and sets the material of each shown part before its display list.

Parameters:

- `resource`: Model resource.
- `owner`: Player that owns the model.
- `matrix`: Model matrix.
- `segment`: Nonzero to use the matrix as a segment.
- `lights`: Lighting block.
- `textures`: Texture pointer.
- `pass`: Draw pass.

### Geometry_DrawVisibleOwnerParts

```c
void Geometry_DrawVisibleOwnerParts(void **resource, struct Owner104 *owner, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

Draws the parts of a model that the owner makes visible.

Behavior:

- Returns when fewer than 3000 display commands remain. Otherwise it marks the resource in use and draws each part whose visibility bit the owner allows.

Parameters:

- `resource`: Model resource.
- `owner`: Owner record.
- `matrix`: Model matrix.
- `segment`: Nonzero to use the matrix as a segment.
- `lights`: Lighting block.
- `textures`: Texture pointer.
- `pass`: Draw pass.

### find_node

```c
static inline NodeGeometryGroupModelInstances *find_node(NodeGeometryGroupModelInstances *n, u32 key);
```

Searches a key tree.

Parameters:

- `n`: Root of the tree.
- `key`: Key to find.

Returns: The node with the key, or the node a new key would hang from.

### Geometry_GroupModelInstances

```c
void Geometry_GroupModelInstances(void);
```

Groups the queued model instances by material.

Behavior:

- When instances are queued, it looks each up in the model's material list and links it into the group of its material, building the group list for the draw. It then clears the queue count.

### Geometry_DrawMaterialGroups

```c
void Geometry_DrawMaterialGroups(void);
```

Draws the grouped model instances.

Behavior:

- For each group with meshes, it sets up the group's material and then emits for each mesh the lighting, the matrix or segment, the vertex segment, the texture scale and the display list.

### Geometry_QueueModelById

```c
void Geometry_QueueModelById(s32 modelIndex, void *matrix, void *lights, s32 textures, s32 pass, s32 direct);
```

Queues a model instance by its model index.

Behavior:

- Requests the model's index and variant list, picks the variant, and queues an instance with the matrix, lights, textures and pass, or draws it directly when the direct flag is set.

Parameters:

- `modelIndex`: Model index.
- `matrix`: Model matrix.
- `lights`: Lighting block.
- `textures`: Texture value.
- `pass`: Draw pass.
- `direct`: Nonzero to draw at once.

### Geometry_DrawResourceModel

```c
void Geometry_DrawResourceModel(s32 alpha, s32 resource, void *matrix, s32 segment, void *unusedLighting, s32 textureAddress, s32 unusedMode);
```

Draws a model resource with an opacity layer.

Behavior:

- Returns when fewer than 3000 display commands remain. Otherwise it sets the opacity from the alpha, loads the matrix and draws each part of the model's table. It resets the cached modes.

Parameters:

- `alpha`: Opacity value.
- `resource`: Model resource.
- `matrix`: Model matrix.
- `segment`: Nonzero to use the matrix as a segment.
- `unusedLighting`: Unused.
- `textureAddress`: Texture address.
- `unusedMode`: Unused.

### Geometry_DrawSharedMaterialModel

```c
void Geometry_DrawSharedMaterialModel(void **resource, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

Draws a model with the shared tinted material.

Behavior:

- Returns when fewer than 3000 display commands remain or the shared material is not drawn. It sets the render and combine modes and draws each part's display list.

Parameters:

- `resource`: Model resource.
- `matrix`: Model matrix.
- `segment`: Nonzero to use the matrix as a segment.
- `lights`: Lighting block.
- `textures`: Texture pointer.
- `pass`: Draw pass.

### Geometry_DrawOwnerFilteredPass

```c
void Geometry_DrawOwnerFilteredPass(void **resource, struct Player *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

Draws a model while filtering by the owner's damage flags.

Behavior:

- Sets flag 0x20 on the shared override material, advances the random number and draws the parts that the owner's damage flags allow.

Parameters:

- `resource`: Model resource.
- `owner`: Owner with the damage flags.
- `matrix`: Model matrix.
- `segment`: Nonzero to use the matrix as a segment.
- `lights`: Lighting block.
- `textures`: Texture pointer.
- `pass`: Draw pass.

### Geometry_DrawCharacterEffectParts

```c
void Geometry_DrawCharacterEffectParts(void **resource, struct Player *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

Draws the parts of a character model with its effects.

Behavior:

- Returns without a matrix. Otherwise it draws each part, hiding or showing parts and applying the glow and bonus effects by the owner's state, and clears the model fill.

Parameters:

- `resource`: Model resource.
- `owner`: Player that owns the model.
- `matrix`: Model matrix.
- `segment`: Nonzero to use the matrix as a segment.
- `lights`: Lighting block.
- `textures`: Texture pointer.
- `pass`: Draw pass.

### Geometry_DrawModelWithSharedMaterial

```c
void Geometry_DrawModelWithSharedMaterial(void **resource, void *matrix, s32 segment, void *lights, void *textures, s32 pass);
```

Draws a model with the shared tinted material.

Behavior:

- Returns without a matrix. Otherwise it advances the random number, sets the shared material's flags and draws each part with it.

Parameters:

- `resource`: Model resource.
- `matrix`: Model matrix.
- `segment`: Nonzero to use the matrix as a segment.
- `lights`: Lighting block.
- `textures`: Texture pointer.
- `pass`: Draw pass.

### Geometry_DrawTintedModelParts

```c
void Geometry_DrawTintedModelParts(void **resource, void *ownerPlayer, void *matrix, s32 segment, void *lights, void *textures, s32 pass, u8 r, u8 g, u8 b, u8 a);
```

Draws a model's parts with a tint color.

Behavior:

- Sets the shared material with the red, green, blue and alpha tint, with fog off and the fill mode on, and draws each part of the model, choosing the render state by the part's flags and the pass.

Parameters:

- `resource`: Model resource.
- `ownerPlayer`: Player that owns the model.
- `matrix`: Model matrix.
- `segment`: Nonzero to use the matrix as a segment.
- `lights`: Lighting block.
- `textures`: Texture pointer.
- `pass`: Draw pass.
- `r`: Red.
- `g`: Green.
- `b`: Blue.
- `a`: Alpha.

---

## Related

- Uses: [effectcontribution](../../Include/Common/effectcontribution.md), [geometry_blend_and_instance_views](../../Include/Common/geometry_blend_and_instance_views.md), [packedmeshmaterial](../../Include/Common/packedmeshmaterial.md), [rendercounters](../../Include/Common/rendercounters.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [self](../../Include/Common/self.md), [shared_gameslot](../../Include/Common/shared_gameslot.md), [Include/Engine/cache](../../Include/Engine/cache.md), [geometry_layouts](../../Include/Engine/geometry_layouts.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [contact_effect](../../Include/System/contact_effect.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [types](../../Include/types.md), [events](events.md), [Source/Engine/session](session.md), [textload](textload.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [particle](particle.md)
- Related Blobs: none
