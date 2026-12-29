<!-- cakeunbake:generated, do not edit by hand -->

[Prev](os_timer_nodes.md) | [Up](../../Home.md) | [Next](output.md)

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
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [engine_data_source](../System/engine_data_source.md), [trigger_links](../../Source/Engine/trigger_links.md), [volume](../../Source/Engine/volume.md), [Source/Frontend/game](../../Source/Frontend/game.md), [resident](../../Source/Frontend/resident.md), [timed](../../Source/Frontend/timed.md), [Source/Menu/Items/player](../../Source/Menu/Items/player.md), [sound](../../Source/Menu/sound.md), [initial](../../Source/Multi/initial.md), [item](../../Source/Multi/item.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md), [Source/frontend](../../Source/frontend.md), [Source/menu](../../Source/menu.md), [options](../../Source/options.md), [pickup](../../Source/pickup.md)
- Related Blobs: none
