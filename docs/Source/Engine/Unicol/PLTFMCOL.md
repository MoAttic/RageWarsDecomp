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

Pointer hazard: corners MUST hold eight CVector3 elements.

Builds the eight world-space corners of a platform's collision shape, enlarged for the actor tested against it.

Behavior:

- Takes the extents from the shape in the platform definition: the radius for kind 1, else half the width and depth, grown by the attachment's radius, base offset and height. Turns the corners by the rest pitch, yaw and rotation and moves them to the platform position. Shape flag 1 puts corners 4 to 7 at the motion record's end height minus its height. Writes g_turretAimSine.

Parameters:

- `obj`: Platform actor.
- `corners`: Receives eight corners; 0 to 3 are the top face, 4 to 7 the bottom face.
- `floor`: Motion record; read only for a shape with flag 1.
- `attachment`: Address of the actor whose radius, height and base offset enlarge the box, or 0 for none.

### CPlatformCollision_PushActorFromBox

```c
void CPlatformCollision_PushActorFromBox(ActorCPlatformCollisionPushActorFromBox *actor, PlatformCollisionEntryOwner *owner, RayCornerBounds *bounds, SurfaceHit *query, CollisionProbe *input);
```

Makes a moving box platform push, crush or carry another actor.

Behavior:

- Moving up, a hit on the top face sweeps the actor onto the surface: a blocked sweep flags both, else it lifts the actor and sets carry flags. Moving down, a bottom face hit flags both. Moving sideways, a side face hit flags the platform and adds its movement to the actor's position1. Writes query and swaps g_collisionCurrentActor to a scratch record while lifting.

Parameters:

- `actor`: Motion record of the moving platform.
- `owner`: Platform actor.
- `bounds`: Box corners from CPlatformCollision_BuildWorldBounds.
- `query`: Surface record to fill with each face.
- `input`: Actor being pushed.

### CPlatformCollision_PushActorFromCylinder

```c
void CPlatformCollision_PushActorFromCylinder(ActorCPlatformCollisionPushActorFromBox *actor, PlatformCollisionEntryOwner *owner, RayCornerBounds *bounds, SurfaceHit *query, CollisionProbe *input);
```

Makes a moving cylinder platform push, crush or carry another actor.

Behavior:

- The radius is the shape radius plus the actor's radius. Moving up, a top disk hit lifts the actor or, when the sweep is blocked, flags both. Moving down, a bottom disk hit flags both. Moving sideways, a wall hit between the top and bottom flags the platform and adds its movement to the actor's position1. Writes query and swaps g_collisionCurrentActor to a scratch record while lifting.

Parameters:

- `actor`: Motion record of the moving platform.
- `owner`: Platform actor.
- `bounds`: Box corners; only the faces and the top and bottom heights are used.
- `query`: Surface record to fill.
- `input`: Actor being pushed.

### CPlatformCollision_TraceShape

```c
void CPlatformCollision_TraceShape(ActorCPlatformCollisionTraceShape *actor, PlatformCollisionEntryOwner *owner);
```

Traces the movement of an actor against a platform's collision shape.

Behavior:

- Does nothing when the actor's collision settings are the first supporting query or are disabled. Otherwise builds the platform bounds enlarged by the actor and tests the actor's segment, per movement direction, against the cylinder wall and end disks (shape kind 1) or the box faces (kind 2). The tests record the nearest hit in the motion record. Other kinds are ignored.

Parameters:

- `actor`: Motion record of the moving actor.
- `owner`: Platform actor.

### CPlatformCollision_ProcessRiderMotion

```c
void CPlatformCollision_ProcessRiderMotion(ActorCPlatformCollisionProcessRiderMotion *actor, struct SourceBarrelUpdateActorController *input);
```

Applies a moving platform to another actor in its way.

Behavior:

- Acts only when the platform's collision settings carry flag 0x40000. Temporarily replaces the motion's previous and position with the actor's position and that position minus the platform delta, builds the bounds, runs the cylinder or box push by shape kind, then restores both values.

Parameters:

- `actor`: Motion record of the moving platform.
- `input`: Actor that the platform may push or carry.

### CPlatformCollision_LiftActorToSurface

```c
void CPlatformCollision_LiftActorToSurface(ActorCPlatformCollisionPushActorFromBox *actor, void *owner, InputCPlatformCollisionLiftActorToSurface *input, SurfaceHit *query);
```

Lifts an actor onto a platform surface, or reports it as blocked.

Behavior:

- Sweeps the actor to the surface height at its x and z plus a clearance, under a scratch g_collisionCurrentActor. A blocked sweep saves the query, sets platform flag 8 and actor flag 0x10. Otherwise it moves the actor's y there, raises a negative floor to 0 and sets carry flags 0x20 (0x60 for a kind 1 actor with flags 0x300000) and contact state 2.

Parameters:

- `actor`: Motion record of the platform.
- `owner`: Platform stored as the actor's owner.
- `input`: Actor to lift.
- `query`: Surface plane to stand on.

### CPlatformCollision_MarkBlocked

```c
void CPlatformCollision_MarkBlocked(void *first, void *second);
```

Flags a platform and the actor it is blocked by.

Behavior:

- Sets flag 8 in the platform motion record and flag 0x10 in the actor's state flags.

Parameters:

- `first`: Motion record of the platform.
- `second`: Actor.

### CPlatformCollision_ApplyMovement

```c
void CPlatformCollision_ApplyMovement(void *platformMotion, void *levelActor);
```

Carries an actor along with a platform.

Behavior:

- Sets flag 8 in the platform motion record and adds its movement to the actor's position1.

Parameters:

- `platformMotion`: Motion record of the platform.
- `levelActor`: Actor to move.

---

## Related

- Uses: [collision_ray](../../../Include/Anim/collision_ray.md), [obj](../../../Include/Common/obj.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [insthdr](../Instance/insthdr.md), [instcol](instcol.md)
- Used By: [wheel](../../Ai/Nav/wheel.md), [player_updateplayercamera](../../Ai/player_updateplayercamera.md), [ai](../../ai.md)
- Related Blobs: none
