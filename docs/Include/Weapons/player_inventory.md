<!-- cakeunbake:generated, do not edit by hand -->

[Prev](aim_types.md) | [Up](../../Home.md) | [Next](weapon_switch_actions.md)

# player_inventory

Source: `Include/Weapons/player_inventory.h`

## Data

### struct WeaponStatus

```c
struct WeaponStatus
```

Weapon status of a player.

Behavior:

- Weapon code reads the active and out flags through this layout.

### struct WeaponPlayer

```c
struct WeaponPlayer
```

Player fields of the weapon inventory.

Behavior:

- Weapon code reads and writes the player's status, ammo, weapon slots, mode and recoil through this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [achieve_match_setup](../Achieve/achieve_match_setup.md), [weapon_unlock_presets](../Common/weapon_unlock_presets.md)
- Related Blobs: none
