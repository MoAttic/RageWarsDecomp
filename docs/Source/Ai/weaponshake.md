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

Advances one axis of a view shake, letting it oscillate and die out.

Behavior:

- Raises m_LastShake to value and m_Amp to twice m_LastShake, resetting m_Angle first when m_Amp is 0. Decays value and m_LastShake. Mode 1 advances m_Angle by the amplitude and decays m_Amp at the active rate; mode 0 only decays m_Amp at the idle rate.

Parameters:

- `state`: Shake axis to update. MUST NOT be null.

Returns: 1 when m_Amp is 0 after the update, otherwise 0.

Note: value and m_LastShake are passed a rate already multiplied by frame time, so it is applied twice.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
