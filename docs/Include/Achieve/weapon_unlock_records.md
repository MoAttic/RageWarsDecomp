<!-- cakeunbake:generated, do not edit by hand -->

[Prev](preset_and_weapon_unlock_views.md) | [Up](../../Home.md) | [Next](../Actors/vertex_light_and_actor_views.md)

# weapon_unlock_records

Source: `Include/Achieve/weapon_unlock_records.h`

## Data

### struct InventorySlot

```c
struct InventorySlot
```

Availability of one inventory slot.

Behavior:

- Each slot records whether its weapon is available and which model slot supplies it.

### struct WeaponUnlockModelView

```c
struct WeaponUnlockModelView
```

Model field used by weapon unlocks.

Behavior:

- Weapon unlock code reads a reserved word of the model through this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [preset_and_weapon_unlock_views](preset_and_weapon_unlock_views.md), [name](../Common/name.md)
- Related Blobs: none
