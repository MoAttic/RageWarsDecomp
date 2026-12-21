<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Plane) | [Up](Home) | [Next](Polycol)

# Pltfmcol

Source: `Include/Engine/Unicol/PLTFMCOL.h`, `Source/Engine/Unicol/PLTFMCOL.c`

## Data

### struct Shape

```c
struct Shape
```

No docblock yet.

## Functions

### CPlatformCollision_BuildWorldBounds

```c
void CPlatformCollision_BuildWorldBounds(char *obj, CVector3 *corners, char *floor, s32 attachment);
```

No docblock yet.

### CPlatformCollision_PushActorFromBox

```c
void CPlatformCollision_PushActorFromBox(ActorCPlatformCollisionPushActorFromBox *actor, PlatformCollisionEntryOwner *owner, RayCornerBounds *bounds, SurfaceHit *query, CollisionProbe *input);
```

No docblock yet.

### CPlatformCollision_PushActorFromCylinder

```c
void CPlatformCollision_PushActorFromCylinder(ActorCPlatformCollisionPushActorFromBox *actor, PlatformCollisionEntryOwner *owner, RayCornerBounds *bounds, SurfaceHit *query, CollisionProbe *input);
```

No docblock yet.

### CPlatformCollision_TraceShape

```c
void CPlatformCollision_TraceShape(ActorCPlatformCollisionTraceShape *actor, PlatformCollisionEntryOwner *owner);
```

No docblock yet.

### CPlatformCollision_ProcessRiderMotion

```c
void CPlatformCollision_ProcessRiderMotion(ActorCPlatformCollisionProcessRiderMotion *actor, struct SourceBarrelUpdateActorController *input);
```

No docblock yet.

### CPlatformCollision_LiftActorToSurface

```c
void CPlatformCollision_LiftActorToSurface(PlatformSavedCollisionQueryView *actor, void *owner, InputCPlatformCollisionLiftActorToSurface *input, SurfaceHit *query);
```

No docblock yet.

### CPlatformCollision_MarkBlocked

```c
void CPlatformCollision_MarkBlocked(void *first, void *second);
```

Set flag 8 in the first object and flag 0x10 in the second.

### CPlatformCollision_ApplyMovement

```c
void CPlatformCollision_ApplyMovement(void *platformMotion, void *levelActor);
```

No docblock yet.

---

## Related

- Uses: [CollisionRay](CollisionRay), [Obj](Obj), [Plane](Plane), [RuntimeDeclarations](RuntimeDeclarations)
- Used By: [Ai](Ai), [PlayerUpdateplayercamera](PlayerUpdateplayercamera), [Wheel](Wheel)
- Related Blobs: none
