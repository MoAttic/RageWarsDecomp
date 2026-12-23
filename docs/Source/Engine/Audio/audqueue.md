<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audioworld.md) | [Up](../../../Home.md) | [Next](channel.md)

# audqueue

Source: `Source/Engine/Audio/audqueue.c`

## Data

None.

## Functions

### Audio_InsertChannelLink

```c
void Audio_InsertChannelLink(void **listHead, ListLink *channelLink);
```

Links an audio channel at the front of a doubly linked list.

Behavior:

- The channel's first word points to the old head, its second word points back to the list head slot, the old head's back pointer points to the channel, and the head slot now holds the channel.

Parameters:

- `listHead`: Slot holding the first node of the list.
- `channelLink`: Channel node to insert.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
