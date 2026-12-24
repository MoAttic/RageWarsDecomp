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

Decodes the visibility grid of a region.

Behavior:

- Stores the grid origin and walks the streams of the source pack. It reads the stream bounds and, for the stream that holds the position, fills the 17 by 17 cell table from the bit reader, giving each undecoded cell its bit position.

Parameters:

- `grid`: Grid to fill.
- `originX`: Origin x.
- `originZ`: Origin z.
- `source`: Pack of visibility streams.
- `position`: Position inside the region.

### offset

```c
static inline int offset(int v);
```

Shifts a centered grid coordinate so that the grid starts at zero.

Parameters:

- `v`: Centered coordinate.

Returns: The table coordinate.

### make_plane

```c
static inline void make_plane(PlaneEquation *plane, CVector3 *from, CVector3 *through, CVector3 *to, CVector3 *point);
```

Builds a clipping plane from two edges and a point on it.

Parameters:

- `plane`: Plane to fill.
- `from`: Start of the first edge.
- `through`: End of the first edge and start of the second.
- `to`: End of the second edge.
- `point`: Point the plane passes through.

### Visdata_AnyPointInsidePlane

```c
static inline s32 Visdata_AnyPointInsidePlane(CVector3 *points, s32 count, f32 *plane);
```

Tests whether any point lies on the inner side of a plane.

Parameters:

- `points`: Points to test.
- `count`: Number of points.
- `plane`: Normal and distance of the plane.

Returns: 1 when a point is inside, otherwise 0.

### Visdata_GetVisibilityCellState

```c
s32 Visdata_GetVisibilityCellState(ResourceBitGrid *resourceGrid, s32 cellX, s32 cellY);
```

Returns the visibility state of a grid cell.

Behavior:

- Returns 0 for a cell 9 or more cells from the origin. Otherwise it reads the cell, returning 1 for -2, 0 for -3, 3 for -1 and the stored state for others.

Parameters:

- `resourceGrid`: Grid.
- `cellX`: Cell x.
- `cellY`: Cell y.

Returns: The cell state.

### Visdata_TestVisibilityGridBit

```c
int Visdata_TestVisibilityGridBit(ResourceBitGrid *grid, int x, int y, int z);
```

Tests one visibility bit of a grid cell.

Behavior:

- Returns 0 outside the grid. A cell of -2 is fully visible and -3 fully hidden. Otherwise it reads the bit at the given index from the cell's bit stream.

Parameters:

- `grid`: Grid.
- `x`: Cell x.
- `y`: Cell y.
- `z`: Bit index.

Returns: 1 when visible, otherwise 0.

### Visdata_SelectVisibilityCell

```c
void Visdata_SelectVisibilityCell(ResourceBitGrid *resourceGrid, s32 x, s32 y);
```

Selects a grid cell for bit reading.

Behavior:

- Does nothing outside the grid. Otherwise it stores the cell state, 1 or 0 for the uniform cells and 3 or 2 for a bit stream cell, whose first nine bits are read as the cell value.

Parameters:

- `resourceGrid`: Grid.
- `x`: Cell x.
- `y`: Cell y.

### Visdata_ReadNextVisibilityBit

```c
s32 Visdata_ReadNextVisibilityBit(ResourceBitGrid *resourceGrid);
```

Reads the next visibility bit of the selected cell.

Behavior:

- For a bit stream cell it reads one bit. For a uniform cell it returns whether the cell is visible.

Parameters:

- `resourceGrid`: Grid.

Returns: 1 or 0.

### Visdata_BuildFrustumPlanes

```c
void Visdata_BuildFrustumPlanes(PlaneEquation *planes, CVector3 *eye, CVector3 *c0, CVector3 *c1, CVector3 *c2, CVector3 *c3);
```

Builds the six frustum planes.

Behavior:

- Builds the near plane from three corners, four side planes through the eye and the corners, and the far plane as the near plane reversed through the eye.

