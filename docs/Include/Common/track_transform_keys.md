<!-- cakeunbake:generated, do not edit by hand -->

[Prev](track_spline.md) | [Up](../../Home.md) | [Next](trigger_and_float_value_operations.md)

# track_transform_keys

Source: `Include/Common/track_transform_keys.h`

## Data

### struct TrackTransformKey

```c
struct TrackTransformKey
```

A camera spline node of a track clip.

Behavior:

- Keys of one clip MUST be ordered by time.

### struct PositionKey

```c
struct PositionKey
```

A keyframe with a position or colour triple and a time.

Behavior:

- Keys MUST be ordered by time.

### struct TrackResourceEntry

```c
struct TrackResourceEntry
```

One cinema directory entry with its ids, name and playback settings.

Behavior:

- Loading a track MUST copy the whole entry into the track context.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [shared_optionsscreen](shared_optionsscreen.md), [track_spline](track_spline.md), [track_tables](../Menu/track_tables.md)
- Related Blobs: none
