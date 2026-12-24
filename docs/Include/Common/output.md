<!-- cakeunbake:generated, do not edit by hand -->

[Prev](osviscale.md) | [Up](../../Home.md) | [Next](packed.md)

# output

Source: `Include/Common/output.h`

## Data

### struct Polygon

```c
struct Polygon
```

Collision polygon record of one surface test.

Behavior:

- Holds one candidate polygon with its surface response, up to four vertices and the hit found on it.

Invariants:

- The layout is that of the contact record inside ActorMotion, from collisionState to interpolated.

### struct Ray

```c
struct Ray
```

Ray of a segment against box or rectangle test.

Behavior:

- Gives the box tests the start, end and velocity of a moving actor's sweep and its nearest hit fraction.

### struct CapsuleSweep

```c
struct CapsuleSweep
```

The sweep of a moving actor as the polygon tests see it.

Behavior:

- Holds the sweep extents, settings, end points and the nearest polygon hit found so far.

Invariants:

- The layout is that of ActorMotion up to its contact record, which nearest covers.

### struct Input

```c
struct Input
```

Trace state whose contact the collision result is filled from.

Behavior:

- Gives contact publication the contact record of a finished sweep.

### struct Range

```c
struct Range
```

Sweep extents at the start of a moving actor's sweep.

Behavior:

- The sweep range setup stores the actor's dimensions here.

Invariants:

- The layout is that of the first words of ActorMotion.

### struct CCollisionResults

```c
struct CCollisionResults
```

Results of a collision move.

Behavior:

- Contact publication records the struck actors, contact points, flags and values here.

### struct CollisionSegmentSurface

```c
struct CollisionSegmentSurface
```

A moving actor's sweep as the ground projection sees it.

Behavior:

- The projection moves the sweep end along the ground and damps the actor's velocity.

## Functions

None.

---

## Related

- Uses: [motion_step](motion_step.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [sky_postscreenmessage](../Sched/sky_postscreenmessage.md), [collision_records](../World/collision_records.md), [types](../types.md)
- Used By: [collision_ray](../Anim/collision_ray.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [turretai](../../Source/Ai/Enemies/turretai.md), [Source/Ai/Nav/player](../../Source/Ai/Nav/player.md), [cbarrel](../../Source/Ai/cbarrel.md), [nav](../../Source/Ai/nav.md), [Source/Ai/player](../../Source/Ai/player.md), [gsky](../../Source/Camera/gsky.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [collide](../../Source/Engine/Unicol/collide.md), [instcol](../../Source/Engine/Unicol/instcol.md), [events](../../Source/Engine/events.md), [track](../../Source/Menu/track.md)
- Related Blobs: none
