<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Engine/Virtual/vhandler.md) | [Up](../../Home.md) | [Next](equip.md)

# achievement

Source: `Source/Frontend/achievement.c`

## Data

None.

## Functions

### Frontend_AwardMatchAchievements

```c
void Frontend_AwardMatchAchievements(s32 player, s32 *awarded);
```

Awards the achievements a player has newly earned in the finished match and reports the first two.

Behavior:

- Does nothing past clearing `awarded` unless Achieve_MatchQualifies passes and the player's settings have `active` 1 and `out` 0. Otherwise sets each newly met bit of 0 through 44 in that profile's `achievementFlags`.

Parameters:

- `player`: local player index; selects the settings record and the profile, and MUST be 0 through 3.
- `awarded`: output of two entries; receives the first two achievement indices unlocked by this call, -1 where none. MUST NOT be null.

Note: Bits 0-35 need `plays[i]` >= 2. Bit 36: 15 kills, with qualification flag A in 1-5, or `counters.timeLimit` >= 0 and `laps` minus the whole part of timeLimit/900 at most 5. Bit 37: the same with 25 kills, flag A in 1-10 and a margin of 10.
Note: With `laps` >= 10 and `players` >= 20: bit 38 needs zero kills, bit 43 a `rewardStatistic` of 10, bit 44 a zero `score` halfword. Bit 39 needs `total` >= 5. Bits 41 and 42 need over 1000 lifetime wins and deaths.
Note: Bit 40 needs `players` >= 20 and each other of the first four players to be enabled, not `computer`, with at least 10 more kills than this player.
Note: Unlocks after the second are still saved in the flags, only not reported.

---

## Related

- Uses: [characterselectionroot](../../Include/Common/characterselectionroot.md), [menulistscreen](../../Include/Common/menulistscreen.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [weapon_unlock_presets](../../Include/Common/weapon_unlock_presets.md), [player_inventory](../../Include/Weapons/player_inventory.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
