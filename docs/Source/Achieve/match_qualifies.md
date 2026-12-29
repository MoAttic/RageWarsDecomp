<!-- cakeunbake:generated, do not edit by hand -->

[Prev](match.md) | [Up](../../Home.md) | [Next](results.md)

# match_qualifies

Source: `Source/Achieve/match_qualifies.c`

## Data

None.

## Functions

### Achieve_ApplyPlayerOptionOverrides

```c
void Achieve_ApplyPlayerOptionOverrides(struct Player *p);
```

Copies the player's enabled option flags and values into the loadout option list.

Behavior:

- The loadout takes the options a present human player has enabled.

Parameters:

- `p`: Player whose settings record and weapon slots are read and written.

### Achieve_EnableLevelWeapons

```c
void Achieve_EnableLevelWeapons(WeaponPlayer *player);
```

Grants the weapons listed in the level data to the player's weapon table.

Behavior:

- The weapons the level lists become available to the player with their slot index.

Parameters:

- `player`: Weapon player whose weapon slots are filled from the level data.

### Achieve_MatchQualifies

```c
s32 Achieve_MatchQualifies(void);
```

Checks whether the current match counts, needing a lap or player limit and two shooters with 76 shots.

Behavior:

- A match counts only with a lap or player limit and at least two shooters who fired 76 shots.

Returns: 1 when the match qualifies, otherwise 0.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [characterselectionroot](../../Include/Common/characterselectionroot.md), [menulistscreen](../../Include/Common/menulistscreen.md), [player_settings](../../Include/Common/player_settings.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [weapon_unlock_presets](../../Include/Common/weapon_unlock_presets.md), [player_inventory](../../Include/Weapons/player_inventory.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
