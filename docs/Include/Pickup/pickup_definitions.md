<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pickup_applyspecialpickup_symbols.md) | [Up](../../Home.md) | [Next](pickup_trailing_text.md)

# pickup_definitions

Source: `Include/Pickup/pickup_definitions.h`

## Data

### struct PickupIds

```c
struct PickupIds
```

Identity of a power up or weapon pickup.

Behavior:

- Collection MUST use the item id to select the record.

### struct PickupShortIds

```c
struct PickupShortIds
```

Identity of a health or special pickup.

Behavior:

- Collection MUST use the item id to select the record.

### struct PickupPowerupDefinition

```c
struct PickupPowerupDefinition
```

A power up pickup: screen text, identity, flags and handler.

Behavior:

- Collecting it MUST run the handler.

### struct PickupWeaponDefinition

```c
struct PickupWeaponDefinition
```

A weapon pickup: screen text, identity and handler.

Behavior:

- Collecting it MUST run the handler.

### struct PickupHealthDefinition

```c
struct PickupHealthDefinition
```

A health pickup: screen text, identity, values and handler.

Behavior:

- Collecting it MUST run the handler.

### struct PickupSpecialDefinition

```c
struct PickupSpecialDefinition
```

A special pickup: screen text, identity and handler.

Behavior:

- Collecting it MUST run the handler.

## Functions

None.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../Ai/Weapon/weapon.md), [gameplay_transition](../Common/gameplay_transition.md), [types](../types.md)
- Used By: [pickup](../../Source/pickup.md)
- Related Blobs: none
