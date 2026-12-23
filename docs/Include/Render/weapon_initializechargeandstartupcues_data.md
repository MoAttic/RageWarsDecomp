<!-- cakeunbake:generated, do not edit by hand -->

[Prev](shared_reactioninteraction.md) | [Up](../../Home.md) | [Next](../Resmgr/resmgr_string_memory.md)

# weapon_initializechargeandstartupcues_data

Source: `Include/Render/weapon_initializechargeandstartupcues_data.h`

## Data

### struct PlayerEffectTimerSet

```c
struct PlayerEffectTimerSet
```

Effect timers of a player.

Behavior:

- Weapon startup reads the five effect timers through this layout.

### struct PlayerForceMarkerMatrixView

```c
struct PlayerForceMarkerMatrixView
```

Player view matrix of the force marker.

Behavior:

- Weapon startup reads the view matrix through this layout.

## Functions

None.

---

## Related

- Uses: [gameplay_transition](../Common/gameplay_transition.md), [player_score_table](../Common/player_score_table.md), [weapon_marker_and_profile_views](../Common/weapon_marker_and_profile_views.md)
- Used By: [Source/Ai/player](../../Source/Ai/player.md), [weaponai](../../Source/Ai/weaponai.md), [particle](../../Source/Engine/particle.md), [ai](../../Source/ai.md)
- Related Blobs: none
