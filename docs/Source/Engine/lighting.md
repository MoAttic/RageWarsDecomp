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

Decodes a stored light volume record into a runtime light volume.

Behavior:

- The fixed-point translation, rotation and scale become the transform matrix and its inverse, and the eight transformed unit-cube corners give the world bounds. A shape 1 volume derives its axis from the stored tilt instead of a rotation. The direction is zeroed when settings flag 0x4000 is set.

Parameters:

- `self`: Runtime light volume to fill.
- `src`: Stored light volume record.

### Lighting_EvaluateLocalVolume

```c
s32 Lighting_EvaluateLocalVolume(SceneLightVolume *lightVolume, CVector3 localPosition, CVector3 *vectorComponents, f32 *intensity);
```

Measures how strongly a light volume lights a point in its local space.

Behavior:

- Fails when the point lies outside the local cube. Shape 0 measures a sphere, shape 2 a cone along +x, and shape 1 a box by its largest absolute axis. The result is the share of the falloff band left, 1 inside the core, and the direction is the volume axis for shape 1 and the normalized local position otherwise.

Parameters:

- `lightVolume`: Light volume that holds the shape and falloff.
- `localPosition`: Point in the volume's local space.
- `vectorComponents`: Receives the light direction, or a default direction on failure.
- `intensity`: Receives the intensity, 0 on failure.

Returns: 1 when the point is lit, otherwise 0.

### Lighting_EvaluateLightVolume

```c
s32 Lighting_EvaluateLightVolume(SceneLightVolume *lightVolume, CVector3 worldPoint, CVector3 surfaceNormal, f32 *lightTransform, CVector3 *lightContribution, f32 *contributionWeight);
```

Computes the light a volume adds to a surface point.

Behavior:

- Moves the point and its normal into the volume's local space, using only the scale and translation entries of the transform when the volume has no rotation. It evaluates the local volume, then weights the intensity by the volume's base value plus the facing term of the normal. Negative volumes subtract light. The weight is optionally reported and the volume direction scaled by it is the contribution.

Parameters:

- `lightVolume`: Light volume.
- `worldPoint`: Surface point in world space.
- `surfaceNormal`: Surface normal.
- `lightTransform`: World to local transform of the volume.
- `lightContribution`: Receives the light direction scaled by the weight.
- `contributionWeight`: Receives the weight when not null.

Returns: 1 when the point is lit, otherwise 0.

### Lighting_AccumulateVertexLighting

```c
void Lighting_AccumulateVertexLighting(SceneLightVolume **lights, s32 lightCount, Vertices38 *mesh, FixedPointMatrix *matrices, CVector3 *output, s32 multiple);
```

Adds the light of every light volume to the vertices of a model.

Behavior:

- Skips vertices flagged 0x80. Each other vertex goes to world space and sums the contribution of every light volume whose bounds hold it. An animated light also sets the vertex pulse bits: mode 1 from the light seed, mode 2 from the position, with a brightness level taken from the weight and the pulse cleared below 0.1. The sum is added to the output entry.

Parameters:

- `lights`: Light volumes that reach the model.
- `lightCount`: Number of light volumes.
- `mesh`: Model vertices.
- `matrices`: Model matrices.
- `output`: Accumulated light per vertex, added to.
- `multiple`: Nonzero picks the matrix per vertex from its flags.

### Lighting_AccumulateDirectionalLighting

```c
void Lighting_AccumulateDirectionalLighting(Vertices38 *data, FixedPointMatrix *matrices, CVector3 *output, s32 skin);
```

Adds the scene's directional light to the vertices of a model.

Behavior:

- Normalizes the first scene light source. Each vertex not flagged 0x80 gets its transformed normal dotted with it, floored at 0 and offset by 0.2196, scaled by 255 and added to all three output channels.

Parameters:

- `data`: Model vertices.
- `matrices`: Model matrices.
- `output`: Accumulated light per vertex, added to.
- `skin`: Nonzero picks the matrix per vertex from its flags.

### Lighting_QueryWorldLightVolumes

