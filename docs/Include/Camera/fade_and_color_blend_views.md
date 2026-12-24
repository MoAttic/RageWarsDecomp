<!-- cakeunbake:generated, do not edit by hand -->

[Prev](collision_sweep_views.md) | [Up](../../Home.md) | [Next](../Common/actor_definition.md)

# fade_and_color_blend_views

Source: `Include/Camera/fade_and_color_blend_views.h`

## Data

### struct ViewFlags

```c
struct ViewFlags
```

Flag word of a view.

Behavior:

- Drawing options MUST be read from this word.

### struct ColorBlendRecord

```c
struct ColorBlendRecord
```

Area record of 0x64 bytes from the level's model section.

Behavior:

- The view color SHOULD ease toward the record's color over its period; held values apply while the player is submerged or stunned.

### struct Overlay

```c
struct Overlay
```

Fade block of a camera record.

Behavior:

- The overlay MUST fade in, hold and fade out without exceeding its maximum alpha. The camera fields before the timer are not described here.

### struct LensFlareEffectState

```c
struct LensFlareEffectState
```

State of a lens flare effect.

Behavior:

- A lens flare MUST draw only while enabled.

### struct ThreeChannels

```c
struct ThreeChannels
```

Camera read for its clear color.

Behavior:

- Screen effects MUST take their color from the camera clear channels.

### struct Rotation

```c
struct Rotation
```

Rotation usable as floats or raw words.

Behavior:

- Copies MAY use the words to avoid floating point moves.

### struct TransformVector

```c
struct TransformVector
```

Vector usable as floats or raw words.

Behavior:

- Copies MAY use the words to avoid floating point moves.

## Functions

None.

---

## Related

- Uses: [gameplay_camera](../Common/gameplay_camera.md), [sharedplayer](../Common/sharedplayer.md)
- Used By: [gsky](../../Source/Camera/gsky.md), [ai](../../Source/ai.md)
- Related Blobs: none
