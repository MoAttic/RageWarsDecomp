<!-- cakeunbake:generated, do not edit by hand -->

[Prev](model_preview_transform.md) | [Up](../../Home.md) | [Next](motion_step.md)

# model_tree_region_operations

Source: `Include/Common/model_tree_region_operations.h`

## Data

### struct RegionVertexReference

```c
struct RegionVertexReference
```

Region vertex reference read as a plain pointer or as a model tree node pointer.

Behavior:

- Lets the region code use one word for both views.

### struct ModelTreeNode

```c
struct ModelTreeNode
```

Node of a model tree with a model id, flags, three corners and three neighbour branches.

Behavior:

- Lets the gregion walks mark and reshape every connected node that shares a model id.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [light_volume_lookup](../Engine/light_volume_lookup.md), [types](../types.md)
- Used By: [events](../../Source/Engine/events.md), [gregion](../../Source/Engine/gregion.md)
- Related Blobs: none
