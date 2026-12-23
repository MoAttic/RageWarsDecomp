<!-- cakeunbake:generated, do not edit by hand -->

[Prev](listheader.md) | [Up](../../Home.md) | [Next](lldivresult.md)

# listnode

Source: `Include/Common/listnode.h`

## Data

### struct ListNode

```c
struct ListNode
```

No docblock yet.

Behavior:

- Doubly linked list node with prev and next links and a trailing value word at offset 0xBC.

### struct AudioPendingFlagsNode

```c
struct AudioPendingFlagsNode
```

No docblock yet.

Behavior:

- Pending sound list node with prev and next links and the flag word of the pending sound.

### struct AudioPrioritizedSoundNode

```c
struct AudioPrioritizedSoundNode
```

No docblock yet.

Behavior:

- List node of a sound waiting by priority, holding a copied sound descriptor start, timer, priority, owner and world position.

### struct AudioPendingSoundLinks

```c
struct AudioPendingSoundLinks
```

No docblock yet.

Behavior:

- Link pair holding the prev and next pointers of the prioritized pending sound list.

### struct AudioDispatchBusySlot

```c
struct AudioDispatchBusySlot
```

No docblock yet.

Behavior:

- Sound dispatch slot of 0xD0 bytes that exposes a busy flag marking whether the slot is in use.

### struct AudioScene

```c
struct AudioScene
```

No docblock yet.

Behavior:

- Audio scene state holding the dispatch busy slots and the current and previous selection values with the active and pending selections.

### struct NodeAudioWorldRecyclePendingSoundsExceptKey

```c
struct NodeAudioWorldRecyclePendingSoundsExceptKey
```

No docblock yet.

Behavior:

- Pending sound list node with prev and next links and the key that decides whether the sound is recycled.

### struct AudioPendingSoundListOwner

```c
struct AudioPendingSoundListOwner
```

No docblock yet.

Behavior:

- Owner of the pending sound lists, holding the active list links and the links of the other list.

### struct Glyphs

```c
struct Glyphs
```

No docblock yet.

Behavior:

- Glyph set header that precedes the array of glyph bitmap handles.

### struct Font

```c
struct Font
```

No docblock yet.

Behavior:

- Font record that holds a pointer to its glyph set.

### struct SoundContext

```c
struct SoundContext
```

No docblock yet.

Behavior:

- Sound and text context holding the font, texture block, sixteen slots, frame and sequence counters and the sound cell array.

### struct SlotAudioIsSoundInstanceLimitReached

```c
struct SlotAudioIsSoundInstanceLimitReached
```

No docblock yet.

Behavior:

- Sound instance slot of 0xCC bytes that starts with the sound identifier counted against the instance limit.

### struct NodeAudioWorldRecyclePendingSoundsByIdentifier

```c
struct NodeAudioWorldRecyclePendingSoundsByIdentifier
```

No docblock yet.

Behavior:

- Pending sound list node with prev and next links and the identifier value used to select sounds to recycle.

### struct AudioInstanceLimitOwner

```c
struct AudioInstanceLimitOwner
```

No docblock yet.

Behavior:

- Owner record holding an owner id and the 17 sound instance slots used to enforce the per sound instance limit.

### struct EntryAudioWorldDispatchPendingSounds

```c
struct EntryAudioWorldDispatchPendingSounds
```

No docblock yet.

Behavior:

- Pending sound entry waiting for dispatch, holding prev and next links, frame, delay, glyph, font, style and sequence values.

### struct AudioQueuedSoundNode

```c
struct AudioQueuedSoundNode
```

No docblock yet.

Behavior:

- Queued sound voice node holding channel, volume, sample, gains, pitch, priority, group, position, pan, flags and mix values.

### struct LinkAudioWorldQueuePrioritizedSound

```c
struct LinkAudioWorldQueuePrioritizedSound
```

No docblock yet.

Behavior:

- Link pair holding the prev and next queued sound node pointers of the prioritized sound queue.

### struct AudioChannelVoiceNode

```c
struct AudioChannelVoiceNode
```

No docblock yet.

Behavior:

- Voice node of a channel set, pairing a list link with the voice header.

### struct ChannelSet

```c
struct ChannelSet
```

No docblock yet.

Behavior:

- Set of 32 channel voice nodes with an owner, split between a free list and an active list, each with its own header.

### struct ListHead

```c
struct ListHead
```

No docblock yet.

Behavior:

- List head holding the prev and next pointers of pending sound entries.

### struct Cache

```c
struct Cache
```

No docblock yet.

Behavior:

- Sound dispatch cache pointing to its sound context and holding the list heads of pending and done entries.

## Functions

None.

---

## Related

- Uses: [audio_chooseweightedsoundvariant](../Audio/audio_chooseweightedsoundvariant.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [list_and_channel_views](../Audio/list_and_channel_views.md), [audioworld](../../Source/Engine/Audio/audioworld.md)
- Related Blobs: none
