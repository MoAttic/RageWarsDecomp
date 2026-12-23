<!-- cakeunbake:generated, do not edit by hand -->

[Prev](colorentry.md) | [Up](../../Home.md) | [Next](contreadformat.md)

# compressed_sequence_and_event_views

Source: `Include/Common/compressed_sequence_and_event_views.h`

## Data

### struct InitParams

```c
struct InitParams
```

No docblock yet.

Behavior:

- Holds the sequence player setup values, including two counts, a kind, debug flags, a context pointer and the oscillator init, update and stop callbacks.

### struct CompressedSequenceEventNode

```c
struct CompressedSequenceEventNode
```

No docblock yet.

Behavior:

- Forms one node of a doubly linked compressed sequence event list, with previous and next links, a value and an event type.

### struct CompressedSequenceEventQueueHead

```c
struct CompressedSequenceEventQueueHead
```

No docblock yet.

Behavior:

- Views the head of a compressed sequence event queue, exposing the pointer to its list of allocated events.

### struct CompressedSequenceAllocatedEventsView

```c
struct CompressedSequenceAllocatedEventsView
```

No docblock yet.

Behavior:

- Views a sequence record at offset 80, exposing the link to its first allocated event node.

### struct DecodeResult

```c
struct DecodeResult
```

No docblock yet.

Behavior:

- Holds the result of decoding one compressed sequence event, with its type, status byte, two data bytes and extra values.

### struct CompressedSequenceEventLink

```c
struct CompressedSequenceEventLink
```

No docblock yet.

Behavior:

- Wraps a single pointer to a compressed sequence event node.

### struct CompressedSequenceMetaEvent

```c
struct CompressedSequenceMetaEvent
```

No docblock yet.

Behavior:

- Holds a decoded sequence meta event with its type, status, meta type and a tempo split into high, middle and low bytes.

### struct CompressedSequenceTempoAndQueueView

```c
struct CompressedSequenceTempoAndQueueView
```

No docblock yet.

Behavior:

- Views a sequence player, exposing its microseconds per tick tempo at offset 0x24 and its event queue at offset 0x48.

## Functions

None.

---

## Related

- Uses: [albank_s](albank_s.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: none
- Related Blobs: none
