<!-- cakeunbake:generated, do not edit by hand -->

[Prev](camera_shake.md) | [Up](../../Home.md) | [Next](ccollisioninfo2_t.md)

# cartridgereadworker

Source: `Include/Common/cartridgereadworker.h`

## Data

### struct Voice

```c
struct Voice
```

No docblock yet.

Behavior:

- Holds one playing sound voice with its sound handle and keys, stereo levels, attenuation, priority, position, envelope and release flags.

### struct VoicePool

```c
struct VoicePool
```

No docblock yet.

Behavior:

- Pool of seventeen voices that starts with the audio context which owns them.

### struct CartridgeReadWorker

```c
struct CartridgeReadWorker
```

No docblock yet.

Behavior:

- Holds the cartridge read thread with its request and completion message queues, its stack and the available and pending request lists.

### struct Window

```c
struct Window
```

No docblock yet.

Behavior:

- Describes one audio sample DMA window as a linked list node with a ROM base address, the frame it was used and its buffer.

### struct CacheEntry

```c
struct CacheEntry
```

No docblock yet.

Behavior:

- Holds one audio cache entry as a linked list node with a lookup key, a state, a size and 128 bytes of cached data.

## Functions

None.

---

## Related

- Uses: [albank_s](albank_s.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sound_player_parameter_events](sound_player_parameter_events.md), [vector](vector.md), [types](../types.md)
- Used By: [audio_context](audio_context.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [cartridge_dma_and_audio_timing_views](../Texture/cartridge_dma_and_audio_timing_views.md), [AUDIOMGR](../../Source/Engine/Audio/AUDIOMGR.md), [mutex](../../Source/Engine/Cache/mutex.md)
- Related Blobs: none
