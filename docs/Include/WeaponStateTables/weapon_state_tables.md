<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Ui/Tsmos/Screens/scenariosetupscreen_layouts.md) | [Up](../../Home.md) | [Next](../Weapons/aim_types.md)

# weapon_state_tables

Source: `Include/WeaponStateTables/weapon_state_tables.h`

## Data

### struct WeaponStateScriptTable

```c
struct WeaponStateScriptTable
```

Each weapon tries its own entries before walking the next table.

Behavior:

- A weapon looks up its fire, alternate fire, ammo and charge states in the tables of this record.

## Functions

None.

---

## Related

- Uses: [weapon_fire_state_table](../Data/WeaponCallbacks/weapon_fire_state_table.md)
- Used By: [rest_source_records](../Data/rest_source_records.md), [Source/Data/Overlays/Weaponslot/constants](../../Source/Data/Overlays/Weaponslot/constants.md)
- Related Blobs: none
