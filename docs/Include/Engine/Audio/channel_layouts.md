<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio.md) | [Up](../../../Home.md) | [Next](../Cache/mutex_layouts.md)

# channel_layouts

Source: `Include/Engine/Audio/channel_layouts.h`

## Data

### struct SoundBankState

```c
struct SoundBankState
```

Sound bank state of the sound engine.

Behavior:

- Holds the sound bank, the 88-byte voice pool, the 16 slot numbers, the allocated count and the current slot.

### struct SoundEngine

```c
struct SoundEngine
```

Sound engine record.

Behavior:

- Holds the sound bank state, the effect and serial counters, the priority table, and the listener and gain fields the voices read.

### struct SoundVoiceParameters

```c
struct SoundVoiceParameters
```

Playback parameters of a sound voice.

Behavior:

- Holds the effect, the reach and its copy, the pitch offset, the pan, the gain, the priority, the note and its variant, and the mode byte.

### struct SoundVoice

```c
struct SoundVoice
```

One sound voice.

Behavior:

- Holds the user data, the slot and serial number of the voice, its playback parameters, the note length and the voice state words.

### struct VoiceEnvelopeBlock

```c
struct VoiceEnvelopeBlock
```

Envelope block of a voice.

Behavior:

- Holds the key, the start and end values and the duration of the envelope.

### struct VoicePanEnvelopeState

```c
struct VoicePanEnvelopeState
```

Pan envelope state of a voice.

Behavior:

- Holds the current pan, the position, the sweeping flag, the pan envelope with its value and step, the track id, the pan context and the fixed pan.

### struct SoundPanEnvelopeDescriptor

```c
struct SoundPanEnvelopeDescriptor
```

Descriptor of a sound that names its pan envelope.

Behavior:

- Holds the index of the pan envelope at offset 0xC.

### struct VoicePanContextView

```c
struct VoicePanContextView
```

Sound engine fields the pan code reads.

Behavior:

- Holds the random pan byte and the address of the listener camera.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [audioworld](../../../Source/Engine/Audio/audioworld.md), [channel](../../../Source/Engine/Audio/channel.md)
- Related Blobs: none
