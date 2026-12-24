<!-- cakeunbake:generated, do not edit by hand -->

[Prev](targetfollow.md) | [Up](../../../Home.md) | [Next](../../Camera/camera.md)

# wheel

Source: `Source/Ai/Nav/wheel.c`

## Data

None.

## Functions

### Wheel_MeasureWheelReach

```c
void Wheel_MeasureWheelReach(Player *player, s32 wheel);
```

Probes one of a vehicle's eight wheel rays and stores the reach as the horizontal distance to the hit, or the full ray length on a miss.

Behavior:

- One of eight probe rays is cast, and the horizontal distance to what it hits is recorded as the reach.

Parameters:

- `player`: Player whose controller stores the reach.
- `wheel`: Index of the wheel ray.

### storeClearance

```c
static inline void storeClearance(Player *player, s32 wheel, s32 stepIndex, f32 reach);
```

Stores the clearance reached before the given step, never below 0.

Parameters:

- `player`: Player whose controller stores the clearance.
- `wheel`: Index of the wheel ray.
- `stepIndex`: Step at which the probe stopped.
- `reach`: Reach of one step.

### Wheel_MeasureWheelClearance

```c
void Wheel_MeasureWheelClearance(Player *player, s32 wheel);
```

Walks a wheel ray outward in steps probing the ground and stores the distance covered before a miss, a kind 5 or 6 surface or a drop.

Behavior:

- A probe ray walks outward over the ground and records how far it got before the floor ended or became unsafe.

Parameters:

- `player`: Player whose controller stores the clearance.
- `wheel`: Index of the wheel ray.

### Wheel_PrepareProbeSegments

```c
void Wheel_PrepareProbeSegments(AiController *controller);
```

Builds the eight radial probe segments around the player at two heights from its reach and clearance, after turning its heading into a sector.

Behavior:

- Eight probe segments surround the player at two heights, sized by the reach and clearance measured.

Parameters:

- `controller`: AI controller whose player heading, reach and clearance are used.

### Wheel_AdvanceWheelProbe

```c
int Wheel_AdvanceWheelProbe(WheelProbeClipState *probe);
```

Measures reach and clearance for the next wheel and advances the frame, wrapping after wheel 7.

Behavior:

- Each call measures one more probe ray, and after the eighth the probe starts over with the first.

Parameters:

- `probe`: Probe state with the clip and frame.

Returns: 1 when there is no probe or after wrapping, otherwise 0.

### Wheel_GetDirectionSector

```c
s32 Wheel_GetDirectionSector(f32 angle);
```

Converts an angle to one of eight direction sectors.

Behavior:

- The caller learns which of eight compass sectors an angle falls in.

Parameters:

- `angle`: Angle in radians.

Returns: The sector from 0 to 7.

### Wheel_NextDirectionSector

```c
int Wheel_NextDirectionSector(int sector);
```

Returns the next direction sector, wrapping from 7 to 0.

Behavior:

- The caller gets the compass sector one step around, and the last sector leads back to the first.

Parameters:

- `sector`: Current sector.

Returns: The next sector.

### Wheel_PreviousDirectionSector

```c
int Wheel_PreviousDirectionSector(int sector);
```

Returns the previous direction sector, wrapping from 0 to 7.

Behavior:

- The caller gets the compass sector one step back, and the first sector leads back to the last.

Parameters:

- `sector`: Current sector.

Returns: The previous sector.

---

## Related

- Uses: [insthdr](../../Engine/Instance/insthdr.md), [PLTFMCOL](../../Engine/Unicol/PLTFMCOL.md), [instcol](../../Engine/Unicol/instcol.md)
- Used By: none
- Related Blobs: none
