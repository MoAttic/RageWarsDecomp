<!-- cakeunbake:generated, do not edit by hand -->

[Prev](instcol.md) | [Up](../../../Home.md) | [Next](polycol.md)

# plane

Source: `Include/Engine/Unicol/plane.h`, `Source/Engine/Unicol/plane.c`

## Data

### struct Measured

```c
struct Measured
```

Storage view with one float at offset 0x4C.

Behavior:

- Skips 76 bytes of unknown layout and exposes the float value.

## Functions

### CCollision_CopyProbePosition

```c
s32 CCollision_CopyProbePosition(struct LevelActor *unusedActor, CVector3 t, s32 room, s32 unusedRadius, CVector3 *outputPoint);
```

Copies a probe position to an output.

Behavior:

- Writes the position to the output and returns a fixed value. The actor, room and radius are not used.

Parameters:

- `unusedActor`: Unused.
- `t`: Position to copy.
- `room`: Unused.
- `unusedRadius`: Unused.
- `outputPoint`: Receives the position.

Returns: A fixed value.

### CCollision_CopyPositionAndGetModelFlags

```c
s32 CCollision_CopyPositionAndGetModelFlags(void *modelStorage, s32 unusedFlags, CVector3 t, s32 unusedRoom, s32 unusedRadius, void *outputStorage);
```

Copies a position and returns the model's flags.

Behavior:

- Writes the position to the output and returns the flags of the model.

Parameters:

- `modelStorage`: Model record.
- `unusedFlags`: Unused.
- `t`: Position to copy.
- `unusedRoom`: Unused.
- `unusedRadius`: Unused.
- `outputStorage`: Receives the position.

Returns: The model flags.

### Plane_TestPointNearPolygon

```c
s32 Plane_TestPointNearPolygon(Polygon *polygon, CVector3 *point, f32 radius);
```

Tests whether a point is within a radius of a polygon.

Behavior:

- Tests the point against the polygon's plane and then its edges, returning 1 when the point is inside the polygon or closer than the radius to an edge.

Parameters:

- `polygon`: Polygon to test.
- `point`: Point to test.
- `radius`: Allowed distance.

Returns: 1 when near, otherwise 0.

### CPlane_GetHeightAt

```c
static inline f32 CPlane_GetHeightAt(Plane *plane, f32 x, f32 z);
```

No docblock yet.

### CPlane_GetSlopeAngle

```c
f32 CPlane_GetSlopeAngle(Plane *plane, f32 x0, f32 z0, f32 x1, f32 z1);
```

Returns the slope angle of a plane along a horizontal segment.

Behavior:

- Returns 0 without a plane. Otherwise it samples the plane height at both ends of the segment and returns the angle of the slope between them, negative when it descends.

Parameters:

- `plane`: Plane to measure.
- `x0`: Start x.
- `z0`: Start z.
- `x1`: End x.
- `z1`: End z.

Returns: The slope angle.

### CPlane_ResetContact

```c
void CPlane_ResetContact(void *contactStorage);
```

Resets a plane contact record.

Behavior:

- Clears the first two words, sets the contact index to -1 and the distance to the initial contact distance.

Parameters:

- `contactStorage`: Contact record.

### quad_normal

```c
static inline void quad_normal(struct Quad *quad);
```

No docblock yet.

### CPlane_BuildTriangleNormal

```c
void CPlane_BuildTriangleNormal(void *query);
```

Builds the normal of a triangle.

Behavior:

- Takes the two edges at the middle vertex, crosses them and normalizes the result into the query's result vector.

Parameters:

- `query`: Query with the three vertices.

### Plane_BuildBoxFace0

```c
void Plane_BuildBoxFace0(struct Quad *quad, CVector3 *points);
```

Builds the first face quad of a box.

Behavior:

- Sets the quad kind to 4, takes its corners from the box points 0 to 3 in reverse order and computes its normal.

Parameters:

- `quad`: Quad to fill.
- `points`: Box points.

### Plane_BuildBoxFace1

```c
void Plane_BuildBoxFace1(struct Quad *quad, CVector3 *points);
```

Builds the second face quad of a box.

Behavior:

- Sets the quad kind to 4, takes its corners from the box points 4 to 7 in reverse order and computes its normal.

Parameters:

- `quad`: Quad to fill.
- `points`: Box points.

### Plane_BuildBoxFace2

```c
void Plane_BuildBoxFace2(struct Quad *quad, CVector3 *points);
```

Builds the third face quad of a box.

Behavior:

- Sets the quad kind to 4, takes its corners from the box points 7, 6, 2 and 3 and computes its normal.

Parameters:

- `quad`: Quad to fill.
- `points`: Box points.

### Plane_BuildBoxFace3

```c
void Plane_BuildBoxFace3(struct Quad *quad, CVector3 *points);
```

Builds the fourth face quad of a box.

Behavior:

- Sets the quad kind to 4, takes its corners from the box points 0, 1, 5 and 4 and computes its normal.

Parameters:

- `quad`: Quad to fill.
- `points`: Box points.

### Plane_BuildBoxFace4

```c
void Plane_BuildBoxFace4(struct Quad *quad, CVector3 *points);
```

Builds the fifth face quad of a box.

Behavior:

