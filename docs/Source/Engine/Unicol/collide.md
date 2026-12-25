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

Advances a moving object's end point and velocity by one frame of gravity and air drag.

Behavior:

- Does nothing unless orientationActive is set and the scaled frame time is non-zero. Drag is the surface AirFriction scaled and capped by a maximum over the frame time; gravity applies only when candidateIndex is non-zero. The end point moves by the velocity plus half a step of acceleration, then the velocity (orientation) gains the acceleration.

Parameters:

- `motion`: Moving object; surface MUST be valid.

### CCollision_TraceActorMotion

```c
s32 CCollision_TraceActorMotion(ActorMotion *object);
```

Sweeps an object from its start to its end point and records the nearest contact.

Behavior:

- Resets the contact state and computes velocity, distance, a retreat-length direction and the sweep bounds. The surface flags select the tests: 0x200000 interactive actors, and for a non-zero distance 0x10000 entity contacts, 0x4000 world elements and 0x80000 the ceiling triangle. Returns at once for a zero distance when actorFlags is 0.

Parameters:

- `object`: Moving object with start, end and surface set.

Returns: Non-zero when a contact was recorded in collisionState, otherwise 0.

### CCollision_ApplyMotionResponse

```c
s32 CCollision_ApplyMotionResponse(void *actorStorage);
```

Resolves the recorded contact into the next position and velocity of a moving object.

Behavior:

- Without a contact does nothing. Otherwise normalizes the normal and retreats the contact point along the sweep, steps up low ledges when grounded in contact state 3, counts down the horizontal or vertical bounce ticks (zeroing that velocity when spent), then by mode stops, slides, bounces, blends or passes through, updating position and projectedOrientation. Pass-through may toggle flags 0x1000 or 0x4000.

Parameters:

- `actorStorage`: ActorMotion that CCollision_TraceActorMotion filled.

Returns: 1 when the caller should trace again from the new position (a step up or a continuing response), 0 when there was no contact or the object stopped.

Note: Mode 6 becomes 2 (slide) when grounded and 3 (bounce) otherwise; a weak slow bounce becomes 1 (stop) or 2.

### CCollision_IntersectSegmentBox

```c
s32 CCollision_IntersectSegmentBox(Ray *ray, Box *box, f32 *out);
```

Original bug: Negative parameters are not rejected, so a face behind the start can be reported as a hit.

Finds where a ray segment meets an axis-aligned box.

Behavior:

- A start inside the box gives parameter 0. Otherwise each axis on which start and end differ yields the parameter of the face it approaches, and the first one below the nearest hit fraction whose point lies within the other two extents is returned.

Parameters:

- `ray`: Ray with start, end, velocity (end minus start) and the current nearest fraction.
- `box`: Box to test.
- `out`: Receives the parameter of the hit; unwritten on a miss.

Returns: 1 when hit, otherwise 0.

### CCollision_IntersectSegmentRectangle

```c
s32 CCollision_IntersectSegmentRectangle(Ray *ray, CQuatern *rect, f32 *t);
```

Original bug: Negative parameters are not rejected, so an edge behind the start can be reported as a hit.

Finds where a ray segment meets a rectangle in the horizontal x-z plane.

Behavior:

- A start inside the rectangle gives parameter 0. Otherwise it tries the x edge facing the start and then the z edge, returning the first parameter below the nearest hit fraction whose point lies within the other extent.

Parameters:

- `ray`: Ray with start, end, velocity and the current nearest fraction.
- `rect`: Rectangle packed as min x, min z, max x, max z.
- `t`: Receives the parameter of the hit; unwritten on a miss.

Returns: 1 when hit, otherwise 0.

### accepts

```c
static inline s32 accepts(CapsuleSweep *ray, Polygon *poly);
```

Decides whether a swept-sphere polygon hit may replace the nearest one.

Behavior:

- A hit at or behind the start passes only if the polygon is not kind 7 or type 5 or 6 and lies within the slack; every hit MUST also be nearer than the current one. Changes nothing.

Parameters:

- `ray`: Sweep with its slack factor and nearest hit.
- `poly`: Candidate hit with its parameter.

Returns: 1 when the hit is acceptable, otherwise 0.

