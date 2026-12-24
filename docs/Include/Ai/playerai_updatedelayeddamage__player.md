<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_updatefragtagselection.md) | [Up](../../Home.md) | [Next](weapon_fire_state_table_row.md)

# playerai_updatedelayeddamage__player

Source: `Include/Ai/playerai_updatedelayeddamage__player.h`

## Data

### struct Slot

```c
struct Slot
```

One damage packet slot of twenty four bytes.

Behavior:

- A delayed hit waits in a slot until its timer ends and then lands on the player.

## Functions

None.

---

## Related

- Uses: [small_records](../Common/small_records.md), [types](../types.md)
- Used By: [Source/Ai/player](../../Source/Ai/player.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md), [ai](../../Source/ai.md)
- Related Blobs: none
