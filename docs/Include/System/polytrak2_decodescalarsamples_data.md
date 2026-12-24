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

- The address MUST be advanced by the range's bit width after each read.

### struct TrackBitarrayExpandCurveSamples

```c
struct TrackBitarrayExpandCurveSamples
```

Packed curve that is expanded into one float per frame.

Behavior:

- The curve MUST be initialized before it is sampled.

### struct DecodeArray

```c
struct DecodeArray
```

Array decode parameters.

Behavior:

- Elements MUST be addressed from the base by the range's bit width.

### struct BitFieldSource

```c
struct BitFieldSource
```

Source of a bit field.

Behavior:

- Fields MUST be addressed from the base in steps of the width.

### struct MotionPackHeader

```c
struct MotionPackHeader
```

Header of a compressed motion section.

Behavior:

- Track decoding MUST use the track counts and mode stored here.

### struct PolytrakWordAndTripleRecord

```c
struct PolytrakWordAndTripleRecord
```

A word followed by a triple.

Behavior:

- Both members MUST be stored together.

### struct RootActor

```c
struct RootActor
```

Level actor that receives root motion and frame events.

Behavior:

- Flag 0x08000000 MUST be cleared once the jump to the last frame is handled.

### struct RootClip

```c
struct RootClip
```

Transition record of an animation.

Behavior:

- A loop target of 0xFFFF MUST be treated as no loop.

### struct AngleKeys

```c
struct AngleKeys
```

Angle key section of an animation.

Behavior:

- Keys MUST be read at a frame below the clip's frame count.

### struct PolytrakScalarSampleMetadata

```c
struct PolytrakScalarSampleMetadata
```

Animation state read to pick the frames of a pose.

Behavior:

- Frames MUST NOT be prepared while the handle is not retained.

## Functions

None.

---

## Related

- Uses: [level_actor](../Common/level_actor.md), [localdecoderange](../Common/localdecoderange.md), [runtime_declarations](../Common/runtime_declarations.md), [sharedplayer](../Common/sharedplayer.md), [small_records](../Common/small_records.md)
- Used By: [compressed_motion](../../Source/Engine/Anim/compressed_motion.md)
- Related Blobs: none
