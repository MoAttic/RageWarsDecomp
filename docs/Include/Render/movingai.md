<!-- cakeunbake:generated, do not edit by hand -->

[Prev](material_color_and_fog_views.md) | [Up](../../Home.md) | [Next](particle_spawninterpolatedtrail.md)

# movingai

Source: `Include/Render/movingai.h`

## Data

### struct PathMotionInterpolationState

```c
struct PathMotionInterpolationState
```

The motion state of a path follower with its path interpolation words laid over it.

Behavior:

- Path motion keeps the next position in motion.carried, the path cursor in motion.routeMode, the two extra angles in motion.yaw and motion.pitch and its direction blend, speed and pause in the overlay at 0x140.

### struct Rec

```c
struct Rec
```

The per actor draw context handed to a draw callback.

Behavior:

- The animated variant draw stores the variant model in first and second before drawing its shadow.

### struct PathMotionWaypoint

```c
struct PathMotionWaypoint
```

One 0x38 byte record of section 1 of a platform route.

Behavior:

- Path motion reads the waypoint's position, heading, flags, arrival radius, blend rate, target speed, angles and pause from this record. Route tracking reads its position, room, heading and flags, and the nearest frame search compares its position.

### struct PathMotionWaypointSet

```c
struct PathMotionWaypointSet
```

Section 1 of a platform route.

Behavior:

- Holds the byte stride of one waypoint, the number of waypoints, and the first waypoint.

## Functions

None.

---

## Related

- Uses: [rec](../Common/rec.md), [sharedplayer](../Common/sharedplayer.md), [vector](../Common/vector.md)
- Used By: [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [portal](../../Source/Ai/Nav/portal.md), [cbarrel](../../Source/Ai/cbarrel.md), [playerai](../../Source/Ai/playerai.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Related Blobs: none
