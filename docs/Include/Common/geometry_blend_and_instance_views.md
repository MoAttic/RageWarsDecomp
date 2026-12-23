<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gameplay_transition.md) | [Up](../../Home.md) | [Next](group.md)

# geometry_blend_and_instance_views

Source: `Include/Common/geometry_blend_and_instance_views.h`

## Data

### struct Mesh

```c
struct Mesh
```

No docblock yet.

Behavior:

- Display list mesh segment holding the list, matrix, auxiliary and vertex addresses, texture scales, segmented flag and the next mesh link.

### struct Material18

```c
struct Material18
```

No docblock yet.

Behavior:

- Partial material record exposing the flag word and the alpha byte used when blending a model group.

### struct Group18

```c
struct Group18
```

No docblock yet.

Behavior:

- Model geometry group holding a render mode, its material, the list of meshes and the next group link.

### struct GeometryModelInstanceEntry

```c
struct GeometryModelInstanceEntry
```

No docblock yet.

Behavior:

- Queued model instance holding a data pointer, model parameters, two source half words and the next entry link.

### struct ResourceSource

```c
struct ResourceSource
```

No docblock yet.

Behavior:

- Resource source record holding flags, an identifier and two half words copied into model instance entries.

### struct NodeGeometryGroupModelInstances

```c
struct NodeGeometryGroupModelInstances
```

No docblock yet.

Behavior:

- Tree node keyed by resource that holds the head and tail of its model instance list, with prev, next, left and right links.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [rangenode](../Render/rangenode.md), [geometry](../../Source/Engine/geometry.md)
- Related Blobs: none
