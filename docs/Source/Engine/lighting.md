<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gregion.md) | [Up](../../Home.md) | [Next](link.md)

# lighting

Source: `Include/Engine/lighting.h`, `Source/Engine/lighting.c`

## Data

### struct SceneLightVolume

```c
struct SceneLightVolume
```

Light volume of a scene.

Behavior:

- Holds the falloff and base value, the light direction and axis, the world to volume and volume to world matrices, the world bounds, the flags, the shape, the animation mode and the animation seed.

### struct LightVolumeList

```c
struct LightVolumeList
```

Light volumes of a world sector.

Behavior:

- Holds the byte stride of one volume, the number of volumes and the first volume. It is section 2 of the sector's model pack.

### struct LightVolumeRecord

```c
struct LightVolumeRecord
```

Light volume as the level resource stores it.

Behavior:

- Holds the translation, rotation, scale, falloff, value and direction as fixed-point words, with the shape, flags and animation mode bytes. The record is 76 bytes long.

### struct ActorEndFragment

```c
struct ActorEndFragment
```

End-state word that closes an actor dispatch table.

Behavior:

- Holds the end state word of the table, as used in the US rev 1 build.

### struct Bounds

```c
struct Bounds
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

Converts a stored fixed-point light volume record into a runtime light volume.

Behavior:

- Builds the volume-to-world matrix and its inverse from scale, rotation and translation, computes world bounds from the eight unit-cube corners, and copies the falloff, base value, colour and flags. A shape 1 volume takes its axis from the stored tilt and gets no rotation. flagB9 is set when no rotation component exceeds 0.01.

Parameters:

- `self`: Runtime light volume to fill.
- `src`: Stored light volume record.

Note: Settings flag 0x4000 zeroes the light colour, held in the direction field.

### Lighting_EvaluateLocalVolume

```c
s32 Lighting_EvaluateLocalVolume(SceneLightVolume *lightVolume, CVector3 localPosition, CVector3 *vectorComponents, f32 *intensity);
```

Measures how strongly a light volume lights a point given in the volume's local space.

Behavior:

- Fails outside the local cube. Shape 0 is a sphere, shape 2 a cone along +x and shape 1 a box measured by its largest absolute axis. The intensity is the remaining distance over the falloff band, at most 1. The direction is the volume axis for shape 1 and the normalized local position otherwise.

Parameters:

- `lightVolume`: Volume that gives the shape, falloff and axis.
- `localPosition`: Point in the volume's local space.
- `vectorComponents`: Receives the light direction, or a default direction on failure.
- `intensity`: Receives the intensity, or 0 on failure.

Returns: 1 when the point is inside the lit shape, otherwise 0.

### Lighting_EvaluateLightVolume

```c
s32 Lighting_EvaluateLightVolume(SceneLightVolume *lightVolume, CVector3 worldPoint, CVector3 surfaceNormal, f32 *lightTransform, CVector3 *lightContribution, f32 *contributionWeight);
```

Computes the light that one volume adds to a surface point.

Behavior:

- Moves the point and normal into local space, using only the diagonal and translation entries for an unrotated volume, and evaluates the volume there. The weight is the intensity times the base value plus its complement times the facing term, floored at 0 and negated for a subtractive volume. The colour scaled by the weight is the contribution.

Parameters:

- `lightVolume`: Light volume.
- `worldPoint`: Surface point in world space.
- `surfaceNormal`: Surface normal in world space.
- `lightTransform`: World-to-local matrix of the volume.
- `lightContribution`: Receives the volume colour scaled by the weight; not written on failure.
- `contributionWeight`: Receives the weight when not null; not written on failure.

Returns: 1 when the point is inside the volume, otherwise 0.

### Lighting_AccumulateVertexLighting

```c
void Lighting_AccumulateVertexLighting(SceneLightVolume **lights, s32 lightCount, Vertices38 *mesh, FixedPointMatrix *matrices, CVector3 *output, s32 multiple);
```

Original bug: Output entries advance only for vertices that are lit, but Lighting_ApplyVertexColors reads one entry per vertex, so a skipped vertex shifts the light of all later ones.

Pointer hazard: Mode 2 casts world coordinates, which may be negative, straight to u32; the result of that cast differs between CPUs.

Adds the light of a set of volumes to each lit vertex of a model and tags animated vertices.

Behavior:

- Skips vertices flagged 0x80. Each other vertex is taken to world space and sums every volume whose bounds hold it into the next output entry. Under an animated volume it rewrites the pulse phase bits (by seed for mode 1, by position for mode 2) and the level bits from the weight, clearing both below 0.1.

Parameters:

- `lights`: Volumes that reach the model.
- `lightCount`: Number of volumes.
- `mesh`: Model vertices; their flag bits are modified.
- `matrices`: Model matrices.
- `output`: Light accumulators, added to.
- `multiple`: Nonzero to pick each vertex matrix by the high byte of its flags.

### Lighting_AccumulateDirectionalLighting

```c
void Lighting_AccumulateDirectionalLighting(Vertices38 *data, FixedPointMatrix *matrices, CVector3 *output, s32 skin);
```

Original bug: Output entries advance only for lit vertices, while Lighting_ApplyVertexColors reads one entry per vertex, so a skipped vertex shifts the light of all later ones.

Adds the first scene light source as a grey directional light to each lit vertex of a model.

Behavior:

- Skips vertices flagged 0x80. For each other one the transformed normal dotted with the normalized light direction, floored at 0, plus an ambient 0.2196 is scaled by 255 and added to all three channels of the next output entry.

Parameters:

- `data`: Model vertices.
- `matrices`: Model matrices.
- `output`: Light accumulators, added to.
- `skin`: Nonzero to pick each vertex matrix by the high byte of its flags.

### Lighting_QueryWorldLightVolumes

```c
s32 Lighting_QueryWorldLightVolumes(Bounds *box, void **out, s32 *outCount);
```

Collects the world sector light volumes that touch a box.

Behavior:

- Selects the sectors whose x and z extent overlaps the box, then gathers the volumes of their pack section 2 whose bounds intersect it, at most 64. Across several sectors it drops duplicates whose summed transform matrix words match.

Parameters:

- `box`: Query bounds in world space.
- `out`: Receives the volume pointers; MUST hold 64.
- `outCount`: Receives the number collected.

Returns: 1 when any collected volume is animated, otherwise 0.

### Lighting_QueryLightVolumes

```c
s32 Lighting_QueryLightVolumes(Bounds *bounds, void *table, void **out, s32 *countOut, u8 *wanted);
```

Collects the light volumes that touch a box for one instance.

Behavior:

- With no table it returns the world query. Otherwise it takes the volumes of pack section 2 that intersect the box, at most 64. A filtered volume (byte 0xBD set) is taken only when the instance's first byte is 1 or its prop index, found by Statinst_FindPlacedPropIndex, is in the volume's section 3 id list.

Parameters:

- `bounds`: Query bounds in world space.
- `table`: Pack holding the volumes and id lists, or null for the world volumes.
- `out`: Receives the volume pointers; MUST hold 64.
- `countOut`: Receives the number collected.
- `wanted`: Instance the id filter is matched against; its first byte is read when a filtered volume intersects.

Returns: 1 when any collected volume is animated, otherwise 0.

Note: Listed ids of 2000, 4000 or 6000 and above have that base subtracted before comparison. The id list is indexed by the countdown value, which runs opposite to the volume order.

### clampIntensity

```c
static inline f32 clampIntensity(f32 c);
```

Clamps one accumulated light channel to the range 5 to 255.

Behavior:

- Pure computation.

Parameters:

- `c`: Channel intensity.

Returns: The clamped intensity.

### Lighting_ApplyVertexColors

```c
void Lighting_ApplyVertexColors(ColorMesh *mesh, VertexColor *colors);
```

Writes accumulated lighting into the vertex colours of a mesh.

Behavior:

- Clamps each channel to 5 through 255, blends it toward 255 by lightingGamma over 255 (at most 1) and stores it on every vertex not flagged 0x80. With settings flag 0x4000 it instead zeroes the red, green and blue of every vertex.

Parameters:

- `mesh`: Mesh whose vertex colours are written.
- `colors`: One accumulated light entry per vertex.

### clampLitColor

```c
static inline void clampLitColor(u8 *dest, LitVertex *vertex);
```

Stores a vertex colour with each channel clamped to 30 through 225.

Behavior:

- Writes three bytes; the fourth byte of the destination slot is left untouched.

Parameters:

- `dest`: Receives red, green and blue.
- `vertex`: Lit vertex to read.

### Lighting_BuildLitModel

```c
s32 Lighting_BuildLitModel(s32 modelResource, void *lightResource, Bounds *bounds, FixedPointMatrix *matrices, s32 skinned, u8 *wanted);
```

Pointer hazard: The vertex count is not checked against the size of g_vertexLightAccumulation.

Builds a newly allocated, lit copy of a model's vertex data.

Behavior:

- Copies pack section 0 into a cache allocation, adding a colour trailer section when an animated volume touches the bounds. It sums the model's packed RGB offsets with volume or directional light into g_vertexLightAccumulation, applies that to the copy's colours and fills the trailer with them clamped to 30 through 225.

Parameters:

- `modelResource`: Model pack address.
- `lightResource`: Pack of light volumes and id lists, or 0 for the world volumes.
- `bounds`: World bounds of the instance, used to find volumes.
- `matrices`: Model matrices.
- `skinned`: Nonzero to pick each vertex matrix by its flags.
- `wanted`: Instance matched by the volume id filter.

Returns: The cache allocation as an integer, or 0 when allocation fails.

Note: Directional light is used when g_vertexLightingMode is 0, or when no volume was collected and no world sector has any.

---

## Related

- Uses: [vertex_light_and_actor_views](../../Include/Actors/vertex_light_and_actor_views.md), [approachlocation](../../Include/Common/approachlocation.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector](../../Include/Common/vector.md), [rest_source_records](../../Include/Data/rest_source_records.md), [lighting_layouts](../../Include/Engine/lighting_layouts.md), [gregion](gregion.md), [Source/Engine/session](session.md)
- Used By: [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [frontend_symbols](../../Include/frontend_symbols.md)
- Related Blobs: none
