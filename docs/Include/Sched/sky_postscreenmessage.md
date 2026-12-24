<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Scene/simple_instance_record.md) | [Up](../../Home.md) | [Next](../System/contact_effect.md)

# sky_postscreenmessage

Source: `Include/Sched/sky_postscreenmessage.h`

## Data

### struct Rotor

```c
struct Rotor
```

A sky layer record as the rotor update and the layer sorts use it.

Behavior:

- Sky code advances the throttle, phase, scroll and depth of the wrapped layer.

### struct Reusable

```c
struct Reusable
```

The current collision result as the reset code writes it, with the contact records at 0x9C to 0xC4.

Behavior:

- Resetting MUST zero the hit instances and contact words and set the part index to -1.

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

## Functions

None.

---

## Related

- Uses: [gameplay_camera](../Common/gameplay_camera.md), [sky_layers](../Common/sky_layers.md), [small_records](../Common/small_records.md), [virtual_pager](../Common/virtual_pager.md), [collision_records](../World/collision_records.md)
- Used By: [output](../Common/output.md), [gsky](../../Source/Camera/gsky.md), [collide](../../Source/Engine/Unicol/collide.md), [vhandler](../../Source/Engine/Virtual/vhandler.md), [sched](../../Source/Engine/sched.md)
- Related Blobs: none