### CCollision_TestOffsetPolygon

```c
s32 CCollision_TestOffsetPolygon(CapsuleSweep *ray, CVector3 *offset, f32 radius, Polygon *poly, s32 keep);
```

Tests a swept sphere against the face of a polygon.

Behavior:

- With an offset, shifts the segment by the offset minus the normal times radius; with none the segment is unshifted. It intersects the segment with the front of the plane, applies the acceptance rules and requires the point to be near the polygon within radius, then writes the hit on the unshifted ray to poly and, with keep, copies poly into the nearest hit.

Parameters:

- `ray`: Sweep with start, end and nearest hit.
- `offset`: Additional shift, or null.
- `radius`: Sphere radius.
- `poly`: Polygon to test; its t and hit fields are written.
- `keep`: Non-zero to record the hit as the nearest.

Returns: 1 when hit, otherwise 0.

### accepts_ccollision_testraycylinder

```c
static inline s32 accepts_ccollision_testraycylinder(RayCCollisionTestRayCylinder *ray, PolygonCCollisionTestRayCylinder *poly);
```

Decides whether a cylinder hit may replace the nearest one.

Behavior:

- A hit at or behind the start passes only if the polygon is not kind 7 or type 5 or 6 and lies within the slack; every hit MUST also be nearer than the current one. Changes nothing.

Parameters:

- `ray`: Ray with its slack factor and nearest hit.
- `poly`: Candidate hit with its parameter.

Returns: 1 when the hit is acceptable, otherwise 0.

### CCollision_TestRayCylinder

```c
s32 CCollision_TestRayCylinder(RayCCollisionTestRayCylinder *ray, CVector3 *center, f32 radius, f32 top, f32 bottom, s32 clip, PolygonCCollisionTestRayCylinder *poly, s32 keep);
```

Tests a ray against a vertical cylinder.

Behavior:

- Rejects a center behind the ray, a ray with no horizontal direction and a pass outside the radius. It writes the entry parameter and hit point into poly, applies the acceptance rules and, with clip, rejects hits above top or below bottom. With keep it records a horizontal, unnormalized normal away from the axis and copies poly into the nearest hit.

Parameters:

- `ray`: Ray to test.
- `center`: Point on the cylinder axis; only x and z are read.
- `radius`: Cylinder radius.
- `top`: Upper height, used when clip is set.
- `bottom`: Lower height, used when clip is set.
- `clip`: Non-zero to limit hits to the top and bottom.
- `poly`: Contact record that receives the hit; written even on some misses.
- `keep`: Non-zero to record the hit as the nearest.

Returns: 1 when hit, otherwise 0.

### CCollision_StoreContactResult

```c
void CCollision_StoreContactResult(Input *contactInput);
```

Pointer hazard: Types 7, 8 and 9 read the contacted instance without a null check.

Publishes the contact of a finished trace into the current collision result.

Behavior:

- By contact type, types 1-4, 7 and 8 record the contacted instance, its value and point (type 8 also a block and value), type 5 records the secondary instance value and type 9 the third instance slot; type 6 and others record none. It then always stores the contact vectors, type and contact value through g_collisionCurrentActor.

Parameters:

- `contactInput`: Trace state holding the contact.

### CCollision_SetSweepRange

```c
void CCollision_SetSweepRange(struct Range *range, f32 low, s32 count, f32 high, f32 extra);
```

Pointer hazard: The declaration callers see types the third argument as f32 while this definition takes s32; only the raw bits make the stored radius correct.

Sets the sweep extents of a moving object from an actor's dimensions.

Behavior:

- Stores low, count, high and extra in consecutive extent fields and, as the last extent, the larger of low and high plus g_collisionCylinderRangeMargin.

Parameters:

- `range`: ActorMotion viewed as a sweep range.
- `low`: Actor reach.
- `count`: Raw word stored in the radius field; callers pass the actor radius as a float.
- `high`: Actor height.
- `extra`: Base offset, stored as the bottom extent.

### CCollision_SetUniformSweepExtent

```c
void CCollision_SetUniformSweepExtent(void *actorMotion, float extent);
```

Gives a moving object the same sweep extent in every direction.

Behavior:

