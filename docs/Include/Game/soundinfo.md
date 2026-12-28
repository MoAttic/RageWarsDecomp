<!-- cakeunbake:generated, do not edit by hand -->

[Prev](attack_selectweightedattackbehavior.md) | [Up](../../Home.md) | [Next](weaponselect.md)

# soundinfo

Source: `Include/Game/soundinfo.h`

## Data

### struct ScalarSampleOutput

```c
struct ScalarSampleOutput
```

One four component frame seen from the component being decoded.

Behavior:

- The decoder MUST write only value and step one whole frame per sample.

### struct PackedCurveSegment

```c
struct PackedCurveSegment
```

Segment of a packed curve.

Behavior:

- A segment MUST be decoded before its coefficients are evaluated.

### struct ScalarSampleDecodeState

```c
struct ScalarSampleDecodeState
```

State of the scalar sample decoder.

Behavior:

- The range MUST be read before any sample is unpacked.

### struct Poly

```c
struct Poly
```

Cubic polynomial segment of a curve.

Behavior:

- The value MUST be evaluated as a + bt + ct^2 + dt^3.

### struct Curve

```c
struct Curve
```

Curve of packed samples and polynomial segments.

Behavior:

- Coefficients MUST be reloaded when the segment changes.

### struct AnimRef

```c
struct AnimRef
```

Playback reference to an animation resource.

Behavior:

- The data handle MUST be retained before the sampled fields are used.

### struct AnimKeyEntry

```c
struct AnimKeyEntry
```

Track indices of one node.

Behavior:

- An index of -1 MUST select the node's initial pose.

### struct AnimKeyTable

```c
struct AnimKeyTable
```

Per node track index section of an animation.

Behavior:

- Entries MUST be indexed by node.

### struct KeyIndex

```c
struct KeyIndex
```

Track index section seen from one entry.

Behavior:

- Callers MUST advance the base by the entry stride before reading an index.

## Functions

None.

---

## Related

- Uses: [small_records](../Common/small_records.md), [Include/Common/stream](../Common/stream.md), [types](../types.md)
- Used By: [GAState](../../Source/Engine/Anim/GAState.md), [compressed_motion](../../Source/Engine/Anim/compressed_motion.md), [Source/Engine/Audio/soundinfo](../../Source/Engine/Audio/soundinfo.md)
- Related Blobs: none
