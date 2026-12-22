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

No docblock yet.

### storeClearance

```c
static inline void storeClearance(Player *player, s32 wheel, s32 stepIndex, f32 reach);
```

No docblock yet.

### Wheel_MeasureWheelClearance

```c
void Wheel_MeasureWheelClearance(Player *player, s32 wheel);
```

No docblock yet.

### Wheel_PrepareProbeSegments

```c
void Wheel_PrepareProbeSegments(AiController *controller);
```

No docblock yet.

### Wheel_AdvanceWheelProbe

```c
int Wheel_AdvanceWheelProbe(WheelProbeClipState *probe);
```

No docblock yet.

### Wheel_GetDirectionSector

```c
s32 Wheel_GetDirectionSector(f32 angle);
```

No docblock yet.

### Wheel_NextDirectionSector

```c
int Wheel_NextDirectionSector(int sector);
```

No docblock yet.

### Wheel_PreviousDirectionSector

```c
int Wheel_PreviousDirectionSector(int sector);
```

No docblock yet.

---

## Related

- Uses: [PLTFMCOL](../../Engine/Unicol/PLTFMCOL.md), [instcol](../../Engine/Unicol/instcol.md)
- Used By: none
- Related Blobs: none
