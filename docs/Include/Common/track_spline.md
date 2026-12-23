<!-- cakeunbake:generated, do not edit by hand -->

[Prev](timing_world.md) | [Up](../../Home.md) | [Next](track_transform_keys.md)

# track_spline

Source: `Include/Common/track_spline.h`

## Data

### struct TrackTimedItemEvent

```c
struct TrackTimedItemEvent
```

No docblock yet.

Behavior:

- Timed track item event with the event time, the side it applies to and an item index.

### struct TriggerStateBitDescriptor

```c
struct TriggerStateBitDescriptor
```

No docblock yet.

Behavior:

- Trigger descriptor with flags, kind, subkind and the index of the persistent trigger state bit.

### struct Tables

```c
struct Tables
```

No docblock yet.

Behavior:

- Partial view of a track owner exposing two trigger state bit descriptor pointers at offset 0x11D0.

### struct TrackOverlayNamedEntry

```c
struct TrackOverlayNamedEntry
```

No docblock yet.

Behavior:

- Track overlay entry with three ids, flags and a 52 byte name string.

### struct SplineNode

```c
struct SplineNode
```

No docblock yet.

Behavior:

- Spline control node with a point, its second derivative, a parameter, a weight and the parameter second derivative.

### struct Spline

```c
struct Spline
```

No docblock yet.

Behavior:

- Spline header with a node size and node count followed by the inline spline node array.

### struct TrackOverlayIdEntry

```c
struct TrackOverlayIdEntry
```

No docblock yet.

Behavior:

- Track overlay entry identified by two ids followed by opaque padding.

### struct RecordMenuProcessTrackItemEvents

```c
struct RecordMenuProcessTrackItemEvents
```

No docblock yet.

Behavior:

- Track item record read by menu event processing with its resource, start and end times and active and pending flags.

### struct ScreenRectangle

```c
struct ScreenRectangle
```

No docblock yet.

Behavior:

- Screen rectangle record exposing its x, y, width and height at offset 0x29C.

### struct SplineSource

```c
struct SplineSource
```

No docblock yet.

Behavior:

- Spline source block with a stride and count followed by inline point or weight data.

### struct SplineTable

```c
struct SplineTable
```

No docblock yet.

Behavior:

- Spline table header holding the number of splines it contains.

### struct SplineSourceCursor

```c
struct SplineSourceCursor
```

No docblock yet.

Behavior:

- Read cursor over a spline source viewed as a header, a point array or a weight array.

## Functions

None.

---

## Related

- Uses: [localdecoderange](localdecoderange.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [track_transform_keys](track_transform_keys.md), [types](../types.md)
- Used By: [teammenu](../Menu/teammenu.md), [Source/Ai/player](../../Source/Ai/player.md), [Source/Engine/scene](../../Source/Engine/scene.md), [track](../../Source/Menu/track.md)
- Related Blobs: none
