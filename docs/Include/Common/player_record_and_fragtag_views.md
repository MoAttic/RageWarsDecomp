<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_pool_and_inode_cache_views.md) | [Up](../../Home.md) | [Next](player_score_table.md)

# player_record_and_fragtag_views

Source: `Include/Common/player_record_and_fragtag_views.h`

## Data

### struct FragTagMatchRulesView

```c
struct FragTagMatchRulesView
```

No docblock yet.

Behavior:

- Overlays the match rules record to expose the frag tag mode byte and the started flag.

### struct PlayerTimedPowerupView

```c
struct PlayerTimedPowerupView
```

No docblock yet.

Behavior:

- Overlays a player record to expose the countdown in seconds of its timed powerup at offset 1656.

### struct PlayerDamageOverTimeView

```c
struct PlayerDamageOverTimeView
```

No docblock yet.

Behavior:

- Overlays a player record to expose the effect timer at offset 0x840 that drives damage over time.

### struct PlayerFragTagSelectionView

```c
struct PlayerFragTagSelectionView
```

No docblock yet.

Behavior:

- Overlays a player record to expose its character, AI profile, state, lives, timer and bot flag during frag tag selection.

### struct PlayerRecordDefaultsView

```c
struct PlayerRecordDefaultsView
```

No docblock yet.

Behavior:

- Lays out the fields that Player_InitRecordDefaults resets on a player record, including keys, initial vector, scalar value and default floats.

## Functions

None.

---

## Related

- Uses: [frag_tag_scores](frag_tag_scores.md), [types](../types.md)
- Used By: [cteamselect](../../Source/Ai/cteamselect.md), [playerai](../../Source/Ai/playerai.md), [weaponai](../../Source/Ai/weaponai.md)
- Related Blobs: none
