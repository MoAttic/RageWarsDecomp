<!-- cakeunbake:generated, do not edit by hand -->

[Prev](osviscale.md) | [Up](../../Home.md) | [Next](packed.md)

# output

Source: `Include/Common/output.h`

## Data

### struct PolygonCCollisionTestRayCylinder

```c
struct PolygonCCollisionTestRayCylinder
```

No docblock yet.

Behavior:

- Views a collision polygon during a ray cylinder test and exposes its type, kind, flag, hit point, normal and ray parameter.

### struct Ray

```c
struct Ray
```

No docblock yet.

Behavior:

- Views a collision ray and exposes its start, end and direction vectors and the nearest hit distance.

### struct Polygon

```c
struct Polygon
```

No docblock yet.

Behavior:

- Holds a collision polygon with its type, response, kind, category, flags, up to four vertices, normal and hit result.

### struct CollisionContactVectorView

```c
struct CollisionContactVectorView
```

No docblock yet.

Behavior:

- Views a collision record and exposes its contact vector at offset 0x18C.

### struct RayCCollisionTestRayCylinder

```c
struct RayCCollisionTestRayCylinder
```

No docblock yet.

Behavior:

- Views a ray for a cylinder test and exposes its start, end, direction, slack and the nearest polygon hit.

### struct CapsuleSweep

```c
struct CapsuleSweep
```

No docblock yet.

Behavior:

- Holds a capsule sweep query with its radii, height, flags, surface, start and end points, slack and the nearest polygon hit.

### struct Instance

```c
struct Instance
```

No docblock yet.

Behavior:

- Views a collision instance and exposes one value word at offset 0x14.

### struct Input

```c
struct Input
```

No docblock yet.

Behavior:

- Views the input record of a collision query and exposes its type, contact values, contact normal, instance pointer and block value.

### struct Range

```c
struct Range
```

No docblock yet.

Behavior:

- Holds a collision range with a low and high bound, a count, an extra value and a limit.

### struct CCollisionResults

```c
struct CCollisionResults
```

No docblock yet.

Behavior:

- Holds the results of a collision test: hit instances, vectors, contact flags, contact values and the particle velocity.

### struct CollisionPolygonNormalView

```c
struct CollisionPolygonNormalView
```

No docblock yet.

Behavior:

- Views a collision polygon and exposes its normal vector at offset 0x48.

### struct CollisionSegmentSurface

```c
struct CollisionSegmentSurface
```

No docblock yet.

Behavior:

- Views a collision surface used by segment tests and exposes its limits pointer, corner coordinates and height.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [sky_postscreenmessage](../Sched/sky_postscreenmessage.md), [collision_records](../World/collision_records.md), [types](../types.md)
- Used By: [collision_ray](../Anim/collision_ray.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [turretai](../../Source/Ai/Enemies/turretai.md), [Source/Ai/Nav/player](../../Source/Ai/Nav/player.md), [cbarrel](../../Source/Ai/cbarrel.md), [nav](../../Source/Ai/nav.md), [Source/Ai/player](../../Source/Ai/player.md), [gsky](../../Source/Camera/gsky.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [instcol](../../Source/Engine/Unicol/instcol.md), [plane](../../Source/Engine/Unicol/plane.md), [events](../../Source/Engine/events.md), [track](../../Source/Menu/track.md)
- Related Blobs: none
