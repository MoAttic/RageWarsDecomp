<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weaponai.md) | [Up](../../Home.md) | [Next](Devices/actionai.md)

# weaponshake

Source: `Source/Ai/weaponshake.c`

## Data

None.

## Functions

### Weapon_UpdateShakeAxis

```c
u32 Weapon_UpdateShakeAxis(CShakeAxis *state);
```

Advances one shake axis: tracks the peak, decays the values, and advances or decays its angle and amplitude by mode.

Behavior:

- A weapon shake along one axis dies away over time, and the peak it reached is remembered.

Parameters:

- `state`: Shake axis to update.

Returns: 1 when the amplitude has reached zero, otherwise 0.

---

## Related

- Uses: [weapon_special_fire](../../Include/Common/weapon_special_fire.md)
- Used By: none
- Related Blobs: none
