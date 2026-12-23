<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weapon_charge_latch.md) | [Up](../../Home.md) | [Next](weapon_switch_actions.md)

# weapon_mode_origin

Source: `Include/Weapons/weapon_mode_origin.h`

## Data

### struct WeaponModeByteView

```c
struct WeaponModeByteView
```

Measured 1-byte access at 0x34; storage view, complete object unknown.

Behavior:

- Weapon code reads the mode byte through this layout.

### struct WeaponOriginScalarView

```c
struct WeaponOriginScalarView
```

Measured 4-byte access at 0x128; storage view, complete object unknown.

Behavior:

- Weapon code reads the origin scalar through this layout.

## Functions

None.

---

## Related

- Uses: [measured_storage](../Common/measured_storage.md)
- Used By: [weapon_charge_latch](weapon_charge_latch.md)
- Related Blobs: none
