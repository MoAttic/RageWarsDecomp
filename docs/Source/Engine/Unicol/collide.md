<!-- cakeunbake:generated, do not edit by hand -->

[Prev](accepts.md) | [Up](../../../Home.md) | [Next](instcol.md)

# collide

Source: `Source/Engine/Unicol/collide.c`

## Data

None.

## Functions

### CCollision_IntegrateGravityAndDrag

```c
void CCollision_IntegrateGravityAndDrag(ActorMotion *motion);
```

Applies gravity and air drag to a moving object for one frame.

Behavior:

- Does nothing unless the orientation is active and the frame time is not zero. It limits the drag by the frame time, builds the acceleration from the gravity and drag, moves the end position by the half step motion and adds the acceleration to the velocity.

Parameters:

- `motion`: Moving object.

### CCollision_TraceActorMotion

```c
s32 CCollision_TraceActorMotion(ActorMotion *object);
```

Traces an actor's motion through the collision world.

Behavior:

- Resets the contact state and computes the velocity and its length from the start and end points. By the surface flags it traces the world collision elements, the ceiling triangle and the other collision shapes and records the nearest hit. Returns whether a collision was found.

Parameters:

- `object`: Moving object.

Returns: Nonzero when a collision was found.

### CCollision_ApplyMotionResponse

```c
s32 CCollision_ApplyMotionResponse(void *actorStorage);
```

Applies the response of a collision to a moving object.

Behavior:

- Does nothing without a collision. Otherwise it normalizes the contact normal, moves the position to the end point, backs off the surface by a small step and resolves the response by the surface settings, which slide, bounce or stop the object with the surface friction and bounce energy.

Parameters:

- `actorStorage`: Moving object.

Returns: Nonzero when the motion ended.

### CCollision_IntersectSegmentBox

```c
s32 CCollision_IntersectSegmentBox(Ray *ray, Box *box, f32 *out);
```

Intersects a ray segment with a box.

Behavior:

- Returns 1 with a distance of 0 when the start is inside the box. Otherwise it finds the entry parameter on each axis and returns the first one that lies on the box.

Parameters:

- `ray`: Ray with start and end.
- `box`: Box to test.
- `out`: Receives the hit parameter.

Returns: 1 when hit, otherwise 0.

### CCollision_IntersectSegmentRectangle

```c
s32 CCollision_IntersectSegmentRectangle(Ray *ray, CQuatern *rect, f32 *t);
```

Intersects a ray segment with a rectangle in the horizontal plane.

Behavior:

- Returns 1 with a parameter of 0 when the start is inside the rectangle. Otherwise it finds the parameter at the rectangle edges and returns the hit that lies on the rectangle.

Parameters:

- `ray`: Ray with start and end.
- `rect`: Rectangle given as x min, z min, x max and z max.
- `t`: Receives the hit parameter.

Returns: 1 when hit, otherwise 0.

### accepts

```c
static inline s32 accepts(CapsuleSweep *ray, Polygon *poly);
```

Decides whether a swept sphere may keep a polygon hit: hits behind the start pass only for solid kinds within the slack, and only a hit nearer than the best one counts.

Parameters:

- `ray`: Sweep with its slack and nearest hit.
- `poly`: Polygon hit to test.

Returns: 1 when the hit is kept, otherwise 0.

### CCollision_TestOffsetPolygon

```c
s32 CCollision_TestOffsetPolygon(CapsuleSweep *ray, CVector3 *offset, f32 radius, Polygon *poly, s32 keep);
```

Tests a swept ray against a polygon moved by an offset.

Behavior:

- Shifts the ray by the offset and the polygon normal scaled by the radius, tests the segment against the polygon and stores the hit point. With keep set it records the polygon as the nearest hit.

Parameters:

- `ray`: Sweep with start, end and nearest hit.
- `offset`: Optional offset.
- `radius`: Radius of the sweep.
- `poly`: Polygon to test.
- `keep`: Nonzero to record the hit.

Returns: 1 when hit, otherwise 0.

### accepts_ccollision_testraycylinder

```c
static inline s32 accepts_ccollision_testraycylinder(RayCCollisionTestRayCylinder *ray, PolygonCCollisionTestRayCylinder *poly);
```

Decides whether a cylinder test may keep a hit: hits behind the start pass only for solid kinds within the slack, and only a hit nearer than the best one counts.

Parameters:

- `ray`: Ray with its slack and nearest hit.
- `poly`: Hit to test.

