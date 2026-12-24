<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sharedplayer.md) | [Up](../../Home.md) | [Next](small_records.md)

# sky_layers

Source: `Include/Common/sky_layers.h`

## Data

### struct Host

```c
struct Host
```

Camera that hosts a sky rotor.

Behavior:

- A boost MUST apply only while bob is not suppressed; height scaling uses the camera position.

### struct CROMSkyLayer

```c
struct CROMSkyLayer
```

Sky layer definition loaded from the level.

Behavior:

- Flag 1 MUST scale depth by host height and flag 2 MUST place the layer at the floor limit.

### struct Effect

```c
struct Effect
```

Sky layer runtime record being initialized.

Behavior:

- Initialization MUST clear the scroll, throttle and phase before the layer updates.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [gameplay_camera](gameplay_camera.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [sky_postscreenmessage](../Sched/sky_postscreenmessage.md), [cartridge_dma_and_audio_timing_views](../Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../Texture/textload_loadtextureframe.md), [vhandler](../../Source/Engine/Virtual/vhandler.md)
- Related Blobs: none
