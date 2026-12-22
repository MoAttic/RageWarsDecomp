<!-- cakeunbake:nav:begin -->
Prev | [Up](../Home.md) | [Next](Index.md)
<!-- cakeunbake:nav:end -->

# Collision Polygon Struct Layout

`Scene_BuildCollisionGeometry` writes section 2 of the built collision block as `CollisionBuildTriangle` records. Floor probes, spawn height checks, and `Region_GetPolygonHeight` read the same memory as `Node75` records.

## Observed 32 bit N64 layout

Both structs match byte for byte at 32 bytes (`0x20`) on 32 bit MIPS:

| Offset | `CollisionBuildTriangle` (`Include/Common/objb.h`) | `Node75` (`Include/Engine/gregion.h`) |
| --- | --- | --- |
| `0x00` | `u16 kind` | `u16 reservedHalf` |
| `0x02` | `u16 flags` | `u16 flags` |
| `0x04` | `CollisionBuildVertex *v[3]` (12 bytes) | `CVector3 *prev`, `cur`, `next` (12 bytes) |
| `0x10` | `CollisionBuildTriangle *adj[3]` (12 bytes) | `u8 reserved10[0x10]` (bytes 0 to 11) |
| `0x1C` | `s32 mask` (4 bytes) | `u8 reserved10[0x10]` (bytes 12 to 15) |

## Failure under 64 bit native pointers

Under 64 bit pointers, `CollisionBuildTriangle` grows to 64 bytes because `v[3]` and `adj[3]` each take 24 bytes and `v[3]` aligns to offset `0x08`.

`Node75` keeps `u8 reserved10[0x10]` as a fixed 16 byte array instead of three adjacency pointers plus `s32 mask`. Its size stops at 48 bytes (`0x30`), diverging from `CollisionBuildTriangle` by 16 bytes per record.

Every polygon index after `0` steps by the wrong stride in `Node75` consumers. `Region_GetPolygonHeight` reads misaligned vertex pointers and hits null dereferences during floor and spawn probes.

## Required port invariant

Replace `u8 reserved10[0x10]` in `Node75` with the three typed adjacency pointers and `s32 mask` so both views share one layout across 32 bit and 64 bit targets.

Guard the invariant in `SCENE_BUILDCOLLISIONGEOMETRY.c` with compile time assertions:

```c
_Static_assert(sizeof(Node75) == sizeof(CollisionBuildTriangle), "a floor polygon is one collision triangle");
_Static_assert(offsetof(Node75, prev) == offsetof(CollisionBuildTriangle, fields.v), "the vertices start at one place");
_Static_assert(offsetof(Node75, mask) == offsetof(CollisionBuildTriangle, fields.mask), "the surface mask is at one place");
```

See [objb](../Include/Common/objb.md) and [gregion](../Source/Engine/gregion.md) for the source declarations.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: [objb](../Include/Common/objb.md), [gregion](../Source/Engine/gregion.md)
- Used By: [Index](Index.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
