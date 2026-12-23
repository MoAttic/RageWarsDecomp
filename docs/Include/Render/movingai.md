<!-- cakeunbake:generated, do not edit by hand -->

[Prev](material_records.md) | [Up](../../Home.md) | [Next](particle_spawninterpolatedtrail.md)

# movingai

Source: `Include/Render/movingai.h`

## Data

### struct MovingPlatformMotionStateView

```c
struct MovingPlatformMotionStateView
```

Motion state of a moving platform.

Behavior:

- Platform motion reads and writes its animation, state, flags, timer, position, throttle, base, shake and phase through this layout.

### struct PathMotionInterpolationState

```c
struct PathMotionInterpolationState
```

Interpolation state of a path follower.

Behavior:

- Path motion reads and writes the next position, the path cursor, the angles, the direction blend, the speed and the pause time through this layout.

### struct Rec

```c
struct Rec
```

Record with two pointers.

Behavior:

- Moving actors read two linked pointers through this layout.

### struct PathMotionActorView

```c
struct PathMotionActorView
```

Actor fields used by path motion.

Behavior:

- Path motion reads and writes the actor's position, input flags and heading through this layout.

### struct PathMotionWaypoint

```c
struct PathMotionWaypoint
```

One waypoint of a path.

Behavior:

- Path motion reads the waypoint's position, heading, flags, arrival radius, blend rate, target speed, angles and pause from this record.

### struct MovingPlatformTrackView

```c
struct MovingPlatformTrackView
```

Track of a moving platform.

Behavior:

- Platform motion reaches the platform intelligence of the track through this layout.

### struct MovingPlatformActorView

```c
struct MovingPlatformActorView
```

Actor fields used by a moving platform.

Behavior:

- Platform motion reads and writes the actor's position, model, track, input flags, yaw and flags through this layout.

## Functions

None.

---

## Related

- Uses: [rec](../Common/rec.md), [sharedplayer](../Common/sharedplayer.md)
- Used By: [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md)
- Related Blobs: none
