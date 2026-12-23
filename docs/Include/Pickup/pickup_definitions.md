<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pickup_applyspecialpickup_symbols.md) | [Up](../../Home.md) | [Next](pickup_trailing_text.md)

# pickup_definitions

Source: `Include/Pickup/pickup_definitions.h`

## Data

### struct PickupIds

```c
struct PickupIds
```

Identity of a power-up or weapon pickup: the item id, its sound, the weapon slot it feeds and the argument it carries.

Behavior:

- A power up or weapon pickup is identified by its item id, sound, weapon slot and argument.

### struct PickupShortIds

```c
struct PickupShortIds
```

Identity of a health or special pickup.

Behavior:

- A health or special pickup is identified by its item id and sound.

### struct PickupPowerupDefinition

```c
struct PickupPowerupDefinition
```

The `label` of each record is the address of its screen text; `handler` words are the addresses of the functions that apply the pickup (called as handler(actor, record)).

Behavior:

- A power up pickup gives its screen text, identity, flags and the handler that applies it.

### struct PickupWeaponDefinition

```c
struct PickupWeaponDefinition
```

One weapon pickup definition.

Behavior:

- A weapon pickup gives its screen text, identity and the handler that applies it.

### struct PickupHealthDefinition

```c
struct PickupHealthDefinition
```

One health pickup definition.

Behavior:

- A health pickup gives its screen text, identity, values and the handler that applies it.

### struct PickupSpecialDefinition

```c
struct PickupSpecialDefinition
```

One special pickup definition.

Behavior:

- A special pickup gives its screen text, identity and the handler that applies it.

## Functions

None.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../Ai/Weapon/weapon.md), [gameplay_transition](../Common/gameplay_transition.md), [types](../types.md)
- Used By: [pickup](../../Source/pickup.md)
- Related Blobs: none
