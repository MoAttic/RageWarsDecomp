<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Ppdecom/early_register_tables.md) | [Up](../../../Home.md) | [Next](accepts.md)

# PLTFMCOL

Source: `Include/Engine/Unicol/PLTFMCOL.h`, `Source/Engine/Unicol/PLTFMCOL.c`

## Data

### struct Shape

```c
struct Shape
```

Collision shape flags.

Behavior:

- Holds the flag word and an enabled byte.

## Functions

### CPlatformCollision_BuildWorldBounds

```c
void CPlatformCollision_BuildWorldBounds(char *obj, CVector3 *corners, char *floor, s32 attachment);
```

Builds the eight world corners of a platform's collision shape.

Behavior:

- Transforms the platform shape's local corners by the platform's position and rotation into the corner array. For a shape with flag 1 it sets the four bottom corners to the lower height of the floor actor.

Parameters:

- `obj`: Platform.
- `corners`: Receives the eight corners.
- `floor`: Actor that stands on the platform.
- `attachment`: Attachment value of the platform.

### CPlatformCollision_PushActorFromBox

```c
void CPlatformCollision_PushActorFromBox(ActorCPlatformCollisionPushActorFromBox *actor, PlatformCollisionEntryOwner *owner, RayCornerBounds *bounds, SurfaceHit *query, CollisionProbe *input);
```

Pushes an actor out of a box shaped platform.

Behavior:

- Tests the actor's movement against the box faces that it moves into. When the segment hits a face it sets the push flag 8 and adds the actor's movement to the rider's motion.

Parameters:

- `actor`: Moving actor.
- `owner`: Platform entry owner.
- `bounds`: Box corners.
- `query`: Contact query.
- `input`: Rider probe.

### CPlatformCollision_PushActorFromCylinder

```c
void CPlatformCollision_PushActorFromCylinder(ActorCPlatformCollisionPushActorFromBox *actor, PlatformCollisionEntryOwner *owner, RayCornerBounds *bounds, SurfaceHit *query, CollisionProbe *input);
```

Pushes an actor out of a cylinder shaped platform.

Behavior:

- Computes the cylinder radius with the rider's radius and tests the actor's movement against the cylinder and the end disks. When it hits it sets the push flag 8 and adds the actor's movement to the rider's motion.

Parameters:

- `actor`: Moving actor.
- `owner`: Platform entry owner.
- `bounds`: Cylinder corners.
- `query`: Contact query.
- `input`: Rider probe.

### CPlatformCollision_TraceShape

```c
void CPlatformCollision_TraceShape(ActorCPlatformCollisionTraceShape *actor, PlatformCollisionEntryOwner *owner);
```

Traces the movement of an actor against a platform's collision shape.

Behavior:

- Skips the supporting query and disabled shapes. It builds the platform's world bounds and, by the shape kind, tests the actor's segment against the box faces, the cylinder or a single face.

Parameters:

- `actor`: Moving actor.
- `owner`: Platform entry owner.

### CPlatformCollision_ProcessRiderMotion

```c
void CPlatformCollision_ProcessRiderMotion(ActorCPlatformCollisionProcessRiderMotion *actor, struct SourceBarrelUpdateActorController *input);
```

Processes the motion of an actor that rides a platform.

Behavior:

- When the platform's flags 0x40000 are set it moves the actor's previous and current positions by the platform's movement and traces the platform's box or cylinder. It restores the saved positions.

Parameters:

- `actor`: Rider motion.
- `input`: Platform controller.

### CPlatformCollision_LiftActorToSurface

```c
void CPlatformCollision_LiftActorToSurface(ActorCPlatformCollisionPushActorFromBox *actor, void *owner, InputCPlatformCollisionLiftActorToSurface *input, SurfaceHit *query);
```

Lifts an actor to the surface of a platform.

Behavior:

- Under a saved collision context it reads the surface height at the actor's position. It compares the platform's reach, radius and height against the surface and, when the actor stands on it, raises the actor to the surface, sets the carry flags and updates the rider's flags.

Parameters:

- `actor`: Platform saved query.
- `owner`: Platform owner.
- `input`: Lift input.
- `query`: Surface query.

### CPlatformCollision_MarkBlocked

```c
void CPlatformCollision_MarkBlocked(void *first, void *second);
```

Set flag 8 in the first object and flag 0x10 in the second.

Behavior:

- Sets flag 8 on the platform and flag 0x10 on the rider.

Parameters:

- `first`: Platform.
- `second`: Rider.

### CPlatformCollision_ApplyMovement

```c
void CPlatformCollision_ApplyMovement(void *platformMotion, void *levelActor);
```

Applies a platform's movement to a rider.

Behavior:

- Sets flag 8 on the platform and adds its movement to the rider's second position.

Parameters:

- `platformMotion`: Platform motion.
- `levelActor`: Rider.

---

## Related

- Uses: [collision_ray](../../../Include/Anim/collision_ray.md), [obj](../../../Include/Common/obj.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [insthdr](../Instance/insthdr.md), [instcol](instcol.md)
- Used By: [wheel](../../Ai/Nav/wheel.md), [player_updateplayercamera](../../Ai/player_updateplayercamera.md), [ai](../../ai.md)
- Related Blobs: none
