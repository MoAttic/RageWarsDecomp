<!-- cakeunbake:generated, do not edit by hand -->

[Prev](model_tree_region_operations.md) | [Up](../../Home.md) | [Next](mtx.md)

# motion_step

Source: `Include/Common/motion_step.h`

## Data

### struct MotionContactResult

```c
struct MotionContactResult
```

No docblock yet.

Behavior:

- Contact result that begins at ActorMotion.collisionState, also passed by the collision resolver to the contact flag helpers.

### struct ActorMotion

```c
struct ActorMotion
```

No docblock yet.

Behavior:

- Movement solver state of one actor, with its sweep extents, start and end points, velocity, contacts, bounds and interpolated position.

## Functions

None.

---

## Related

- Uses: [ccollisioninfo2_t](ccollisioninfo2_t.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [collision_sweep_views](../Camera/collision_sweep_views.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md)
- Related Blobs: none
