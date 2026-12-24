<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ovlgame_initializedynamiclightpool.md) | [Up](../../Home.md) | [Next](player_layouts.md)

# ovlgame_initializeplayerpool

Source: `Include/Ovlgame/ovlgame_initializeplayerpool.h`

## Data

### struct PlayerSpawnActivationActor

```c
struct PlayerSpawnActivationActor
```

Player being activated at a spawn point.

Behavior:

- Activation MUST mark the profile before the round reset.

### struct MenuPlayerPoolRecord

```c
struct MenuPlayerPoolRecord
```

Menu player pool of 0x44 bytes.

Behavior:

- A reset MUST empty both lists and clear every counter.

## Functions

None.

---

## Related

- Uses: [aiprofile](../Common/aiprofile.md), [types](../types.md)
- Used By: [gameplay_transition](../Common/gameplay_transition.md), [player_pool_and_inode_cache_views](../Common/player_pool_and_inode_cache_views.md), [Source/Engine/scene](../../Source/Engine/scene.md), [Source/Engine/session](../../Source/Engine/session.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md)
- Related Blobs: none
