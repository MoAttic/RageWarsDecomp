<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ovlgame_initializedynamiclightpool.md) | [Up](../../Home.md) | [Next](player_layouts.md)

# ovlgame_initializeplayerpool

Source: `Include/Ovlgame/ovlgame_initializeplayerpool.h`

## Data

### struct PlayerPoolModeStateView

```c
struct PlayerPoolModeStateView
```

Mode flags of the player pool.

Behavior:

- Player pool setup reads the frag tag and capture the flag modes through this layout.

### struct PlayerSpawnActivationActor

```c
struct PlayerSpawnActivationActor
```

Player fields used to activate a spawn.

Behavior:

- Spawn activation reads the part and the two effect blocks of the player through this layout.

### struct MenuPlayerPoolRecord

```c
struct MenuPlayerPoolRecord
```

A 0x44-byte record: three leading words, two lists of 0x16DC/0x16E0-linked nodes, four trailing words.

Behavior:

- The menu player pool keeps its player counts, free and active lists and flags in this record.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [gameplay_transition](../Common/gameplay_transition.md), [player_pool_and_inode_cache_views](../Common/player_pool_and_inode_cache_views.md), [Source/Engine/scene](../../Source/Engine/scene.md), [Source/Engine/session](../../Source/Engine/session.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md)
- Related Blobs: none
