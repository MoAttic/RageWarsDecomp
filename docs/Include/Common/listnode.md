<!-- cakeunbake:generated, do not edit by hand -->

[Prev](listheader.md) | [Up](../../Home.md) | [Next](lldivresult.md)

# listnode

Source: `Include/Common/listnode.h`

## Data

### struct ListNode

```c
struct ListNode
```

Queued voice seen by the owner key recycle.

Behavior:

- Holds the previous and next links of the pending sound lists and the voice record of the sound.

### struct VoiceMixState

```c
struct VoiceMixState
```

Front of a voice record through its delay, held by the flag recycle.

Behavior:

- Holds the sound handle slot, keys, levels, mix, pan, attenuation, priority, position and attenuation curve in the order of Voice up to its ramps.

### struct AudioPendingFlagsNode

```c
struct AudioPendingFlagsNode
```

Pending sound list node seen by the flag recycle.

Behavior:

- Holds the list links and the front of the queued voice record through its flag word.

### struct AudioPrioritizedSoundNode

```c
struct AudioPrioritizedSoundNode
```

List node of a sound waiting by priority.

Behavior:

- Holds the list links and a copy of the 204 byte voice record with its delay, priority, handle and world position.

### struct AudioPendingSoundLinks

```c
struct AudioPendingSoundLinks
```

No docblock yet.

Behavior:

- Link pair holding the prev and next pointers of the prioritized pending sound list.

### struct NodeAudioWorldRecyclePendingSoundsExceptKey

```c
struct NodeAudioWorldRecyclePendingSoundsExceptKey
```

Pending sound list node seen by the sound id recycles.

Behavior:

- Holds the list links and the queued voice record whose sound id decides whether it is recycled.

### struct AudioPendingSoundListOwner

```c
struct AudioPendingSoundListOwner
```

Owner of the pending sound lists.

Behavior:

- Holds the owner word, the links of the active list, its sentinel voice and the links of the other list.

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

Audio context seen by the sound instance limit test.

Behavior:

- Holds the context whose selected slot and voice sound ids enforce the per sound instance limit.

### struct EntryAudioWorldDispatchPendingSounds

```c
struct EntryAudioWorldDispatchPendingSounds
```

Pending sound entry waiting for dispatch.

Behavior:

- Holds the list links and the queued voice record that dispatch copies into a voice slot once its delay ends.

### struct AudioQueuedSoundNode

```c
struct AudioQueuedSoundNode
```

Queued sound voice node.

Behavior:

- Holds the list links and the voice record of a sound queued by priority.

### struct LinkAudioWorldQueuePrioritizedSound

```c
struct LinkAudioWorldQueuePrioritizedSound
```

No docblock yet.

Behavior:

- Link pair holding the prev and next queued sound node pointers of the prioritized sound queue.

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

Sound dispatch cache.

Behavior:

- Points to its audio context and holds the list heads of pending and done entries with the sentinel voice between them.

## Functions

None.

---

## Related

- Uses: [audio_context](audio_context.md), [channel_set](channel_set.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [list_and_channel_views](../Audio/list_and_channel_views.md), [audioworld](../../Source/Engine/Audio/audioworld.md)
- Related Blobs: none
