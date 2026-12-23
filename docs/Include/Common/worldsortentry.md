<!-- cakeunbake:generated, do not edit by hand -->

[Prev](world.md) | [Up](../../Home.md) | [Next](../Data/g_unlockgatedlistscreen.md)

# worldsortentry

Source: `Include/Common/worldsortentry.h`

## Data

### struct WorldSortEntry

```c
struct WorldSortEntry
```

No docblock yet.

Behavior:

- Sort entry pairing an item with its distance, used to order world draw items.

### struct Def

```c
struct Def
```

No docblock yet.

Behavior:

- Partial view of a definition record exposing its type, flags at offset 0x4 and id at 0x28.

### struct Panel

```c
struct Panel
```

No docblock yet.

Behavior:

- Scheduler panel with active flag, mode, two label rows with slots, an element block and scheduler client and task list state.

### struct LevelActorArrayView

```c
struct LevelActorArrayView
```

No docblock yet.

Behavior:

- Partial view of the world exposing the level actor array pointer at offset 0x138 and its count.

### struct OSScClientWork

```c
struct OSScClientWork
```

No docblock yet.

Behavior:

- Scheduler client list node with a next link and the message queue that receives the client messages.

### struct ImageSet

```c
struct ImageSet
```

No docblock yet.

Behavior:

- Image set descriptor with the column and row counts and the width and height of each image.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [scene_updateanddrawworld](../Scene/scene_updateanddrawworld.md)
- Related Blobs: none
