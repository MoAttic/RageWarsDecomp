<!-- cakeunbake:generated, do not edit by hand -->

[Prev](argb_color.md) | [Up](../../Home.md) | [Next](audio_effect_chain.md)

# audio_context

Source: `Include/Common/audio_context.h`

## Data

### struct AudioMetadataRecord

```c
struct AudioMetadataRecord
```

Metadata record of the sound bank.

Behavior:

- One 12 byte entry of a metadata section; its layout depends on the section that holds it.

### struct VoiceQueueNode

```c
struct VoiceQueueNode
```

Voice waiting in the context queue.

Behavior:

- Holds the previous and next links of a priority ordered list and the voice record that waits. The list head is a sentinel node inside the context.

### struct GameAudioContext

```c
struct GameAudioContext
```

Global audio context of the game.

Behavior:

- Holds the sound bank, player and voice pool, selected sound state, sequence and instrument data, metadata sections and mix settings.

Invariants:

- The voice pool starts at 0x1DB8 and the spare record is voice 16.

## Functions

None.

---

## Related

- Uses: [albank_s](albank_s.md), [cartridgereadworker](cartridgereadworker.md), [channel_set](channel_set.md), [sound_player_parameter_events](sound_player_parameter_events.md), [types](../types.md), [mutex](../../Source/Engine/Cache/mutex.md)
- Used By: [externs](../Audio/externs.md), [voice_and_spatial_source_views](../Audio/voice_and_spatial_source_views.md), [listnode](listnode.md), [runtime_declarations](runtime_declarations.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md)
- Related Blobs: none