```c
s32 Lighting_QueryWorldLightVolumes(Bounds *box, void **out, s32 *outCount);
```

Collects the light volumes of the world that touch a box.

Behavior:

- Takes the world sectors whose x and z extent overlaps the box. The hit boxes in pack section 2 of those sectors whose bounds intersect the box are accepted, at most 64, and duplicates across sectors are dropped by their summed signature words.

Parameters:

- `box`: Query bounds.
- `out`: Receives the accepted hit boxes.
- `outCount`: Receives the number accepted.

Returns: 1 when any accepted box has flagBA set, otherwise 0.

### Lighting_QueryLightVolumes

```c
s32 Lighting_QueryLightVolumes(Bounds *bounds, void *table, void **out, s32 *countOut, u8 *wanted);
```

Collects the light volumes of a pack table that touch a box.

Behavior:

- Keeps the hit boxes of pack section 2 whose bounds intersect the box and that carry no id filter, are paired with wanted, or list the key that Statinst_FindPlacedPropIndex finds inside the id list stored for their index in section 3. At most 64 are kept. With no table it defers to Lighting_QueryWorldLightVolumes.

Parameters:

- `bounds`: Query bounds.
- `table`: Pack table of light volumes, or null for the world volumes.
- `out`: Receives the accepted hit boxes.
- `countOut`: Receives the number accepted.
- `wanted`: Placed prop the id filter is matched against.

Returns: 1 when any accepted box has flagBA set, otherwise 0.

### clampIntensity

```c
static inline f32 clampIntensity(f32 c);
```

Clamps a light intensity to the range from 5 to 255.

Parameters:

- `c`: Intensity.

Returns: The clamped intensity.

### Lighting_ApplyVertexColors

```c
void Lighting_ApplyVertexColors(ColorMesh *mesh, VertexColor *colors);
```

Writes accumulated lighting into the vertex colors of a mesh.

Behavior:

- Each channel is clamped to 5 through 255, blended toward white by the brightness setting (brightness over 255, at most 1) and stored clamped to a byte, except on vertices flagged 0x80. With settings flag 0x4000 the colors are masked to black instead.

Parameters:

- `mesh`: Mesh whose vertex colors are written.
- `colors`: Accumulated light per vertex.

### clampLitColor

```c
static inline void clampLitColor(u8 *dest, LitVertex *vertex);
```

Clamps a vertex color to the range from 30 to 225 per channel and stores it as bytes.

Parameters:

- `dest`: Receives red, green and blue.
- `vertex`: Lit vertex.

### Lighting_BuildLitModel

```c
s32 Lighting_BuildLitModel(s32 modelResource, void *lightResource, Bounds *bounds, FixedPointMatrix *matrices, s32 skinned, u8 *wanted);
```

Builds a lit copy of a model.

Behavior:

- Clears the per-vertex light accumulators and copies pack section 0 of the model into a new allocation, with a color trailer section when the bounds query found light volumes that need it. It adds the model's packed RGB lighting, then directional or volume lighting, applies the result to the vertex colors and, for the trailer, stores each vertex color clamped to 30 through 225.

Parameters:

- `modelResource`: Model pack.
- `lightResource`: Pack table of light volumes, or 0 for the world volumes.
- `bounds`: Model bounds used to find the light volumes.
- `matrices`: Model matrices.
- `skinned`: Nonzero picks the matrix per vertex.
- `wanted`: Placed prop used by the light volume id filter.

Returns: The allocation handle, or 0 when allocation fails.

---

## Related

- Uses: [vertex_light_and_actor_views](../../Include/Actors/vertex_light_and_actor_views.md), [approachlocation](../../Include/Common/approachlocation.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector](../../Include/Common/vector.md), [rest_source_records](../../Include/Data/rest_source_records.md), [lighting_layouts](../../Include/Engine/lighting_layouts.md), [gregion](gregion.md), [Source/Engine/session](session.md)
- Used By: [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [frontend_symbols](../../Include/frontend_symbols.md)
- Related Blobs: none