- Sets bottom to 0 and the reach, radius, height and last extents to extent.

Parameters:

- `actorMotion`: Moving object.
- `extent`: Extent in world units.

### accepts_ccollision_testsegmentpolygon

```c
static inline s32 accepts_ccollision_testsegmentpolygon(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly);
```

Decides whether a segment polygon hit may replace the nearest one.

Behavior:

- A hit at or behind the start passes only if the polygon is not kind 7 or type 5 or 6 and lies within the slack; every hit MUST also be nearer than the current one. Changes nothing.

Parameters:

- `ray`: Sweep with its slack factor and nearest hit.
- `poly`: Candidate hit with its parameter.

Returns: 1 when the hit is acceptable, otherwise 0.

### CCollision_ProjectSegmentOntoSurface

```c
void CCollision_ProjectSegmentOntoSurface(CollisionSegmentSurface *segment, struct Query *query);
```

Makes a motion segment follow a ground surface and applies ground friction to its velocity.

Behavior:

- Samples the surface height at the start and end, raises the end height by an offset, then shortens the horizontal step so the new slope length matches the flat length and sets the end height on that line. Scales the velocity by 1 - GroundFriction (0 when friction exceeds 1). A zero length only sets the end height and skips friction.

Parameters:

- `segment`: ActorMotion viewed as a segment; its end point and velocity are modified.
- `query`: Surface hit with the ground point and normal.

### CCollision_ResetContactNormal

```c
void CCollision_ResetContactNormal(void *contactInput);
```

Forgets the stored contact normal of a trace state.

Behavior:

- Forwards to CCollision_ClearContactNormal.

Parameters:

- `contactInput`: Trace state.

### CCollision_ClearContactNormal

```c
void CCollision_ClearContactNormal(void *contactStorage);
```

Zeroes the stored contact normal of a trace state.

Behavior:

- Sets the three rememberedNormal components to 0.

Parameters:

- `contactStorage`: Trace state.

### CCollision_HasMatchingNormal

```c
s32 CCollision_HasMatchingNormal(struct Input *input, PolygonCCollisionTestSegmentPolygon *polygon);
```

Tests whether a polygon faces exactly the same way as the stored contact.

Behavior:

- Compares the three normal components for exact equality. Changes nothing.

Parameters:

- `input`: Trace state with the stored contact normal.
- `polygon`: Polygon to compare.

Returns: 1 when all components are equal, otherwise 0.

### CCollision_CopyPolygonNormal

```c
void CCollision_CopyPolygonNormal(void *contactStorage, void *polygonStorage);
```

Remembers a polygon's normal as the contact normal.

Behavior:

- Copies the normal into the trace state's rememberedNormal.

Parameters:

- `contactStorage`: Trace state.
- `polygonStorage`: Polygon record.

### CCollision_TestSegmentPolygon

```c
s32 CCollision_TestSegmentPolygon(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly, s32 keep);
```

Tests a segment against the front face of a polygon.

Behavior:

- Intersects the segment with the plane, applies the acceptance rules, interpolates the hit point into poly and requires it to lie inside the polygon. With keep, copies poly into the nearest hit.

Parameters:

- `ray`: Sweep with start, end and nearest hit.
- `poly`: Polygon to test; its t and hit fields are written.
- `keep`: Non-zero to record the hit.

Returns: 1 when hit, otherwise 0.

### accepts_ccollision_testsegmentdisk

```c
static inline s32 accepts_ccollision_testsegmentdisk(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly);
```

Decides whether a disk hit may replace the nearest one.

Behavior:

- A hit at or behind the start passes only if the polygon is not kind 7 or type 5 or 6 and lies within the slack; every hit MUST also be nearer than the current one. Changes nothing.

Parameters:

- `ray`: Sweep with its slack factor and nearest hit.
- `poly`: Candidate hit with its parameter.

Returns: 1 when the hit is acceptable, otherwise 0.

### CCollision_TestSegmentDisk

```c
s32 CCollision_TestSegmentDisk(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly, CVector3 *point, f32 radius, s32 keep);
```

Tests a segment against a horizontal disk lying on a plane.

Behavior:

- Intersects the segment with the front of poly's plane, applies the acceptance rules and requires the hit to be within radius of point in x and z. With keep, copies poly into the nearest hit.

