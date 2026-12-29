<!-- cakeunbake:generated, do not edit by hand -->

[Prev](selectionscreenstate.md) | [Up](../../Home.md) | [Next](session_state.md)

# self

Source: `Include/Common/self.h`

## Data

### struct Self

```c
struct Self
```

A player record as the visible pursuit update receives it.

Behavior:

- The pursuit update MUST treat it as a whole player.

### struct CloseAttackBrain

```c
struct CloseAttackBrain
```

The brain as the close attack pickup search sees it.

Behavior:

- The search MUST set the route phase of the brain.

### struct CloseAttackActor

```c
struct CloseAttackActor
```

A player record as the close attack updates receive it.

Behavior:

- Combat updates MUST treat it as a whole player.

### struct WheelProbeState

```c
struct WheelProbeState
```

The brain as the wheel probe reset sees it.

Behavior:

- A reset MUST refill both wheel tables of a brain that has a player.

### struct WheelProbeClipState

```c
struct WheelProbeClipState
```

The brain as the wheel probe step sees it.

Behavior:

- Each step MUST measure one ray and advance the ray index.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [brain](brain.md), [navigation_node_and_route_views](navigation_node_and_route_views.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [farthest](../Ai/Nav/farthest.md), [behaviour](../../Source/Ai/Nav/behaviour.md), [combatinit](../../Source/Ai/Nav/combatinit.md), [Source/Ai/Nav/patrol](../../Source/Ai/Nav/patrol.md), [reselect](../../Source/Ai/Nav/reselect.md), [targetfollow](../../Source/Ai/Nav/targetfollow.md), [playerai](../../Source/Ai/playerai.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md), [audioworld](../../Source/Engine/Audio/audioworld.md), [geometry](../../Source/Engine/geometry.md), [lists](../../Source/Engine/lists.md), [Source/Frontend/player](../../Source/Frontend/player.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md)
- Related Blobs: none
