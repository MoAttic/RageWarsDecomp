<!-- cakeunbake:generated, do not edit by hand -->

[Prev](aim_types.md) | [Up](../../Home.md) | [Next](weapon_switch_actions.md)

# player_inventory

Source: `Include/Weapons/player_inventory.h`

## Data

None.

## Functions

### Achieve_EnableLevelWeapons

```c
extern void Achieve_EnableLevelWeapons(WeaponPlayer *player);
```

Grants the weapons listed in the level data to a player.

Behavior:

- Only an enabled, unlocked player receives the weapons.

Parameters:

- `player`: Player whose weapon slots are filled.

---

## Related

- Uses: [types](../types.md)
- Used By: [weapon_unlock_presets](../Common/weapon_unlock_presets.md), [match_qualifies](../../Source/Achieve/match_qualifies.md), [Source/Achieve/results](../../Source/Achieve/results.md), [playerai](../../Source/Ai/playerai.md), [Source/Engine/scene](../../Source/Engine/scene.md), [achievement](../../Source/Frontend/achievement.md)
- Related Blobs: none
