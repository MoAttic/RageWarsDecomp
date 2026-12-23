<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sound_player_parameter_events.md) | [Up](../../Home.md) | [Next](stagepreset.md)

# soundvoicepool

Source: `Include/Common/soundvoicepool.h`

## Data

### struct SoundVoicePool

```c
struct SoundVoicePool
```

No docblock yet.

Behavior:

- Pool of sound voices that move between an available list and a playing list, with a state word.

### struct CLoopingSoundData_t

```c
struct CLoopingSoundData_t
```

No docblock yet.

Behavior:

- Looping sound node linked to a next entry, with a state and a world position or position pointer for the source.

### struct BankAudioStartDialogGroup

```c
struct BankAudioStartDialogGroup
```

No docblock yet.

Behavior:

- Partial view of an audio bank exposing the dialog group table and its entry count at offset 0x2B60.

### struct Bank

```c
struct Bank
```

No docblock yet.

Behavior:

- Partial view of an audio bank exposing its song table pointer at offset 0x2B50.

### struct Resource

```c
struct Resource
```

No docblock yet.

Behavior:

- Audio resource entry holding a base volume and the high word of its duration.

### struct AudioPlaybackContextView

```c
struct AudioPlaybackContextView
```

No docblock yet.

Behavior:

- Partial view of the audio playback context with song table, resource index table, volume percent and music attenuation flag.

### struct QueueRec

```c
struct QueueRec
```

No docblock yet.

Behavior:

- Sequence queue record with a sequence pointer, a kind byte and head and tail positions.

### struct Track

```c
struct Track
```

No docblock yet.

Behavior:

- Music track state with its sequence and player, playback flags, base and current volume, and fade parameters.

### struct AudioHeapD844

```c
struct AudioHeapD844
```

No docblock yet.

Behavior:

- Audio heap bounds holding a start pointer, an allocation cursor and a total size.

### struct AudioRootD844

```c
struct AudioRootD844
```

No docblock yet.

Behavior:

- Partial view of the audio root exposing its heap descriptor at offset 0x1DA8.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md), [sequencer](../../Source/Engine/Audio/sequencer.md)
- Related Blobs: none
