<!-- cakeunbake:generated, do not edit by hand -->

[Prev](objb.md) | [Up](../../Home.md) | [Next](os_timer_nodes.md)

# object_instance_transform_and_render_views

Source: `Include/Common/object_instance_transform_and_render_views.h`

## Data

### struct ActorAnimationResetState

```c
struct ActorAnimationResetState
```

No docblock yet.

Behavior:

- Views an actor and exposes its flags, animation time and the pending and changed animation bytes that a reset clears.

### struct SineTable

```c
struct SineTable
```

No docblock yet.

Behavior:

- Holds a sine lookup table with an entry count and 120 sampled values.

### struct Box70

```c
struct Box70
```

No docblock yet.

Behavior:

- Holds the eight corner points of a bounding box followed by a mask word, 0x70 bytes in total.

### struct ActorModelResourceView

```c
struct ActorModelResourceView
```

No docblock yet.

Behavior:

- Views an actor's model resources and exposes its position, current and previous model, definition, flags, collision resource and type id.

### struct ActorPoseBufferState

```c
struct ActorPoseBufferState
```

No docblock yet.

Behavior:

- Views an actor and exposes its current and previous pose matrix buffers, two cleared words and its flags.

### struct ActorModelLoadState

```c
struct ActorModelLoadState
```

No docblock yet.

Behavior:

- Views an actor while its model loads and exposes the model header pointer, a four float rotation and the flags.

### struct Lookup

```c
struct Lookup
```

No docblock yet.

Behavior:

- Holds the draw model and draw shadow switches of an actor lookup entry together with its resource pointer.

### struct BoneBoundsActorView

```c
struct BoneBoundsActorView
```

No docblock yet.

Behavior:

- Views an actor for bone bounds and exposes its team, current and previous pose matrices, flags and bone mask.

### struct BlendPartBlockView

```c
struct BlendPartBlockView
```

No docblock yet.

Behavior:

- Holds one blend part block as six raw words.

### struct TypeEntry

```c
struct TypeEntry
```

No docblock yet.

Behavior:

- Pairs a data pointer with the callback that is invoked for that actor type entry.

### struct ActorModelCallbackView

```c
struct ActorModelCallbackView
```

No docblock yet.

Behavior:

- Views an actor and exposes the model collision callback stored at offset 644.

### struct ActorLightingBlockView

```c
struct ActorLightingBlockView
```

No docblock yet.

Behavior:

- Views an actor and exposes its two lighting blocks at offset 0x140.

### struct RootMotionActorView

```c
struct RootMotionActorView
```

No docblock yet.

Behavior:

- Views an actor for root motion and exposes its team, position, previous pose matrices, type, flags and bone mask.

### struct ActorCollisionResourceView

```c
struct ActorCollisionResourceView
```

No docblock yet.

Behavior:

- Views an actor and exposes its collision info pointer at offset 0xC.

### struct ActorCollisionDataView

```c
struct ActorCollisionDataView
```

No docblock yet.

Behavior:

- Views actor collision data and exposes its collision parameter value at offset 0x8.

### struct TintedPlayerRenderActor

```c
struct TintedPlayerRenderActor
```

No docblock yet.

Behavior:

- Views a player actor drawn with a tint and exposes its render variant, positions, rotation, pose matrices and four blend part blocks.

### struct Actor36

```c
struct Actor36
```

No docblock yet.

Behavior:

- Views an actor and exposes its position, scale, heading, matrix, bounding box, current and previous animation tracks, blend values and update callback.

### struct ActorRenderSettings

```c
struct ActorRenderSettings
```

No docblock yet.

Behavior:

- Holds the options passed with an actor render submission: draw model and shadow switches, the view and the blob shadow offset.

## Functions

None.

---

## Related

- Uses: [level_input](level_input.md), [localdecoderange](localdecoderange.md), [material_tree](material_tree.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [vector4f](vector4f.md), [material_records](../Render/material_records.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md)
- Related Blobs: none
