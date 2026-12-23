<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../pickup.md) | [Up](../../Home.md) | [Next](match_qualifies.md)

# match

Source: `Source/Achieve/match.c`

## Data

None.

## Functions

### Match_UpdateMatchCounters

```c
void Match_UpdateMatchCounters(s32 playerIndex, s32 counterIndex);
```

Increments the capped player match count and, for a qualifying match, the eligible level counter.

Behavior:

- A player's match count rises up to 99999 and a qualifying match raises the level counter once.

Parameters:

- `playerIndex`: Index of the player whose profile rows are updated.
- `counterIndex`: Index of the level counter slot to advance, capped at 5.

### Match_UpdateRankText

```c
char *Match_UpdateRankText(s32 index);
```

Counts the player's unlocked achievements, stores the rank and returns its version specific title.

Behavior:

- The caller gets the rank title that fits the number of achievements the player has unlocked.

Parameters:

- `index`: Index of the local player profile, 4 or above selects the lowest title.

Returns: The rank title text for the achievement count.

### Match_ApplyLevelCompletionReward

```c
s32 Match_ApplyLevelCompletionReward(s32 index);
```

Applies the reward for the first completion of the selected level and returns its result code.

Behavior:

- The first completion of a level sets its done flag and gives the reward of the level's preset, and later ones give nothing.

Parameters:

- `index`: Index of the local player profile receiving the reward.

Returns: 5000 plus the stage preset (5001 for preset 2 on an even counter), or -1 when already rewarded or no reward exists.

### Match_GetResultText

```c
char *Match_GetResultText(s32 result);
```

Maps a reward result code to its localized acquired item text.

Behavior:

- A reward code shows its localized acquired item text, and a negative or unknown code shows nothing.

Parameters:

- `result`: Reward result code from Match_ApplyLevelCompletionReward, negative for none.

Returns: The text for the reward, or null when the code has no text.

---

## Related

- Uses: [match_getresulttext](../../Include/Achieve/match_getresulttext.md), [stagepreset](../../Include/Common/stagepreset.md), [defs](../Engine/defs.md)
- Used By: none
- Related Blobs: none
