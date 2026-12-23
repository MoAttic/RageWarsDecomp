<!-- cakeunbake:generated, do not edit by hand -->

[Prev](externs.md) | [Up](../../Home.md) | [Next](sequence_timing_records.md)

# list_and_channel_views

Source: `Include/Audio/list_and_channel_views.h`

## Data

### struct Lists

```c
struct Lists
```

Two pending flag lists.

Behavior:

- Audio code walks the first and second pending flag lists through this layout.

### struct AudioSpatialVoiceManagerView

```c
struct AudioSpatialVoiceManagerView
```

Spatial voice manager fields.

Behavior:

- The manager keeps its scene and its active and free voice link lists in this layout.

### struct AudioVoiceListLinks

```c
struct AudioVoiceListLinks
```

Previous and next links of a voice list.

Behavior:

- Voice lists chain their nodes through these two pointers.

### struct AudioSoundCell

```c
struct AudioSoundCell
```

One sound cell of the audio scene.

Behavior:

- Audio code reads the cell's index, texture, sequence and frame from this record.

### struct AudioPriorityQueueManagerView

```c
struct AudioPriorityQueueManagerView
```

Priority queue manager fields.

Behavior:

- The manager keeps its scene and its active and free queues of prioritized sounds in this layout.

### struct LinkPair

```c
struct LinkPair
```

A pair of link pointers.

Behavior:

- Code that passes two linked resources at once uses this pair.

### struct Bytes12

```c
struct Bytes12
```

A block of twelve raw bytes.

Behavior:

- Code that copies twelve bytes at a time treats the span as one value.

### struct ChannelPitchMotionView

```c
struct ChannelPitchMotionView
```

Channel fields that drive pitch motion.

Behavior:

- Channel code reads the motion, angles, pitch and pitch step and the preset word through this layout.

## Functions

None.

---

## Related

- Uses: [listnode](../Common/listnode.md), [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md)
- Used By: [audioworld](../../Source/Engine/Audio/audioworld.md)
- Related Blobs: none
