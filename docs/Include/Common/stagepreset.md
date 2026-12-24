<!-- cakeunbake:generated, do not edit by hand -->

[Prev](soundvoicepool.md) | [Up](../../Home.md) | [Next](statepair.md)

# stagepreset

Source: `Include/Common/stagepreset.h`

## Data

### struct StagePreset

```c
struct StagePreset
```

Stage entry of the match being set up: recorded flag, seven opponents, score, limit, time and laps.

Behavior:

- One record MUST serve the frontend, results and in game readers.

### struct LevelChallenge

```c
struct LevelChallenge
```

Head of a level challenge record: title, opponent character and starting weapons.

Behavior:

- Challenge setup MUST equip the listed weapons, and the trial catalogue MUST list them.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [Source/Achieve/match](../../Source/Achieve/match.md), [Source/Achieve/results](../../Source/Achieve/results.md), [menu_choice](../../Source/Frontend/menu_choice.md), [random](../../Source/Frontend/random.md), [Source/Ovlgame/player](../../Source/Ovlgame/player.md), [Source/frontend](../../Source/frontend.md)
- Related Blobs: none
