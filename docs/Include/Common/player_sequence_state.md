<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_score_table.md) | [Up](../../Home.md) | [Next](probe.md)

# player_sequence_state

Source: `Include/Common/player_sequence_state.h`

## Data

### struct PlayerSequenceRunEndStateView

```c
struct PlayerSequenceRunEndStateView
```

No docblock yet.

Behavior:

- Overlays a player record to expose the burst request and the action flag frame counter used at the end of a run.

### struct PlayerSequenceRunEndActorView

```c
struct PlayerSequenceRunEndActorView
```

No docblock yet.

Behavior:

- Overlays a player actor to expose its scale, pose timer, reaction flags, tint state, overkill value and controller pointer at the end of a run.

### struct PlayerStrafeVelocityView

```c
struct PlayerStrafeVelocityView
```

No docblock yet.

Behavior:

- Overlays a player record to expose its strafe velocity at offset 1700 and its lateral leap speed.

## Functions

None.

---

## Related

- Uses: [gameplay_transition](gameplay_transition.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [nav](../../Source/Ai/nav.md), [Source/Ai/player](../../Source/Ai/player.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md), [playerai](../../Source/Ai/playerai.md), [Source/Ai/weapon](../../Source/Ai/weapon.md), [weaponai](../../Source/Ai/weaponai.md), [camera](../../Source/Camera/camera.md), [unicol](../../Source/Engine/Unicol/unicol.md), [ai](../../Source/ai.md)
- Related Blobs: none
