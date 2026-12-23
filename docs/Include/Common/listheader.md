<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lightdata.md) | [Up](../../Home.md) | [Next](listnode.md)

# listheader

Source: `Include/Common/listheader.h`

## Data

### struct ListLinkHeader

```c
struct ListLinkHeader
```

No docblock yet.

Behavior:

- Header of a doubly linked list of list links, holding the head pointer, the tail pointer and an entry count.

### struct ListHeader

```c
struct ListHeader
```

No docblock yet.

Behavior:

- Untyped list header holding the head pointer, the tail pointer and an entry count.

### struct LinkTriggerMessageView

```c
struct LinkTriggerMessageView
```

No docblock yet.

Behavior:

- Partial view of a trigger message exposing the platform index, sequence identifier, message kind and message state.

### struct Lists18

```c
struct Lists18
```

No docblock yet.

Behavior:

- Pair of list headers that separates active entries from inactive entries.

### struct WeightedTable

```c
struct WeightedTable
```

No docblock yet.

Behavior:

- Weighted choice table of 0x68 bytes holding an entry count and up to 24 weighted choices plus a terminating entry.

### struct Trigger

```c
struct Trigger
```

No docblock yet.

Behavior:

- Trigger record holding a mask, the actor, track argument, action and owner, a flag word with message state, and sound, table and entry bytes.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [actionai](../../Source/Ai/Devices/actionai.md), [Source/Ai/Devices/actionhit](../../Source/Ai/Devices/actionhit.md), [devicecallback](../../Source/Ai/Devices/devicecallback.md), [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [portal](../../Source/Ai/Nav/portal.md), [engine_link_unit_scale_floats](../../Source/Data/Engine/engine_link_unit_scale_floats.md), [g_miniguntext_words](../../Source/Data/Engine/g_miniguntext_words.md), [link](../../Source/Engine/link.md)
- Related Blobs: none
