<!-- cakeunbake:generated, do not edit by hand -->

[Prev](model_preview_transform.md) | [Up](../../Home.md) | [Next](motion_step.md)

# model_tree_region_operations

Source: `Include/Common/model_tree_region_operations.h`

## Data

### struct RegionVertexReference

```c
struct RegionVertexReference
```

No docblock yet.

Behavior:

- Reference to a region vertex that is read either as a plain pointer or as a pointer to a model tree node.

### struct RegionTriangleVertexView

```c
struct RegionTriangleVertexView
```

No docblock yet.

Behavior:

- Region triangle exposing three vertex pointers and the three branch references that belong to those vertices.

### struct ModelTreeNode

```c
struct ModelTreeNode
```

No docblock yet.

Behavior:

- Node of a model tree with a model id, flags and three child branch pointers, shared by all model tree consumers.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [light_volume_lookup](../Engine/light_volume_lookup.md), [types](../types.md)
- Used By: [events](../../Source/Engine/events.md), [gregion](../../Source/Engine/gregion.md)
- Related Blobs: none
