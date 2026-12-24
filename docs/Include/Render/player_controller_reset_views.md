<!-- cakeunbake:generated, do not edit by hand -->

[Prev](particle_spawninterpolatedtrail.md) | [Up](../../Home.md) | [Next](rangenode.md)

# player_controller_reset_views

Source: `Include/Render/player_controller_reset_views.h`

## Data

### struct Cursor

```c
struct Cursor
```

Animation cursor.

Behavior:

- Animation code reads the state, clip, frame and previous frame of the cursor from this record.

### struct CompactAnimationState

```c
struct CompactAnimationState
```

An actor definition header being reset to its defaults.

Behavior:

- Initialization zeroes the kind, character and first selector, opens the gate and sets the send selector to -1.

### struct AnimationSprite

```c
struct AnimationSprite
```

Sprite driven by an animation.

Behavior:

- Animation code reads the model, matrices, scale, pitch, yaw, position and active flag from this record, which lies over a player's HUD effect block.

## Functions

None.

---

## Related

- Uses: [actor_definition](../Common/actor_definition.md), [mtx](../Common/mtx.md), [route_cursor](../Common/route_cursor.md), [sharedplayer](../Common/sharedplayer.md), [small_records](../Common/small_records.md), [vector4f](../Common/vector4f.md), [types](../types.md), [particle](../../Source/Engine/particle.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Used By: [playerai_playerai](../Ai/Playerai/playerai_playerai.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md)
- Related Blobs: none
