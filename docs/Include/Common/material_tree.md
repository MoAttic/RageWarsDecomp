<!-- cakeunbake:generated, do not edit by hand -->

[Prev](match_settings.md) | [Up](../../Home.md) | [Next](memory_stream_buffer.md)

# material_tree

Source: `Include/Common/material_tree.h`

## Data

### struct MaterialTreeNode

```c
struct MaterialTreeNode
```

Node of the material search tree keyed by a material key.

Behavior:

- Geometry_FindMaterialNodeOrParent walks the left and right children to find a key.

### struct ModelBoundingBox

```c
struct ModelBoundingBox
```

Axis aligned bounding box of a model.

Behavior:

- Keeps the minimum and maximum corner of the model in model space.

### struct ResourceSectionReference

```c
struct ResourceSectionReference
```

Reference stored in section zero of a resource entry.

Behavior:

- Holds two prefix words ahead of the resource value.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [graphics_math](../../Source/Engine/graphics_math.md)
- Related Blobs: none
