<!-- cakeunbake:generated, do not edit by hand -->

[Prev](camera_layouts.md) | [Up](../../Home.md) | [Next](fade_and_color_blend_views.md)

# collision_sweep_views

Source: `Include/Camera/collision_sweep_views.h`

## Data

### struct CollisionState

```c
struct CollisionState
```

Two activity words of a collision actor.

Behavior:

- A collision sweep reads whether the actor is active through this layout.

### struct UnicolMotionSettings

```c
struct UnicolMotionSettings
```

How an actor's motion reacts to the ground and to other actors.

Behavior:

- A moving actor collides with the ground and with instances as these flags and behaviors say.

### struct Access_s32_C4

```c
struct Access_s32_C4
```

A word at offset 0xC4 of a collision actor.

Behavior:

- A collision sweep reads that word through this layout.

### struct Access_s32_D0

```c
struct Access_s32_D0
```

A word at offset 0xD0 of a collision actor.

Behavior:

- A collision sweep reads that word through this layout.

### struct Group

```c
struct Group
```

A group of actors with a lead and its members.

Behavior:

- A collision sweep walks the members of a group starting from its lead.

### struct VectorPair

```c
struct VectorPair
```

Two vectors, the start and the end of a sweep.

Behavior:

- A collision sweep moves a point from the first vector to the second.

### struct CollisionSweepWork

```c
struct CollisionSweepWork
```

Scratch space of one collision sweep.

Behavior:

- A collision sweep keeps its working data here while it runs.

### struct UnicolCurrentActorRoom

```c
struct UnicolCurrentActorRoom
```

The room position of the actor being moved.

Behavior:

- A collision sweep reads the room position of the current actor through this layout.

### struct Access_s8_E6

```c
struct Access_s8_E6
```

A byte at offset 0xE6 of a collision actor.

Behavior:

- A collision sweep reads that byte through this layout.

## Functions

None.

---

## Related

- Uses: [group](../Common/group.md), [legacy_collision_actor](../Common/legacy_collision_actor.md), [motion_step](../Common/motion_step.md), [sharedplayer](../Common/sharedplayer.md), [types](../types.md)
- Used By: [sequence](../../Source/Engine/Cinema/sequence.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [unicol](../../Source/Engine/Unicol/unicol.md)
- Related Blobs: none
