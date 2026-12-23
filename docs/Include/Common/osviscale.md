<!-- cakeunbake:generated, do not edit by hand -->

[Prev](osthread_s.md) | [Up](../../Home.md) | [Next](output.md)

# osviscale

Source: `Include/Common/osviscale.h`

## Data

### struct __OSViScale

```c
struct __OSViScale
```

No docblock yet.

Behavior:

- Holds one axis of the video interface scale as a float factor, an offset and the packed scale register value.

### struct __OSViContext

```c
struct __OSViContext
```

No docblock yet.

Behavior:

- Holds the libultra video interface context with state, retrace count, frame buffer, mode, control, message queue and X and Y scales.

### struct VideoDeviceManager

```c
struct VideoDeviceManager
```

No docblock yet.

Behavior:

- Holds a libultra device manager with its active flag, thread, command, event and access queues and the DMA and extended DMA handlers.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [engine_data_source](../System/engine_data_source.md)
- Related Blobs: none
