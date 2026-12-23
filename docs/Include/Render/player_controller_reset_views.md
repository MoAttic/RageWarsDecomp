<!-- cakeunbake:generated, do not edit by hand -->

[Prev](particle_spawninterpolatedtrail.md) | [Up](../../Home.md) | [Next](rangenode.md)

# player_controller_reset_views

Source: `Include/Render/player_controller_reset_views.h`

## Data

### struct PlayerMarkerPrismView

```c
struct PlayerMarkerPrismView
```

Player fields of the marker prism.

Behavior:

- Controller reset reads the marker and writes the view and marker matrices through this layout.

### struct PlayerControllerReleaseView

```c
struct PlayerControllerReleaseView
```

Player fields cleared when the controller is released.

Behavior:

- Controller release reads and clears the player's position, speeds, landing and active flags through this layout.

### struct Cursor

```c
struct Cursor
```

Animation cursor.

Behavior:

- Animation code reads the state, clip, frame and previous frame of the cursor from this record.

### struct PlayerControllerResetStateView

```c
struct PlayerControllerResetStateView
```

Player state byte.

Behavior:

- Controller reset reads the player's state through this layout.

### struct CompactAnimationState

```c
struct CompactAnimationState
```

Compact animation state of a player.

Behavior:

- Animation code reads the state, active flag, cursor, flags and clip from this record.

### struct AnimationSprite

```c
struct AnimationSprite
```

Sprite driven by an animation.

Behavior:

- Animation code reads the model, matrices, scale, pitch, yaw, position and active flag of the sprite from this record.

## Functions

None.

---

## Related

- Uses: [playerai_findtransientplayer](../Ai/Player/playerai_findtransientplayer.md), [route_cursor](../Common/route_cursor.md), [sharedplayer](../Common/sharedplayer.md), [small_records](../Common/small_records.md), [vector4f](../Common/vector4f.md), [types](../types.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Used By: [playerai_playerai](../Ai/Playerai/playerai_playerai.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md)
- Related Blobs: none
