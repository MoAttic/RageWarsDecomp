<!-- cakeunbake:generated, do not edit by hand -->

[Prev](visdata.md) | [Up](../../Home.md) | [Next](volume.md)

# visdata_decoderegiongrid

Source: `Source/Engine/visdata_decoderegiongrid.c`

## Data

None.

## Functions

### Visdata_DecodeRegionGrid

```c
void Visdata_DecodeRegionGrid(ResourceBitGrid *grid, s32 originX, s32 originZ, Pack *source, CVector3 *position);
```

No docblock yet.

### offset

```c
static inline int offset(int v);
```

No docblock yet.

### make_plane

```c
static inline void make_plane(PlaneEquation *plane, CVector3 *from, CVector3 *through, CVector3 *to, CVector3 *point);
```

No docblock yet.

### Visdata_AnyPointInsidePlane

```c
static inline s32 Visdata_AnyPointInsidePlane(CVector3 *points, s32 count, f32 *plane);
```

No docblock yet.

### Visdata_GetVisibilityCellState

```c
s32 Visdata_GetVisibilityCellState(ResourceBitGrid *resourceGrid, s32 cellX, s32 cellY);
```

No docblock yet.

### Visdata_TestVisibilityGridBit

```c
int Visdata_TestVisibilityGridBit(ResourceBitGrid *grid, int x, int y, int z);
```

No docblock yet.

### Visdata_SelectVisibilityCell

```c
void Visdata_SelectVisibilityCell(ResourceBitGrid *resourceGrid, s32 x, s32 y);
```

No docblock yet.

### Visdata_ReadNextVisibilityBit

```c
s32 Visdata_ReadNextVisibilityBit(ResourceBitGrid *resourceGrid);
```

No docblock yet.

### Visdata_BuildFrustumPlanes

```c
void Visdata_BuildFrustumPlanes(PlaneEquation *planes, CVector3 *eye, CVector3 *c0, CVector3 *c1, CVector3 *c2, CVector3 *c3);
```

No docblock yet.

### Visdata_BuildPlaneFromPoints

```c
void Visdata_BuildPlaneFromPoints(PlaneEquation *planeEquation, void *rightVector, void *middleVector, void *leftVector);
```

No docblock yet.

### Visdata_GetPlaneSegmentFraction

```c
f32 Visdata_GetPlaneSegmentFraction(f32 *plane, f32 *segmentStart, f32 *segmentEnd);
```

No docblock yet.

### Visdata_EvaluatePlaneAtPoint

```c
f32 Visdata_EvaluatePlaneAtPoint(f32 *a, f32 *b);
```

No docblock yet.

### Visdata_ContainsPoint

```c
s32 Visdata_ContainsPoint(f32 (*planes)[4], f32 *point);
```

No docblock yet.

### Visdata_TestPointsAgainstFrustum

```c
s32 Visdata_TestPointsAgainstFrustum(CQuatern *planes, s32 n, CVector3 *points);
```

No docblock yet.

### Visdata_TestPointsAgainstFivePlanes

```c
s32 Visdata_TestPointsAgainstFivePlanes(Frustum *frustum, s32 count, CVector3 *points);
```

No docblock yet.

### Visdata_TestBoxAgainstFrustum

```c
s32 Visdata_TestBoxAgainstFrustum(f32 (*planes)[4], f32 *boxBounds);
```

No docblock yet.

### Visdata_TestBoxAgainstPlane

```c
s32 Visdata_TestBoxAgainstPlane(f32 *plane, f32 *boxBounds);
```

No docblock yet.

---

## Related

- Uses: [approachlocation](../../Include/Common/approachlocation.md), [rangenode](../../Include/Render/rangenode.md), [Source/Engine/session](session.md), [visdata](visdata.md)
- Used By: none
- Related Blobs: none
