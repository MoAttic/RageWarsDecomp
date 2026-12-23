<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Devices/Movingai/movingai.md) | [Up](../../../Home.md) | [Next](../Nav/farthest.md)

# turretai_layouts

Source: `Include/Ai/Enemies/turretai_layouts.h`

## Data

### struct NavRider

```c
struct NavRider
```

The rider of a turret seen as a target, a rider or a navigation state.

Behavior:

- A turret reads its rider's heading, speed and aim through whichever view suits the code.

### struct NavResult

```c
struct NavResult
```

The result of a turret's target search.

Behavior:

- A turret search records the kind and the target it found, with how far in front of the turret it lies.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [turretai](../../../Source/Ai/Enemies/turretai.md)
- Related Blobs: none
