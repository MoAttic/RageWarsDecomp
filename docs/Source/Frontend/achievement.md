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

Awards the end-of-match achievements a player has newly earned and records the first two of them.

Behavior:

- Grants the player each match achievement they newly qualify for, and reports the first two through the awarded array.

Parameters:

- `player`: index of the player whose profile is checked.
- `awarded`: two-entry output array that receives the achievement indices unlocked this match, -1 for an empty entry.

---

## Related

- Uses: [achieve_match_setup](../../Include/Achieve/achieve_match_setup.md)
- Used By: none
- Related Blobs: none
