<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rendersettings.md) | [Up](../../Home.md) | [Next](resident_event_handler.md)

# rendersortrecord

Source: `Include/Common/rendersortrecord.h`

## Data

### struct RenderSortRecord

```c
struct RenderSortRecord
```

Sortable render item.

Behavior:

- Represents a sortable render item as an eight byte record of an item index and its depth.

### struct Quad

```c
struct Quad
```

Four cornered collision polygon.

Behavior:

- Describes a four cornered collision surface with its kind, corner positions and surface normal.

Invariants:

- The layout is the start of SurfaceHit.

### struct Plane

```c
struct Plane
```

Collision plane stored as a polygon.

Behavior:

- Describes a collision plane with a position on the plane and its surface normal.

Invariants:

- The layout is the start of SurfaceHit; vertices[0] is a point on the plane.

## Functions

None.

---

## Related

- Uses: [box_contact](box_contact.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [collision_ray](../Anim/collision_ray.md), [approachlocation](approachlocation.md), [instcol](../../Source/Engine/Unicol/instcol.md)
- Related Blobs: none
