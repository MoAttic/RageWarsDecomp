<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_rules.md) | [Up](../../Home.md) | [Next](weaponselect.md)

# soundinfo

Source: `Include/Game/soundinfo.h`

## Data

### struct ScalarSampleOutput

```c
struct ScalarSampleOutput
```

Output of a decoded scalar sample.

Behavior:

- The decoder writes one float value into the first word of the output.

### struct PackedCurveSegment

```c
struct PackedCurveSegment
```

Segment of a packed curve.

Behavior:

- The decoder reads the bit width, base value, value range, bit stream and segment position from this record.

### struct ScalarSampleDecodeState

```c
struct ScalarSampleDecodeState
```

State of the scalar sample decoder.

Behavior:

- The decoder keeps its quantization range, bit stream and bit widths in this state.

### struct Poly

```c
struct Poly
```

Cubic polynomial segment of a curve.

Behavior:

- A curve segment is evaluated from the four coefficients over the given duration.

### struct Curve

```c
struct Curve
```

Curve of packed samples and polynomial segments.

Behavior:

- The curve reads its bit width, base, range, bit stream, polynomial coefficients and segment position from this record.

### struct AnimTrack

```c
struct AnimTrack
```

Animation track with its length and rate.

Behavior:

- Animation code reads the length and the rate of a track through this layout.

### struct AnimRef

```c
struct AnimRef
```

Reference to an animation.

Behavior:

- Animation code reads the id, frame, count, flags, span and data of the reference through this layout.

### struct AnimKeyEntry

```c
struct AnimKeyEntry
```

Position and rotation key of an animation.

Behavior:

- Animation code reads the position and rotation indices of one key from this record.

### struct AnimKeyTable

```c
struct AnimKeyTable
```

Table of animation keys.

Behavior:

- Animation code reads the key entries after the two reserved words.

### struct KeyIndex

```c
struct KeyIndex
```

Key indices of an animation.

Behavior:

- Animation code reads the position and rotation indices from this layout.

### struct PoseTable

```c
struct PoseTable
```

Table of pose values.

Behavior:

- Animation code reads the stride and four pose values from this layout.

## Functions

None.

---

## Related

- Uses: [small_records](../Common/small_records.md), [Include/Common/stream](../Common/stream.md), [types](../types.md)
- Used By: [GAState](../../Source/Engine/Anim/GAState.md), [compressed_motion](../../Source/Engine/Anim/compressed_motion.md), [Source/Engine/Audio/soundinfo](../../Source/Engine/Audio/soundinfo.md)
- Related Blobs: none
