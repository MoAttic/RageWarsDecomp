<!-- cakeunbake:generated, do not edit by hand -->

[Prev](texture_request.md) | [Up](../../Home.md) | [Next](track_spline.md)

# timing_world

Source: `Include/Common/timing_world.h`

## Data

### struct TimingWorld

```c
struct TimingWorld
```

Frontend timing world with the screen message viewport, elapsed time, mode transitions and fade.

Behavior:

- The frame timing code advances it once per frame.

### struct FrameCallback

```c
struct FrameCallback
```

Frame callback table.

Behavior:

- Holds a draw callback followed by the two other state dispatch slots.

## Functions

None.

---

## Related

- Uses: [gameplay_camera](gameplay_camera.md), [textlayermetrics](textlayermetrics.md), [types](../types.md)
- Used By: [Source/Engine/session](../../Source/Engine/session.md)
- Related Blobs: none
