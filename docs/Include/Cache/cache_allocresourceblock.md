<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Audio/voice_and_spatial_source_views.md) | [Up](../../Home.md) | [Next](../Camera/camera_layouts.md)

# cache_allocresourceblock

Source: `Include/Cache/cache_allocresourceblock.h`

## Data

### struct CacheResourceNode

```c
struct CacheResourceNode
```

A cache resource node: its heap allocation, byte size, lock count and state flags.

Behavior:

- The resource cache tracks each resource by its data, size, reference count and flags in this node.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [sharedplayer](../Common/sharedplayer.md), [Include/Engine/cache](../Engine/cache.md)
- Related Blobs: none
