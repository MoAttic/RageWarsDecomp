<!-- cakeunbake:generated, do not edit by hand -->

[Prev](model_tree_region_operations.md) | [Up](../../Home.md) | [Next](mtx.md)

# motion_step

Source: `Include/Common/motion_step.h`

## Data

### struct MotionContactResult

```c
struct MotionContactResult
```

Contact words at the start of the contact record of a moving object.

Behavior:

- Contact result that begins at ActorMotion.collisionState, also passed by the collision resolver to the contact flag helpers.

### struct ActorMotion

```c
struct ActorMotion
```

State of one swept movement of an actor.

Behavior:

- Movement solver state of one actor, with its sweep extents, start and end points, velocity, contact record, bounds and interpolated position.

Invariants:

- The words from collisionState to interpolated form one collision polygon record that the segment tests write.

## Functions

None.

---

## Related

- Uses: [box_contact](box_contact.md), [ccollisioninfo2_t](ccollisioninfo2_t.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [collision_ray](../Anim/collision_ray.md), [collision_sweep_views](../Camera/collision_sweep_views.md), [output](output.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md)
- Related Blobs: none
