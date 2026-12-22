<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gregion.md) | [Up](../../Home.md) | [Next](link.md)

# lighting

Source: `Include/Engine/lighting.h`, `Source/Engine/lighting.c`

## Data

### struct SceneLightVolume

```c
struct SceneLightVolume
```

No docblock yet.

### struct LightVolumeList

```c
struct LightVolumeList
```

No docblock yet.

### struct LightVolumeRecord

```c
struct LightVolumeRecord
```

No docblock yet.

### struct ActorEndFragment

```c
struct ActorEndFragment
```

No docblock yet.

### struct Bounds

```c
struct Bounds
```

No docblock yet.

### struct HitBox

```c
struct HitBox
```

No docblock yet.

### struct HitBoxTable

```c
struct HitBoxTable
```

No docblock yet.

### struct IdList

```c
struct IdList
```

No docblock yet.

### struct ColorVertex

```c
struct ColorVertex
```

No docblock yet.

### struct ColorMesh

```c
struct ColorMesh
```

No docblock yet.

### struct VertexColor

```c
struct VertexColor
```

No docblock yet.

### struct LitVertex

```c
struct LitVertex
```

No docblock yet.

### struct LitColorTable

```c
struct LitColorTable
```

No docblock yet.

## Functions

### Lighting_DecodeBoxTransform

```c
void Lighting_DecodeBoxTransform(SceneLightVolume *self, LightVolumeRecord *src);
```

No docblock yet.

### Lighting_EvaluateLocalVolume

```c
s32 Lighting_EvaluateLocalVolume(SceneLightVolume *lightVolume, CVector3 localPosition, CVector3 *vectorComponents, f32 *intensity);
```

No docblock yet.

### Lighting_EvaluateLightVolume

```c
s32 Lighting_EvaluateLightVolume(SceneLightVolume *lightVolume, CVector3 worldPoint, CVector3 surfaceNormal, f32 *lightTransform, CVector3 *lightContribution, f32 *contributionWeight);
```

No docblock yet.

### Lighting_AccumulateVertexLighting

```c
void Lighting_AccumulateVertexLighting(SceneLightVolume **lights, s32 lightCount, Vertices38 *mesh, FixedPointMatrix *matrices, CVector3 *output, s32 multiple);
```

No docblock yet.

### Lighting_AccumulateDirectionalLighting

```c
void Lighting_AccumulateDirectionalLighting(Vertices38 *data, FixedPointMatrix *matrices, CVector3 *output, s32 skin);
```

No docblock yet.

### Lighting_QueryWorldLightVolumes

```c
s32 Lighting_QueryWorldLightVolumes(Bounds *box, void **out, s32 *outCount);
```

No docblock yet.

### Lighting_QueryLightVolumes

```c
s32 Lighting_QueryLightVolumes(Bounds *bounds, void *table, void **out, s32 *countOut, u8 *wanted);
```

No docblock yet.

### clampIntensity

```c
static inline f32 clampIntensity(f32 c);
```

No docblock yet.

### Lighting_ApplyVertexColors

```c
void Lighting_ApplyVertexColors(ColorMesh *mesh, VertexColor *colors);
```

No docblock yet.

### clampLitColor

```c
static inline void clampLitColor(u8 *dest, LitVertex *vertex);
```

No docblock yet.

### Lighting_BuildLitModel

```c
s32 Lighting_BuildLitModel(s32 modelResource, void *lightResource, Bounds *bounds, FixedPointMatrix *matrices, s32 skinned, u8 *wanted);
```

No docblock yet.

---

## Related

- Uses: [vertex_light_and_actor_views](../../Include/Actors/vertex_light_and_actor_views.md), [approachlocation](../../Include/Common/approachlocation.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector](../../Include/Common/vector.md), [rest_source_records](../../Include/Data/rest_source_records.md), [gregion](gregion.md), [Source/Engine/session](session.md)
- Used By: [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [frontend_symbols](../../Include/frontend_symbols.md)
- Related Blobs: none
