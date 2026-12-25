<!-- cakeunbake:generated, do not edit by hand -->

[Prev](output.md) | [Up](../../Home.md) | [Next](packedmeshmaterial.md)

# packed

Source: `Include/Common/packed.h`

## Data

### struct Packed

```c
struct Packed
```

A packed collision region record as the level stores it.

Behavior:

- Region_DecodePackedRegion MUST expand it into a CGameRegion.

### struct CGameRegion_t

```c
struct CGameRegion_t
```

A decoded game region with its kind, flags, two sets of three pointers and a mask.

Behavior:

- Collision and drawing walk the level through these records.

### struct Triangle

```c
struct Triangle
```

A collision triangle with its flags and pointers to three vertices.

Behavior:

- Gives the slope and containment tests the fields they read from a decoded region.

### struct GeometryEdge

```c
struct GeometryEdge
```

Start and end of an edge with the vectors that the edge helpers derive.

Behavior:

- Graphu64_InitializeEdge MUST fill it before the other edge helpers read it.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [objb](objb.md), [gobjinst_layouts](../Engine/Instance/gobjinst_layouts.md), [scene_resource_preview_and_collision_views](../Menu/scene_resource_preview_and_collision_views.md), [gregion](../../Source/Engine/gregion.md), [ovlgame](../../Source/ovlgame.md)
- Related Blobs: none