Returns: 1 when the hit is kept, otherwise 0.

### CCollision_TestRayCylinder

```c
s32 CCollision_TestRayCylinder(RayCCollisionTestRayCylinder *ray, CVector3 *center, f32 radius, f32 top, f32 bottom, s32 clip, PolygonCCollisionTestRayCylinder *poly, s32 keep);
```

Tests a ray against a vertical cylinder.

Behavior:

- Returns 0 when the cylinder is behind the ray. It finds where the ray passes the axis within the radius and between the top and bottom, optionally clipped, and records the hit polygon with a horizontal normal when it is the nearest.

Parameters:

- `ray`: Ray to test.
- `center`: Cylinder center.
- `radius`: Cylinder radius.
- `top`: Top height.
- `bottom`: Bottom height.
- `clip`: Nonzero to clip the hit.
- `poly`: Polygon that receives the hit.
- `keep`: Nonzero to record the hit as the nearest.

Returns: 1 when hit, otherwise 0.

### CCollision_StoreContactResult

```c
void CCollision_StoreContactResult(Input *contactInput);
```

Stores a contact input into the current actor's result.

Behavior:

- Copies the contact details selected by the contact type into the current actor's result fields, then stores the contact vectors, the type and the contact value.

Parameters:

- `contactInput`: Contact input.

### CCollision_SetSweepRange

```c
void CCollision_SetSweepRange(struct Range *range, f32 low, s32 count, f32 high, f32 extra);
```

Sets a sweep range.

Behavior:

- Stores the count, low, high and extra values and a limit of the larger of low and high plus a margin.

Parameters:

- `range`: Range to fill.
- `low`: Low value.
- `count`: Count.
- `high`: High value.
- `extra`: Extra value.

### CCollision_SetUniformSweepExtent

```c
void CCollision_SetUniformSweepExtent(void *actorMotion, float extent);
```

Sets all sweep extents of a moving object to one value.

Behavior:

- Sets the bottom to 0 and the first and last extents, radius and height to the extent.

Parameters:

- `actorMotion`: Moving object.
- `extent`: Extent value.

### accepts_ccollision_testsegmentpolygon

```c
static inline s32 accepts_ccollision_testsegmentpolygon(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly);
```

Decides whether a segment test may keep a polygon hit: hits behind the start pass only for solid kinds within the slack, and only a hit nearer than the best one counts.

Parameters:

- `ray`: Sweep with its slack and nearest hit.
- `poly`: Polygon hit to test.

Returns: 1 when the hit is kept, otherwise 0.

### CCollision_ProjectSegmentOntoSurface

```c
void CCollision_ProjectSegmentOntoSurface(CollisionSegmentSurface *segment, struct Query *query);
```

Projects a segment onto a surface.

Behavior:

- Samples the surface height at both ends of the segment and computes the rise between them. It then scales the node vector by a fade of one minus the limit, or by zero when the limit is above one.

Parameters:

- `segment`: Segment with its end points.
- `query`: Surface query.

### CCollision_ResetContactNormal

```c
void CCollision_ResetContactNormal(void *contactInput);
```

Thin wrapper around CCollision_ClearContactNormal.

Behavior:

- Calls CCollision_ClearContactNormal.

Parameters:

- `contactInput`: Contact input.

### CCollision_ClearContactNormal

```c
void CCollision_ClearContactNormal(void *contactStorage);
```

Clears the contact normal.

Behavior:

- Sets the three components to 0.

Parameters:

- `contactStorage`: Contact input.

### CCollision_HasMatchingNormal

```c
s32 CCollision_HasMatchingNormal(struct Input *input, PolygonCCollisionTestSegmentPolygon *polygon);
```

Tests whether the contact normal equals a polygon normal.

Behavior:

- Compares the three components exactly.

Parameters:

- `input`: Contact input.
- `polygon`: Polygon.

Returns: 1 when equal, otherwise 0.

### CCollision_CopyPolygonNormal

```c
void CCollision_CopyPolygonNormal(void *contactStorage, void *polygonStorage);
```

Copy the polygon's normal into the contact's contact vector.

Behavior:

- Copies the normal vector.

Parameters:

- `contactStorage`: Contact record.
- `polygonStorage`: Polygon record.

### CCollision_TestSegmentPolygon

```c
s32 CCollision_TestSegmentPolygon(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly, s32 keep);
```

Tests a segment against a polygon.

Behavior:

