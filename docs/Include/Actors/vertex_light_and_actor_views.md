<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Achieve/weapon_unlock_records.md) | [Up](../../Home.md) | [Next](../Ai/cbarrel_layouts.md)

# vertex_light_and_actor_views

Source: `Include/Actors/vertex_light_and_actor_views.h`

## Data

### struct TriggerSoundIdView

```c
struct TriggerSoundIdView
```

Trigger field that holds a sound id.

Behavior:

- A trigger reads the sound id it plays through this layout.

### struct TriggerActorTransformView

```c
struct TriggerActorTransformView
```

Actor position, heading and flags used by triggers.

Behavior:

- A trigger reads the actor's position, yaw and flags through this layout.

### struct TriggerTargetTransformView

```c
struct TriggerTargetTransformView
```

Captured target position and heading of a trigger.

Behavior:

- A trigger stores the target's captured position and yaw through this layout.

### struct TriggerActivationView

```c
struct TriggerActivationView
```

Enabled flag of a trigger.

Behavior:

- A trigger reads whether it is enabled through this layout.

### struct Vertex38

```c
struct Vertex38
```

One vertex of a 38 byte vertex table.

Behavior:

- Level geometry reads each vertex's position, flags, texture coordinates, normal and alpha from this record.

### struct Vertices38

```c
struct Vertices38
```

A vertex table with its stride and count.

Behavior:

- Level geometry reads the vertex stride and count and then the vertices that follow.

### struct Light38

```c
struct Light38
```

Light record with a direction.

Behavior:

- Level lighting reads the direction bytes of a light from this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [lighting](../../Source/Engine/lighting.md), [link](../../Source/Engine/link.md)
- Related Blobs: none
