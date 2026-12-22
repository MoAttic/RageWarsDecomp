<!-- cakeunbake:generated, do not edit by hand -->

[Prev](instcol.md) | [Up](../../../Home.md) | [Next](polycol.md)

# plane

Source: `Include/Engine/Unicol/plane.h`, `Source/Engine/Unicol/plane.c`

## Data

### struct Measured

```c
struct Measured
```

No docblock yet.

## Functions

### CCollision_CopyProbePosition

```c
s32 CCollision_CopyProbePosition(struct LevelActor *unusedActor, CVector3 t, s32 room, s32 unusedRadius, CVector3 *outputPoint);
```

No docblock yet.

### CCollision_CopyPositionAndGetModelFlags

```c
s32 CCollision_CopyPositionAndGetModelFlags(void *modelStorage, s32 unusedFlags, CVector3 t, s32 unusedRoom, s32 unusedRadius, void *outputStorage);
```

No docblock yet.

### Plane_TestPointNearPolygon

```c
s32 Plane_TestPointNearPolygon(Polygon *polygon, CVector3 *point, f32 radius);
```

No docblock yet.

### CPlane_GetHeightAt

```c
static inline f32 CPlane_GetHeightAt(Plane *plane, f32 x, f32 z);
```

No docblock yet.

### CPlane_GetSlopeAngle

```c
f32 CPlane_GetSlopeAngle(Plane *plane, f32 x0, f32 z0, f32 x1, f32 z1);
```

No docblock yet.

### CPlane_ResetContact

```c
void CPlane_ResetContact(void *contactStorage);
```

No docblock yet.

### quad_normal

```c
static inline void quad_normal(struct Quad *quad);
```

No docblock yet.

### CPlane_BuildTriangleNormal

```c
void CPlane_BuildTriangleNormal(void *query);
```

No docblock yet.

### Plane_BuildBoxFace0

```c
void Plane_BuildBoxFace0(struct Quad *quad, CVector3 *points);
```

No docblock yet.

### Plane_BuildBoxFace1

```c
void Plane_BuildBoxFace1(struct Quad *quad, CVector3 *points);
```

No docblock yet.

### Plane_BuildBoxFace2

```c
void Plane_BuildBoxFace2(struct Quad *quad, CVector3 *points);
```

No docblock yet.

### Plane_BuildBoxFace3

```c
void Plane_BuildBoxFace3(struct Quad *quad, CVector3 *points);
```

No docblock yet.

### Plane_BuildBoxFace4

```c
void Plane_BuildBoxFace4(struct Quad *quad, CVector3 *points);
```

No docblock yet.

### Plane_BuildBoxFace5

```c
void Plane_BuildBoxFace5(struct Quad *quad, CVector3 *points);
```

No docblock yet.

### CPlane_IsPointBehind

```c
s32 CPlane_IsPointBehind(void *plane, CVector3 *testPoint);
```

No docblock yet.

### CCollision_IntersectFrontPlaneFraction

```c
s32 CCollision_IntersectFrontPlaneFraction(void *poly, void *start, void *segmentEnd, f32 *outputFraction);
```

No docblock yet.

### CCollision_IntersectFrontPlanePoint

```c
s32 CCollision_IntersectFrontPlanePoint(void *contactPlane, void *segmentStart, void *segmentEnd, void *outputPoint);
```

No docblock yet.

### CCollision_IsPointInsidePolygon

```c
s32 CCollision_IsPointInsidePolygon(Polygon *poly, void *testPoint);
```

No docblock yet.

### CCollision_IsPointInsideDisk

```c
s32 CCollision_IsPointInsideDisk(void *poly, void *point, f32 radius, void *testPoint);
```

No docblock yet.

### CCollision_IsPointInsideFootprint

```c
s32 CCollision_IsPointInsideFootprint(Footprint *fp, CVector3 *p);
```

No docblock yet.

### CCollision_GetSurfaceHeight

```c
f32 CCollision_GetSurfaceHeight(void *query, f32 x, f32 z);
```

No docblock yet.

### CCollision_GetContactYaw

```c
f32 CCollision_GetContactYaw(f32 *contactRecord);
```

No docblock yet.

### CCollision_DistanceToSegment

```c
f32 CCollision_DistanceToSegment(CVector3 *a, CVector3 *b, CVector3 *p);
```

No docblock yet.

---

## Related

- Uses: [collision_ray](../../../Include/Anim/collision_ray.md), [measured_storage](../../../Include/Common/measured_storage.md), [output](../../../Include/Common/output.md), [vector](../../../Include/Common/vector.md), [types](../../../Include/types.md)
- Used By: [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [PLTFMCOL](PLTFMCOL.md), [polycol](polycol.md), [unicol](unicol.md)
- Related Blobs: none
