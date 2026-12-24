<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Audio/channel_layouts.md) | [Up](../../../Home.md) | [Next](../Instance/gobjinst_layouts.md)

# mutex_layouts

Source: `Include/Engine/Cache/mutex_layouts.h`

## Data

### struct Object

```c
struct Object
```

A recursive style lock made of a message queue, its slot and a depth count.

Behavior:

- A task that finds depth above one MUST wait for a message on the queue.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [mutex](../../../Source/Engine/Cache/mutex.md)
- Related Blobs: none
