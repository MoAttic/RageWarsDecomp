<!-- cakeunbake:generated, do not edit by hand -->

[Prev](song_player_views.md) | [Up](../../Home.md) | [Next](voice_and_spatial_source_views.md)

# synth_player_and_voice_records

Source: `Include/Audio/synth_player_and_voice_records.h`

## Data

### struct ALPlayer_s14

```c
struct ALPlayer_s14
```

Client of the audio synthesizer in a timed list.

Behavior:

- The synthesizer calls the player's handler when its call time arrives, and keeps the samples left until then.

### struct AudioVoiceChannelFilterView

```c
struct AudioVoiceChannelFilterView
```

Voice channel filter link.

Behavior:

- A filter points at its source and its handler and parameter setter.

### struct AudioAllocatedPhysicalVoiceView

```c
struct AudioAllocatedPhysicalVoiceView
```

Physical voice that has been allocated.

Behavior:

- The voice allocator reads the node, the voice, the channel knob and the offset through this layout.

## Functions

None.

---

## Related

- Uses: [small_records](../Common/small_records.md), [types](../types.md)
- Used By: [audio_voice_allocation](../Common/audio_voice_allocation.md), [contreadformat](../Common/contreadformat.md)
- Related Blobs: none
