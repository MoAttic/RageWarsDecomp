<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gdynlight.md) | [Up](../../Home.md) | [Next](ghot.md)

# geometry

Source: `Include/Engine/geometry.h`, `Source/Engine/geometry.c`

## Data

### struct TreeNode

```c
struct TreeNode
```

No docblock yet.

### struct ModelMaterial

```c
struct ModelMaterial
```

No docblock yet.

## Functions

### Geometry_SetCombineMode

```c
void Geometry_SetCombineMode(u32 mode);
```

No docblock yet.

### Geometry_SetModePreset

```c
s32 Geometry_SetModePreset(s32 tailEnum);
```

No docblock yet.

### Geometry_DrawIntensityMask

```c
void Geometry_DrawIntensityMask(void *matrix, s32 pass, u32 alpha);
```

No docblock yet.

### Geometry_SetupMaterial

```c
s32 Geometry_SetupMaterial(struct Shared_GfxMaterial *mat, s32 pass);
```

No docblock yet.

### Geometry_SetupIntensityPass

```c
void Geometry_SetupIntensityPass(void);
```

No docblock yet.

### Geometry_ExpandModelCommands

```c
void Geometry_ExpandModelCommands(s32 cacheContext, struct CacheResourceNode **res, s32 extra, s32 sentinel);
```

No docblock yet.

### Geometry_ApplyMaterialLighting

```c
s32 Geometry_ApplyMaterialLighting(void *model, void *lights, ModelMaterial *material);
```

No docblock yet.

### Geometry_DrawActorModelParts

```c
void Geometry_DrawActorModelParts(void **resource, struct Player *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

No docblock yet.

### Geometry_DrawVisibleOwnerParts

```c
void Geometry_DrawVisibleOwnerParts(void **resource, struct Owner104 *owner, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

No docblock yet.

### find_node

```c
static inline NodeGeometryGroupModelInstances *find_node(NodeGeometryGroupModelInstances *n, u32 key);
```

No docblock yet.

### Geometry_GroupModelInstances

```c
void Geometry_GroupModelInstances(void);
```

No docblock yet.

### Geometry_DrawMaterialGroups

```c
void Geometry_DrawMaterialGroups(void);
```

No docblock yet.

### Geometry_QueueModelById

```c
void Geometry_QueueModelById(s32 modelIndex, void *matrix, void *lights, s32 textures, s32 pass, s32 direct);
```

No docblock yet.

### Geometry_DrawResourceModel

```c
void Geometry_DrawResourceModel(s32 alpha, s32 resource, void *matrix, s32 segment, void *unusedLighting, s32 textureAddress, s32 unusedMode);
```

No docblock yet.

### Geometry_DrawSharedMaterialModel

```c
void Geometry_DrawSharedMaterialModel(void **resource, s32 matrix, s32 segment, s32 lights, void *textures, s32 pass);
```

No docblock yet.

### Geometry_DrawOwnerFilteredPass

```c
void Geometry_DrawOwnerFilteredPass(void **resource, PlayerDamageFlagsView *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

No docblock yet.

### Geometry_DrawCharacterEffectParts

```c
void Geometry_DrawCharacterEffectParts(void **resource, struct Player *owner, void *matrix, s32 segment, Shared_ParticleLighting *lights, void *textures, s32 pass);
```

No docblock yet.

### Geometry_DrawModelWithSharedMaterial

```c
void Geometry_DrawModelWithSharedMaterial(void **resource, void *matrix, s32 segment, void *lights, void *textures, s32 pass);
```

No docblock yet.

### Geometry_DrawTintedModelParts

```c
void Geometry_DrawTintedModelParts(void **resource, void *ownerPlayer, void *matrix, s32 segment, void *lights, void *textures, s32 pass, u8 r, u8 g, u8 b, u8 a);
```

No docblock yet.

---

## Related

- Uses: [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [effectcontribution](../../Include/Common/effectcontribution.md), [geometry_blend_and_instance_views](../../Include/Common/geometry_blend_and_instance_views.md), [packedmeshmaterial](../../Include/Common/packedmeshmaterial.md), [rendercounters](../../Include/Common/rendercounters.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [self](../../Include/Common/self.md), [shared_gameslot](../../Include/Common/shared_gameslot.md), [Include/Engine/cache](../../Include/Engine/cache.md), [geometry_layouts](../../Include/Engine/geometry_layouts.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [contact_effect](../../Include/System/contact_effect.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [types](../../Include/types.md), [events](events.md), [Source/Engine/session](session.md), [textload](textload.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [particle](particle.md)
- Related Blobs: none
