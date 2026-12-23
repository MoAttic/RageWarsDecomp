<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../insthdr_layouts.md) | [Up](../../../../Home.md) | [Next](../../Unicol/instcol_layouts.md)

# statinst

Source: `Include/Engine/Instance/Statinst/statinst.h`

## Data

### struct GeometryVariantByteView

```c
struct GeometryVariantByteView
```

View of the geometry variant of a static instance.

Behavior:

- Exposes the prop model index byte at offset 18.

### struct OwnerStaticInstanceDrawGeometryVariant

```c
struct OwnerStaticInstanceDrawGeometryVariant
```

View of a static instance used to draw a geometry variant.

Behavior:

- Exposes the resource descriptor, the transform, the lit resource key flags and the color frame at their offsets.

### struct ActorResourceStatusView

```c
struct ActorResourceStatusView
```

View of a static actor's resource status.

Behavior:

- Exposes the geometry variant pointer at offset 0x18 and the status flags at 0xD8.

### struct ResourceBinding

```c
struct ResourceBinding
```

Shared layout of the static instances that bind a resource.

Behavior:

- Exposes the variant, the resource descriptor, the transform, the loaded resource, the runtime lighting state, the registration flags, the status flags and the color frame.

### struct ResourceFadeDefinition

```c
struct ResourceFadeDefinition
```

Definition fields that select a near or far variant.

Behavior:

- Exposes the near value, the far value and the frame threshold that chooses between them.

## Functions

None.

---

## Related

- Uses: [approachlocation](../../../Common/approachlocation.md), [gameplay_camera](../../../Common/gameplay_camera.md), [objb](../../../Common/objb.md), [propgeometry](../../../Common/propgeometry.md), [runtime_declarations](../../../Common/runtime_declarations.md), [sharedplayer](../../../Common/sharedplayer.md), [scene_resource_preview_and_collision_views](../../../Menu/scene_resource_preview_and_collision_views.md), [material_color_and_fog_views](../../../Render/material_color_and_fog_views.md), [engine_data_source](../../../System/engine_data_source.md), [types](../../../types.md), [geometry](../../../../Source/Engine/geometry.md), [link](../../../../Source/Engine/link.md), [Source/Engine/session](../../../../Source/Engine/session.md)
- Used By: [Source/Engine/Instance/statinst](../../../../Source/Engine/Instance/statinst.md), [Source/Engine/scene](../../../../Source/Engine/scene.md)
- Related Blobs: none
