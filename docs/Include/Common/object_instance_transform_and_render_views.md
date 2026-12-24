<!-- cakeunbake:generated, do not edit by hand -->

[Prev](objb.md) | [Up](../../Home.md) | [Next](os_timer_nodes.md)

# object_instance_transform_and_render_views

Source: `Include/Common/object_instance_transform_and_render_views.h`

## Data

### struct SineTable

```c
struct SineTable
```

Sine lookup table.

Behavior:

- Samples MUST be indexed modulo the table size.

### struct ActorModelLoadState

```c
struct ActorModelLoadState
```

Actor whose ground rotation is updated after its model loads.

Behavior:

- The ground polygon MUST be set before the rotation follows it.

### struct Lookup

```c
struct Lookup
```

Model draw settings.

Behavior:

- The model MUST be drawn only when drawModel is nonzero.

### struct TypeEntry

```c
struct TypeEntry
```

Operations of one actor type.

Behavior:

- The callback MUST be checked for null before it is called.

### struct TintedPlayerRenderActor

```c
struct TintedPlayerRenderActor
```

Player actor drawn with a tint.

Behavior:

- Lighting MUST be selected by the current lighting buffer index.

### struct ActorRenderSettings

```c
struct ActorRenderSettings
```

Options passed with an actor render submission.

Behavior:

- Each switch MUST be tested before its part is drawn.

## Functions

None.

---

## Related

- Uses: [level_actor](level_actor.md), [level_input](level_input.md), [localdecoderange](localdecoderange.md), [material_tree](material_tree.md), [particle_lighting](particle_lighting.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md)
- Related Blobs: none
