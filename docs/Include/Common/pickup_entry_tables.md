<!-- cakeunbake:generated, do not edit by hand -->

[Prev](particle_lighting.md) | [Up](../../Home.md) | [Next](player_action_and_pose_views.md)

# pickup_entry_tables

Source: `Include/Common/pickup_entry_tables.h`

## Data

### struct PowerupIdEntry

```c
struct PowerupIdEntry
```

No docblock yet.

Behavior:

- Holds the common head of a pickup definition with its resource, id, sound, callback, index and effect argument.

### struct PickupLifeDefinition

```c
struct PickupLifeDefinition
```

No docblock yet.

Behavior:

- Life pickup definition. Holds the common pickup head, whose index is the life points it grants, and the handler that applies it.

### struct AmmoPickupDefinition

```c
struct AmmoPickupDefinition
```

No docblock yet.

Behavior:

- Holds one of the five 0x14 byte ammunition definitions searched at g_pickupWeaponDefinitions, with its effect and apply handler.

### struct PickupDefinition24

```c
struct PickupDefinition24
```

No docblock yet.

Behavior:

- Holds a 0x18 byte pickup definition with its effect, two extra effect arguments and an apply handler.

### struct HealthPickupDefinition

```c
struct HealthPickupDefinition
```

No docblock yet.

Behavior:

- Holds a health pickup definition that carries word sized amount and limit values, unlike the halfword weapon arguments.

### struct AmmoBundleDefinition

```c
struct AmmoBundleDefinition
```

No docblock yet.

Behavior:

- Holds one of sixteen mutable ammunition records with its effect, third ammo quantity and apply handler. The handler is stored at +0x14, after the +0x10 third channel quantity.

### struct TargetedPickupDefinition

```c
struct TargetedPickupDefinition
```

No docblock yet.

Behavior:

- Holds a compact pickup record that ends at +0x10 and whose callback occupies +0xC instead of the quantity words of PowerupIdEntry.

### struct PickupCallbackDefinition

```c
struct PickupCallbackDefinition
```

No docblock yet.

Behavior:

- Holds a pickup definition with its resource, id, sound, callback and an apply handler that takes only the actor and the definition.

### struct MultiChannelItemEffect

```c
struct MultiChannelItemEffect
```

No docblock yet.

Behavior:

- Holds a three channel pickup effect that extends the common two argument effect record with a third value.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [gameplay_transition](gameplay_transition.md)
- Related Blobs: none
