<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loadout.md) | [Up](../../Home.md) | [Next](manager.md)

# localdecoderange

Source: `Include/Common/localdecoderange.h`

## Data

### struct Anim

```c
struct Anim
```

No docblock yet.

Behavior:

- Tracks playback of one animation, with the current and next frame, frame count, blend flag and resource pointer.

### struct Pack

```c
struct Pack
```

No docblock yet.

Behavior:

- Header of a packed resource holding an entry count followed by the offset of each entry.

### struct CGameAnimateState_t

```c
struct CGameAnimateState_t
```

No docblock yet.

Behavior:

- Playback state of a game animation with a float time, current and next frame, frame count and resource pointer.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [Include/Common/stream](stream.md), [types](../types.md)
- Used By: [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [track_spline](track_spline.md), [polytrak2_decodescalarsamples_data](../System/polytrak2_decodescalarsamples_data.md), [compressed_motion](../../Source/Engine/Anim/compressed_motion.md)
- Related Blobs: none
