<!-- cakeunbake:generated, do not edit by hand -->

[Prev](instcol.md) | [Up](../../../Home.md) | [Next](polycol.md)

# plane

Source: `Source/Engine/Unicol/plane.c`

## Data

None.

## Functions

### CCollision_CopyProbePosition

```c
s32 CCollision_CopyProbePosition(struct LevelActor *unusedActor, CVector3 t, struct Node75 *room, s32 unusedRadius,CVector3 *outputPoint);
```

Accepts a probe position unchanged.

Behavior:

- Copies t to outputPoint; touches nothing else.

Parameters:

- `unusedActor`: Unused.
- `t`: Position to copy.
- `room`: Unused.
- `unusedRadius`: Unused.
- `outputPoint`: Receives the position.

Returns: Always 1.

### CCollision_CopyPositionAndGetModelFlags

```c
s32 CCollision_CopyPositionAndGetModelFlags(void *modelStorage, s32 unusedFlags, CVector3 t, struct Node75 *unusedRoom, s32 unusedRadius,void *outputStorage);
```

Copies a probe position and returns the model's flags.

Behavior:

- Copies t to the output; touches nothing else.

Parameters:

- `modelStorage`: Model record.
- `unusedFlags`: Unused.
- `t`: Position to copy.
- `unusedRoom`: Unused.
- `unusedRadius`: Unused.
- `outputStorage`: Receives the position (CVector3).

Returns: The flags field of the model.

### Plane_TestPointNearPolygon

```c
s32 Plane_TestPointNearPolygon(Polygon *polygon, CVector3 *point, f32 radius);
```

Tests whether a point is inside a polygon's edge prism or within a radius of its edges.

Behavior:

- A one-vertex polygon always passes. For each edge (normal x edge points outward) that the point is outside of, types 3 and 4 require a distance to the edge segment of at most radius; other types require the distance to the edge line, with the projection past either end by at most radius. The height above the polygon plane is not tested.

Parameters:

- `polygon`: Polygon to test.
- `point`: Point to test.
- `radius`: Allowed distance; zero or less accepts only points inside the edges.

Returns: 1 when every edge passes, otherwise 0.

### CPlane_GetHeightAt

```c
static inline f32 CPlane_GetHeightAt(Plane *plane, f32 x, f32 z);
```

Computes the height of a plane above a horizontal point.

Behavior:

- Solves the plane equation for y, or returns the anchor height when the normal has no vertical part. Writes nothing.

Parameters:

- `plane`: Plane to read.
- `x`: Horizontal x.
- `z`: Horizontal z.

Returns: The height.

### CPlane_GetSlopeAngle

```c
f32 CPlane_GetSlopeAngle(Plane *plane, f32 x0, f32 z0, f32 x1, f32 z1);
```

Returns the signed incline of a plane along a horizontal segment.

Behavior:

- Samples the plane height at both ends and takes the arc cosine of the horizontal to slant length ratio. Writes nothing.

Parameters:

- `plane`: Plane to measure, or NULL.
- `x0`: Start x.
- `z0`: Start z.
- `x1`: End x.
- `z1`: End z.

Returns: The angle from Graphu64_ArcCos, positive when the end is higher and negated otherwise; 0 for a NULL plane or a zero-length segment.

### CPlane_ResetContact

```c
void CPlane_ResetContact(void *contactStorage);
```

Resets a polygon contact record to no contact.

Behavior:

- Sets type and the input pointer to 0, index to -1 and the distance t to g_planeInitialContactDistance.

Parameters:

- `contactStorage`: Contact record (Polygon).

### quad_normal

```c
static inline void quad_normal(struct Quad *quad);
```

Computes the normalized face normal of a quad from two of its edges.

Behavior:

- Crosses edge corner2 - corner1 with edge corner1 - corner0, normalizes and stores the result in quad->normal.

Parameters:

- `quad`: Quad whose first three corners are read.

Note: The edge vectors live in this helper: declared in a face function itself, GCC 2.8.1 keeps the second edge's frame address in a saved register and grows the frame.

