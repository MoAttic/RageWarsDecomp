<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../WeaponStateTables/weapon_state_tables.md) | [Up](../../Home.md) | [Next](player_inventory.md)

# aim_types

Source: `Include/Weapons/aim_types.h`

## Data

### struct AimOutput

```c
struct AimOutput
```

Result of an aim computation.

Behavior:

- An aim result is read as a position, a full quaternion or four words.

### struct AimWeapon

```c
struct AimWeapon
```

Crosshair icons a weapon shows.

Behavior:

- Aiming picks the idle icon without a lock target and the locked icon with one.

## Functions

None.

---

## Related

- Uses: [objb](../Common/objb.md), [sharedplayer](../Common/sharedplayer.md), [vector4f](../Common/vector4f.md), [types](../types.md)
- Used By: [multiplayeroptions](../Common/multiplayeroptions.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md)
- Related Blobs: none
