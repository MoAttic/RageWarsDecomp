<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loadout.md) | [Up](../../Home.md) | [Next](manager.md)

# localdecoderange

Source: `Include/Common/localdecoderange.h`

## Data

### struct Anim

```c
struct Anim
```

Playback state of one animation track.

Behavior:

- The resource MUST be resident before the frame fields are sampled.

### struct Pack

```c
struct Pack
```

Header of a packed resource.

Behavior:

- Offsets MUST be measured from the start of the pack.

### struct CGameAnimateState_t

```c
struct CGameAnimateState_t
```

Playback state of a game animation.

Behavior:

- The animation data MUST be resident before it is advanced.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [Include/Common/stream](stream.md), [types](../types.md)
- Used By: [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [track_spline](track_spline.md), [polytrak2_decodescalarsamples_data](../System/polytrak2_decodescalarsamples_data.md), [compressed_motion](../../Source/Engine/Anim/compressed_motion.md)
- Related Blobs: none