### CPlane_BuildTriangleNormal

```c
void CPlane_BuildTriangleNormal(void *query);
```

Builds the unit normal of a triangle.

Behavior:

- Crosses edge v2 - v1 with edge v1 - v0, normalizes and stores the result in the query's normal.

Parameters:

- `query`: Polygon holding the three vertices; its normal receives the result (SurfaceHit).

### Plane_BuildBoxFace0

```c
void Plane_BuildBoxFace0(struct Quad *quad, CVector3 *points);
```

Builds the first face quad of a box.

Behavior:

- Sets vertexCount 4, sets corners 0 to 3 from box points 3, 2, 1 and 0 and computes the normal.

Parameters:

- `quad`: Quad to fill.
- `points`: The eight box corners.

Note: The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame address in a saved register, grows the frame and breaks the ROM match.

### Plane_BuildBoxFace1

```c
void Plane_BuildBoxFace1(struct Quad *quad, CVector3 *points);
```

Builds the second face quad of a box.

Behavior:

- Sets vertexCount 4, sets corners 0 to 3 from box points 4, 5, 6 and 7 and computes the normal.

Parameters:

- `quad`: Quad to fill.
- `points`: The eight box corners.

Note: The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame address in a saved register, grows the frame and breaks the ROM match.

### Plane_BuildBoxFace2

```c
void Plane_BuildBoxFace2(struct Quad *quad, CVector3 *points);
```

Builds the third face quad of a box.

Behavior:

- Sets vertexCount 4, sets corners 0 to 3 from box points 7, 6, 2 and 3 and computes the normal.

Parameters:

- `quad`: Quad to fill.
- `points`: The eight box corners.

Note: The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame address in a saved register, grows the frame and breaks the ROM match.

### Plane_BuildBoxFace3

```c
void Plane_BuildBoxFace3(struct Quad *quad, CVector3 *points);
```

Builds the fourth face quad of a box.

Behavior:

- Sets vertexCount 4, sets corners 0 to 3 from box points 0, 1, 5 and 4 and computes the normal.

Parameters:

- `quad`: Quad to fill.
- `points`: The eight box corners.

Note: The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame address in a saved register, grows the frame and breaks the ROM match.

### Plane_BuildBoxFace4

```c
void Plane_BuildBoxFace4(struct Quad *quad, CVector3 *points);
```

Builds the fifth face quad of a box.

Behavior:

- Sets vertexCount 4, sets corners 0 to 3 from box points 4, 7, 3 and 0 and computes the normal.

Parameters:

- `quad`: Quad to fill.
- `points`: The eight box corners.

Note: The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame address in a saved register, grows the frame and breaks the ROM match.

### Plane_BuildBoxFace5

```c
void Plane_BuildBoxFace5(struct Quad *quad, CVector3 *points);
```

Builds the sixth face quad of a box.

Behavior:

- Sets vertexCount 4, sets corners 0 to 3 from box points 6, 5, 1 and 2 and computes the normal.

Parameters:

- `quad`: Quad to fill.
- `points`: The eight box corners.

Note: The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame address in a saved register, grows the frame and breaks the ROM match.

### CPlane_IsPointBehind

```c
s32 CPlane_IsPointBehind(void *plane, CVector3 *testPoint);
```

Tests whether a point lies behind a plane.

Behavior:

- Dots the plane normal with the offset from the plane position. Writes nothing.

Parameters:

- `plane`: Plane to test.
- `testPoint`: Point to test.

Returns: 0 when the dot product is zero or positive, otherwise 1.

### CCollision_IntersectFrontPlaneFraction

```c
s32 CCollision_IntersectFrontPlaneFraction(void *poly, void *start, void *segmentEnd, f32 *outputFraction);
```

Finds the fraction along a segment where it meets the front of a polygon's plane.

Behavior:

- Rejects a polygon of kind 0 and writes nothing. Otherwise, a segment heading into the front face stores the fraction measured through vertex 0; any other segment stores g_frontPlaneIntersectionInitialFraction.

