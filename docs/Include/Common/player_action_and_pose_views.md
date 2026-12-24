<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pickup_entry_tables.md) | [Up](../../Home.md) | [Next](player_item_inventory.md)

# player_action_and_pose_views

Source: `Include/Common/player_action_and_pose_views.h`

## Data

### struct PlayerRangedPitchLimits

```c
struct PlayerRangedPitchLimits
```

Pose definition that pitches the body by the player's aim.

Behavior:

- Events outside the first and last index MUST be left unpitched.

### struct Actor126

```c
struct Actor126
```

Player drawn with a force marker.

Behavior:

- The marker offset MAY change only the render flags, hold time and kick yaw of the player.

### struct Object126

```c
struct Object126
```

Actor used as the force marker object.

Behavior:

- The marker MUST move only in the ground plane and turn about the vertical axis.

## Functions

None.

---

## Related

- Uses: [actor_definition](actor_definition.md), [aiprofile](aiprofile.md), [level_actor](level_actor.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [Source/Ai/player](../../Source/Ai/player.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md), [ai](../../Source/ai.md)
- Related Blobs: none
