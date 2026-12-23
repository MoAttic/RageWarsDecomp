<!-- cakeunbake:generated, do not edit by hand -->

[Prev](shared_reactioninteraction.md) | [Up](../../Home.md) | [Next](../Resmgr/resmgr_string_memory.md)

# weapon_initializechargeandstartupcues_data

Source: `Include/Render/weapon_initializechargeandstartupcues_data.h`

## Data

### struct PlayerForceMarkerCounterView

```c
struct PlayerForceMarkerCounterView
```

Player event counter of the force marker.

Behavior:

- Weapon startup reads the event counter through this layout.

### struct PlayerTintBlendStateView

```c
struct PlayerTintBlendStateView
```

Player fields used by the tint blend.

Behavior:

- Weapon startup reads the health and the reaction reserve through this layout.

### struct PlayerEffectTimerSet

```c
struct PlayerEffectTimerSet
```

Effect timers of a player.

Behavior:

- Weapon startup reads the five effect timers through this layout.

### struct PlayerAlternateFireStateView

```c
struct PlayerAlternateFireStateView
```

Player fields of the alternate fire state.

Behavior:

- Weapon startup reads the health and the alternate fire marker through this layout.

### struct PlayerWeaponDelayStateView

```c
struct PlayerWeaponDelayStateView
```

Player fields of the delayed damage.

Behavior:

- Weapon code reads the damage state, delayed damage, its timer and the source through this layout.

### struct PlayerForceMarkerHandleView

```c
struct PlayerForceMarkerHandleView
```

Player field that selects the force marker model.

Behavior:

- Weapon startup reads the model selector through this layout.

### struct PlayerWeaponTransitionParameterView

```c
struct PlayerWeaponTransitionParameterView
```

Player field of the weapon transition.

Behavior:

- Weapon startup reads the transition parameter through this layout.

### struct PlayerForceMarkerMatrixView

```c
struct PlayerForceMarkerMatrixView
```

Player view matrix of the force marker.

Behavior:

- Weapon startup reads the view matrix through this layout.

### struct PlayerForceMarkerOwnerView

```c
struct PlayerForceMarkerOwnerView
```

Player field that holds the transform owner.

Behavior:

- Weapon startup reaches the transform owner through this layout.

### struct PlayerLoopingSoundHandleView

```c
struct PlayerLoopingSoundHandleView
```

Player field of the looping sound.

Behavior:

- Weapon startup reads the handle of the primary looping sound through this layout.

### struct PlayerForceMarkerStateView

```c
struct PlayerForceMarkerStateView
```

Player field of the force marker timer.

Behavior:

- Weapon startup reads the remaining time through this layout.

## Functions

None.

---

## Related

- Uses: [gameplay_transition](../Common/gameplay_transition.md), [player_score_table](../Common/player_score_table.md), [weapon_marker_and_profile_views](../Common/weapon_marker_and_profile_views.md)
- Used By: [Source/Ai/player](../../Source/Ai/player.md), [weaponai](../../Source/Ai/weaponai.md), [particle](../../Source/Engine/particle.md), [ai](../../Source/ai.md)
- Related Blobs: none
