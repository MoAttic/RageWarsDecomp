<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio_voice_allocation.md) | [Up](../../Home.md) | [Next](box_contact.md)

# audio_voice_slots

Source: `Include/Common/audio_voice_slots.h`

## Data

### struct AudioVoiceRecordView

```c
struct AudioVoiceRecordView
```

No docblock yet.

Behavior:

- View of one voice record. Holds the index, position, envelope values, sound id, owning audio context and the per slot volume scale at offset 0xC8.

### struct AudioVoiceKeySlotView

```c
struct AudioVoiceKeySlotView
```

No docblock yet.

Behavior:

- View of a voice slot that carries a key. Exposes the used flag at offset 0x8 and the key value at offset 0xA8.

### struct AudioSelectedHandleView

```c
struct AudioSelectedHandleView
```

No docblock yet.

Behavior:

- View of the audio context exposing the local selected handle at offset 0x102.

### struct AudioSoundPlayerOwnerView

```c
struct AudioSoundPlayerOwnerView
```

No docblock yet.

Behavior:

- View of the sound player that owns voices. Exposes the sound storage, a 20 entry sample array and the key at offset 0x104.

### struct AudioVoiceStopKeySlotView

```c
struct AudioVoiceStopKeySlotView
```

No docblock yet.

Behavior:

- View of a voice slot used when stopping voices by key. Exposes index, state, used flag, key, flag, value, active flag and the owner pointer.

### struct AudioVoiceSoundSlotView

```c
struct AudioVoiceSoundSlotView
```

No docblock yet.

Behavior:

- View of a voice slot used for sound playback. Exposes the flag word at offset 0xA8 and the owner pointer at offset 0xB4.

### struct AudioVoiceKeyedSlotView

```c
struct AudioVoiceKeyedSlotView
```

No docblock yet.

Behavior:

- View of a voice slot with two keys. Exposes the slot id, the first key at offset 0xA0 and the second key at offset 0xAC.

### struct Slots

```c
struct Slots
```

No docblock yet.

Behavior:

- Table of sixteen 16 bit voice slot ids located at offset 0x60.

### struct AudioVoiceSecondarySlotView

```c
struct AudioVoiceSecondarySlotView
```

No docblock yet.

Behavior:

- View of a voice slot with a secondary value. Exposes index, state, used flag, key, flag, other and value words, the active flag and the owner pointer.

### struct VoiceQueueNode

```c
struct VoiceQueueNode
```

No docblock yet.

Behavior:

- Voice waiting in the context queue. Holds previous and next links and the priority, and the queue head is a sentinel node inside the context.

### struct AudioVoiceContextView

```c
struct AudioVoiceContextView
```

No docblock yet.

Behavior:

- View of the audio context for voice management. Exposes the slot id table, frame, track, the waiting voice queue sentinel and the result value.

### struct AudioVoiceControlSlotView

```c
struct AudioVoiceControlSlotView
```

No docblock yet.

Behavior:

- View of a voice slot with control state. Exposes index, state, release markers, key, priority, channel, flag, mask, value and the owner pointer.

### struct AudioVoiceFlagsPoolView

```c
struct AudioVoiceFlagsPoolView
```

No docblock yet.

Behavior:

- View of the voice pool. Holds the selected handle header pointer followed by 17 control slots.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [externs](../Audio/externs.md), [voice_and_spatial_source_views](../Audio/voice_and_spatial_source_views.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md)
- Related Blobs: none
