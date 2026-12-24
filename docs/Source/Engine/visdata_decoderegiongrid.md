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

Pointer hazard: The grid's bit reader points into source, which MUST stay loaded while the grid is read.
Pointer hazard: Cell bit offsets are stored in 16 signed bits, so an offset above 32767 reads back negative.

Decodes the 17 by 17 visibility grid of the region around a position.

Behavior:

- Stores the grid origin, points the grid's bit reader at the first stream from 1 whose bounds strictly contain the position, or at stream 0, and decodes a 2-bit code per cell. Code 0 stores -3 (hidden), code 1 stores -2 (visible) and code 2 stores the bit offset of the cell's data, skipping each by its 9-bit length.

Parameters:

- `grid`: Grid to fill.
- `originX`: Region cell index along world x of the grid centre.
- `originZ`: Region cell index along world z of the grid centre.
- `source`: Pack of visibility streams; streams past 0 start with six 32-bit float bounds.
- `position`: World position tested against the stream bounds.

Note: A code of 3 is stored as 3, which the readers treat as a data offset rather than as the -1 they also test for.

### offset

```c
static inline int offset(int v);
```

Adds 9 to a coordinate.

Behavior:

- Returns the sum and has no side effects.

Parameters:

- `v`: Value to shift.

Returns: v plus 9.

### make_plane

```c
static inline void make_plane(PlaneEquation *plane, CVector3 *from, CVector3 *through, CVector3 *to, CVector3 *point);
```

Builds a clipping plane from two chained edges and a point on the plane.

Behavior:

- Sets the normal to the normalized cross product of the second edge and the first, and the distance to the normal's dot product with the point.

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

Behavior:

- Stops at the first point whose dot product with the normal does not exceed the plane distance. It writes nothing.

Parameters:

- `points`: Points to test.
- `count`: Number of points.
- `plane`: Normal x, y, z and distance of the plane.

Returns: 1 when a point is inside, otherwise 0.

### Visdata_GetVisibilityCellState

```c
s32 Visdata_GetVisibilityCellState(ResourceBitGrid *resourceGrid, s32 cellX, s32 cellY);
```

Returns the visibility state of a grid cell.

Behavior:

- Reads the cell without moving the bit reader.

Parameters:

- `resourceGrid`: Decoded grid.
- `cellX`: Region cell index along world x.
- `cellY`: Region cell index along world z.

Returns: 0 when the cell is hidden (-3) or 9 or more cells from the origin on an axis, 1 when visible (-2), 3 for a cell of -1, otherwise 2.

### Visdata_TestVisibilityGridBit

```c
int Visdata_TestVisibilityGridBit(ResourceBitGrid *grid, int x, int y, int z);
```

Tests one visibility bit of a grid cell.

Behavior:

- Answers from the cell value for uniform cells. For a data cell it moves the grid's bit reader past the 9-bit length to the wanted bit and reads it.

Parameters:

- `grid`: Decoded grid.
- `x`: Region cell index along world x.
- `y`: Region cell index along world z.
- `z`: Bit index within the cell's data, the sector index in the scene draw. It is not checked against the cell's length.

Returns: 1 when visible, 0 when hidden or the cell is 9 or more cells from the origin on an axis.

### Visdata_SelectVisibilityCell

```c
void Visdata_SelectVisibilityCell(ResourceBitGrid *resourceGrid, s32 x, s32 y);
```

Selects a grid cell for sequential bit reading.

Behavior:

- Does nothing 9 or more cells from the origin on an axis. Otherwise it stores cellState as 1 (visible), 0 (hidden), 3 (a cell of -1) or 2 (data). For data it moves the bit reader to the cell and reads its 9-bit length into cellValue.

Parameters:

- `resourceGrid`: Decoded grid.
- `x`: Region cell index along world x.
- `y`: Region cell index along world z.

Note: Outside the grid the previous selection stays in effect.

### Visdata_ReadNextVisibilityBit

```c
s32 Visdata_ReadNextVisibilityBit(ResourceBitGrid *resourceGrid);
```

Reads the next visibility bit of the selected cell.

Behavior:

- For a data cell it reads one bit and advances the reader. For any other state it reads nothing.

Parameters:

- `resourceGrid`: Grid with a selected cell.

Returns: For data the next bit, otherwise 1 when the state is 1 and 0 when not. The result is 0 or 1.

### Visdata_BuildFrustumPlanes

```c
void Visdata_BuildFrustumPlanes(PlaneEquation *planes, CVector3 *eye, CVector3 *c0, CVector3 *c1, CVector3 *c2, CVector3 *c3);
```

Builds the six planes of a view frustum from its eye and far corners.

Behavior:

- Plane 2 is the far plane through c0, c1 and c3. Planes 0, 1, 3 and 4 are the sides through the eye. Plane 5 is the near plane, with the normal of plane 2 reversed, through the eye. Points inside have normal dot point not above the distance.

