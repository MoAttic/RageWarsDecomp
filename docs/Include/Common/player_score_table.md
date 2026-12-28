<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_pool_and_inode_cache_views.md) | [Up](../../Home.md) | [Next](player_settings.md)

# player_score_table

Source: `Include/Common/player_score_table.h`

## Data

### struct ScoreTable

```c
struct ScoreTable
```

No docblock yet.

Behavior:

- Holds the per player score values, eight shorts starting at offset 0x3C.

### struct ScoredPlayerRecord

```c
struct ScoredPlayerRecord
```

No docblock yet.

Behavior:

- Overlays a player record to expose its score table pointer and the link to the next scored player record.

### struct Timer

```c
struct Timer
```

No docblock yet.

Behavior:

- Tracks a damage effect that applies a per frame amount over the frames remaining, with its total and issued damage.

### struct Context

```c
struct Context
```

No docblock yet.

Behavior:

- Holds the base and head pointers of the scored player record list that the highest scorer search walks.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [aiprofile](aiprofile.md), [weapon_initializechargeandstartupcues_data](../Render/weapon_initializechargeandstartupcues_data.md), [playerai](../../Source/Ai/playerai.md), [Source/Ovlgame/player](../../Source/Ovlgame/player.md), [ovlgame](../../Source/ovlgame.md)
- Related Blobs: none
