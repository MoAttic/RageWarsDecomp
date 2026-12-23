<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ccollisionsetup_t.md) | [Up](../../Home.md) | [Next](characterselectionroot.md)

# channel_set

Source: `Include/Common/channel_set.h`

## Data

### struct Header

```c
struct Header
```

An opaque 204 byte header block.

Behavior:

- Reserves the bytes of a header that frontend and audio code copy or pass around as one unit.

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

## Functions

None.

---

## Related

- Uses: [small_records](small_records.md), [types](../types.md)
- Used By: [audio_context](audio_context.md), [listnode](listnode.md), [Include/Frontend/frontend](../Frontend/frontend.md)
- Related Blobs: none
