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

Traces a moving ray against the faces of a box.

Behavior:

- Tests the top face when the ray moves up, the four side faces when it moves horizontally and the bottom face when it moves down, and returns whether any was hit.

Parameters:

- `ray`: Ray.
- `unusedPlatform`: Unused.
- `corners`: Box corners.
- `quad`: Quad that receives the face.

Returns: Nonzero when a face was hit.

### CPolyCollision_TraceCylinderFaces

```c
s32 CPolyCollision_TraceCylinderFaces(void *ray, void *platform, void *corners, s32 *contactPolygon);
```

Traces a moving ray against a cylinder.

Behavior:

- Tests the side of the cylinder when the ray moves horizontally and the top or bottom disk when it moves vertically, and returns whether any was hit.

Parameters:

- `ray`: Ray.
- `platform`: Platform that holds the cylinder.
- `corners`: Cylinder bounds.
- `contactPolygon`: Polygon that receives the contact.

Returns: Nonzero when it was hit.

### CPolyCollision_TraceWorldElements

```c
void CPolyCollision_TraceWorldElements(Ray180 *ray);
```

Traces a ray against the world's collision elements.

Behavior:

- Walks the elements and, for each that the ray can touch, sets up the trace context with the element's kind and traces its mesh.

Parameters:

- `ray`: Ray.

### PolyCol_TraceMeshDisplayList

```c
void PolyCol_TraceMeshDisplayList(ContextB0 *context, void *resource);
```

Traces a ray against the triangles of a mesh display list.

Behavior:

- Reads the mesh flags and walks the display list commands. It loads the vertices and traces each triangle command with PolyCol_TraceMeshTriangle until the end command.

Parameters:

- `context`: Trace context.
- `resource`: Mesh display list.

### PolyCol_TraceMeshTriangle

```c
void PolyCol_TraceMeshTriangle(ContextB0 *mesh,CollisionVertex **points);
```

Traces a ray against one mesh triangle.

Behavior:

- Builds the triangle polygon and its normal, rejects it by the bounds and the facing, and tests the segment or the offset sweep against it at each step of the context.

Parameters:

- `mesh`: Trace context.
- `points`: Three vertices.

### CPolyCollision_SwapHits

```c
void CPolyCollision_SwapHits(Hit8 *leftHit, Hit8 *rightHit);
```

Swap two pairs of words.

Behavior:

- Exchanges the contents of the two records.

Parameters:

- `leftHit`: First hit.
- `rightHit`: Second hit.

### CPolyCollision_CompareHitFractions

```c
s32 CPolyCollision_CompareHitFractions(Hit8 *a, Hit8 *b);
```

Compares two hits by their fraction.

Behavior:

- Returns -1 when the first fraction is below the second and 1 otherwise.

Parameters:

- `a`: First hit.
- `b`: Second hit.

Returns: -1 or 1.

### CPolyCollision_TraceElementMesh

```c
void CPolyCollision_TraceElementMesh(void *contextAddress);
```

Traces a ray against the mesh of a collision element.

Behavior:

- Does nothing without a mesh. Otherwise it combines the element transform with the context's, loads the vertices and traces each display list of the mesh.

Parameters:

- `contextAddress`: Trace context.

### CPolyCollision_TraceCeilingTriangle

```c
void CPolyCollision_TraceCeilingTriangle(ActorB0 *actor);
```

Traces a ray against the ceiling triangle of an actor.

Behavior:

- Needs the actor's model record and flag 8 without 0x100000. It builds a polygon from the triangle's three vertices and tests the segment against it.

Parameters:

- `actor`: Moving actor.

---

## Related

- Uses: [collision_ray](../../../Include/Anim/collision_ray.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [types](../../../Include/types.md), [plane](plane.md), [Source/Engine/session](../session.md)
- Used By: [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [particle](../particle.md)
- Related Blobs: none
