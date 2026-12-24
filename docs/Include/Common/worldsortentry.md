<!-- cakeunbake:generated, do not edit by hand -->

[Prev](world.md) | [Up](../../Home.md) | [Next](../Data/g_unlockgatedlistscreen.md)

# worldsortentry

Source: `Include/Common/worldsortentry.h`

## Data

### struct WorldSortEntry

```c
struct WorldSortEntry
```

Sort entry pairing an item with its distance.

Behavior:

- World drawing orders its items by the distance.

### struct Def

```c
struct Def
```

Definition record of an actor, seen through its type, flags and id.

Behavior:

- Scene state code reads it to pick switches and pickups.

### struct Panel

```c
struct Panel
```

Scheduler state, laid out like the OSSched record of libultra.

Behavior:

- The scheduler thread keeps its messages, queues, thread and task lists here.

### struct OSScClientWork

```c
struct OSScClientWork
```

Scheduler client list node.

Behavior:

- The scheduler posts retrace messages to the queue of every client.

### struct ImageSet

```c
struct ImageSet
```

Image set descriptor.

Behavior:

- Gives the grid and size of the images of a set.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [scene_updateanddrawworld](../Scene/scene_updateanddrawworld.md)
- Related Blobs: none
