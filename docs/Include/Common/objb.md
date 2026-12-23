<!-- cakeunbake:generated, do not edit by hand -->

[Prev](obj.md) | [Up](../../Home.md) | [Next](object_instance_transform_and_render_views.md)

# objb

Source: `Include/Common/objb.h`

## Data

### struct CDLight_t

```c
struct CDLight_t
```

No docblock yet.

Behavior:

- Holds one of the eight 0x18 byte dynamic light pool records, linked into its lists by m_pPrev at +0 and m_pNext at +4.

### struct CROMLevel_t

```c
struct CROMLevel_t
```

No docblock yet.

Behavior:

- Holds the ROM level lighting header with grid distance, directional and ambient light colors, lighting flags and light direction.

### struct Floats

```c
struct Floats
```

No docblock yet.

Behavior:

- Holds a block of six floats addressed by their byte offsets from 0x4 to 0x14.

### struct ItemsHandleOwner

```c
struct ItemsHandleOwner
```

No docblock yet.

Behavior:

- Views the owner of a resource handle and exposes two words at offset 0x11BC.

### struct ObjA

```c
struct ObjA
```

No docblock yet.

Behavior:

- Holds a placed scene object with its state, type, id, position, placement matrices, bounds, render state, timer and distance fade.

### struct ObjB

```c
struct ObjB
```

No docblock yet.

Behavior:

- Holds a placed model object with its room, definition, cached model resource, four matrices, bounds, scale, lighting and cached display list.

### struct CollisionBuildVertex

```c
struct CollisionBuildVertex
```

No docblock yet.

Behavior:

- Holds one collision build vertex with its X, Y and Z coordinates and the ceiling height.

### struct CollisionBuildTriangle

```c
struct CollisionBuildTriangle
```

No docblock yet.

Behavior:

- Holds one collision build triangle with its kind, flags, three vertices, three adjacent triangles and a mask, or the packed region form.

## Functions

None.

---

## Related

- Uses: [level_input](level_input.md), [packed](packed.md), [particle_lighting](particle_lighting.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [farthest](../Ai/Nav/farthest.md), [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [scene_resource_preview_and_collision_views](../Menu/scene_resource_preview_and_collision_views.md), [ovlgame_initializedynamiclightpool](../Ovlgame/ovlgame_initializedynamiclightpool.md), [aim_types](../Weapons/aim_types.md), [insthdr](../../Source/Engine/Instance/insthdr.md), [instcol](../../Source/Engine/Unicol/instcol.md), [defs](../../Source/Engine/defs.md), [particle](../../Source/Engine/particle.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Related Blobs: none
