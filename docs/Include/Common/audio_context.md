<!-- cakeunbake:generated, do not edit by hand -->

[Prev](argb_color.md) | [Up](../../Home.md) | [Next](audio_effect_chain.md)

# audio_context

Source: `Include/Common/audio_context.h`

## Data

### struct AudioMetadataRecord

```c
struct AudioMetadataRecord
```

No docblock yet.

Behavior:

- One 12 byte entry of a metadata section of the sound bank.

### struct VoiceQueueNode

```c
struct VoiceQueueNode
```

No docblock yet.

Behavior:

- Voice waiting in the context queue. Holds previous and next links and the priority, and the queue head is a sentinel node inside the context.

### struct GameAudioContext

```c
struct GameAudioContext
```

No docblock yet.

Behavior:

- Global audio context of the game. Holds the sound bank, player and voice pool, selected sound state, sequence and instrument data, metadata sections and mix settings.

## Functions

None.

---

## Related

- Uses: [albank_s](albank_s.md), [cartridgereadworker](cartridgereadworker.md), [channel_set](channel_set.md), [sound_player_parameter_events](sound_player_parameter_events.md), [types](../types.md), [mutex](../../Source/Engine/Cache/mutex.md)
- Used By: [externs](../Audio/externs.md), [voice_and_spatial_source_views](../Audio/voice_and_spatial_source_views.md), [runtime_declarations](runtime_declarations.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md)
- Related Blobs: none
