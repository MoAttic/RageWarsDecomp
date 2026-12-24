<!-- cakeunbake:generated, do not edit by hand -->

[Prev](colorentry.md) | [Up](../../Home.md) | [Next](contreadformat.md)

# compressed_sequence_and_event_views

Source: `Include/Common/compressed_sequence_and_event_views.h`

## Data

### struct InitParams

```c
struct InitParams
```

Setup values of a sequence player, in the libaudio sequence player configuration layout.

Behavior:

- A sequence player constructor MUST size its voice, event and channel pools from these values.

### struct CompressedSequenceEventNode

```c
struct CompressedSequenceEventNode
```

Head of one item of the sequence event queue: its list links, delay and event type.

Behavior:

- Queue walkers MUST treat the delay as relative to the item before it.

### struct CompressedSequenceEventQueueHead

```c
struct CompressedSequenceEventQueueHead
```

Start of an audio event queue: the free list followed by the allocated list.

Behavior:

- Reposting an event MUST walk the allocated list in delay order.

### struct DecodeResult

```c
struct DecodeResult
```

One decoded compressed sequence event.

Behavior:

- The track decoder MUST fill the members that match the event type it reports.

### struct CompressedSequenceEventLink

```c
struct CompressedSequenceEventLink
```

The forward link at the start of a sequence event item.

Behavior:

- A queue walker MAY read it to step before unlinking the item.

### struct CompressedSequenceMetaEvent

```c
struct CompressedSequenceMetaEvent
```

A sequence meta event carrying a tempo split into three bytes.

Behavior:

- The player MUST change tempo only for a meta status with the tempo meta type.

## Functions

None.

---

## Related

- Uses: [albank_s](albank_s.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: none
- Related Blobs: none