Parameters:

- `ray`: Sweep with start, end and nearest hit.
- `poly`: Polygon record that holds the plane; its t and hit fields are written.
- `point`: Disk center.
- `radius`: Disk radius.
- `keep`: Non-zero to record the hit.

Returns: 1 when hit, otherwise 0.

### CCollision_ClearResultFlags

```c
void CCollision_ClearResultFlags(void *collisionWork);
```

Empties the contact fields of the current collision result.

Behavior:

- Zeroes instance0, instance88, contactFlags9C, contactFlagsB0, instanceValueC4, typeFC and contactValue through g_collisionCurrentActor.

Parameters:

- `collisionWork`: Not read.

### CCollision_UpdateSurfaceResponseFlags

```c
void CCollision_UpdateSurfaceResponseFlags(ActorMotion *motion, MotionContactResult *contact);
```

Records which special surface class a contact hit.

Behavior:

- Clears motion flags 0xE00, then sets 0x200 for contact flag 0x20000000, else 0x400 for 0x40000000, else 0x800 when the sign bit is set.

Parameters:

- `motion`: Moving object.
- `contact`: Contact result whose flags are read.

### CCollision_UpdateMaterialFlags

```c
void CCollision_UpdateMaterialFlags(ActorMotion *motion, MotionContactResult *contact);
```

Updates a moving object's material state from a contact material.

Behavior:

- Clears flag 0x2000 when 0x1000 is set and always clears 0x38000. When any of flags 0x7000 is set, material 8 sets 0x10000 and material 7 sets 0x8000.

Parameters:

- `motion`: Moving object.
- `contact`: Contact record whose material is read.

### CCollision_UpdateModelSurfaceFlags

```c
void CCollision_UpdateModelSurfaceFlags(void *motionStorage, u16 *surfaceKey);
```

Updates a moving object's material state from a model surface.

Behavior:

- Clears flag 0x2000 when 0x1000 is set and clears 0x38000. When any of flags 0x7000 is set and the model record exists, collision flag 0x400000 sets 0x8000, otherwise material flag 0x80 sets 0x10000.

Parameters:

- `motionStorage`: Collision move frame holding the motion flags.
- `surfaceKey`: Model index pointer passed to Scene_GetModelRecordByIndexPointer.

### CCollision_IsNearerContact

```c
s32 CCollision_IsNearerContact(BoxContactRay *ray, BoxContactPolygon *polygon);
```

Tests whether a box contact would beat the nearest one.

Behavior:

- A contact at or behind the start is rejected when it is kind 7, type 5 or 6 or beyond the slack. Otherwise compares its parameter with the nearest. Changes nothing.

Parameters:

- `ray`: Ray with its slack factor and nearest hit.
- `polygon`: Candidate contact.

Returns: 1 when it is nearer than the nearest hit, otherwise 0.

### CCollision_Initialize

```c
void CCollision_Initialize(void);
```

Sets up the collision system for use.

Behavior:

- Points g_collisionCurrentActor at g_currentActorInstance and applies g_collisionSetupTableResource.

### CCollision_ResetResult

```c
void CCollision_ResetResult(void);
```

Clears the current collision result before a new use.

Behavior:

- Zeroes the hit instances and contact words and sets the part index to -1, through g_collisionCurrentActor.

### CCollision_ApplySetupTable

```c
void CCollision_ApplySetupTable(CCollisionSetup_t *setupTable);
```

Loads the per-kind collision behaviour settings from a setup table.

Behavior:

- For each row until one with a null info pointer, resets the current collision result (part index -1) and copies flags, the three behaviours, gravity, bounce energy and the ground, air and water friction into the row's collision info.

Parameters:

- `setupTable`: Rows terminated by a null m_pCollInfo. g_collisionCurrentActor MUST be set.

---

## Related

- Uses: [Include/Ai/player_layouts](../../../Include/Ai/player_layouts.md), [level_actor](../../../Include/Common/level_actor.md), [output](../../../Include/Common/output.md), [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [sky_postscreenmessage](../../../Include/Sched/sky_postscreenmessage.md)
- Used By: none
- Related Blobs: none
