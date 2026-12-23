<!-- cakeunbake:generated, do not edit by hand -->

[Prev](localdecoderange.md) | [Up](../../Home.md) | [Next](match_settings.md)

# manager

Source: `Include/Common/manager.h`

## Data

### struct CMemEntry

```c
struct CMemEntry
```

No docblock yet.

Behavior:

- Cache entry for a managed resource, recording its size, reference count, last use, owner, key and load callback.

### struct CachedResource

```c
struct CachedResource
```

No docblock yet.

Behavior:

- Cached resource node holding the data pointer, data size, use count, flags, stamp and owning load request.

### struct ResourceLoadRequest

```c
struct ResourceLoadRequest
```

No docblock yet.

Behavior:

- Queued request to load a resource, with its node, optional companion resource, key, priority, owner bank and reply queue.

### struct ResourceHashEntry

```c
struct ResourceHashEntry
```

No docblock yet.

Behavior:

- Chained hash table entry mapping a resource key to its load request.

### struct NodeCacheRunResourceCompletionWorker

```c
struct NodeCacheRunResourceCompletionWorker
```

No docblock yet.

Behavior:

- Cache node view read when a resource load completes, exposing the data pointer, count and flags.

### struct RequestCacheRunResourceCompletionWorker

```c
struct RequestCacheRunResourceCompletionWorker
```

No docblock yet.

Behavior:

- Load request view read when a resource load completes, exposing the cache node pointer and request flags.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [heap_arena](heap_arena.md), [navigation_actor_search_views](navigation_actor_search_views.md), [propgeometry](propgeometry.md), [runtime_declarations](runtime_declarations.md), [Source/Engine/Cache/cache](../../Source/Engine/Cache/cache.md)
- Related Blobs: none
