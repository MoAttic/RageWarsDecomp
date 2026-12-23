<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rendersettings.md) | [Up](../../Home.md) | [Next](resident_event_handler.md)

# rendersortrecord

Source: `Include/Common/rendersortrecord.h`

## Data

### struct RenderSortRecord

```c
struct RenderSortRecord
```

No docblock yet.

Behavior:

- Represents a sortable render item as an eight byte record of an item index and its depth.

### struct PlaneContactStorageView

```c
struct PlaneContactStorageView
```

No docblock yet.

Behavior:

- Overlays a plane contact record to expose the cleared words, the invalid contact index and the contact distance.

### struct Quad

```c
struct Quad
```

No docblock yet.

Behavior:

- Describes a four cornered collision surface with its kind, corner positions and surface normal.

### struct Plane

```c
struct Plane
```

No docblock yet.

Behavior:

- Describes a collision plane with a position on the plane and its surface normal.

## Functions

None.

---

## Related

- Uses: [box_contact](box_contact.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [collision_ray](../Anim/collision_ray.md), [approachlocation](approachlocation.md), [instcol](../../Source/Engine/Unicol/instcol.md)
- Related Blobs: none