Parameters:

- `poly`: Polygon record.
- `start`: Segment start.
- `segmentEnd`: Segment end.
- `outputFraction`: Receives the fraction; left unwritten for kind 0.

Returns: 1 when the segment heads into the front face, otherwise 0.

Note: The fraction is not range checked: it may lie outside 0..1, and the caller MUST check it.

### CCollision_IntersectFrontPlanePoint

```c
s32 CCollision_IntersectFrontPlanePoint(void *contactPlane, void *segmentStart, void *segmentEnd, void *outputPoint);
```

Finds the point where a segment's line meets the front of a polygon's plane.

Behavior:

- Rejects a polygon of kind 0 or a segment not heading into the front face. Otherwise interpolates the point through Graphu64_InterpolateVector.

Parameters:

- `contactPlane`: Polygon record.
- `segmentStart`: Segment start.
- `segmentEnd`: Segment end.
- `outputPoint`: Receives the point; unwritten on failure.

Returns: 1 when a point was written, otherwise 0.

Note: The fraction is not clamped, so the point may lie outside the segment.

### CCollision_IsPointInsidePolygon

```c
s32 CCollision_IsPointInsidePolygon(Polygon *poly, void *testPoint);
```

Tests whether a point lies inside the edge prism of a convex polygon.

Behavior:

- A one-vertex polygon accepts every point. Otherwise returns 0 at the first edge whose outward vector (normal x edge) has a positive dot with the offset to the point. Writes nothing.

Parameters:

- `poly`: Polygon.
- `testPoint`: Point to test (CVector3).

Returns: 1 when inside or on every edge, otherwise 0.

### CCollision_IsPointInsideDisk

```c
s32 CCollision_IsPointInsideDisk(void *poly, void *point, f32 radius, void *testPoint);
```

Tests whether a point lies within a horizontal disk.

Behavior:

- Compares the x and z distance between point and testPoint with the radius; y is ignored.

Parameters:

- `poly`: Unused.
- `point`: Disk center (CVector3).
- `radius`: Disk radius.
- `testPoint`: Point to test (CVector3).

Returns: 1 when the distance is at most radius, otherwise 0.

### CCollision_IsPointInsideFootprint

```c
s32 CCollision_IsPointInsideFootprint(struct Quad *fp, CVector3 *p);
```

Tests whether a point lies inside a four-corner footprint in the x-z plane.

Behavior:

- Checks each of the four edges, walking them reversed when the normal points down. Writes nothing.

Parameters:

- `fp`: Footprint polygon.
- `p`: Point to test; y is ignored.

Returns: 0 when the point is outside any edge, otherwise 1.

### CCollision_GetSurfaceHeight

```c
f32 CCollision_GetSurfaceHeight(void *query, f32 x, f32 z);
```

Returns the height of a surface plane at x and z.

Behavior:

- Solves the plane equation for y, or returns the plane point's height when the normal has no vertical part. Writes nothing.

Parameters:

- `query`: Surface record with a first vertex and normal (SurfaceHit).
- `x`: X position.
- `z`: Z position.

Returns: The height.

### CCollision_GetContactYaw

```c
f32 CCollision_GetContactYaw(f32 *contactRecord);
```

Returns the yaw of the horizontal part of a contact normal.

Behavior:

- Reads the x and z of the normal at words 18 and 20, takes the arc cosine of the normalized z and negates it when x is not positive. Writes nothing.

Parameters:

- `contactRecord`: Contact record viewed as floats.

Returns: The yaw angle, or 0 when the horizontal part has no length.

### CCollision_DistanceToSegment

```c
f32 CCollision_DistanceToSegment(CVector3 *a, CVector3 *b, CVector3 *p);
```

Returns the distance from a point to a line segment.

Behavior:

- Projects the point onto the segment, clamps to its ends and measures the remaining offset. Writes nothing.

Parameters:

- `a`: Segment start.
- `b`: Segment end.
- `p`: Point.

Returns: The distance.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
