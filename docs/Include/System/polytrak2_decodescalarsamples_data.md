<!-- cakeunbake:generated, do not edit by hand -->

[Prev](engine_data_source.md) | [Up](../../Home.md) | [Next](timed_effect_and_item_menu_views.md)

# polytrak2_decodescalarsamples_data

Source: `Include/System/polytrak2_decodescalarsamples_data.h`

## Data

### struct LocalDecodeRange

```c
struct LocalDecodeRange
```

Bit address and quantization range of a decode.

Behavior:

- The scalar decoder reads the bit address and the range from this record.

### struct TrackBitarrayExpandCurveSamples

```c
struct TrackBitarrayExpandCurveSamples
```

Track fields used to expand curve samples.

Behavior:

- The curve expansion reads the keys and the stride through this layout.

### struct DecodeArray

```c
struct DecodeArray
```

Array decode parameters.

Behavior:

- The decoder reads the base, the range and the count from this record.

### struct BitFieldSource

```c
struct BitFieldSource
```

Source of a bit field.

Behavior:

- The decoder reads the base and the width of the field from this record.

### struct MotionPackHeader

```c
struct MotionPackHeader
```

Header of a motion pack.

Behavior:

- The motion decoder reads the header's values and counts through this layout.

### struct PolytrakWordAndTripleRecord

```c
struct PolytrakWordAndTripleRecord
```

A word followed by a triple.

Behavior:

- The decoder reads a word and a triple of values through this layout.

### struct RootActor

```c
struct RootActor
```

Root actor flags.

Behavior:

- The motion decoder reads the flags of the root actor through this layout.

### struct RootClip

```c
struct RootClip
```

Clip of a root animation.

Behavior:

- The motion decoder reads the count, loop start and rate of the clip from this record.

### struct AngleKeys

```c
struct AngleKeys
```

Angle keys of an animation.

Behavior:

- The motion decoder reads the angle keys after the eight byte header.

### struct PolytrakScalarSampleMetadata

```c
struct PolytrakScalarSampleMetadata
```

Metadata of the scalar samples of an animation.

Behavior:

- The decoder reads the frame position, the frame count, the loop start and the animation handle from this record.

## Functions

None.

---

## Related

- Uses: [localdecoderange](../Common/localdecoderange.md), [runtime_declarations](../Common/runtime_declarations.md), [sharedplayer](../Common/sharedplayer.md), [small_records](../Common/small_records.md)
- Used By: [compressed_motion](../../Source/Engine/Anim/compressed_motion.md)
- Related Blobs: none
