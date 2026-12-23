<!-- cakeunbake:generated, do not edit by hand -->

[Prev](achieve_advanceresultmodelpreview.md) | [Up](../../Home.md) | [Next](match_getresulttext.md)

# achieve_match_setup

Source: `Include/Achieve/achieve_match_setup.h`

## Data

### struct MatchMenuApplySlotValueGfx

```c
struct MatchMenuApplySlotValueGfx
```

Match menu fields used to apply the slot values.

Behavior:

- Applying slot values reads the menu mode, the two match qualifier flags and the eight roster slots through this layout.

### struct PlayerLoadoutSelectionView

```c
struct PlayerLoadoutSelectionView
```

Player loadout selection fields.

Behavior:

- Loadout code reads the player's info record and writes the 22 option flags and values through this layout.

## Functions

None.

---

## Related

- Uses: [characterselectionroot](../Common/characterselectionroot.md), [menulistscreen](../Common/menulistscreen.md), [resident_event_handler](../Common/resident_event_handler.md), [weapon_unlock_presets](../Common/weapon_unlock_presets.md), [player_inventory](../Weapons/player_inventory.md), [types](../types.md)
- Used By: [match_qualifies](../../Source/Achieve/match_qualifies.md), [Source/Achieve/results](../../Source/Achieve/results.md), [playerai](../../Source/Ai/playerai.md), [Source/Engine/scene](../../Source/Engine/scene.md), [achievement](../../Source/Frontend/achievement.md)
- Related Blobs: none
