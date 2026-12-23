<!-- cakeunbake:generated, do not edit by hand -->

[Prev](animation_frame.md) | [Up](../../Home.md) | [Next](../Audio/audio_chooseweightedsoundvariant.md)

# collision_ray

Source: `Include/Anim/collision_ray.h`

## Data

### struct Ray180

```c
struct Ray180
```

Collision ray with its reach, radius and hit results.

Behavior:

- A ray collision query reads the ray's start, end, radius and flags and writes the nearest hit through this layout.

### struct ElementE8

```c
struct ElementE8
```

One collision element of a model.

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

Owner of the platform collision entries.

Behavior:

- Platform collision finds its entry array through the owner.

### struct ActorCPlatformCollisionTraceShape

```c
struct ActorCPlatformCollisionTraceShape
```

Actor fields used to trace a platform's collision shape.

Behavior:

- The platform trace reads the owner, radius, shape and movement of the actor through this layout.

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

### struct PlatformCollisionQuery

```c
struct PlatformCollisionQuery
```

Query record of platform collision.

Behavior:

- A platform collision query carries its result words, the owner and the entry index.

### struct PlatformHeightView

```c
struct PlatformHeightView
```

Cylinder radius used for platform height.

Behavior:

- Platform height tests read the cylinder radius through this layout.

### struct Footprint

```c
struct Footprint
```

Four corner footprint of an object.

Behavior:

- Collision code reads the four footprint corners and the winding of the footprint.

### struct ActorB0

```c
struct ActorB0
```

Actor fields used by collision.

Behavior:

- Collision code reads the actor's height, flag pointer and data pointer through this layout.

### struct PlatformRadiusMovementView

```c
struct PlatformRadiusMovementView
```

Radius and movement of a platform actor.

Behavior:

- Platform code reads the actor's radius and movement vector through this layout.

### struct PlatformMovementView

```c
struct PlatformMovementView
```

Movement vector of a platform actor.

Behavior:

- Platform code reads the actor's movement vector through this layout.

### struct RayCornerBounds

```c
struct RayCornerBounds
```

The eight corners of a bounding box.

Behavior:

- Ray tests receive the box as eight corner points.

### struct CollisionKindValueRecord

```c
struct CollisionKindValueRecord
```

Collision record of a kind and a value.

Behavior:

- Collision code reads the kind and the value of an entry from this record.

### struct RayEntryBlock

```c
struct RayEntryBlock
```

Block that holds a collision kind and value entry.

Behavior:

- Collision code finds a kind and value entry after the block header.

### struct SurfaceHit

```c
struct SurfaceHit
```

Result of a surface test.

Behavior:

- A surface test reports whether it hit, the hit point, the surface normal and the input and index it tested.

### struct PlatformSavedCollisionQueryView

```c
struct PlatformSavedCollisionQueryView
```

Platform fields that hold a saved collision query.

Behavior:

- Platform code reads the flags and the saved surface hit through this layout.

### struct CollisionKindRecord

```c
struct CollisionKindRecord
```

Collision record with its kind.

Behavior:

- Collision code reads the kind of a record through this layout.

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

Probe record used for collision queries.

Behavior:

- A probe carries a position, a floor height, an owner and two flag words for the query.

### struct QueryE0

```c
struct QueryE0
```

Query record with four vectors and a result.

Behavior:

- A query carries its input vectors and writes the result vector, the input and the index.

### struct ActorCPlatformCollisionPushActorFromBox

```c
struct ActorCPlatformCollisionPushActorFromBox
```

Actor fields used when a platform pushes an actor out of a box.

Behavior:

- Pushing reads the actor's flags and writes its movement and saved surface hit through this layout.

### struct PlatformActivityPhaseView

```c
struct PlatformActivityPhaseView
```

Top and bottom of a platform's activity range.

Behavior:

- Platform code reads the top and the bottom of the range through this layout.

### struct ActorCPlatformCollisionProcessRiderMotion

```c
struct ActorCPlatformCollisionProcessRiderMotion
```

Actor fields used to carry a rider with a platform.

Behavior:

- Rider motion reads the actor's owner, flags and previous, current and delta positions through this layout.

### struct InputCPlatformCollisionLiftActorToSurface

```c
struct InputCPlatformCollisionLiftActorToSurface
```

Input record of lifting an actor to a surface.

Behavior:

- Lifting reads the actor's kind, position, floor height, owner and flags from this record.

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

- Uses: [output](../Common/output.md), [rendersortrecord](../Common/rendersortrecord.md), [resident_event_handler](../Common/resident_event_handler.md), [sharedplayer](../Common/sharedplayer.md), [vector4f](../Common/vector4f.md), [types](../types.md), [cbarrel](../../Source/Ai/cbarrel.md)
- Used By: [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [PLTFMCOL](../../Source/Engine/Unicol/PLTFMCOL.md), [plane](../../Source/Engine/Unicol/plane.md), [polycol](../../Source/Engine/Unicol/polycol.md)
- Related Blobs: none
