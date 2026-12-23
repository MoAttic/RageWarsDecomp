<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gameplay_sound_table.md) | [Up](../../Home.md) | [Next](geometry_blend_and_instance_views.md)

# gameplay_transition

Source: `Include/Common/gameplay_transition.h`

## Data

### struct Shared_ProjectileView

```c
struct Shared_ProjectileView
```

No docblock yet.

Behavior:

- Partial view of a projectile, exposing its source, flag half word and state flags.

### struct Shared_PlayerSettingsView

```c
struct Shared_PlayerSettingsView
```

No docblock yet.

Behavior:

- Partial view of a player record used during round transitions, exposing character, active flag, effect and state.

### struct Shared_ModelView

```c
struct Shared_ModelView
```

No docblock yet.

Behavior:

- Minimal model view holding an unused word and the model flags.

### struct Shared_SpecialObjectView

```c
struct Shared_SpecialObjectView
```

No docblock yet.

Behavior:

- Partial view of a special object, exposing its 100 byte segment buffer and the reset flag.

### struct Shared_GlobalPlayers

```c
struct Shared_GlobalPlayers
```

No docblock yet.

Behavior:

- Global player list header holding the player array pointer, the player count, controller bytes and the effects byte.

### struct Shared_PickupAmmoDefinition

```c
struct Shared_PickupAmmoDefinition
```

No docblock yet.

Behavior:

- Ammo pickup definition holding a lookup id, the label slot naming the item, a message id, three ammo drop amounts and the apply entry.

### struct Shared_HeightBonuses

```c
struct Shared_HeightBonuses
```

No docblock yet.

Behavior:

- Height bonus pair holding the spawn height and the projectile height.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [gameplay_settings](gameplay_settings.md), [hud_effects](hud_effects.md), [level_actor](level_actor.md), [pickup_entry_tables](pickup_entry_tables.md), [sharedplayer](sharedplayer.md), [ovlgame_initializeplayerpool](../Ovlgame/ovlgame_initializeplayerpool.md), [types](../types.md), [onscrn](../../Source/onscrn.md)
- Used By: [player_sequence_state](player_sequence_state.md), [pickup_definitions](../Pickup/pickup_definitions.md), [weapon_initializechargeandstartupcues_data](../Render/weapon_initializechargeandstartupcues_data.md), [common](../../Source/Data/common.md), [Source/Ovlgame/player](../../Source/Ovlgame/player.md)
- Related Blobs: none