- Finds where the segment crosses the front plane, checks the accept test and the point in polygon test and stores the hit point. With keep set it records the polygon as the nearest hit.

Parameters:

- `ray`: Sweep with start, end and nearest hit.
- `poly`: Polygon to test.
- `keep`: Nonzero to record the hit.

Returns: 1 when hit, otherwise 0.

### accepts_ccollision_testsegmentdisk

```c
static inline s32 accepts_ccollision_testsegmentdisk(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly);
```

Decides whether a disk test may keep a hit: hits behind the start pass only for solid kinds within the slack, and only a hit nearer than the best one counts.

Parameters:

- `ray`: Sweep with its slack and nearest hit.
- `poly`: Hit to test.

Returns: 1 when the hit is kept, otherwise 0.

### CCollision_TestSegmentDisk

```c
s32 CCollision_TestSegmentDisk(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly, CVector3 *point, f32 radius, s32 keep);
```

Tests a segment against a disk.

Behavior:

- Finds where the segment crosses the front plane, checks the accept test and the point in disk test and stores the hit point. With keep set it records the polygon as the nearest hit.

Parameters:

- `ray`: Sweep with start, end and nearest hit.
- `poly`: Polygon that holds the plane.
- `point`: Disk center.
- `radius`: Disk radius.
- `keep`: Nonzero to record the hit.

Returns: 1 when hit, otherwise 0.

### CCollision_ClearResultFlags

```c
void CCollision_ClearResultFlags(void *collisionWork);
```

Clears the result values of the current actor.

Behavior:

- Sets the contact value, the type and the instance value of the current actor to 0.

Parameters:

- `collisionWork`: Unused.

### CCollision_UpdateSurfaceResponseFlags

```c
void CCollision_UpdateSurfaceResponseFlags(ActorMotion *motion, MotionContactResult *contact);
```

Updates the surface response flags of a moving object.

Behavior:

- Clears the flags 0xE00 and sets 0x200, 0x400 or 0x800 by contact flag 0x20000000, 0x40000000 or the sign bit.

Parameters:

- `motion`: Moving object.
- `contact`: Contact result.

### CCollision_UpdateMaterialFlags

```c
void CCollision_UpdateMaterialFlags(ActorMotion *motion, MotionContactResult *contact);
```

Updates the material flags of a moving object.

Behavior:

- Clears flag 0x2000 when 0x1000 is set and clears the material bits 0x38000. When flags 0x7000 are set it sets 0x10000 or 0x8000 by the contact material.

Parameters:

- `motion`: Moving object.
- `contact`: Contact result.

### CCollision_UpdateModelSurfaceFlags

```c
void CCollision_UpdateModelSurfaceFlags(void *motionStorage, u16 *surfaceKey);
```

Updates the material flags of a moving object from a model surface.

Behavior:

- Clears flag 0x2000 when 0x1000 is set and the material bits, and sets 0x10000 when the surface record has the material flag 0x80.

Parameters:

- `motionStorage`: Moving object.
- `surfaceKey`: Surface key.

### CCollision_IsNearerContact

```c
s32 CCollision_IsNearerContact(BoxContactRay *ray, BoxContactPolygon *polygon);
```

Tests whether a polygon contact is nearer than the stored one.

Behavior:

- Rejects contacts behind the ray when they are of kind 7, of type 5 or 6 or beyond the slack. Otherwise it returns whether the polygon's distance is below the nearest one.

Parameters:

- `ray`: Ray with the nearest hit.
- `polygon`: Candidate polygon.

Returns: 1 when nearer, otherwise 0.

### CCollision_Initialize

```c
void CCollision_Initialize(void);
```

Initializes the collision system.

Behavior:

- Points the current actor at the global actor instance and applies the setup table.

### CCollision_ResetResult

```c
void CCollision_ResetResult(void);
```

Reset the selected fields of the current global record.

Behavior:

- Clears the reserved words and sets the collision counter to -1.

### CCollision_ApplySetupTable

```c
void CCollision_ApplySetupTable(CCollisionSetup_t *setupTable);
```

Applies the collision setup table.

Behavior:

- For each setup entry up to the zero terminator it resets the result with a counter of -1 and copies the entry's bounce, friction and other surface values into its collision info.

Parameters:

- `setupTable`: Setup table.

---

## Related

- Uses: [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [sky_postscreenmessage](../../../Include/Sched/sky_postscreenmessage.md)
- Used By: none
- Related Blobs: none
