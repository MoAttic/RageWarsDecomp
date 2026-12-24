<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Data/WeaponCallbacks/weapon_fire_state_table.md) | [Up](../../Home.md) | [Next](debug_value_labels.md)

# cache

Source: `Include/Engine/cache.h`

## Data

### struct HashNode

```c
struct HashNode
```

One entry of the resource hash table: a chained bucket node.

Behavior:

- Holds a lookup key and its value pointer, with a next link that chains colliding keys in the same bucket.

## Functions

None.

---

## Related

- Uses: [cache_allocresourceblock](../Cache/cache_allocresourceblock.md), [types](../types.md)
- Used By: [compressed_motion](../../Source/Engine/Anim/compressed_motion.md), [Source/Engine/Cache/cache](../../Source/Engine/Cache/cache.md), [Source/Engine/Instance/statinst](../../Source/Engine/Instance/statinst.md), [geometry](../../Source/Engine/geometry.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Related Blobs: none
