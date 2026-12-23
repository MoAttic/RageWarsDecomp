<!-- cakeunbake:generated, do not edit by hand -->

[Prev](match_getresulttext.md) | [Up](../../Home.md) | [Next](weapon_unlock_records.md)

# preset_and_weapon_unlock_views

Source: `Include/Achieve/preset_and_weapon_unlock_views.h`

## Data

### struct PresetTable

```c
struct PresetTable
```

Table of preset rows of a level.

Behavior:

- The preset reader finds the rows of presets behind the table header through this layout.

### struct WeaponUnlockPlayerView

```c
struct WeaponUnlockPlayerView
```

Player fields used to apply weapon unlocks.

Behavior:

- Weapon unlock code reads the player's model and profile and marks the eight inventory slots through this layout.

## Functions

None.

---

## Related

- Uses: [weapon_unlock_records](weapon_unlock_records.md), [weapon_unlock_presets](../Common/weapon_unlock_presets.md), [types](../types.md)
- Used By: [Source/achieve](../../Source/achieve.md)
- Related Blobs: none
