<!-- cakeunbake:generated, do not edit by hand -->

[Prev](plane.md) | [Up](../../../Home.md) | [Next](unicol.md)

# polycol

Source: `Include/Engine/Unicol/polycol.h`, `Source/Engine/Unicol/polycol.c`

## Data

None.

## Functions

### Clip_AxisOutside

```c
static inline u32 Clip_AxisOutside(f32 *value, f32 *limit, s32 shift);
```

Computes the two clip bits of one axis: bit shift when value is above limit and bit shift plus 1 when value is below minus limit.

Parameters:

- `value`: Coordinate to test.
- `limit`: Positive clip limit.
- `shift`: Bit position of the first clip bit.

Returns: The clip bits, shifted into place.

### Clip_BeyondPositive

```c
static inline u32 Clip_BeyondPositive(f32 *value, f32 *limit);
```

Tests whether a non-negative value is beyond the limit.

Parameters:

- `value`: Coordinate to test.
- `limit`: Positive clip limit.

Returns: 1 when the value is non-negative and beyond the limit, else 0.

### Clip_BeyondNegative

```c
static inline u32 Clip_BeyondNegative(f32 *value, f32 *limit);
```

Tests whether a negative value is beyond minus the limit.

Parameters:

- `value`: Coordinate to test.
- `limit`: Positive clip limit.

Returns: 1 when the value is negative and beyond minus the limit, else 0.

### CPolyCollision_TraceBoxFaces

```c
s32 CPolyCollision_TraceBoxFaces(void *ray, void *unusedPlatform, void *corners, s32 *quad);
```

No docblock yet.

### CPolyCollision_TraceCylinderFaces

```c
s32 CPolyCollision_TraceCylinderFaces(void *ray, void *platform, void *corners, s32 *contactPolygon);
```

No docblock yet.

### CPolyCollision_TraceWorldElements

```c
void CPolyCollision_TraceWorldElements(Ray180 *ray);
```

No docblock yet.

### PolyCol_TraceMeshDisplayList

```c
void PolyCol_TraceMeshDisplayList(ContextB0 *context, void *resource);
```

No docblock yet.

### PolyCol_TraceMeshTriangle

```c
void PolyCol_TraceMeshTriangle(ContextB0 *mesh,CollisionVertex **points);
```

No docblock yet.

### CPolyCollision_SwapHits

```c
void CPolyCollision_SwapHits(Hit8 *leftHit, Hit8 *rightHit);
```

Swap two pairs of words.

### CPolyCollision_CompareHitFractions

```c
s32 CPolyCollision_CompareHitFractions(Hit8 *a, Hit8 *b);
```

No docblock yet.

### CPolyCollision_TraceElementMesh

```c
void CPolyCollision_TraceElementMesh(void *contextAddress);
```

No docblock yet.

### CPolyCollision_TraceCeilingTriangle

```c
void CPolyCollision_TraceCeilingTriangle(ActorB0 *actor);
```

No docblock yet.

---

## Related

- Uses: [collision_ray](../../../Include/Anim/collision_ray.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [types](../../../Include/types.md), [plane](plane.md), [Source/Engine/session](../session.md)
- Used By: [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [particle](../particle.md)
- Related Blobs: none
