<!-- cakeunbake:generated, do not edit by hand -->

[Prev](collision_sweep_views.md) | [Up](../../Home.md) | [Next](../Common/active.md)

# fade_and_color_blend_views

Source: `Include/Camera/fade_and_color_blend_views.h`

## Data

### struct ViewFlags

```c
struct ViewFlags
```

The flag word of a view.

Behavior:

- A view's drawing options are read from this flag word.

### struct ColorBlendRecord

```c
struct ColorBlendRecord
```

A color keyframe of an area's environment.

Behavior:

- The view color changes toward the keyframe color over its period, and a held color keeps it steady.

### struct Overlay

```c
struct Overlay
```

A screen overlay with its fade timings.

Behavior:

- An overlay fades in, holds and fades out by the timings stored here and never gets more opaque than its maximum.

### struct LensFlareEffectState

```c
struct LensFlareEffectState
```

The state of a lens flare effect.

Behavior:

- A lens flare is shown or hidden by its enabled word, and its scale and angle start from defaults.

### struct ThreeChannels

```c
struct ThreeChannels
```

Three color channels of a screen effect.

Behavior:

- A screen effect takes its red, green and blue values from these three bytes.

### struct Rotation

```c
struct Rotation
```

A rotation of four floats that can also be read as four words.

Behavior:

- The same rotation can be handled as numbers or copied as raw words.

### struct TransformVector

```c
struct TransformVector
```

A vector that can also be read as three words.

Behavior:

- The same vector can be handled as numbers or copied as raw words.

## Functions

None.

---

## Related

- Uses: [gameplay_camera](../Common/gameplay_camera.md), [sharedplayer](../Common/sharedplayer.md)
- Used By: [gsky](../../Source/Camera/gsky.md), [ai](../../Source/ai.md)
- Related Blobs: none
