<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pickup_entry_tables.md) | [Up](../../Home.md) | [Next](player_item_inventory.md)

# player_action_and_pose_views

Source: `Include/Common/player_action_and_pose_views.h`

## Data

### struct WeaponChargeAmmunitionView

```c
struct WeaponChargeAmmunitionView
```

No docblock yet.

Behavior:

- Overlays the weapon charge record to expose its ammunition count at offset 8.

### struct EntryPlayerHasLinkedWorldFlagSix

```c
struct EntryPlayerHasLinkedWorldFlagSix
```

No docblock yet.

Behavior:

- Overlays a linked world object to expose the flag halfword at offset 0x52 that Playerai_HasLinkedWorldFlagSix tests.

### struct PlayerRangedPitchStateView

```c
struct PlayerRangedPitchStateView
```

No docblock yet.

Behavior:

- Overlays a player record to expose its current action at offset 0x650 and its ranged pitch at offset 0x724.

### struct PlayerRangedPitchLimits

```c
struct PlayerRangedPitchLimits
```

No docblock yet.

Behavior:

- Overlays a pitch limit record to expose its first and last event indices and the pitch divisor.

### struct PlayerRangedPitchEventView

```c
struct PlayerRangedPitchEventView
```

No docblock yet.

Behavior:

- Overlays an event record to expose its event index, the actor pointer and the pointer to the pitch limits.

### struct Actor126

```c
struct Actor126
```

No docblock yet.

Behavior:

- Overlays an actor record to expose its flags, a value at offset 0x1D4, its state halfword at 652 and an offset value at 0x728.

### struct PlayerWeaponChargeEffectView

```c
struct PlayerWeaponChargeEffectView
```

No docblock yet.

Behavior:

- Overlays a player record to expose its weapon profile, charge request and enable flags, weapon type, charge blend values and effect byte.

### struct Object126

```c
struct Object126
```

No docblock yet.

Behavior:

- Overlays a positioned object to expose its x and y coordinates and its angle.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [Source/Ai/player](../../Source/Ai/player.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md), [ai](../../Source/ai.md)
- Related Blobs: none
