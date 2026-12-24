<!-- cakeunbake:generated, do not edit by hand -->

[Prev](label.md) | [Up](../../Home.md) | [Next](lens_flare.md)

# legacy_collision_actor

Source: `Include/Common/legacy_collision_actor.h`

## Data

### struct Shared_CollisionActor

```c
struct Shared_CollisionActor
```

No docblock yet.

Behavior:

- Actor record used by collision movement, holding type, position, room, vertical velocity, ground height, contact data, angle and status.

Invariants:

- The layout is that of the first 0x104 bytes of LevelActor.

### struct Shared_CollisionProbeState

```c
struct Shared_CollisionProbeState
```

No docblock yet.

Behavior:

- Collision probe state holding a flag word and six result words filled by the collision sweep.

### struct Shared_CollisionSurface

```c
struct Shared_CollisionSurface
```

No docblock yet.

Behavior:

- Collision surface record holding the surface identifier and its flag half word.

### struct Shared_CollisionMoveFrame

```c
struct Shared_CollisionMoveFrame
```

No docblock yet.

Behavior:

- Working frame of one collision move, holding the actor, sweep reach, start and target points, hit data, probe words and the resulting position.

Invariants:

- The first 0x1B0 bytes have the layout of ActorMotion and the ground record at 0x1B0 that of SurfaceHit.

## Functions

None.

---

## Related

- Uses: [box_contact](box_contact.md), [vector](vector.md), [types](../types.md)
- Used By: [collision_sweep_views](../Camera/collision_sweep_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md)
- Related Blobs: none
