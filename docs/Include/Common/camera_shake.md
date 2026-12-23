<!-- cakeunbake:generated, do not edit by hand -->

[Prev](callback.md) | [Up](../../Home.md) | [Next](cartridgereadworker.md)

# camera_shake

Source: `Include/Common/camera_shake.h`

## Data

### struct CShakeAxis_t

```c
struct CShakeAxis_t
```

No docblock yet.

Behavior:

- Holds one 0x14-byte shake waveform with its mode, value, last shake, amplitude and angle, embedded once per axis in each shake.

### struct CShake_t

```c
struct CShake_t
```

No docblock yet.

Behavior:

- Represents one camera shake with a link to the next shake, a world position, a radius and an x, y and z waveform.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [gameplay_camera](gameplay_camera.md), [weapon_special_fire](weapon_special_fire.md)
- Related Blobs: none
