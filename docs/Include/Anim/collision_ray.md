<!-- cakeunbake:generated, do not edit by hand -->

[Prev](animation_frame.md) | [Up](../../Home.md) | [Next](../Audio/externs.md)

# collision_ray

Source: `Include/Anim/collision_ray.h`

## Data

### struct Ray180

```c
struct Ray180
```

Ray of a world element collision query.

Behavior:

- A ray collision query reads the sweep of the moving actor and records the nearest hit in the same record.

### struct ElementE8

```c
struct ElementE8
```

Placed scene object as a collision element of a model.

Behavior:

- Ray tests read the element's transform, resource, bounding box and flags through this layout.

### struct Hit8

```c
struct Hit8
```

A ray hit on an element.

Behavior:

- A ray test reports the element it hit and the distance along the ray.

### struct PlatformCollisionEntryOwner

```c
struct PlatformCollisionEntryOwner
```

Platform actor that owns a collision shape.

Behavior:

- Platform collision finds the shape in the definition of the platform actor.

### struct ActorCPlatformCollisionTraceShape

```c
struct ActorCPlatformCollisionTraceShape
```

Sweep of an actor traced against a platform shape.

Behavior:

- The platform trace reads the moving actor, its radius, collision settings and velocity, and records the nearest hit.

### struct EntryC

```c
struct EntryC
```

Collision entry that names a resource and rectangle.

Behavior:

- A collision entry points at its resource and rectangle.

### struct CollisionShapeDefinition

```c
struct CollisionShapeDefinition
```

Definition of a collision shape.

Behavior:

- Collision code reads the shape's kind, radius, half sizes, height and center from this record.

### struct ActorB0

```c
struct ActorB0
```

Moving actor tested against the ceiling of its floor triangle.

Behavior:

- The ceiling test reads the actor height, collision settings and floor triangle from the sweep.

### struct RayCornerBounds

```c
struct RayCornerBounds
```

The eight corners of a bounding box.

Behavior:

- Ray tests receive the box as eight corner points.

### struct SurfaceHit

```c
struct SurfaceHit
```

Collision polygon record of one surface test.

Behavior:

- A surface test fills the polygon and its normal, and the segment tests add the hit parameter and point.

Invariants:

- The layout is that of the contact record inside ActorMotion, from collisionState to interpolated.

### struct ContextB0

```c
struct ContextB0
```

Context shared by the ray traversal callbacks.

Behavior:

- Traversal callbacks read the ray, its endpoints, reach, step and current element from this context.

### struct CollisionProbe

```c
struct CollisionProbe
```

Actor tested against a platform that pushes or lifts it.

Behavior:

- Platform pushing and lifting read the position, velocity and state words of the actor and move it.

### struct ActorCPlatformCollisionPushActorFromBox

```c
struct ActorCPlatformCollisionPushActorFromBox
```

Motion record of a platform that pushes an actor out of a box.

Behavior:

- Pushing reads the platform's sweep and writes its flags and contact record.

### struct ActorCPlatformCollisionProcessRiderMotion

```c
struct ActorCPlatformCollisionProcessRiderMotion
```

Motion record of a platform that carries a rider.

Behavior:

- Rider motion reads the platform owner, collision settings and sweep positions.

### struct InputCPlatformCollisionLiftActorToSurface

```c
struct InputCPlatformCollisionLiftActorToSurface
```

Actor that a platform lifts onto its surface.

Behavior:

- Lifting reads the actor's kind, position, velocity, owner and flags and moves it up.

### struct ModelF0

```c
struct ModelF0
```

Model with its collision elements.

Behavior:

- Ray tests walk the element count and the elements of a model through this layout.

### struct CollisionVertex

```c
struct CollisionVertex
```

One collision vertex.

Behavior:

- Collision code reads the vertex position, clip flags and compressed position pointer from this record.

## Functions

None.

---

## Related

- Uses: [level_actor](../Common/level_actor.md), [motion_step](../Common/motion_step.md), [output](../Common/output.md), [rendersortrecord](../Common/rendersortrecord.md), [resident_event_handler](../Common/resident_event_handler.md), [sharedplayer](../Common/sharedplayer.md), [vector4f](../Common/vector4f.md), [types](../types.md), [cbarrel](../../Source/Ai/cbarrel.md), [graphics_math](../../Source/Engine/graphics_math.md)
- Used By: [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [insthdr](../../Source/Engine/Instance/insthdr.md), [PLTFMCOL](../../Source/Engine/Unicol/PLTFMCOL.md), [polycol](../../Source/Engine/Unicol/polycol.md)
- Related Blobs: none
