<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weapon_marker_and_profile_views.md) | [Up](../../Home.md) | [Next](widget_texture_retention.md)

# weapon_unlock_presets

Source: `Include/Common/weapon_unlock_presets.h`

## Data

### struct WeaponUnlockProfileView

```c
struct WeaponUnlockProfileView
```

No docblock yet.

Behavior:

- Partial view of a player profile exposing the present flag at 0x78, the profile index and the locked flag.

### struct Preset

```c
struct Preset
```

No docblock yet.

Behavior:

- Single weapon preset stored as a 42 byte record.

### struct PresetRow

```c
struct PresetRow
```

No docblock yet.

Behavior:

- Row of twenty weapon presets.

### struct PlayerLoadoutInfo

```c
struct PlayerLoadoutInfo
```

No docblock yet.

Behavior:

- Partial view of a player loadout with 22 enabled flags, 22 weapon values, a present flag and a locked flag.

## Functions

None.

---

## Related

- Uses: [player_inventory](../Weapons/player_inventory.md), [types](../types.md)
- Used By: [Include/Achieve/achieve](../Achieve/achieve.md), [achieve_match_setup](../Achieve/achieve_match_setup.md), [preset_and_weapon_unlock_views](../Achieve/preset_and_weapon_unlock_views.md), [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md)
- Related Blobs: none
