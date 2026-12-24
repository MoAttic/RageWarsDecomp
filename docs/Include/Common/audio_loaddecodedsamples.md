<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio_initialize.md) | [Up](../../Home.md) | [Next](audio_voice_allocation.md)

# audio_loaddecodedsamples

Source: `Include/Common/audio_loaddecodedsamples.h`

## Data

### struct ALLoadFilter48_2

```c
struct ALLoadFilter48_2
```

No docblock yet.

Behavior:

- Sample loading filter of 0x48 bytes. Holds its filter, state, loop, wave table, DMA callback and state, and sample position counters.

### struct TransformAudioFrame

```c
struct TransformAudioFrame
```

No docblock yet.

Behavior:

- Frame of transformed audio data. Holds sixteen band scales and 256 transform coefficients.

### struct DecodeState

```c
struct DecodeState
```

No docblock yet.

Behavior:

- State of the sample decoder. Holds the source and cursor pointers, counters and a packed transport frame that is also read as a transform frame.

### struct DecodeNode

```c
struct DecodeNode
```

No docblock yet.

Behavior:

- Dictionary tree node shared by the block and phrase streams. Holds two 16 bit child values.

### struct DecodeSample

```c
struct DecodeSample
```

No docblock yet.

Behavior:

- Decoded dictionary sample. Holds a tag and a value as 16 bit fields.

### struct DecodePhrase

```c
struct DecodePhrase
```

No docblock yet.

Behavior:

- Dictionary phrase of the decoder. Holds up to 64 decoded samples and their count at offset 0x1A0.

### struct DecodeTable

```c
struct DecodeTable
```

No docblock yet.

Behavior:

- Decode table for one block kind. Holds symbol range, escape and zero run settings, the code width, the phrase array and the tree pointer.

### struct DecodeBlock

```c
struct DecodeBlock
```

No docblock yet.

Behavior:

- Record describing one block of the decoder. Holds the kind, start, length, offset and the decode table pointer.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [lldivresult](lldivresult.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md), [decoder](../../Source/Engine/Audio/decoder.md)
- Related Blobs: none
