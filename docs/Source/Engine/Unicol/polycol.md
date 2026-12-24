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

Traces a moving ray against the faces of a box that face its movement.

Behavior:

- Tests the bottom face when the ray moves up, the four side faces when it moves horizontally and the top face when it moves down. Each face is built into quad with its polygon type set (2, 3 or 9) and tested with the segment test, which records a nearer hit on the ray.

Parameters:

- `ray`: Ray record; its movement vector selects the faces.
- `unusedPlatform`: Not read.
- `corners`: Eight box corner points, the first four on top.
- `quad`: Scratch polygon that each tested face is written into.

Returns: Nonzero when any tested face was hit.

### CPolyCollision_TraceCylinderFaces

```c
s32 CPolyCollision_TraceCylinderFaces(void *ray, void *platform, void *corners, s32 *contactPolygon);
```

Traces a moving ray against the side and end disks of an upright cylinder.

Behavior:

- The cylinder is centred on the platform position, with the definition's radius plus the ray's secondary radius. It tests the side when the ray moves horizontally, the bottom disk when it moves up and the top disk when it moves down, recording nearer hits on the ray.

Parameters:

- `ray`: Ray record; its movement vector selects the surfaces.
- `platform`: Level actor that supplies the cylinder position and definition radius.
- `corners`: Corner points; corners 0 and 4 give the top and bottom heights.
- `contactPolygon`: Scratch polygon given type 3, 2 or 9 for the surface tested.

Returns: Nonzero when any tested surface was hit.

### CPolyCollision_TraceWorldElements

```c
void CPolyCollision_TraceWorldElements(Ray180 *ray);
```

Traces a ray against the meshes of the world collision elements along its path, nearest first.

Behavior:

- Filters the entries of g_worldCollisionElementTable by ground-plane rectangle, then their elements without flag 0x10 by bounding box, all grown by the ray radius. It records up to 128 hits, sorts them by fraction and traces each mesh while its fraction is below the ray's nearest hit, which the traces update.

Parameters:

- `ray`: Ray with its bounds, radius, spacing, length and nearest hit set.

Note: With a nonzero spacing the context sweeps at least two offsets, one per spacing along the ray length; otherwise one.
Note: Candidate elements beyond the first 128 are dropped without a report.

### PolyCol_TraceMeshDisplayList

```c
void PolyCol_TraceMeshDisplayList(ContextB0 *context, void *resource);
```

Pointer hazard: Vertex slots come from the command words and index a 32-entry stack array without a check.

Traces the triangles of one mesh display list against the context's ray.

Behavior:

- Reads the mesh flags from section 0 into the context and runs the commands of section 1 until ENDDL. VTX transforms vertices into trace space and computes clip bits; TRI1 and TRI2 trace each triangle not outside one common clip plane, and trace it again with reversed winding when flag 4 is set or the context kind is 1, 7 or 8.

Parameters:

- `context`: Trace context with the ray, transform, vertex base and kind set.
- `resource`: Display list pack holding the flags and command sections.

### PolyCol_TraceMeshTriangle

```c
void PolyCol_TraceMeshTriangle(ContextB0 *mesh,CollisionVertex **points);
```

Classifies one front-facing mesh triangle and tests the context's ray against it.

Behavior:

- Returns for a triangle wound away in trace space, else builds its world polygon. Kinds 1, 7 and 8 need surface flag 8 without 0x80000 and are tested as type 6 and, raised by the ray height unless vertical, type 5 polygons. Other kinds become wall, ground or ceiling polygons by their normal and are tested as a segment, or swept at each context offset when the ray has a radius.

Parameters:

- `mesh`: Trace context with the ray, element, kind, flags and sweep steps.
- `points`: Three transformed vertices, in winding order.

Note: In a swept test, ground is tried only at the first (lowest) offset and ceilings only at the last; walls are tried at every offset. With a single offset, ceilings are skipped.

### CPolyCollision_SwapHits

```c
void CPolyCollision_SwapHits(Hit8 *leftHit, Hit8 *rightHit);
```

Swaps two collision hit records.

Behavior:

- Exchanges the whole contents of the two records in memory.

Parameters:

- `leftHit`: First record.
- `rightHit`: Second record.

### CPolyCollision_CompareHitFractions

```c
s32 CPolyCollision_CompareHitFractions(Hit8 *a, Hit8 *b);
```

Orders two collision hits by their fraction along the ray.

Behavior:

- Reads both fractions and writes nothing.

Parameters:

- `a`: First hit.
- `b`: Second hit.

Returns: -1 when a's fraction is below b's, otherwise 1, including when they are equal.

### CPolyCollision_TraceElementMesh

```c
void CPolyCollision_TraceElementMesh(void *contextAddress);
```

Traces every display list of the current collision element's mesh.

Behavior:

- Does nothing when the element has no mesh resource. Otherwise it writes the combined element and view transform and the vertex base (section 0) into the context, then traces each display list in section 2.

Parameters:

- `contextAddress`: Trace context with the element, ray, view matrix and kind set.

### CPolyCollision_TraceCeilingTriangle

```c
void CPolyCollision_TraceCeilingTriangle(ActorB0 *actor);
```

Tests an actor's ray against its current triangle at the triangle's ceiling heights, as a type 5 surface.

Behavior:

- Requires triangle data with a model record, and surface flag 8 without 0x100000. It builds the triangle from the three ceiling heights raised by the actor height and, when the normal points up by more than 0.1, runs the segment test, which records a nearer hit.

Parameters:

- `actor`: Moving actor record with its triangle data, surface flags and height.

---

## Related

- Uses: [Include/Ai/player_layouts](../../../Include/Ai/player_layouts.md), [collision_ray](../../../Include/Anim/collision_ray.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [particle](../particle.md)
- Related Blobs: none
