<!-- cakeunbake:generated, do not edit by hand -->

[Prev](selectionscreenstate.md) | [Up](../../Home.md) | [Next](session_state.md)

# self

Source: `Include/Common/self.h`

## Data

### struct Self

```c
struct Self
```

No docblock yet.

Behavior:

- Partial player actor view that exposes position, flags, yaw, slot and strafe, plus the brain pointer used for navigation.

### struct BrainNavUpdateVisiblePursuit

```c
struct BrainNavUpdateVisiblePursuit
```

No docblock yet.

Behavior:

- Partial bot brain view for visible pursuit that holds the route, route nodes, target, clearance values and visibility counters.

### struct CloseAttackActor

```c
struct CloseAttackActor
```

No docblock yet.

Behavior:

- Partial player actor view for close attack logic that exposes position, yaw, slot, strafe, forward, buttons and brain.

### struct CloseAttackBrain

```c
struct CloseAttackBrain
```

No docblock yet.

Behavior:

- Partial bot brain view for close attack logic that holds route data, target, combat state, attack pattern and fire timer.

### struct WheelProbeState

```c
struct WheelProbeState
```

No docblock yet.

Behavior:

- State of the wheel probe that holds an active flag, a timer, two sets of eight probe values, a level and a ready flag.

### struct SweepHit

```c
struct SweepHit
```

No docblock yet.

Behavior:

- Result of a sweep test that exposes the hit position at offset 0xE4 and the kind of surface hit.

### struct WheelProbeClipState

```c
struct WheelProbeClipState
```

No docblock yet.

Behavior:

- Clip playback state of the wheel probe that holds the clip pointer and the current frame.

## Functions

None.

---

## Related

- Uses: [navigation_node_and_route_views](navigation_node_and_route_views.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [farthest](../Ai/Nav/farthest.md), [behaviour](../../Source/Ai/Nav/behaviour.md), [Source/Ai/Nav/patrol](../../Source/Ai/Nav/patrol.md), [reselect](../../Source/Ai/Nav/reselect.md), [targetfollow](../../Source/Ai/Nav/targetfollow.md), [playerai](../../Source/Ai/playerai.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md), [audioworld](../../Source/Engine/Audio/audioworld.md), [geometry](../../Source/Engine/geometry.md), [lists](../../Source/Engine/lists.md), [Source/Frontend/player](../../Source/Frontend/player.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md)
- Related Blobs: none
