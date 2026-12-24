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

Measures how far the player's body can travel along one of eight radial probe rays.

Behavior:

- Sweeps from the position raised by 61.44 to the ray end at controller->length. On a hit it stores in reach[wheel] the absolute x or z offset, or (|x| + |z|) * 0.7071 when both are nonzero; on a miss it stores the full length. A hit with both offsets 0 leaves the old value.

Parameters:

- `player`: Player whose controller receives the reach. player and its controller MUST be valid.
- `wheel`: Ray index, 0 to 7, not range checked.

### storeClearance

```c
static inline void storeClearance(Player *player, s32 wheel, s32 stepIndex, f32 reach);
```

Records the clear distance of a ground probe that stopped early.

Behavior:

- Stores (stepIndex - 1, at least 0) times reach in clearance[wheel].

Parameters:

- `player`: Player whose controller receives the value.
- `wheel`: Ray index.
- `stepIndex`: Step at which the probe stopped.
- `reach`: Actor reach used as the unit of distance.

### Wheel_MeasureWheelClearance

```c
void Wheel_MeasureWheelClearance(Player *player, s32 wheel);
```

Probes the floor outward along one radial ray to find how far the ground stays usable.

Behavior:

- Sets clearance[wheel] to 100 and returns if the actor reach exceeds that. Otherwise it takes steps of 2.25 reach, sweeping down 307.2 from 153.6 above the player's height, and calls storeClearance at the first miss, surface type 5 or 6, or hit 100 below the sweep end. If all steps pass, the value stays 100.

Parameters:

- `player`: Player whose controller receives the value. player and its controller MUST be valid.
- `wheel`: Ray index, 0 to 7, not range checked.

Note: The stored distance counts in single reach units although each step is 2.25 reach long.

### Wheel_PrepareProbeSegments

```c
void Wheel_PrepareProbeSegments(AiController *controller);
```

Builds probe segment end points around the player from the measured reach and clearance, then discards them.

Behavior:

- Converts the heading to a sector value and, for each of eight directions, computes points raised by 180 and 140 from the reach and clearance. Everything stays in locals: no memory outside the function is written.

Parameters:

- `controller`: AI controller read for heading, position, reach and clearance.

Note: The routine has no observable effect.

### Wheel_AdvanceWheelProbe

```c
int Wheel_AdvanceWheelProbe(WheelProbeClipState *probe);
```

Spreads the eight radial measurements over successive calls, one ray per call.

Behavior:

- While `wheelRay` is below 8 it measures reach and clearance for that ray and increments `wheelRay`. At 8 it resets `wheelRay` to 0 without measuring.

Parameters:

- `probe`: Probe state holding the player pointer and ray index.

Returns: 0 when a ray was measured; 1 when probe or its player is NULL, or on the call that resets the index.

### Wheel_GetDirectionSector

```c
s32 Wheel_GetDirectionSector(f32 angle);
```

Maps a heading to one of eight 45 degree sectors, centered on the multiples of 45 degrees.

Behavior:

- Adds pi/8, wraps to 0..2 pi, clamps to 0.1..6.1831856 and scales to eight sectors.

Parameters:

- `angle`: Angle in radians.

Returns: The sector, 0 to 7.

### Wheel_NextDirectionSector

```c
int Wheel_NextDirectionSector(int sector);
```

Steps one sector forward around the eight sector circle.

Behavior:

- Adds 1 and maps 8 to 0.

Parameters:

- `sector`: Current sector, 0 to 7.

Returns: The next sector.

### Wheel_PreviousDirectionSector

```c
int Wheel_PreviousDirectionSector(int sector);
```

Steps one sector back around the eight sector circle.

Behavior:

- Subtracts 1, mapping sector 0 to 7.

Parameters:

- `sector`: Current sector, 0 to 7.

Returns: The previous sector.

---

## Related

- Uses: [insthdr](../../Engine/Instance/insthdr.md), [PLTFMCOL](../../Engine/Unicol/PLTFMCOL.md), [instcol](../../Engine/Unicol/instcol.md)
- Used By: none
- Related Blobs: none
