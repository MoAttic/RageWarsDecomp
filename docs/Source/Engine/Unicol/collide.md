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

No docblock yet.

### CCollision_TraceActorMotion

```c
s32 CCollision_TraceActorMotion(ActorMotion *object);
```

No docblock yet.

### CCollision_ApplyMotionResponse

```c
s32 CCollision_ApplyMotionResponse(void *actorStorage);
```

No docblock yet.

### CCollision_IntersectSegmentBox

```c
s32 CCollision_IntersectSegmentBox(Ray *ray, Box *box, f32 *out);
```

No docblock yet.

### CCollision_IntersectSegmentRectangle

```c
s32 CCollision_IntersectSegmentRectangle(Ray *ray, CQuatern *rect, f32 *t);
```

No docblock yet.

### accepts

```c
static inline s32 accepts(CapsuleSweep *ray, Polygon *poly);
```

No docblock yet.

### CCollision_TestOffsetPolygon

```c
s32 CCollision_TestOffsetPolygon(CapsuleSweep *ray, CVector3 *offset, f32 radius, Polygon *poly, s32 keep);
```

No docblock yet.

### accepts_ccollision_testraycylinder

```c
static inline s32 accepts_ccollision_testraycylinder(RayCCollisionTestRayCylinder *ray, PolygonCCollisionTestRayCylinder *poly);
```

No docblock yet.

### CCollision_TestRayCylinder

```c
s32 CCollision_TestRayCylinder(RayCCollisionTestRayCylinder *ray, CVector3 *center, f32 radius, f32 top, f32 bottom, s32 clip, PolygonCCollisionTestRayCylinder *poly, s32 keep);
```

No docblock yet.

### CCollision_StoreContactResult

```c
void CCollision_StoreContactResult(Input *contactInput);
```

No docblock yet.

### CCollision_SetSweepRange

```c
void CCollision_SetSweepRange(struct Range *range, f32 low, s32 count, f32 high, f32 extra);
```

No docblock yet.

### CCollision_SetUniformSweepExtent

```c
void CCollision_SetUniformSweepExtent(void *actorMotion, float extent);
```

No docblock yet.

### accepts_ccollision_testsegmentpolygon

```c
static inline s32 accepts_ccollision_testsegmentpolygon(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly);
```

No docblock yet.

### CCollision_ProjectSegmentOntoSurface

```c
void CCollision_ProjectSegmentOntoSurface(CollisionSegmentSurface *segment, struct Query *query);
```

No docblock yet.

### CCollision_ResetContactNormal

```c
void CCollision_ResetContactNormal(void *contactInput);
```

Thin wrapper around CCollision_ClearContactNormal.

### CCollision_ClearContactNormal

```c
void CCollision_ClearContactNormal(void *contactStorage);
```

No docblock yet.

### CCollision_HasMatchingNormal

```c
s32 CCollision_HasMatchingNormal(struct Input *input, PolygonCCollisionTestSegmentPolygon *polygon);
```

No docblock yet.

### CCollision_CopyPolygonNormal

```c
void CCollision_CopyPolygonNormal(void *contactStorage, void *polygonStorage);
```

Copy the polygon's normal into the contact's contact vector.

### CCollision_TestSegmentPolygon

```c
s32 CCollision_TestSegmentPolygon(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly, s32 keep);
```

No docblock yet.

### accepts_ccollision_testsegmentdisk

```c
static inline s32 accepts_ccollision_testsegmentdisk(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly);
```

No docblock yet.

### CCollision_TestSegmentDisk

```c
s32 CCollision_TestSegmentDisk(CapsuleSweep *ray, PolygonCCollisionTestSegmentPolygon *poly, CVector3 *point, f32 radius, s32 keep);
```

No docblock yet.

### CCollision_ClearResultFlags

```c
void CCollision_ClearResultFlags(void *collisionWork);
```

No docblock yet.

### CCollision_UpdateSurfaceResponseFlags

```c
void CCollision_UpdateSurfaceResponseFlags(ActorMotion *motion, MotionContactResult *contact);
```

No docblock yet.

### CCollision_UpdateMaterialFlags

```c
void CCollision_UpdateMaterialFlags(ActorMotion *motion, MotionContactResult *contact);
```

No docblock yet.

### CCollision_UpdateModelSurfaceFlags

```c
void CCollision_UpdateModelSurfaceFlags(void *motionStorage, u16 *surfaceKey);
```

No docblock yet.

### CCollision_IsNearerContact

```c
s32 CCollision_IsNearerContact(BoxContactRay *ray, BoxContactPolygon *polygon);
```

No docblock yet.

### CCollision_Initialize

```c
void CCollision_Initialize(void);
```

No docblock yet.

### CCollision_ResetResult

```c
void CCollision_ResetResult(void);
```

Reset the selected fields of the current global record.

### CCollision_ApplySetupTable

```c
void CCollision_ApplySetupTable(CCollisionSetup_t *setupTable);
```

No docblock yet.

---

## Related

- Uses: [polycol_tracegeometry](../../../Include/Engine/Unicol/Polycol/polycol_tracegeometry.md), [sky_postscreenmessage](../../../Include/Sched/sky_postscreenmessage.md)
- Used By: none
- Related Blobs: none
