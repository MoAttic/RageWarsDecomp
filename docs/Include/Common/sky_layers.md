<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sharedplayer.md) | [Up](../../Home.md) | [Next](small_records.md)

# sky_layers

Source: `Include/Common/sky_layers.h`

## Data

### struct Host

```c
struct Host
```

No docblock yet.

Behavior:

- Partial view of a sky host actor exposing its stalled flag at offset 0x24 and its speed.

### struct CROMSkyLayer

```c
struct CROMSkyLayer
```

No docblock yet.

Behavior:

- Sky layer definition with texture id, tint and environment colors, spin, scale, phase and throttle rates, alpha and flags.

### struct Effect

```c
struct Effect
```

No docblock yet.

Behavior:

- Sky effect instance with its definition pointer, mask, resource, two angles, timer, velocity, scale and offsets.

### struct ClipView

```c
struct ClipView
```

No docblock yet.

Behavior:

- Camera clip view with index, hidden flag, depth, view projection matrix, five fan vectors and a clip plane.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [gameplay_camera](gameplay_camera.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [sky_postscreenmessage](../Sched/sky_postscreenmessage.md), [cartridge_dma_and_audio_timing_views](../Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../Texture/textload_loadtextureframe.md), [vhandler](../../Source/Engine/Virtual/vhandler.md)
- Related Blobs: none
