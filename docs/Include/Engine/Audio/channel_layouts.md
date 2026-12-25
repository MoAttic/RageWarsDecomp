<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio.md) | [Up](../../../Home.md) | [Next](../Instance/gobjinst_layouts.md)

# channel_layouts

Source: `Include/Engine/Audio/channel_layouts.h`

## Data

### struct SoundBankState

```c
struct SoundBankState
```

Sound bank state of the sound engine.

Behavior:

- Holds the sound bank, the 88 byte sound player, the 16 slot handles, the allocated count and the current slot. It starts at the font field of the audio context.

### struct SoundVoiceParameters

```c
struct SoundVoiceParameters
```

Playback parameters of a sound voice.

Behavior:

- Holds the start frame, levels, FX mix, pan, pitch factor, priority, channel, variant, followed position and attenuation curve of a new voice.

### struct SoundVoice

```c
struct SoundVoice
```

One sound voice.

Behavior:

- Holds the user data, the slot and serial number of the voice, its playback parameters, the start delay and the voice state words.

### struct VoiceEnvelopeBlock

```c
struct VoiceEnvelopeBlock
```

Envelope block of a voice.

Behavior:

- Holds the key, the start and end values, the duration and the delay of the envelope.

### struct VoicePanEnvelopeState

```c
struct VoicePanEnvelopeState
```

Pan envelope state of a voice.

Behavior:

- Holds the current pan, the position, the sweeping flag, the pan envelope with its value and step, the sound id, the audio context and the fixed pan. It covers a whole Voice record.

### struct SoundPanEnvelopeDescriptor

```c
struct SoundPanEnvelopeDescriptor
```

Descriptor of a sound that names its pan envelope.

Behavior:

- Holds the leading fields of the sound descriptor through the pan envelope index.

## Functions

None.

---

## Related

- Uses: [cartridgereadworker](../../Common/cartridgereadworker.md), [types](../../types.md)
- Used By: [audioworld](../../../Source/Engine/Audio/audioworld.md), [channel](../../../Source/Engine/Audio/channel.md)
- Related Blobs: none
