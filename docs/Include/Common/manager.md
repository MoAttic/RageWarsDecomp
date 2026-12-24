<!-- cakeunbake:generated, do not edit by hand -->

[Prev](localdecoderange.md) | [Up](../../Home.md) | [Next](match_settings.md)

# manager

Source: `Include/Common/manager.h`

## Data

### struct CMemEntry

```c
struct CMemEntry
```

Node of a managed resource.

Behavior:

- Records the data, size, reference count, state, last use, owning request and list link of a resource.

### struct CachedResource

```c
struct CachedResource
```

Cached resource node.

Behavior:

- Callers MUST hold a reference while they use the data.

### struct ResourceLoadRequest

```c
struct ResourceLoadRequest
```

Request to load or build a resource.

Behavior:

- A request is on the free list, the allocated list or the in-flight list of the resource manager.

### struct ResourceHashEntry

```c
struct ResourceHashEntry
```

Chained hash table entry of the resource cache.

Behavior:

- Maps a resource key to its load request.

### struct NodeCacheRunResourceCompletionWorker

```c
struct NodeCacheRunResourceCompletionWorker
```

A resource node as the completion worker reads it.

Behavior:

- Exposes the fields the worker changes when a load cannot be finished.

### struct RequestCacheRunResourceCompletionWorker

```c
struct RequestCacheRunResourceCompletionWorker
```

A load request as the completion worker reads it.

Behavior:

- Exposes the node and the state bits of a finished load.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [heap_arena](heap_arena.md), [navigation_actor_search_views](navigation_actor_search_views.md), [propgeometry](propgeometry.md), [runtime_declarations](runtime_declarations.md), [Source/Engine/Cache/cache](../../Source/Engine/Cache/cache.md)
- Related Blobs: none
