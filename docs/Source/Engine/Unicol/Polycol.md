<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Pltfmcol) | [Up](Home) | [Next](Unicol)

# Polycol

Source: `Include/Engine/Unicol/polycol.h`, `Source/Engine/Unicol/polycol.c`

## Data

None.

## Functions

### Clip_AxisOutside

```c
static inline u32 Clip_AxisOutside(f32 *value, f32 *limit, s32 shift);
```

No docblock yet.

### Clip_BeyondPositive

```c
static inline u32 Clip_BeyondPositive(f32 *value, f32 *limit);
```

No docblock yet.

### Clip_BeyondNegative

```c
static inline u32 Clip_BeyondNegative(f32 *value, f32 *limit);
```

No docblock yet.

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

- Uses: [CollisionRay](CollisionRay), [Plane](Plane), [PolycolTracegeometry](PolycolTracegeometry), [RuntimeDeclarations](RuntimeDeclarations), [Types](Types)
- Used By: [Particle](Particle), [PolycolTracegeometry](PolycolTracegeometry)
- Related Blobs: none
