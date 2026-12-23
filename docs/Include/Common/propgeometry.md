<!-- cakeunbake:generated, do not edit by hand -->

[Prev](probe.md) | [Up](../../Home.md) | [Next](rec.md)

# propgeometry

Source: `Include/Common/propgeometry.h`

## Data

### struct PackedPlacedPropDefinition

```c
struct PackedPlacedPropDefinition
```

No docblock yet.

Behavior:

- Stores the packed on-disk definition of a placed prop with its scale, ids, model, extents and grid cell.

### struct PlacedPropRecord

```c
struct PlacedPropRecord
```

No docblock yet.

Behavior:

- Holds one unpacked placed prop with its position, scale, extents, ids, model, flags and rotation bytes.

### struct PropGeometry

```c
struct PropGeometry
```

No docblock yet.

Behavior:

- Describes the collision geometry of a prop with its kind, radius, variant, material, speed and squared radius.

### struct StaticModelAnimationDescriptor

```c
struct StaticModelAnimationDescriptor
```

No docblock yet.

Behavior:

- Describes the animation of a static model with its kind, gate, keys, argument, scene visibility flags and period.

### struct StaticModelMaterialDescriptor

```c
struct StaticModelMaterialDescriptor
```

No docblock yet.

Behavior:

- Describes the material of a static model with its key byte at offset 0xE and its argument byte.

### struct ResourceOwner

```c
struct ResourceOwner
```

No docblock yet.

Behavior:

- Overlays a resource owner to expose its key, index, selected entry, size and resource pointer.

## Functions

None.

---

## Related

- Uses: [manager](manager.md), [probe](probe.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [simpinst](../../Source/Engine/Instance/simpinst.md), [Source/Engine/Instance/statinst](../../Source/Engine/Instance/statinst.md), [linked](../../Source/Ui/Tsmos/Smp/linked.md)
- Related Blobs: none