Parameters:

- `planes`: Output planes.
- `eye`: Eye position.
- `c0`: First corner.
- `c1`: Second corner.
- `c2`: Third corner.
- `c3`: Fourth corner.

### Visdata_BuildPlaneFromPoints

```c
void Visdata_BuildPlaneFromPoints(PlaneEquation *planeEquation, void *rightVector, void *middleVector, void *leftVector);
```

Builds a plane from three points.

Behavior:

- Crosses the two edges, normalizes the normal and sets the distance from the first point.

Parameters:

- `planeEquation`: Output plane.
- `rightVector`: First point.
- `middleVector`: Second point.
- `leftVector`: Third point.

### Visdata_GetPlaneSegmentFraction

```c
f32 Visdata_GetPlaneSegmentFraction(f32 *plane, f32 *segmentStart, f32 *segmentEnd);
```

Returns where a segment crosses a plane.

Behavior:

- Returns the parallel default when both ends have the same distance. Otherwise it returns the fraction of the segment at which the plane is reached.

Parameters:

- `plane`: Plane as normal and distance.
- `segmentStart`: Segment start.
- `segmentEnd`: Segment end.

Returns: The fraction.

### Visdata_EvaluatePlaneAtPoint

```c
f32 Visdata_EvaluatePlaneAtPoint(f32 *a, f32 *b);
```

Returns the signed distance of a point to a plane.

Behavior:

- Returns the dot product of the normal and the point minus the plane distance.

Parameters:

- `a`: Plane.
- `b`: Point.

Returns: The signed distance.

### Visdata_ContainsPoint

```c
s32 Visdata_ContainsPoint(f32 (*planes)[4], f32 *point);
```

Tests whether a point is inside the six planes.

Behavior:

- Returns 0 when the point is beyond any plane.

Parameters:

- `planes`: Six planes.
- `point`: Point.

Returns: 1 or 0.

### Visdata_TestPointsAgainstFrustum

```c
s32 Visdata_TestPointsAgainstFrustum(CQuatern *planes, s32 n, CVector3 *points);
```

Tests whether any point is inside each of the six planes.

Behavior:

- For each plane at least one point must be inside, otherwise it returns 0.

Parameters:

- `planes`: Six planes.
- `n`: Number of points.
- `points`: Points.

Returns: 1 or 0.

### Visdata_TestPointsAgainstFivePlanes

```c
s32 Visdata_TestPointsAgainstFivePlanes(Frustum *frustum, s32 count, CVector3 *points);
```

Tests points against the frustum without its far plane.

Behavior:

- For each plane except plane 2 at least one point must be inside, otherwise it returns 0.

Parameters:

- `frustum`: Frustum.
- `count`: Number of points.
- `points`: Points.

Returns: 1 or 0.

### Visdata_TestBoxAgainstFrustum

```c
s32 Visdata_TestBoxAgainstFrustum(f32 (*planes)[4], f32 *boxBounds);
```

Tests whether a box touches the frustum.

Behavior:

- For each of the six planes it takes the box corner nearest to the inside and returns 0 when that corner is outside.

Parameters:

- `planes`: Six planes.
- `boxBounds`: Box minimum and maximum.

Returns: 1 or 0.

### Visdata_TestBoxAgainstPlane

```c
s32 Visdata_TestBoxAgainstPlane(f32 *plane, f32 *boxBounds);
```

Tests whether a box has a point on the inside of a plane.

Behavior:

- Takes the box corner nearest to the inside and returns whether it is inside.

Parameters:

- `plane`: Plane.
- `boxBounds`: Box minimum and maximum.

Returns: 1 or 0.

---

## Related

- Uses: [approachlocation](../../Include/Common/approachlocation.md), [rangenode](../../Include/Render/rangenode.md), [Source/Engine/session](session.md), [visdata](visdata.md)
- Used By: none
- Related Blobs: none