- Sets the quad kind to 4, takes its corners from the box points 4, 7, 3 and 0 and computes its normal.

Parameters:

- `quad`: Quad to fill.
- `points`: Box points.

### Plane_BuildBoxFace5

```c
void Plane_BuildBoxFace5(struct Quad *quad, CVector3 *points);
```

Builds the sixth face quad of a box.

Behavior:

- Sets the quad kind to 4, takes its corners from the box points 6, 5, 1 and 2 and computes its normal.

Parameters:

- `quad`: Quad to fill.
- `points`: Box points.

### CPlane_IsPointBehind

```c
s32 CPlane_IsPointBehind(void *plane, CVector3 *testPoint);
```

Tests whether a point lies behind a plane.

Behavior:

- Returns 1 when the dot product of the plane normal and the offset from the plane position is negative.

Parameters:

- `plane`: Plane to test.
- `testPoint`: Point to test.

Returns: 1 or 0.

### CCollision_IntersectFrontPlaneFraction

```c
s32 CCollision_IntersectFrontPlaneFraction(void *poly, void *start, void *segmentEnd, f32 *outputFraction);
```

Finds where a segment crosses the front of a plane.

Behavior:

- Returns 0 for a disabled plane or when the segment does not head into the front face. Otherwise it stores the crossing fraction along the segment and returns 1.

Parameters:

- `poly`: Plane record.
- `start`: Segment start.
- `segmentEnd`: Segment end.
- `outputFraction`: Receives the fraction.

Returns: 1 when crossed, otherwise 0.

### CCollision_IntersectFrontPlanePoint

```c
s32 CCollision_IntersectFrontPlanePoint(void *contactPlane, void *segmentStart, void *segmentEnd, void *outputPoint);
```

Finds the point where a segment crosses the front of a plane.

Behavior:

- Returns 0 for a disabled plane or when the segment does not head into the front face. Otherwise it interpolates the crossing point along the segment and returns 1.

Parameters:

- `contactPlane`: Plane record.
- `segmentStart`: Segment start.
- `segmentEnd`: Segment end.
- `outputPoint`: Receives the crossing point.

Returns: 1 when crossed, otherwise 0.

### CCollision_IsPointInsidePolygon

```c
s32 CCollision_IsPointInsidePolygon(Polygon *poly, void *testPoint);
```

Tests whether a point lies inside a convex polygon.

Behavior:

- A one vertex polygon accepts the point. Otherwise it builds the edge plane normal of each edge from the polygon normal and returns 0 when the point is outside any edge.

Parameters:

- `poly`: Polygon.
- `testPoint`: Point to test.

Returns: 1 when inside, otherwise 0.

### CCollision_IsPointInsideDisk

```c
s32 CCollision_IsPointInsideDisk(void *poly, void *point, f32 radius, void *testPoint);
```

Tests whether a point lies inside a horizontal disk.

Behavior:

- Returns 1 when the horizontal distance between the point and the disk center is at most the radius.

Parameters:

- `poly`: Unused polygon.
- `point`: Disk center.
- `radius`: Disk radius.
- `testPoint`: Point to test.

Returns: 1 or 0.

### CCollision_IsPointInsideFootprint

```c
s32 CCollision_IsPointInsideFootprint(Footprint *fp, CVector3 *p);
```

Tests whether a point lies inside a four corner footprint.

Behavior:

- Tests the point against each of the four edges in the footprint's winding order and returns 0 when it is outside any of them.

Parameters:

- `fp`: Footprint.
- `p`: Point to test.

Returns: 1 or 0.

### CCollision_GetSurfaceHeight

```c
f32 CCollision_GetSurfaceHeight(void *query, f32 x, f32 z);
```

Returns the height of a surface plane at x and z.

Behavior:

- Returns the plane point's height when the normal has no vertical part. Otherwise it solves the plane equation for the height at the given x and z.

Parameters:

- `query`: Surface plane with point and normal.
- `x`: X position.
- `z`: Z position.

Returns: The height.

### CCollision_GetContactYaw

```c
f32 CCollision_GetContactYaw(f32 *contactRecord);
```

Returns the yaw of a contact's horizontal direction.

Behavior:

- Returns 0 when the horizontal part has no length. Otherwise it takes the arc cosine of the normalized z part, negated when the x part is not positive.

Parameters:

- `contactRecord`: Contact record.

Returns: The yaw angle.

### CCollision_DistanceToSegment

```c
f32 CCollision_DistanceToSegment(CVector3 *a, CVector3 *b, CVector3 *p);
```

Returns the distance from a point to a line segment.

Behavior:

- Projects the point on the segment, clamps the projection to the segment ends and returns the length of the remaining offset.

Parameters:

- `a`: Segment start.
- `b`: Segment end.
- `p`: Point.

Returns: The distance.

---

## Related

- Uses: [collision_ray](../../../Include/Anim/collision_ray.md), [measured_storage](../../../Include/Common/measured_storage.md), [output](../../../Include/Common/output.md), [vector](../../../Include/Common/vector.md), [types](../../../Include/types.md)
- Used By: [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [PLTFMCOL](PLTFMCOL.md), [polycol](polycol.md), [unicol](unicol.md)
- Related Blobs: none
