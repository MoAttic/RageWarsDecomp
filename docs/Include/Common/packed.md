<!-- cakeunbake:generated, do not edit by hand -->

[Prev](output.md) | [Up](../../Home.md) | [Next](packedmeshmaterial.md)

# packed

Source: `Include/Common/packed.h`

## Data

### struct Packed

```c
struct Packed
```

No docblock yet.

Behavior:

- Holds a packed collision region record with its kind, flags, two sets of three halfword offsets and a mask.

### struct CGameRegion_t

```c
struct CGameRegion_t
```

No docblock yet.

Behavior:

- Holds a decoded game region with its kind, flags, two sets of three pointers and a mask.

### struct GeometryEdgeDirectionView

```c
struct GeometryEdgeDirectionView
```

No docblock yet.

Behavior:

- Views a geometry edge and exposes its direction vector at offset 0x18 and its unit direction vector at offset 0x24.

### struct Triangle

```c
struct Triangle
```

No docblock yet.

Behavior:

- Holds a collision triangle with its flags and pointers to three vertices.

### struct GeometryEdge

```c
struct GeometryEdge
```

No docblock yet.

Behavior:

- Holds the start and end points of an edge plus the direction, unit direction and normal that the edge helpers derive.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [objb](objb.md), [scene_resource_preview_and_collision_views](../Menu/scene_resource_preview_and_collision_views.md), [gregion](../../Source/Engine/gregion.md)
- Related Blobs: none
