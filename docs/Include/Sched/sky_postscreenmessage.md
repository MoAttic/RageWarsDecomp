<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Scene/simple_instance_record.md) | [Up](../../Home.md) | [Next](../Sound/player_movement_scalar_view.md)

# sky_postscreenmessage

Source: `Include/Sched/sky_postscreenmessage.h`

## Data

### struct Rotor

```c
struct Rotor
```

Rotor fields of a sky layer.

Behavior:

- Sky code reads the descriptor, mask, angles, throttle, phase, speed and trim through this layout.

### struct SkyEffectSortValueView

```c
struct SkyEffectSortValueView
```

Sort value of a sky effect.

Behavior:

- Sky code reads the sort value through this layout.

### struct Reusable

```c
struct Reusable
```

Reusable object with its counters.

Behavior:

- Sky code reads the collision counter and the reserved words through this layout.

### struct BlockVirtualFreeVirtualRegion

```c
struct BlockVirtualFreeVirtualRegion
```

Request to free a virtual region.

Behavior:

- The pager reads the type, value and data of the request from this record.

### struct PagerState

```c
struct PagerState
```

State of the resource pager.

Behavior:

- The pager keeps its counters, queues, thread stacks, slots, channels, page list and regions in this record.

### struct Block10

```c
struct Block10
```

Pager operation request.

Behavior:

- The pager reads the operation, source address, region and completion queue from this record.

### struct AnimationInfo

```c
struct AnimationInfo
```

Frame count and frames of an animation.

Behavior:

- Animation code reads the frame count and the frames through this layout.

## Functions

None.

---

## Related

- Uses: [gameplay_camera](../Common/gameplay_camera.md), [sky_layers](../Common/sky_layers.md), [virtual_pager](../Common/virtual_pager.md)
- Used By: [output](../Common/output.md), [gsky](../../Source/Camera/gsky.md), [collide](../../Source/Engine/Unicol/collide.md), [vhandler](../../Source/Engine/Virtual/vhandler.md), [sched](../../Source/Engine/sched.md)
- Related Blobs: none