Parameters:

- `planes`: Six output planes.
- `eye`: Eye position.
- `c0`: Far corner; the camera passes the one at view +x, +y.
- `c1`: Far corner at view -x, +y.
- `c2`: Far corner at view +x, -y.
- `c3`: Far corner at view -x, -y.

### Visdata_BuildPlaneFromPoints

```c
void Visdata_BuildPlaneFromPoints(PlaneEquation *planeEquation, void *rightVector, void *middleVector, void *leftVector);
```

Builds a plane from three points.

Behavior:

- Sets the normal to the normalized cross product of the middle-to-left and right-to-middle edges, and the distance to the normal's dot product with the first point.

Parameters:

- `planeEquation`: Output plane.
- `rightVector`: First point, a CVector3.
- `middleVector`: Second point, a CVector3.
- `leftVector`: Third point, a CVector3.

### Visdata_GetPlaneSegmentFraction

```c
f32 Visdata_GetPlaneSegmentFraction(f32 *plane, f32 *segmentStart, f32 *segmentEnd);
```

Returns the fraction along a segment at which its line meets a plane.

Behavior:

- Solves for the fraction from the normal dot products of both ends. When the two are equal it returns g_planeParallelSegmentFraction, 1.0.

Parameters:

- `plane`: Normal x, y, z and distance.
- `segmentStart`: Segment start point.
- `segmentEnd`: Segment end point.

Returns: 0 at the start and 1 at the end; the value is not clamped to that range.

### Visdata_EvaluatePlaneAtPoint

```c
f32 Visdata_EvaluatePlaneAtPoint(f32 *a, f32 *b);
```

Returns the signed distance of a point from a plane.

Behavior:

- Subtracts the plane distance from the normal dot the point. It writes nothing.

Parameters:

- `a`: Plane as normal x, y, z and distance.
- `b`: Point.

Returns: Positive on the outer side, 0 on the plane, negative on the inner side, in world units for a unit normal.

### Visdata_ContainsPoint

```c
s32 Visdata_ContainsPoint(f32 (*planes)[4], f32 *point);
```

Tests whether a point is inside all six planes of a frustum.

Behavior:

- Stops at the first plane whose normal dot the point exceeds its distance.

Parameters:

- `planes`: Six planes, each a normal and a distance.
- `point`: Point to test.

Returns: 1 when the point is on or inside every plane, otherwise 0.

### Visdata_TestPointsAgainstFrustum

```c
s32 Visdata_TestPointsAgainstFrustum(CQuatern *planes, s32 n, CVector3 *points);
```

Tests whether each of the six planes has some point on or inside it.

Behavior:

- Stops at the first plane with every point outside. Different planes may be satisfied by different points.

Parameters:

- `planes`: Six planes, normal in x, y, z and distance in w.
- `n`: Number of points.
- `points`: Points to test.

Returns: 1 when no plane has all points outside, otherwise 0.

### Visdata_TestPointsAgainstFivePlanes

```c
s32 Visdata_TestPointsAgainstFivePlanes(Frustum *frustum, s32 count, CVector3 *points);
```

Tests points against a frustum while ignoring its far plane.

Behavior:

- For every plane except plane 2 it needs at least one point on or inside; it stops at the first plane with none.

Parameters:

- `frustum`: Frustum planes.
- `count`: Number of points.
- `points`: Points to test.

Returns: 1 when the five planes each have a point, otherwise 0.

### Visdata_TestBoxAgainstFrustum

```c
s32 Visdata_TestBoxAgainstFrustum(f32 (*planes)[4], f32 *boxBounds);
```

Tests whether an axis aligned box may touch the frustum.

Behavior:

- For each plane it takes the box corner furthest to the inner side and stops when even that corner is outside. The test is conservative: a box outside the frustum can still pass.

Parameters:

- `planes`: Six planes, each a normal and a distance.
- `boxBounds`: Minimum x, y, z followed by maximum x, y, z.

Returns: 1 when no plane rejects the box, otherwise 0.

### Visdata_TestBoxAgainstPlane

```c
s32 Visdata_TestBoxAgainstPlane(f32 *plane, f32 *boxBounds);
```

Tests whether any part of an axis aligned box is on the inner side of a plane.

Behavior:

- Compares the box corner furthest to the inner side with the plane distance.

Parameters:

- `plane`: Normal x, y, z and distance.
- `boxBounds`: Minimum x, y, z followed by maximum x, y, z.

Returns: 1 when that corner is on or inside the plane, otherwise 0.

---

## Related

- Uses: [approachlocation](../../Include/Common/approachlocation.md), [rangenode](../../Include/Render/rangenode.md), [Source/Engine/session](session.md), [visdata](visdata.md)
- Used By: none
- Related Blobs: none
