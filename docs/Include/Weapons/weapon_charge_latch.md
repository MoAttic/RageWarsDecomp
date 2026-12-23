<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_inventory.md) | [Up](../../Home.md) | [Next](weapon_mode_origin.md)

# weapon_charge_latch

Source: `Include/Weapons/weapon_charge_latch.h`

## Data

### struct WeaponChargeAccumulatorView

```c
struct WeaponChargeAccumulatorView
```

Measured 4-byte access at 0x124; storage view, complete object unknown.

Behavior:

- Weapon charge code reads the charge value through this layout.

### struct WeaponFireLatchView

```c
struct WeaponFireLatchView
```

Measured 1-byte access at 0xCB; storage view, complete object unknown.

Behavior:

- Weapon charge code reads the fire latch byte through this layout.

## Functions

None.

---

## Related

- Uses: [measured_storage](../Common/measured_storage.md), [weapon_mode_origin](weapon_mode_origin.md)
- Used By: [Source/Ai/weapon](../../Source/Ai/weapon.md)
- Related Blobs: none
